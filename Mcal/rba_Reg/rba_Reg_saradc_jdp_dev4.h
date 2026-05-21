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

#ifndef RBA_SARADC_JDP_DEV4_H
#define RBA_SARADC_JDP_DEV4_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_SARADC_UL(x) x##UL
#define RBA_REG_SARADC_NUM_CHL  (8)
#define RBA_REG_SARADC_NUM_UNIT    (12)
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module SARADC on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 MCR;                                             //[0xFFE3C000] : Main Configuration Register
    volatile uint32 MSR;                                             //[0xFFE3C004] : Main Status Register
    volatile uint32 RESERVED0[2];                                    //[0xFFE3C008...0xFFE3C00F] : reserved space
    volatile uint32 ISR;                                             //[0xFFE3C010] : Interrupt Status Register
    volatile uint32 ICIPR[3];                                        //[0xFFE3C014...0xFFE3C01C] : Internal channel Interrupt Pending Register
    volatile uint32 IMR;                                             //[0xFFE3C020] : Interrupt Mask Register
    volatile uint32 ICIMR[3];                                        //[0xFFE3C024...0xFFE3C02C] : Internal Channel Interrupt Mask Register
    volatile uint32 WTISR;                                           //[0xFFE3C030] : Watchdog Threshold Interrupt Status Register
    volatile uint32 WTIMR;                                           //[0xFFE3C034] : Watchdog Threshold Interrupt Mask Register
    volatile uint32 RESERVED1[2];                                    //[0xFFE3C038...0xFFE3C03F] : reserved space
    volatile uint32 DMAE;                                            //[0xFFE3C040] : DMA Enable Register
    volatile uint32 ICDSR[3];                                        //[0xFFE3C044...0xFFE3C04C] : Internal Channel DMA Select Register
    volatile uint32 RESERVED2[4];                                    //[0xFFE3C050...0xFFE3C05F] : reserved space
    volatile uint32 WTHRHLRA[4];                                     //[0xFFE3C060...0xFFE3C06C] : Watchdog Threshold Register
    volatile uint32 RESERVED3[9];                                    //[0xFFE3C070...0xFFE3C093] : reserved space
    volatile uint32 CTR[4];                                          //[0xFFE3C094...0xFFE3C0A0] : Conversion Timing Register
    volatile uint32 ICNCMR[3];                                       //[0xFFE3C0A4...0xFFE3C0AC] : Internal Channel Normal Conversion Mask Register
    volatile uint32 RESERVED4[1];                                    //[0xFFE3C0B0...0xFFE3C0B3] : reserved space
    volatile uint32 ICJCMR[3];                                       //[0xFFE3C0B4...0xFFE3C0BC] : Internal Channel Injected Conversion Mask Register
    volatile uint32 RESERVED5[2];                                    //[0xFFE3C0C0...0xFFE3C0C7] : reserved space
    volatile uint32 PDEDR;                                           //[0xFFE3C0C8] : Power Down Exit Delay Register
    volatile uint32 RESERVED6[13];                                   //[0xFFE3C0CC...0xFFE3C0FF] : reserved space
    volatile uint32 ICDR[96];                                        //[0xFFE3C100...0xFFE3C27C] : Internal Channel Data Register
    volatile uint32 WTHRHLRB4_15[12];                                //[0xFFE3C280...0xFFE3C2AC] : Watchdog Threshold Register
    volatile uint32 ICWSELR[12];                                     //[0xFFE3C2B0...0xFFE3C2DC] : Internal Channel Watchdog Selection Register
    volatile uint32 ICWENR[3];                                       //[0xFFE3C2E0...0xFFE3C2E8] : Internal Channel Watchdog Enable Register
    volatile uint32 RESERVED8[1];                                    //[0xFFE3C2EC...0xFFE3C2EF] : reserved space
    volatile uint32 ICAWORR[3];                                      //[0xFFE3C2F0...0xFFE3C2F8] : Internal Channel Analog Watchdog Out of Range register
    volatile uint32 RESERVED9[65];                                   //[0xFFE3C2FC...0xFFE3C3FF] : reserved space
    volatile uint32 TCIPR;                                           //[0xFFE3C400] : Test Channel Interrupt Pending Register
    volatile uint32 TCIMR;                                           //[0xFFE3C404] : Test Channel Interrupt Mask Register
    volatile uint32 TCDSR;                                           //[0xFFE3C408] : Test Channel DMA Select Register
    volatile uint32 TCNCMR;                                          //[0xFFE3C40C] : Test Channel Normal Conversion Mask Register
    volatile uint32 TCJCMR;                                          //[0xFFE3C410] : Test Channel Injected Conversion Mask Register
    volatile uint32 TCWSELR[4];                                      //[0xFFE3C414...0xFFE3C420] : Test Channel Watchdog Selection Register
    volatile uint32 TCWENR;                                          //[0xFFE3C424] : Test Channel Watchdog Enable Register
    volatile uint32 TCAWORR;                                         //[0xFFE3C428] : Test Channel Analog Watchdog Out of Range Register
    volatile uint32 RESERVED10[1];                                   //[0xFFE3C42C...0xFFE3C42F] : reserved space
    volatile uint32 TCCAPR[8];                                       //[0xFFE3C430...0xFFE3C44C] : Test Channel Connection with Analog Pin Register
    volatile uint32 TCDR96_127[32];                                  //[0xFFE3C450] : Test Channel Data Register
    volatile uint32 RESERVED11[12];                                  //[0xFFE3C4D0...0xFFE3C4FF] : reserved space
    volatile uint32 ECDSD;                                           //[0xFFE3C500] : External Channel Decode Signals Delay Register
    volatile uint32 RESERVED12[3];                                   //[0xFFE3C504...0xFFE3C50F] : reserved space
    volatile uint32 ECIPR[4];                                        //[0xFFE3C510...0xFFE3C51C] : External Channel Interrupt Pending Register
    volatile uint32 ECIMR[4];                                        //[0xFFE3C520...0xFFE3C52C] : External Channel Interrupt Mask Register
    volatile uint32 ECDSR[4];                                        //[0xFFE3C530...0xFFE3C53C] : External Channel DMA Select Register
    volatile uint32 ECNCMR[4];                                       //[0xFFE3C540...0xFFE3C54C] : External Channel Normal Conversion Mask Register
    volatile uint32 ECJCMR[4];                                       //[0xFFE3C550...0xFFE3C55C] : External Channel Injected Conversion Mask Register
    volatile uint32 ECWSELR[16];                                     //[0xFFE3C560...0xFFE3C59C] : External Channel Watchdog Selection Register
    volatile uint32 ECWENR[4];                                       //[0xFFE3C5A0...0xFFE3C5AC] : External Channel Watchdog Enable Register
    volatile uint32 ECAWORR[4];                                      //[0xFFE3C5B0...0xFFE3C5BC] : External Channel Analog Watchdog Out of Range register
    volatile uint32 ECMICR[4];                                       //[0xFFE3C5C0...0xFFE3C5CC] : External Channel Mapping to Internal Channel Register
    volatile uint32 ECDR128_255[128];                                //[0xFFE3C5D0] : external Channel Data Register
} rba_Reg_SARADC_tst;

/* C-structure definition for hardware module */
typedef struct
{
    rba_Reg_SARADC_tst* UNIT[RBA_REG_SARADC_NUM_UNIT];
} rba_Reg_SARADC_Unit_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */

extern rba_Reg_SARADC_tst SARADC_1      RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SARADC_tst SARADC_7      RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SARADC_tst SARADC_5      RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SARADC_tst SARADC_2      RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SARADC_tst SARADC_6      RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SARADC_tst SARADC_0      RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SARADC_tst SARADC_B      RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SARADC_tst SARADC_9      RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SARADC_tst SARADC_3      RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SARADC_tst SARADC_4      RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SARADC_tst SARADC_8      RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SARADC_tst SARADC_10     RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_SARADC_MCR_PWDN (RW) */
#define RBA_REG_SARADC_MCR_PWDN_POS                                        RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_MCR_PWDN_LEN                                        RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_MCR_EDCSELF (RW) */
#define RBA_REG_SARADC_MCR_EDCSELF_POS                                     RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_MCR_EDCSELF_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_MCR_FRZ (RW) */
#define RBA_REG_SARADC_MCR_FRZ_POS                                         RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_MCR_FRZ_LEN                                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_MCR_ABORT (RW) */
#define RBA_REG_SARADC_MCR_ABORT_POS                                       RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_MCR_ABORT_LEN                                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_MCR_ABORTCHAIN (RW) */
#define RBA_REG_SARADC_MCR_ABORTCHAIN_POS                                  RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_MCR_ABORTCHAIN_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_MCR_JTRGSEL (RW) */
#define RBA_REG_SARADC_MCR_JTRGSEL_POS                                     RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_MCR_JTRGSEL_LEN                                     RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_MCR_WTRIGOUT (RW) */
#define RBA_REG_SARADC_MCR_WTRIGOUT_POS                                    RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_MCR_WTRIGOUT_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_MCR_CTU_MODE (RW) */
#define RBA_REG_SARADC_MCR_CTU_MODE_POS                                    RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_MCR_CTU_MODE_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_MCR_CTUEN (RW) */
#define RBA_REG_SARADC_MCR_CTUEN_POS                                       RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_MCR_CTUEN_LEN                                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_MCR_JTRGSEQ (RW) */
#define RBA_REG_SARADC_MCR_JTRGSEQ_POS                                     RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_MCR_JTRGSEQ_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_MCR_JEDGESEL (RW) */
#define RBA_REG_SARADC_MCR_JEDGESEL_POS                                    RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_MCR_JEDGESEL_LEN                                    RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_MCR_JTRGEN (RW) */
#define RBA_REG_SARADC_MCR_JTRGEN_POS                                      RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_MCR_JTRGEN_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_MCR_JSTART (RW) */
#define RBA_REG_SARADC_MCR_JSTART_POS                                      RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_MCR_JSTART_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_MCR_NEDGESEL (RW) */
#define RBA_REG_SARADC_MCR_NEDGESEL_POS                                    RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_MCR_NEDGESEL_LEN                                    RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_MCR_NTRGEN (RW) */
#define RBA_REG_SARADC_MCR_NTRGEN_POS                                      RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_MCR_NTRGEN_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_MCR_NSTART (RW) */
#define RBA_REG_SARADC_MCR_NSTART_POS                                      RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_MCR_NSTART_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_MCR_XSTRTEN (RW) */
#define RBA_REG_SARADC_MCR_XSTRTEN_POS                                     RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_MCR_XSTRTEN_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_MCR_MODE (RW) */
#define RBA_REG_SARADC_MCR_MODE_POS                                        RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_MCR_MODE_LEN                                        RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_MCR_WLSIDE (RW) */
#define RBA_REG_SARADC_MCR_WLSIDE_POS                                      RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_MCR_WLSIDE_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_MCR_OWREN (RW) */
#define RBA_REG_SARADC_MCR_OWREN_POS                                       RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_MCR_OWREN_LEN                                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_MSR_ADCSTATUS (RO) */
#define RBA_REG_SARADC_MSR_ADCSTATUS_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_MSR_ADCSTATUS_LEN                                   RBA_REG_SARADC_UL(3)

/* RBA_REG_SARADC_MSR_CHADDR (RO) */
#define RBA_REG_SARADC_MSR_CHADDR_POS                                      RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_MSR_CHADDR_LEN                                      RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_MSR_CTUSTART (RO) */
#define RBA_REG_SARADC_MSR_CTUSTART_POS                                    RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_MSR_CTUSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_MSR_JABORTCHAIN (RO) */
#define RBA_REG_SARADC_MSR_JABORTCHAIN_POS                                 RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_MSR_JABORTCHAIN_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_MSR_JSTART (RO) */
#define RBA_REG_SARADC_MSR_JSTART_POS                                      RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_MSR_JSTART_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_MSR_NSTART (RO) */
#define RBA_REG_SARADC_MSR_NSTART_POS                                      RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_MSR_NSTART_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_ISR_NECH (W1C) */
#define RBA_REG_SARADC_ISR_NECH_POS                                        RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ISR_NECH_LEN                                        RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_ISR_NEOC (W1C) */
#define RBA_REG_SARADC_ISR_NEOC_POS                                        RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_ISR_NEOC_LEN                                        RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_ISR_JECH (W1C) */
#define RBA_REG_SARADC_ISR_JECH_POS                                        RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_ISR_JECH_LEN                                        RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_ISR_JEOC (W1C) */
#define RBA_REG_SARADC_ISR_JEOC_POS                                        RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_ISR_JEOC_LEN                                        RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_ISR_EOCTU (W1C) */
#define RBA_REG_SARADC_ISR_EOCTU_POS                                       RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_ISR_EOCTU_LEN                                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_ICIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_ICIPRx_EOC_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ICIPRx_EOC_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_IMR_MSKNECH (RW) */
#define RBA_REG_SARADC_IMR_MSKNECH_POS                                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_IMR_MSKNECH_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_IMR_MSKNEOC (RW) */
#define RBA_REG_SARADC_IMR_MSKNEOC_POS                                     RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_IMR_MSKNEOC_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_IMR_MSKJECH (RW) */
#define RBA_REG_SARADC_IMR_MSKJECH_POS                                     RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_IMR_MSKJECH_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_IMR_MSKJEOC (RW) */
#define RBA_REG_SARADC_IMR_MSKJEOC_POS                                     RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_IMR_MSKJEOC_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_IMR_MSKEOCTU (RW) */
#define RBA_REG_SARADC_IMR_MSKEOCTU_POS                                    RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_IMR_MSKEOCTU_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_ICIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_ICIMRx_IM_CH_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ICIMRx_IM_CH_LEN                                    RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_WTISR_WDG0L (W1C) */
#define RBA_REG_SARADC_WTISR_WDG0L_POS                                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_WTISR_WDG0L_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG0H (W1C) */
#define RBA_REG_SARADC_WTISR_WDG0H_POS                                     RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_WTISR_WDG0H_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG1L (W1C) */
#define RBA_REG_SARADC_WTISR_WDG1L_POS                                     RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_WTISR_WDG1L_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG1H (W1C) */
#define RBA_REG_SARADC_WTISR_WDG1H_POS                                     RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_WTISR_WDG1H_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG2L (W1C) */
#define RBA_REG_SARADC_WTISR_WDG2L_POS                                     RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_WTISR_WDG2L_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG2H (W1C) */
#define RBA_REG_SARADC_WTISR_WDG2H_POS                                     RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_WTISR_WDG2H_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG3L (W1C) */
#define RBA_REG_SARADC_WTISR_WDG3L_POS                                     RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_WTISR_WDG3L_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG3H (W1C) */
#define RBA_REG_SARADC_WTISR_WDG3H_POS                                     RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_WTISR_WDG3H_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG4L (W1C) */
#define RBA_REG_SARADC_WTISR_WDG4L_POS                                     RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_WTISR_WDG4L_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG4H (W1C) */
#define RBA_REG_SARADC_WTISR_WDG4H_POS                                     RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_WTISR_WDG4H_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG5L (W1C) */
#define RBA_REG_SARADC_WTISR_WDG5L_POS                                     RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_WTISR_WDG5L_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG5H (W1C) */
#define RBA_REG_SARADC_WTISR_WDG5H_POS                                     RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_WTISR_WDG5H_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG6L (W1C) */
#define RBA_REG_SARADC_WTISR_WDG6L_POS                                     RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_WTISR_WDG6L_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG6H (W1C) */
#define RBA_REG_SARADC_WTISR_WDG6H_POS                                     RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_WTISR_WDG6H_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG7L (W1C) */
#define RBA_REG_SARADC_WTISR_WDG7L_POS                                     RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_WTISR_WDG7L_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG7H (W1C) */
#define RBA_REG_SARADC_WTISR_WDG7H_POS                                     RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_WTISR_WDG7H_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG8L (W1C) */
#define RBA_REG_SARADC_WTISR_WDG8L_POS                                     RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_WTISR_WDG8L_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG8H (W1C) */
#define RBA_REG_SARADC_WTISR_WDG8H_POS                                     RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_WTISR_WDG8H_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG9L (W1C) */
#define RBA_REG_SARADC_WTISR_WDG9L_POS                                     RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_WTISR_WDG9L_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG9H (W1C) */
#define RBA_REG_SARADC_WTISR_WDG9H_POS                                     RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_WTISR_WDG9H_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG10L (W1C) */
#define RBA_REG_SARADC_WTISR_WDG10L_POS                                    RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_WTISR_WDG10L_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG10H (W1C) */
#define RBA_REG_SARADC_WTISR_WDG10H_POS                                    RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_WTISR_WDG10H_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG11L (W1C) */
#define RBA_REG_SARADC_WTISR_WDG11L_POS                                    RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_WTISR_WDG11L_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG11H (W1C) */
#define RBA_REG_SARADC_WTISR_WDG11H_POS                                    RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_WTISR_WDG11H_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG12L (W1C) */
#define RBA_REG_SARADC_WTISR_WDG12L_POS                                    RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_WTISR_WDG12L_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG12H (W1C) */
#define RBA_REG_SARADC_WTISR_WDG12H_POS                                    RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_WTISR_WDG12H_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG13L (W1C) */
#define RBA_REG_SARADC_WTISR_WDG13L_POS                                    RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_WTISR_WDG13L_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG13H (W1C) */
#define RBA_REG_SARADC_WTISR_WDG13H_POS                                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_WTISR_WDG13H_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG14L (W1C) */
#define RBA_REG_SARADC_WTISR_WDG14L_POS                                    RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_WTISR_WDG14L_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG14H (W1C) */
#define RBA_REG_SARADC_WTISR_WDG14H_POS                                    RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_WTISR_WDG14H_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG15L (W1C) */
#define RBA_REG_SARADC_WTISR_WDG15L_POS                                    RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_WTISR_WDG15L_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTISR_WDG15H (W1C) */
#define RBA_REG_SARADC_WTISR_WDG15H_POS                                    RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_WTISR_WDG15H_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG0L (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG0L_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_WTIMR_MSKWDG0L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG0H (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG0H_POS                                  RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_WTIMR_MSKWDG0H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG1L (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG1L_POS                                  RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_WTIMR_MSKWDG1L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG1H (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG1H_POS                                  RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_WTIMR_MSKWDG1H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG2L (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG2L_POS                                  RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_WTIMR_MSKWDG2L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG2H (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG2H_POS                                  RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_WTIMR_MSKWDG2H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG3L (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG3L_POS                                  RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_WTIMR_MSKWDG3L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG3H (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG3H_POS                                  RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_WTIMR_MSKWDG3H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG4L (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG4L_POS                                  RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_WTIMR_MSKWDG4L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG4H (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG4H_POS                                  RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_WTIMR_MSKWDG4H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG5L (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG5L_POS                                  RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_WTIMR_MSKWDG5L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG5H (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG5H_POS                                  RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_WTIMR_MSKWDG5H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG6L (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG6L_POS                                  RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_WTIMR_MSKWDG6L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG6H (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG6H_POS                                  RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_WTIMR_MSKWDG6H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG7L (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG7L_POS                                  RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_WTIMR_MSKWDG7L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG7H (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG7H_POS                                  RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_WTIMR_MSKWDG7H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG8L (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG8L_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_WTIMR_MSKWDG8L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG8H (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG8H_POS                                  RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_WTIMR_MSKWDG8H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG9L (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG9L_POS                                  RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_WTIMR_MSKWDG9L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG9H (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG9H_POS                                  RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_WTIMR_MSKWDG9H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG10L (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG10L_POS                                 RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_WTIMR_MSKWDG10L_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG10H (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG10H_POS                                 RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_WTIMR_MSKWDG10H_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG11L (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG11L_POS                                 RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_WTIMR_MSKWDG11L_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG11H (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG11H_POS                                 RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_WTIMR_MSKWDG11H_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG12L (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG12L_POS                                 RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_WTIMR_MSKWDG12L_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG12H (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG12H_POS                                 RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_WTIMR_MSKWDG12H_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG13L (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG13L_POS                                 RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_WTIMR_MSKWDG13L_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG13H (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG13H_POS                                 RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_WTIMR_MSKWDG13H_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG14L (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG14L_POS                                 RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_WTIMR_MSKWDG14L_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG14H (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG14H_POS                                 RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_WTIMR_MSKWDG14H_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG15L (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG15L_POS                                 RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_WTIMR_MSKWDG15L_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTIMR_MSKWDG15H (RW) */
#define RBA_REG_SARADC_WTIMR_MSKWDG15H_POS                                 RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_WTIMR_MSKWDG15H_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_DMAE_DMAEN (RW) */
#define RBA_REG_SARADC_DMAE_DMAEN_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_DMAE_DMAEN_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_DMAE_DCLR (RW) */
#define RBA_REG_SARADC_DMAE_DCLR_POS                                       RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_DMAE_DCLR_LEN                                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_ICDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_ICDSRx_DS_CH_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ICDSRx_DS_CH_LEN                                    RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_WTHRHLRAx_THRL (RW) */
#define RBA_REG_SARADC_WTHRHLRAx_THRL_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_WTHRHLRAx_THRL_LEN                                  RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_WTHRHLRAx_THRH (RW) */
#define RBA_REG_SARADC_WTHRHLRAx_THRH_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_WTHRHLRAx_THRH_LEN                                  RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_CTRx_INPSAMP (RW) */
#define RBA_REG_SARADC_CTRx_INPSAMP_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_CTRx_INPSAMP_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_CTRx_PRECHG (RW) */
#define RBA_REG_SARADC_CTRx_PRECHG_POS                                     RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_CTRx_PRECHG_LEN                                     RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ICNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_ICNCMRx_NCE_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ICNCMRx_NCE_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_ICJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_ICJCMRx_JCE_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ICJCMRx_JCE_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_PDEDR_PDED (RW) */
#define RBA_REG_SARADC_PDEDR_PDED_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_PDEDR_PDED_LEN                                      RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_ICDRx_CDATA (RW) */
#define RBA_REG_SARADC_ICDRx_CDATA_POS                                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ICDRx_CDATA_LEN                                     RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_ICDRx_RESULT (RW) */
#define RBA_REG_SARADC_ICDRx_RESULT_POS                                    RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_ICDRx_RESULT_LEN                                    RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_ICDRx_OVERW (RW) */
#define RBA_REG_SARADC_ICDRx_OVERW_POS                                     RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_ICDRx_OVERW_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_ICDRx_VALID (RW) */
#define RBA_REG_SARADC_ICDRx_VALID_POS                                     RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_ICDRx_VALID_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_ICDRx_CTSEL (RW) */
#define RBA_REG_SARADC_ICDRx_CTSEL_POS                                     RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_ICDRx_CTSEL_LEN                                     RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_ICDRx_PCE (RW) */
#define RBA_REG_SARADC_ICDRx_PCE_POS                                       RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_ICDRx_PCE_LEN                                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_ICDRx_REFSEL (RW) */
#define RBA_REG_SARADC_ICDRx_REFSEL_POS                                    RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_ICDRx_REFSEL_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_WTHRHLRB4_15x_THRL (RW) */
#define RBA_REG_SARADC_WTHRHLRB4_15x_THRL_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_WTHRHLRB4_15x_THRL_LEN                              RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_WTHRHLRB4_15x_THRH (RW) */
#define RBA_REG_SARADC_WTHRHLRB4_15x_THRH_POS                              RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_WTHRHLRB4_15x_THRH_LEN                              RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_ICWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_ICWSELRx_WSEL_CH0_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ICWSELRx_WSEL_CH0_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ICWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_ICWSELRx_WSEL_CH1_POS                               RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_ICWSELRx_WSEL_CH1_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ICWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_ICWSELRx_WSEL_CH2_POS                               RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_ICWSELRx_WSEL_CH2_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ICWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_ICWSELRx_WSEL_CH3_POS                               RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_ICWSELRx_WSEL_CH3_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ICWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_ICWSELRx_WSEL_CH4_POS                               RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_ICWSELRx_WSEL_CH4_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ICWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_ICWSELRx_WSEL_CH5_POS                               RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_ICWSELRx_WSEL_CH5_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ICWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_ICWSELRx_WSEL_CH6_POS                               RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_ICWSELRx_WSEL_CH6_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ICWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_ICWSELRx_WSEL_CH7_POS                               RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_ICWSELRx_WSEL_CH7_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ICWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_ICWENRx_WEN_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ICWENRx_WEN_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_ICAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_ICAWORRx_AWOR_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ICAWORRx_AWOR_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_TCIPR_EOC_CH (RO) */
#define RBA_REG_SARADC_TCIPR_EOC_CH_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_TCIPR_EOC_CH_LEN                                    RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_TCIMR_IM_CH (RW) */
#define RBA_REG_SARADC_TCIMR_IM_CH_POS                                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_TCIMR_IM_CH_LEN                                     RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_TCDSR_DS_CH (RW) */
#define RBA_REG_SARADC_TCDSR_DS_CH_POS                                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_TCDSR_DS_CH_LEN                                     RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_TCNCMR_NCE_CH (RW) */
#define RBA_REG_SARADC_TCNCMR_NCE_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_TCNCMR_NCE_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_TCJCMR_JCE_CH (RW) */
#define RBA_REG_SARADC_TCJCMR_JCE_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_TCJCMR_JCE_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_TCWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_TCWSELRx_WSEL_CH0_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_TCWSELRx_WSEL_CH0_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_TCWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_TCWSELRx_WSEL_CH1_POS                               RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_TCWSELRx_WSEL_CH1_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_TCWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_TCWSELRx_WSEL_CH2_POS                               RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_TCWSELRx_WSEL_CH2_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_TCWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_TCWSELRx_WSEL_CH3_POS                               RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_TCWSELRx_WSEL_CH3_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_TCWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_TCWSELRx_WSEL_CH4_POS                               RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_TCWSELRx_WSEL_CH4_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_TCWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_TCWSELRx_WSEL_CH5_POS                               RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_TCWSELRx_WSEL_CH5_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_TCWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_TCWSELRx_WSEL_CH6_POS                               RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_TCWSELRx_WSEL_CH6_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_TCWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_TCWSELRx_WSEL_CH7_POS                               RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_TCWSELRx_WSEL_CH7_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_TCWENR_WEN_CH (RW) */
#define RBA_REG_SARADC_TCWENR_WEN_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_TCWENR_WEN_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_TCAWORR_AWOR_CH (RO) */
#define RBA_REG_SARADC_TCAWORR_AWOR_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_TCAWORR_AWOR_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_TCCAPRx_ICSEL_TCH0 (RW) */
#define RBA_REG_SARADC_TCCAPRx_ICSEL_TCH0_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_TCCAPRx_ICSEL_TCH0_LEN                              RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_TCCAPRx_ESIC_TCH0 (RW) */
#define RBA_REG_SARADC_TCCAPRx_ESIC_TCH0_POS                               RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_TCCAPRx_ESIC_TCH0_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_TCCAPRx_ICSEL_TCH1 (RW) */
#define RBA_REG_SARADC_TCCAPRx_ICSEL_TCH1_POS                              RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_TCCAPRx_ICSEL_TCH1_LEN                              RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_TCCAPRx_ESIC_TCH1 (RW) */
#define RBA_REG_SARADC_TCCAPRx_ESIC_TCH1_POS                               RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_TCCAPRx_ESIC_TCH1_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_TCCAPRx_ICSEL_TCH2 (RW) */
#define RBA_REG_SARADC_TCCAPRx_ICSEL_TCH2_POS                              RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_TCCAPRx_ICSEL_TCH2_LEN                              RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_TCCAPRx_ESIC_TCH2 (RW) */
#define RBA_REG_SARADC_TCCAPRx_ESIC_TCH2_POS                               RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_TCCAPRx_ESIC_TCH2_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_TCCAPRx_ICSEL_TCH3 (RW) */
#define RBA_REG_SARADC_TCCAPRx_ICSEL_TCH3_POS                              RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_TCCAPRx_ICSEL_TCH3_LEN                              RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_TCCAPRx_ESIC_TCH3 (RW) */
#define RBA_REG_SARADC_TCCAPRx_ESIC_TCH3_POS                               RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_TCCAPRx_ESIC_TCH3_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_TCDR96_127x_CDATA (RW) */
#define RBA_REG_SARADC_TCDR96_127x_CDATA_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_TCDR96_127x_CDATA_LEN                               RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_TCDR96_127x_RESULT (RW) */
#define RBA_REG_SARADC_TCDR96_127x_RESULT_POS                              RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_TCDR96_127x_RESULT_LEN                              RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_TCDR96_127x_OVERW (RW) */
#define RBA_REG_SARADC_TCDR96_127x_OVERW_POS                               RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_TCDR96_127x_OVERW_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_TCDR96_127x_VALID (RW) */
#define RBA_REG_SARADC_TCDR96_127x_VALID_POS                               RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_TCDR96_127x_VALID_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_TCDR96_127x_CTSEL (RW) */
#define RBA_REG_SARADC_TCDR96_127x_CTSEL_POS                               RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_TCDR96_127x_CTSEL_LEN                               RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_TCDR96_127x_PCE (RW) */
#define RBA_REG_SARADC_TCDR96_127x_PCE_POS                                 RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_TCDR96_127x_PCE_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_TCDR96_127x_REFSEL (RW) */
#define RBA_REG_SARADC_TCDR96_127x_REFSEL_POS                              RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_TCDR96_127x_REFSEL_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_ECDSD_DSD (RW) */
#define RBA_REG_SARADC_ECDSD_DSD_POS                                       RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ECDSD_DSD_LEN                                       RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_ECIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_ECIPRx_EOC_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ECIPRx_EOC_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_ECIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_ECIMRx_IM_CH_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ECIMRx_IM_CH_LEN                                    RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_ECDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_ECDSRx_DS_CH_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ECDSRx_DS_CH_LEN                                    RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_ECNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_ECNCMRx_NCE_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ECNCMRx_NCE_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_ECJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_ECJCMRx_JCE_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ECJCMRx_JCE_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_ECWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_ECWSELRx_WSEL_CH0_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ECWSELRx_WSEL_CH0_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ECWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_ECWSELRx_WSEL_CH1_POS                               RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_ECWSELRx_WSEL_CH1_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ECWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_ECWSELRx_WSEL_CH2_POS                               RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_ECWSELRx_WSEL_CH2_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ECWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_ECWSELRx_WSEL_CH3_POS                               RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_ECWSELRx_WSEL_CH3_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ECWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_ECWSELRx_WSEL_CH4_POS                               RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_ECWSELRx_WSEL_CH4_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ECWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_ECWSELRx_WSEL_CH5_POS                               RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_ECWSELRx_WSEL_CH5_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ECWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_ECWSELRx_WSEL_CH6_POS                               RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_ECWSELRx_WSEL_CH6_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ECWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_ECWSELRx_WSEL_CH7_POS                               RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_ECWSELRx_WSEL_CH7_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ECWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_ECWENRx_WEN_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ECWENRx_WEN_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_ECAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_ECAWORRx_AWOR_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ECAWORRx_AWOR_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_ECMICRx_ICSEL_ECH128_135 (RW) */
#define RBA_REG_SARADC_ECMICRx_ICSEL_ECH128_135_POS                        RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ECMICRx_ICSEL_ECH128_135_LEN                        RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_ECMICRx_ICSEL_ECH136_143 (RW) */
#define RBA_REG_SARADC_ECMICRx_ICSEL_ECH136_143_POS                        RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_ECMICRx_ICSEL_ECH136_143_LEN                        RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_ECMICRx_ICSEL_ECH144_151 (RW) */
#define RBA_REG_SARADC_ECMICRx_ICSEL_ECH144_151_POS                        RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_ECMICRx_ICSEL_ECH144_151_LEN                        RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_ECMICRx_ICSEL_ECH152_159 (RW) */
#define RBA_REG_SARADC_ECMICRx_ICSEL_ECH152_159_POS                        RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_ECMICRx_ICSEL_ECH152_159_LEN                        RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_ECDR128_255x_CDATA (RW) */
#define RBA_REG_SARADC_ECDR128_255x_CDATA_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ECDR128_255x_CDATA_LEN                              RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_ECDR128_255x_RESULT (RW) */
#define RBA_REG_SARADC_ECDR128_255x_RESULT_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_ECDR128_255x_RESULT_LEN                             RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_ECDR128_255x_OVERW (RW) */
#define RBA_REG_SARADC_ECDR128_255x_OVERW_POS                              RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_ECDR128_255x_OVERW_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_ECDR128_255x_VALID (RW) */
#define RBA_REG_SARADC_ECDR128_255x_VALID_POS                              RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_ECDR128_255x_VALID_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_ECDR128_255x_CTSEL (RW) */
#define RBA_REG_SARADC_ECDR128_255x_CTSEL_POS                              RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_ECDR128_255x_CTSEL_LEN                              RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_ECDR128_255x_PCE (RW) */
#define RBA_REG_SARADC_ECDR128_255x_PCE_POS                                RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_ECDR128_255x_PCE_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_ECDR128_255x_REFSEL (RW) */
#define RBA_REG_SARADC_ECDR128_255x_REFSEL_POS                             RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_ECDR128_255x_REFSEL_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_MCR_PWDN (RW) */
#define RBA_REG_SARADC_0_MCR_PWDN_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_MCR_PWDN_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_MCR_EDCSELF (RW) */
#define RBA_REG_SARADC_0_MCR_EDCSELF_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_0_MCR_EDCSELF_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_MCR_FRZ (RW) */
#define RBA_REG_SARADC_0_MCR_FRZ_POS                                       RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_0_MCR_FRZ_LEN                                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_MCR_ABORT (RW) */
#define RBA_REG_SARADC_0_MCR_ABORT_POS                                     RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_0_MCR_ABORT_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_MCR_ABORTCHAIN (RW) */
#define RBA_REG_SARADC_0_MCR_ABORTCHAIN_POS                                RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_0_MCR_ABORTCHAIN_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_MCR_JTRGSEL (RW) */
#define RBA_REG_SARADC_0_MCR_JTRGSEL_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_0_MCR_JTRGSEL_LEN                                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_MCR_WTRIGOUT (RW) */
#define RBA_REG_SARADC_0_MCR_WTRIGOUT_POS                                  RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_0_MCR_WTRIGOUT_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_MCR_CTU_MODE (RW) */
#define RBA_REG_SARADC_0_MCR_CTU_MODE_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_0_MCR_CTU_MODE_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_MCR_CTUEN (RW) */
#define RBA_REG_SARADC_0_MCR_CTUEN_POS                                     RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_0_MCR_CTUEN_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_MCR_JTRGSEQ (RW) */
#define RBA_REG_SARADC_0_MCR_JTRGSEQ_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_0_MCR_JTRGSEQ_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_MCR_JEDGESEL (RW) */
#define RBA_REG_SARADC_0_MCR_JEDGESEL_POS                                  RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_0_MCR_JEDGESEL_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_0_MCR_JTRGEN (RW) */
#define RBA_REG_SARADC_0_MCR_JTRGEN_POS                                    RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_0_MCR_JTRGEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_MCR_JSTART (RW) */
#define RBA_REG_SARADC_0_MCR_JSTART_POS                                    RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_0_MCR_JSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_MCR_NEDGESEL (RW) */
#define RBA_REG_SARADC_0_MCR_NEDGESEL_POS                                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_0_MCR_NEDGESEL_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_0_MCR_NTRGEN (RW) */
#define RBA_REG_SARADC_0_MCR_NTRGEN_POS                                    RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_0_MCR_NTRGEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_MCR_NSTART (RW) */
#define RBA_REG_SARADC_0_MCR_NSTART_POS                                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_0_MCR_NSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_MCR_XSTRTEN (RW) */
#define RBA_REG_SARADC_0_MCR_XSTRTEN_POS                                   RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_0_MCR_XSTRTEN_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_MCR_MODE (RW) */
#define RBA_REG_SARADC_0_MCR_MODE_POS                                      RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_0_MCR_MODE_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_MCR_WLSIDE (RW) */
#define RBA_REG_SARADC_0_MCR_WLSIDE_POS                                    RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_0_MCR_WLSIDE_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_MCR_OWREN (RW) */
#define RBA_REG_SARADC_0_MCR_OWREN_POS                                     RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_0_MCR_OWREN_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_MSR_ADCSTATUS (RO) */
#define RBA_REG_SARADC_0_MSR_ADCSTATUS_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_MSR_ADCSTATUS_LEN                                 RBA_REG_SARADC_UL(3)

/* RBA_REG_SARADC_0_MSR_CHADDR (RO) */
#define RBA_REG_SARADC_0_MSR_CHADDR_POS                                    RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_0_MSR_CHADDR_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_0_MSR_CTUSTART (RO) */
#define RBA_REG_SARADC_0_MSR_CTUSTART_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_0_MSR_CTUSTART_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_MSR_JABORTCHAIN (RO) */
#define RBA_REG_SARADC_0_MSR_JABORTCHAIN_POS                               RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_0_MSR_JABORTCHAIN_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_MSR_JSTART (RO) */
#define RBA_REG_SARADC_0_MSR_JSTART_POS                                    RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_0_MSR_JSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_MSR_NSTART (RO) */
#define RBA_REG_SARADC_0_MSR_NSTART_POS                                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_0_MSR_NSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_ISR_NECH (W1C) */
#define RBA_REG_SARADC_0_ISR_NECH_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ISR_NECH_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_ISR_NEOC (W1C) */
#define RBA_REG_SARADC_0_ISR_NEOC_POS                                      RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_0_ISR_NEOC_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_ISR_JECH (W1C) */
#define RBA_REG_SARADC_0_ISR_JECH_POS                                      RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_0_ISR_JECH_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_ISR_JEOC (W1C) */
#define RBA_REG_SARADC_0_ISR_JEOC_POS                                      RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_0_ISR_JEOC_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_ISR_EOCTU (W1C) */
#define RBA_REG_SARADC_0_ISR_EOCTU_POS                                     RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_0_ISR_EOCTU_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_ICIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_0_ICIPRx_EOC_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ICIPRx_EOC_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_IMR_MSKNECH (RW) */
#define RBA_REG_SARADC_0_IMR_MSKNECH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_IMR_MSKNECH_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_IMR_MSKNEOC (RW) */
#define RBA_REG_SARADC_0_IMR_MSKNEOC_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_0_IMR_MSKNEOC_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_IMR_MSKJECH (RW) */
#define RBA_REG_SARADC_0_IMR_MSKJECH_POS                                   RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_0_IMR_MSKJECH_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_IMR_MSKJEOC (RW) */
#define RBA_REG_SARADC_0_IMR_MSKJEOC_POS                                   RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_0_IMR_MSKJEOC_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_IMR_MSKEOCTU (RW) */
#define RBA_REG_SARADC_0_IMR_MSKEOCTU_POS                                  RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_0_IMR_MSKEOCTU_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_ICIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_0_ICIMRx_IM_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ICIMRx_IM_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_WTISR_WDG0L (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG0L_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_WTISR_WDG0L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG0H (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG0H_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_0_WTISR_WDG0H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG1L (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG1L_POS                                   RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_0_WTISR_WDG1L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG1H (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG1H_POS                                   RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_0_WTISR_WDG1H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG2L (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG2L_POS                                   RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_0_WTISR_WDG2L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG2H (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG2H_POS                                   RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_0_WTISR_WDG2H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG3L (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG3L_POS                                   RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_0_WTISR_WDG3L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG3H (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG3H_POS                                   RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_0_WTISR_WDG3H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG4L (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG4L_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_0_WTISR_WDG4L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG4H (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG4H_POS                                   RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_0_WTISR_WDG4H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG5L (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG5L_POS                                   RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_0_WTISR_WDG5L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG5H (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG5H_POS                                   RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_0_WTISR_WDG5H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG6L (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG6L_POS                                   RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_0_WTISR_WDG6L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG6H (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG6H_POS                                   RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_0_WTISR_WDG6H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG7L (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG7L_POS                                   RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_0_WTISR_WDG7L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG7H (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG7H_POS                                   RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_0_WTISR_WDG7H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG8L (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG8L_POS                                   RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_0_WTISR_WDG8L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG8H (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG8H_POS                                   RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_0_WTISR_WDG8H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG9L (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG9L_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_0_WTISR_WDG9L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG9H (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG9H_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_0_WTISR_WDG9H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG10L (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG10L_POS                                  RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_0_WTISR_WDG10L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG10H (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG10H_POS                                  RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_0_WTISR_WDG10H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG11L (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG11L_POS                                  RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_0_WTISR_WDG11L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG11H (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG11H_POS                                  RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_0_WTISR_WDG11H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG12L (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG12L_POS                                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_0_WTISR_WDG12L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG12H (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG12H_POS                                  RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_0_WTISR_WDG12H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG13L (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG13L_POS                                  RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_0_WTISR_WDG13L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG13H (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG13H_POS                                  RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_0_WTISR_WDG13H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG14L (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG14L_POS                                  RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_0_WTISR_WDG14L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG14H (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG14H_POS                                  RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_0_WTISR_WDG14H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG15L (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG15L_POS                                  RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_0_WTISR_WDG15L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTISR_WDG15H (W1C) */
#define RBA_REG_SARADC_0_WTISR_WDG15H_POS                                  RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_0_WTISR_WDG15H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG0L (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG0L_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG0L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG0H (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG0H_POS                                RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG0H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG1L (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG1L_POS                                RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG1L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG1H (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG1H_POS                                RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG1H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG2L (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG2L_POS                                RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG2L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG2H (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG2H_POS                                RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG2H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG3L (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG3L_POS                                RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG3L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG3H (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG3H_POS                                RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG3H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG4L (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG4L_POS                                RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG4L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG4H (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG4H_POS                                RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG4H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG5L (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG5L_POS                                RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG5L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG5H (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG5H_POS                                RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG5H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG6L (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG6L_POS                                RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG6L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG6H (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG6H_POS                                RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG6H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG7L (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG7L_POS                                RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG7L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG7H (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG7H_POS                                RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG7H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG8L (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG8L_POS                                RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG8L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG8H (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG8H_POS                                RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG8H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG9L (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG9L_POS                                RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG9L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG9H (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG9H_POS                                RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG9H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG10L (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG10L_POS                               RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG10L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG10H (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG10H_POS                               RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG10H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG11L (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG11L_POS                               RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG11L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG11H (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG11H_POS                               RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG11H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG12L (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG12L_POS                               RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG12L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG12H (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG12H_POS                               RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG12H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG13L (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG13L_POS                               RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG13L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG13H (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG13H_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG13H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG14L (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG14L_POS                               RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG14L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG14H (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG14H_POS                               RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG14H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG15L (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG15L_POS                               RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG15L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTIMR_MSKWDG15H (RW) */
#define RBA_REG_SARADC_0_WTIMR_MSKWDG15H_POS                               RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_0_WTIMR_MSKWDG15H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_DMAE_DMAEN (RW) */
#define RBA_REG_SARADC_0_DMAE_DMAEN_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_DMAE_DMAEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_DMAE_DCLR (RW) */
#define RBA_REG_SARADC_0_DMAE_DCLR_POS                                     RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_0_DMAE_DCLR_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_ICDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_0_ICDSRx_DS_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ICDSRx_DS_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_WTHRHLRAx_THRL (RW) */
#define RBA_REG_SARADC_0_WTHRHLRAx_THRL_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_WTHRHLRAx_THRL_LEN                                RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_0_WTHRHLRAx_THRH (RW) */
#define RBA_REG_SARADC_0_WTHRHLRAx_THRH_POS                                RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_0_WTHRHLRAx_THRH_LEN                                RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_0_CTRx_INPSAMP (RW) */
#define RBA_REG_SARADC_0_CTRx_INPSAMP_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_CTRx_INPSAMP_LEN                                  RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_0_CTRx_PRECHG (RW) */
#define RBA_REG_SARADC_0_CTRx_PRECHG_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_0_CTRx_PRECHG_LEN                                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ICNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_0_ICNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ICNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_ICJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_0_ICJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ICJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_PDEDR_PDED (RW) */
#define RBA_REG_SARADC_0_PDEDR_PDED_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_PDEDR_PDED_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_0_ICDRx_CDATA (RW) */
#define RBA_REG_SARADC_0_ICDRx_CDATA_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ICDRx_CDATA_LEN                                   RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_0_ICDRx_RESULT (RW) */
#define RBA_REG_SARADC_0_ICDRx_RESULT_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_0_ICDRx_RESULT_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_0_ICDRx_OVERW (RW) */
#define RBA_REG_SARADC_0_ICDRx_OVERW_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_0_ICDRx_OVERW_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_ICDRx_VALID (RW) */
#define RBA_REG_SARADC_0_ICDRx_VALID_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_0_ICDRx_VALID_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_ICDRx_CTSEL (RW) */
#define RBA_REG_SARADC_0_ICDRx_CTSEL_POS                                   RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_0_ICDRx_CTSEL_LEN                                   RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_0_ICDRx_PCE (RW) */
#define RBA_REG_SARADC_0_ICDRx_PCE_POS                                     RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_0_ICDRx_PCE_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_ICDRx_REFSEL (RW) */
#define RBA_REG_SARADC_0_ICDRx_REFSEL_POS                                  RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_0_ICDRx_REFSEL_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_WTHRHLRB4_15x_THRL (RW) */
#define RBA_REG_SARADC_0_WTHRHLRB4_15x_THRL_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_WTHRHLRB4_15x_THRL_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_0_WTHRHLRB4_15x_THRH (RW) */
#define RBA_REG_SARADC_0_WTHRHLRB4_15x_THRH_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_0_WTHRHLRB4_15x_THRH_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_0_ICWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_0_ICWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ICWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ICWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_0_ICWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_0_ICWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ICWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_0_ICWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_0_ICWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ICWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_0_ICWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_0_ICWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ICWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_0_ICWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_0_ICWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ICWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_0_ICWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_0_ICWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ICWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_0_ICWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_0_ICWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ICWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_0_ICWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_0_ICWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ICWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_0_ICWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ICWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_ICAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_0_ICAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ICAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_TCIPR_EOC_CH (RO) */
#define RBA_REG_SARADC_0_TCIPR_EOC_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_TCIPR_EOC_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_TCIMR_IM_CH (RW) */
#define RBA_REG_SARADC_0_TCIMR_IM_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_TCIMR_IM_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_TCDSR_DS_CH (RW) */
#define RBA_REG_SARADC_0_TCDSR_DS_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_TCDSR_DS_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_TCNCMR_NCE_CH (RW) */
#define RBA_REG_SARADC_0_TCNCMR_NCE_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_TCNCMR_NCE_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_TCJCMR_JCE_CH (RW) */
#define RBA_REG_SARADC_0_TCJCMR_JCE_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_TCJCMR_JCE_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_TCWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_TCWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_TCWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_TCWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_TCWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_TCWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_TCWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_TCWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_TCWENR_WEN_CH (RW) */
#define RBA_REG_SARADC_0_TCWENR_WEN_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_TCWENR_WEN_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_TCAWORR_AWOR_CH (RO) */
#define RBA_REG_SARADC_0_TCAWORR_AWOR_CH_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_TCAWORR_AWOR_CH_LEN                               RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_TCCAPRx_ICSEL_TCH0 (RW) */
#define RBA_REG_SARADC_0_TCCAPRx_ICSEL_TCH0_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_TCCAPRx_ICSEL_TCH0_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_0_TCCAPRx_ESIC_TCH0 (RW) */
#define RBA_REG_SARADC_0_TCCAPRx_ESIC_TCH0_POS                             RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_0_TCCAPRx_ESIC_TCH0_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_TCCAPRx_ICSEL_TCH1 (RW) */
#define RBA_REG_SARADC_0_TCCAPRx_ICSEL_TCH1_POS                            RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_0_TCCAPRx_ICSEL_TCH1_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_0_TCCAPRx_ESIC_TCH1 (RW) */
#define RBA_REG_SARADC_0_TCCAPRx_ESIC_TCH1_POS                             RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_0_TCCAPRx_ESIC_TCH1_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_TCCAPRx_ICSEL_TCH2 (RW) */
#define RBA_REG_SARADC_0_TCCAPRx_ICSEL_TCH2_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_0_TCCAPRx_ICSEL_TCH2_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_0_TCCAPRx_ESIC_TCH2 (RW) */
#define RBA_REG_SARADC_0_TCCAPRx_ESIC_TCH2_POS                             RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_0_TCCAPRx_ESIC_TCH2_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_TCCAPRx_ICSEL_TCH3 (RW) */
#define RBA_REG_SARADC_0_TCCAPRx_ICSEL_TCH3_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_0_TCCAPRx_ICSEL_TCH3_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_0_TCCAPRx_ESIC_TCH3 (RW) */
#define RBA_REG_SARADC_0_TCCAPRx_ESIC_TCH3_POS                             RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_0_TCCAPRx_ESIC_TCH3_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_TCDR96_127x_CDATA (RW) */
#define RBA_REG_SARADC_0_TCDR96_127x_CDATA_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_TCDR96_127x_CDATA_LEN                             RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_0_TCDR96_127x_RESULT (RW) */
#define RBA_REG_SARADC_0_TCDR96_127x_RESULT_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_0_TCDR96_127x_RESULT_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_0_TCDR96_127x_OVERW (RW) */
#define RBA_REG_SARADC_0_TCDR96_127x_OVERW_POS                             RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_0_TCDR96_127x_OVERW_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_TCDR96_127x_VALID (RW) */
#define RBA_REG_SARADC_0_TCDR96_127x_VALID_POS                             RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_0_TCDR96_127x_VALID_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_TCDR96_127x_CTSEL (RW) */
#define RBA_REG_SARADC_0_TCDR96_127x_CTSEL_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_0_TCDR96_127x_CTSEL_LEN                             RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_0_TCDR96_127x_PCE (RW) */
#define RBA_REG_SARADC_0_TCDR96_127x_PCE_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_0_TCDR96_127x_PCE_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_TCDR96_127x_REFSEL (RW) */
#define RBA_REG_SARADC_0_TCDR96_127x_REFSEL_POS                            RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_0_TCDR96_127x_REFSEL_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_ECDSD_DSD (RW) */
#define RBA_REG_SARADC_0_ECDSD_DSD_POS                                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ECDSD_DSD_LEN                                     RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_0_ECIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_0_ECIPRx_EOC_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ECIPRx_EOC_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_ECIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_0_ECIMRx_IM_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ECIMRx_IM_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_ECDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_0_ECDSRx_DS_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ECDSRx_DS_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_ECNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_0_ECNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ECNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_ECJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_0_ECJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ECJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_ECWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ECWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ECWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ECWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ECWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ECWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ECWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ECWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ECWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_0_ECWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ECWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_ECAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_0_ECAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ECAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_ECMICRx_ICSEL_ECH128_135 (RW) */
#define RBA_REG_SARADC_0_ECMICRx_ICSEL_ECH128_135_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ECMICRx_ICSEL_ECH128_135_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_0_ECMICRx_ICSEL_ECH136_143 (RW) */
#define RBA_REG_SARADC_0_ECMICRx_ICSEL_ECH136_143_POS                      RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_0_ECMICRx_ICSEL_ECH136_143_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_0_ECMICRx_ICSEL_ECH144_151 (RW) */
#define RBA_REG_SARADC_0_ECMICRx_ICSEL_ECH144_151_POS                      RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_0_ECMICRx_ICSEL_ECH144_151_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_0_ECMICRx_ICSEL_ECH152_159 (RW) */
#define RBA_REG_SARADC_0_ECMICRx_ICSEL_ECH152_159_POS                      RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_0_ECMICRx_ICSEL_ECH152_159_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_0_ECDR128_255x_CDATA (RW) */
#define RBA_REG_SARADC_0_ECDR128_255x_CDATA_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ECDR128_255x_CDATA_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_0_ECDR128_255x_RESULT (RW) */
#define RBA_REG_SARADC_0_ECDR128_255x_RESULT_POS                           RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_0_ECDR128_255x_RESULT_LEN                           RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_0_ECDR128_255x_OVERW (RW) */
#define RBA_REG_SARADC_0_ECDR128_255x_OVERW_POS                            RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_0_ECDR128_255x_OVERW_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_ECDR128_255x_VALID (RW) */
#define RBA_REG_SARADC_0_ECDR128_255x_VALID_POS                            RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_0_ECDR128_255x_VALID_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_ECDR128_255x_CTSEL (RW) */
#define RBA_REG_SARADC_0_ECDR128_255x_CTSEL_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_0_ECDR128_255x_CTSEL_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_0_ECDR128_255x_PCE (RW) */
#define RBA_REG_SARADC_0_ECDR128_255x_PCE_POS                              RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_0_ECDR128_255x_PCE_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_ECDR128_255x_REFSEL (RW) */
#define RBA_REG_SARADC_0_ECDR128_255x_REFSEL_POS                           RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_0_ECDR128_255x_REFSEL_LEN                           RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_MCR_PWDN (RW) */
#define RBA_REG_SARADC_2_MCR_PWDN_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_MCR_PWDN_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_MCR_EDCSELF (RW) */
#define RBA_REG_SARADC_2_MCR_EDCSELF_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_2_MCR_EDCSELF_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_MCR_FRZ (RW) */
#define RBA_REG_SARADC_2_MCR_FRZ_POS                                       RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_2_MCR_FRZ_LEN                                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_MCR_ABORT (RW) */
#define RBA_REG_SARADC_2_MCR_ABORT_POS                                     RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_2_MCR_ABORT_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_MCR_ABORTCHAIN (RW) */
#define RBA_REG_SARADC_2_MCR_ABORTCHAIN_POS                                RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_2_MCR_ABORTCHAIN_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_MCR_JTRGSEL (RW) */
#define RBA_REG_SARADC_2_MCR_JTRGSEL_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_2_MCR_JTRGSEL_LEN                                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_MCR_WTRIGOUT (RW) */
#define RBA_REG_SARADC_2_MCR_WTRIGOUT_POS                                  RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_2_MCR_WTRIGOUT_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_MCR_CTU_MODE (RW) */
#define RBA_REG_SARADC_2_MCR_CTU_MODE_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_2_MCR_CTU_MODE_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_MCR_CTUEN (RW) */
#define RBA_REG_SARADC_2_MCR_CTUEN_POS                                     RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_2_MCR_CTUEN_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_MCR_JTRGSEQ (RW) */
#define RBA_REG_SARADC_2_MCR_JTRGSEQ_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_2_MCR_JTRGSEQ_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_MCR_JEDGESEL (RW) */
#define RBA_REG_SARADC_2_MCR_JEDGESEL_POS                                  RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_2_MCR_JEDGESEL_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_2_MCR_JTRGEN (RW) */
#define RBA_REG_SARADC_2_MCR_JTRGEN_POS                                    RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_2_MCR_JTRGEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_MCR_JSTART (RW) */
#define RBA_REG_SARADC_2_MCR_JSTART_POS                                    RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_2_MCR_JSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_MCR_NEDGESEL (RW) */
#define RBA_REG_SARADC_2_MCR_NEDGESEL_POS                                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_2_MCR_NEDGESEL_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_2_MCR_NTRGEN (RW) */
#define RBA_REG_SARADC_2_MCR_NTRGEN_POS                                    RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_2_MCR_NTRGEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_MCR_NSTART (RW) */
#define RBA_REG_SARADC_2_MCR_NSTART_POS                                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_2_MCR_NSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_MCR_XSTRTEN (RW) */
#define RBA_REG_SARADC_2_MCR_XSTRTEN_POS                                   RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_2_MCR_XSTRTEN_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_MCR_MODE (RW) */
#define RBA_REG_SARADC_2_MCR_MODE_POS                                      RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_2_MCR_MODE_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_MCR_WLSIDE (RW) */
#define RBA_REG_SARADC_2_MCR_WLSIDE_POS                                    RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_2_MCR_WLSIDE_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_MCR_OWREN (RW) */
#define RBA_REG_SARADC_2_MCR_OWREN_POS                                     RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_2_MCR_OWREN_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_MSR_ADCSTATUS (RO) */
#define RBA_REG_SARADC_2_MSR_ADCSTATUS_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_MSR_ADCSTATUS_LEN                                 RBA_REG_SARADC_UL(3)

/* RBA_REG_SARADC_2_MSR_CHADDR (RO) */
#define RBA_REG_SARADC_2_MSR_CHADDR_POS                                    RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_2_MSR_CHADDR_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_2_MSR_CTUSTART (RO) */
#define RBA_REG_SARADC_2_MSR_CTUSTART_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_2_MSR_CTUSTART_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_MSR_JABORTCHAIN (RO) */
#define RBA_REG_SARADC_2_MSR_JABORTCHAIN_POS                               RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_2_MSR_JABORTCHAIN_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_MSR_JSTART (RO) */
#define RBA_REG_SARADC_2_MSR_JSTART_POS                                    RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_2_MSR_JSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_MSR_NSTART (RO) */
#define RBA_REG_SARADC_2_MSR_NSTART_POS                                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_2_MSR_NSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_ISR_NECH (W1C) */
#define RBA_REG_SARADC_2_ISR_NECH_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ISR_NECH_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_ISR_NEOC (W1C) */
#define RBA_REG_SARADC_2_ISR_NEOC_POS                                      RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_2_ISR_NEOC_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_ISR_JECH (W1C) */
#define RBA_REG_SARADC_2_ISR_JECH_POS                                      RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_2_ISR_JECH_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_ISR_JEOC (W1C) */
#define RBA_REG_SARADC_2_ISR_JEOC_POS                                      RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_2_ISR_JEOC_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_ISR_EOCTU (W1C) */
#define RBA_REG_SARADC_2_ISR_EOCTU_POS                                     RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_2_ISR_EOCTU_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_ICIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_2_ICIPRx_EOC_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ICIPRx_EOC_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_IMR_MSKNECH (RW) */
#define RBA_REG_SARADC_2_IMR_MSKNECH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_IMR_MSKNECH_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_IMR_MSKNEOC (RW) */
#define RBA_REG_SARADC_2_IMR_MSKNEOC_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_2_IMR_MSKNEOC_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_IMR_MSKJECH (RW) */
#define RBA_REG_SARADC_2_IMR_MSKJECH_POS                                   RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_2_IMR_MSKJECH_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_IMR_MSKJEOC (RW) */
#define RBA_REG_SARADC_2_IMR_MSKJEOC_POS                                   RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_2_IMR_MSKJEOC_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_IMR_MSKEOCTU (RW) */
#define RBA_REG_SARADC_2_IMR_MSKEOCTU_POS                                  RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_2_IMR_MSKEOCTU_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_ICIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_2_ICIMRx_IM_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ICIMRx_IM_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_WTISR_WDG0L (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG0L_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_WTISR_WDG0L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG0H (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG0H_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_2_WTISR_WDG0H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG1L (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG1L_POS                                   RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_2_WTISR_WDG1L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG1H (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG1H_POS                                   RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_2_WTISR_WDG1H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG2L (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG2L_POS                                   RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_2_WTISR_WDG2L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG2H (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG2H_POS                                   RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_2_WTISR_WDG2H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG3L (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG3L_POS                                   RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_2_WTISR_WDG3L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG3H (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG3H_POS                                   RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_2_WTISR_WDG3H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG4L (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG4L_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_2_WTISR_WDG4L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG4H (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG4H_POS                                   RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_2_WTISR_WDG4H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG5L (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG5L_POS                                   RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_2_WTISR_WDG5L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG5H (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG5H_POS                                   RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_2_WTISR_WDG5H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG6L (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG6L_POS                                   RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_2_WTISR_WDG6L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG6H (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG6H_POS                                   RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_2_WTISR_WDG6H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG7L (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG7L_POS                                   RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_2_WTISR_WDG7L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG7H (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG7H_POS                                   RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_2_WTISR_WDG7H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG8L (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG8L_POS                                   RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_2_WTISR_WDG8L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG8H (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG8H_POS                                   RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_2_WTISR_WDG8H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG9L (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG9L_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_2_WTISR_WDG9L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG9H (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG9H_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_2_WTISR_WDG9H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG10L (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG10L_POS                                  RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_2_WTISR_WDG10L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG10H (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG10H_POS                                  RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_2_WTISR_WDG10H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG11L (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG11L_POS                                  RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_2_WTISR_WDG11L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG11H (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG11H_POS                                  RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_2_WTISR_WDG11H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG12L (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG12L_POS                                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_2_WTISR_WDG12L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG12H (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG12H_POS                                  RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_2_WTISR_WDG12H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG13L (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG13L_POS                                  RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_2_WTISR_WDG13L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG13H (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG13H_POS                                  RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_2_WTISR_WDG13H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG14L (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG14L_POS                                  RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_2_WTISR_WDG14L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG14H (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG14H_POS                                  RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_2_WTISR_WDG14H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG15L (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG15L_POS                                  RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_2_WTISR_WDG15L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTISR_WDG15H (W1C) */
#define RBA_REG_SARADC_2_WTISR_WDG15H_POS                                  RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_2_WTISR_WDG15H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG0L (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG0L_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG0L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG0H (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG0H_POS                                RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG0H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG1L (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG1L_POS                                RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG1L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG1H (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG1H_POS                                RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG1H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG2L (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG2L_POS                                RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG2L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG2H (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG2H_POS                                RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG2H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG3L (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG3L_POS                                RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG3L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG3H (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG3H_POS                                RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG3H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG4L (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG4L_POS                                RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG4L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG4H (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG4H_POS                                RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG4H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG5L (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG5L_POS                                RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG5L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG5H (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG5H_POS                                RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG5H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG6L (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG6L_POS                                RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG6L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG6H (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG6H_POS                                RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG6H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG7L (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG7L_POS                                RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG7L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG7H (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG7H_POS                                RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG7H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG8L (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG8L_POS                                RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG8L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG8H (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG8H_POS                                RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG8H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG9L (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG9L_POS                                RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG9L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG9H (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG9H_POS                                RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG9H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG10L (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG10L_POS                               RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG10L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG10H (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG10H_POS                               RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG10H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG11L (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG11L_POS                               RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG11L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG11H (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG11H_POS                               RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG11H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG12L (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG12L_POS                               RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG12L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG12H (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG12H_POS                               RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG12H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG13L (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG13L_POS                               RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG13L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG13H (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG13H_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG13H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG14L (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG14L_POS                               RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG14L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG14H (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG14H_POS                               RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG14H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG15L (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG15L_POS                               RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG15L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTIMR_MSKWDG15H (RW) */
#define RBA_REG_SARADC_2_WTIMR_MSKWDG15H_POS                               RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_2_WTIMR_MSKWDG15H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_DMAE_DMAEN (RW) */
#define RBA_REG_SARADC_2_DMAE_DMAEN_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_DMAE_DMAEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_DMAE_DCLR (RW) */
#define RBA_REG_SARADC_2_DMAE_DCLR_POS                                     RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_2_DMAE_DCLR_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_ICDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_2_ICDSRx_DS_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ICDSRx_DS_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_WTHRHLRAx_THRL (RW) */
#define RBA_REG_SARADC_2_WTHRHLRAx_THRL_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_WTHRHLRAx_THRL_LEN                                RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_2_WTHRHLRAx_THRH (RW) */
#define RBA_REG_SARADC_2_WTHRHLRAx_THRH_POS                                RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_2_WTHRHLRAx_THRH_LEN                                RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_2_CTRx_INPSAMP (RW) */
#define RBA_REG_SARADC_2_CTRx_INPSAMP_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_CTRx_INPSAMP_LEN                                  RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_2_CTRx_PRECHG (RW) */
#define RBA_REG_SARADC_2_CTRx_PRECHG_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_2_CTRx_PRECHG_LEN                                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ICNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_2_ICNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ICNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_ICJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_2_ICJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ICJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_PDEDR_PDED (RW) */
#define RBA_REG_SARADC_2_PDEDR_PDED_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_PDEDR_PDED_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_2_ICDRx_CDATA (RW) */
#define RBA_REG_SARADC_2_ICDRx_CDATA_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ICDRx_CDATA_LEN                                   RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_2_ICDRx_RESULT (RW) */
#define RBA_REG_SARADC_2_ICDRx_RESULT_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_2_ICDRx_RESULT_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_2_ICDRx_OVERW (RW) */
#define RBA_REG_SARADC_2_ICDRx_OVERW_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_2_ICDRx_OVERW_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_ICDRx_VALID (RW) */
#define RBA_REG_SARADC_2_ICDRx_VALID_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_2_ICDRx_VALID_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_ICDRx_CTSEL (RW) */
#define RBA_REG_SARADC_2_ICDRx_CTSEL_POS                                   RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_2_ICDRx_CTSEL_LEN                                   RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_2_ICDRx_PCE (RW) */
#define RBA_REG_SARADC_2_ICDRx_PCE_POS                                     RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_2_ICDRx_PCE_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_ICDRx_REFSEL (RW) */
#define RBA_REG_SARADC_2_ICDRx_REFSEL_POS                                  RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_2_ICDRx_REFSEL_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_WTHRHLRB4_15x_THRL (RW) */
#define RBA_REG_SARADC_2_WTHRHLRB4_15x_THRL_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_WTHRHLRB4_15x_THRL_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_2_WTHRHLRB4_15x_THRH (RW) */
#define RBA_REG_SARADC_2_WTHRHLRB4_15x_THRH_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_2_WTHRHLRB4_15x_THRH_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_2_ICWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_2_ICWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ICWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ICWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_2_ICWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_2_ICWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ICWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_2_ICWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_2_ICWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ICWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_2_ICWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_2_ICWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ICWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_2_ICWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_2_ICWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ICWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_2_ICWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_2_ICWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ICWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_2_ICWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_2_ICWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ICWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_2_ICWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_2_ICWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ICWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_2_ICWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ICWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_ICAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_2_ICAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ICAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_TCIPR_EOC_CH (RO) */
#define RBA_REG_SARADC_2_TCIPR_EOC_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_TCIPR_EOC_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_TCIMR_IM_CH (RW) */
#define RBA_REG_SARADC_2_TCIMR_IM_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_TCIMR_IM_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_TCDSR_DS_CH (RW) */
#define RBA_REG_SARADC_2_TCDSR_DS_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_TCDSR_DS_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_TCNCMR_NCE_CH (RW) */
#define RBA_REG_SARADC_2_TCNCMR_NCE_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_TCNCMR_NCE_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_TCJCMR_JCE_CH (RW) */
#define RBA_REG_SARADC_2_TCJCMR_JCE_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_TCJCMR_JCE_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_TCWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_TCWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_TCWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_TCWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_TCWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_TCWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_TCWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_TCWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_TCWENR_WEN_CH (RW) */
#define RBA_REG_SARADC_2_TCWENR_WEN_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_TCWENR_WEN_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_TCAWORR_AWOR_CH (RO) */
#define RBA_REG_SARADC_2_TCAWORR_AWOR_CH_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_TCAWORR_AWOR_CH_LEN                               RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_TCCAPRx_ICSEL_TCH0 (RW) */
#define RBA_REG_SARADC_2_TCCAPRx_ICSEL_TCH0_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_TCCAPRx_ICSEL_TCH0_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_2_TCCAPRx_ESIC_TCH0 (RW) */
#define RBA_REG_SARADC_2_TCCAPRx_ESIC_TCH0_POS                             RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_2_TCCAPRx_ESIC_TCH0_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_TCCAPRx_ICSEL_TCH1 (RW) */
#define RBA_REG_SARADC_2_TCCAPRx_ICSEL_TCH1_POS                            RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_2_TCCAPRx_ICSEL_TCH1_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_2_TCCAPRx_ESIC_TCH1 (RW) */
#define RBA_REG_SARADC_2_TCCAPRx_ESIC_TCH1_POS                             RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_2_TCCAPRx_ESIC_TCH1_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_TCCAPRx_ICSEL_TCH2 (RW) */
#define RBA_REG_SARADC_2_TCCAPRx_ICSEL_TCH2_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_2_TCCAPRx_ICSEL_TCH2_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_2_TCCAPRx_ESIC_TCH2 (RW) */
#define RBA_REG_SARADC_2_TCCAPRx_ESIC_TCH2_POS                             RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_2_TCCAPRx_ESIC_TCH2_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_TCCAPRx_ICSEL_TCH3 (RW) */
#define RBA_REG_SARADC_2_TCCAPRx_ICSEL_TCH3_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_2_TCCAPRx_ICSEL_TCH3_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_2_TCCAPRx_ESIC_TCH3 (RW) */
#define RBA_REG_SARADC_2_TCCAPRx_ESIC_TCH3_POS                             RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_2_TCCAPRx_ESIC_TCH3_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_TCDR96_127x_CDATA (RW) */
#define RBA_REG_SARADC_2_TCDR96_127x_CDATA_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_TCDR96_127x_CDATA_LEN                             RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_2_TCDR96_127x_RESULT (RW) */
#define RBA_REG_SARADC_2_TCDR96_127x_RESULT_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_2_TCDR96_127x_RESULT_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_2_TCDR96_127x_OVERW (RW) */
#define RBA_REG_SARADC_2_TCDR96_127x_OVERW_POS                             RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_2_TCDR96_127x_OVERW_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_TCDR96_127x_VALID (RW) */
#define RBA_REG_SARADC_2_TCDR96_127x_VALID_POS                             RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_2_TCDR96_127x_VALID_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_TCDR96_127x_CTSEL (RW) */
#define RBA_REG_SARADC_2_TCDR96_127x_CTSEL_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_2_TCDR96_127x_CTSEL_LEN                             RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_2_TCDR96_127x_PCE (RW) */
#define RBA_REG_SARADC_2_TCDR96_127x_PCE_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_2_TCDR96_127x_PCE_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_TCDR96_127x_REFSEL (RW) */
#define RBA_REG_SARADC_2_TCDR96_127x_REFSEL_POS                            RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_2_TCDR96_127x_REFSEL_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_ECDSD_DSD (RW) */
#define RBA_REG_SARADC_2_ECDSD_DSD_POS                                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ECDSD_DSD_LEN                                     RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_2_ECIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_2_ECIPRx_EOC_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ECIPRx_EOC_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_ECIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_2_ECIMRx_IM_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ECIMRx_IM_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_ECDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_2_ECDSRx_DS_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ECDSRx_DS_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_ECNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_2_ECNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ECNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_ECJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_2_ECJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ECJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_ECWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ECWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ECWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ECWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ECWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ECWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ECWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ECWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ECWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_2_ECWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ECWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_ECAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_2_ECAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ECAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_ECMICRx_ICSEL_ECH128_135 (RW) */
#define RBA_REG_SARADC_2_ECMICRx_ICSEL_ECH128_135_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ECMICRx_ICSEL_ECH128_135_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_2_ECMICRx_ICSEL_ECH136_143 (RW) */
#define RBA_REG_SARADC_2_ECMICRx_ICSEL_ECH136_143_POS                      RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_2_ECMICRx_ICSEL_ECH136_143_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_2_ECMICRx_ICSEL_ECH144_151 (RW) */
#define RBA_REG_SARADC_2_ECMICRx_ICSEL_ECH144_151_POS                      RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_2_ECMICRx_ICSEL_ECH144_151_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_2_ECMICRx_ICSEL_ECH152_159 (RW) */
#define RBA_REG_SARADC_2_ECMICRx_ICSEL_ECH152_159_POS                      RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_2_ECMICRx_ICSEL_ECH152_159_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_2_ECDR128_255x_CDATA (RW) */
#define RBA_REG_SARADC_2_ECDR128_255x_CDATA_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ECDR128_255x_CDATA_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_2_ECDR128_255x_RESULT (RW) */
#define RBA_REG_SARADC_2_ECDR128_255x_RESULT_POS                           RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_2_ECDR128_255x_RESULT_LEN                           RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_2_ECDR128_255x_OVERW (RW) */
#define RBA_REG_SARADC_2_ECDR128_255x_OVERW_POS                            RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_2_ECDR128_255x_OVERW_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_ECDR128_255x_VALID (RW) */
#define RBA_REG_SARADC_2_ECDR128_255x_VALID_POS                            RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_2_ECDR128_255x_VALID_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_ECDR128_255x_CTSEL (RW) */
#define RBA_REG_SARADC_2_ECDR128_255x_CTSEL_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_2_ECDR128_255x_CTSEL_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_2_ECDR128_255x_PCE (RW) */
#define RBA_REG_SARADC_2_ECDR128_255x_PCE_POS                              RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_2_ECDR128_255x_PCE_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_ECDR128_255x_REFSEL (RW) */
#define RBA_REG_SARADC_2_ECDR128_255x_REFSEL_POS                           RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_2_ECDR128_255x_REFSEL_LEN                           RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_MCR_PWDN (RW) */
#define RBA_REG_SARADC_1_MCR_PWDN_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_MCR_PWDN_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_MCR_EDCSELF (RW) */
#define RBA_REG_SARADC_1_MCR_EDCSELF_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_1_MCR_EDCSELF_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_MCR_FRZ (RW) */
#define RBA_REG_SARADC_1_MCR_FRZ_POS                                       RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_1_MCR_FRZ_LEN                                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_MCR_ABORT (RW) */
#define RBA_REG_SARADC_1_MCR_ABORT_POS                                     RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_1_MCR_ABORT_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_MCR_ABORTCHAIN (RW) */
#define RBA_REG_SARADC_1_MCR_ABORTCHAIN_POS                                RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_1_MCR_ABORTCHAIN_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_MCR_JTRGSEL (RW) */
#define RBA_REG_SARADC_1_MCR_JTRGSEL_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_1_MCR_JTRGSEL_LEN                                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_MCR_WTRIGOUT (RW) */
#define RBA_REG_SARADC_1_MCR_WTRIGOUT_POS                                  RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_1_MCR_WTRIGOUT_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_MCR_CTU_MODE (RW) */
#define RBA_REG_SARADC_1_MCR_CTU_MODE_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_1_MCR_CTU_MODE_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_MCR_CTUEN (RW) */
#define RBA_REG_SARADC_1_MCR_CTUEN_POS                                     RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_1_MCR_CTUEN_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_MCR_JTRGSEQ (RW) */
#define RBA_REG_SARADC_1_MCR_JTRGSEQ_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_1_MCR_JTRGSEQ_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_MCR_JEDGESEL (RW) */
#define RBA_REG_SARADC_1_MCR_JEDGESEL_POS                                  RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_1_MCR_JEDGESEL_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_1_MCR_JTRGEN (RW) */
#define RBA_REG_SARADC_1_MCR_JTRGEN_POS                                    RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_1_MCR_JTRGEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_MCR_JSTART (RW) */
#define RBA_REG_SARADC_1_MCR_JSTART_POS                                    RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_1_MCR_JSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_MCR_NEDGESEL (RW) */
#define RBA_REG_SARADC_1_MCR_NEDGESEL_POS                                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_1_MCR_NEDGESEL_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_1_MCR_NTRGEN (RW) */
#define RBA_REG_SARADC_1_MCR_NTRGEN_POS                                    RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_1_MCR_NTRGEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_MCR_NSTART (RW) */
#define RBA_REG_SARADC_1_MCR_NSTART_POS                                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_1_MCR_NSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_MCR_XSTRTEN (RW) */
#define RBA_REG_SARADC_1_MCR_XSTRTEN_POS                                   RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_1_MCR_XSTRTEN_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_MCR_MODE (RW) */
#define RBA_REG_SARADC_1_MCR_MODE_POS                                      RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_1_MCR_MODE_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_MCR_WLSIDE (RW) */
#define RBA_REG_SARADC_1_MCR_WLSIDE_POS                                    RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_1_MCR_WLSIDE_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_MCR_OWREN (RW) */
#define RBA_REG_SARADC_1_MCR_OWREN_POS                                     RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_1_MCR_OWREN_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_MSR_ADCSTATUS (RO) */
#define RBA_REG_SARADC_1_MSR_ADCSTATUS_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_MSR_ADCSTATUS_LEN                                 RBA_REG_SARADC_UL(3)

/* RBA_REG_SARADC_1_MSR_CHADDR (RO) */
#define RBA_REG_SARADC_1_MSR_CHADDR_POS                                    RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_1_MSR_CHADDR_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_1_MSR_CTUSTART (RO) */
#define RBA_REG_SARADC_1_MSR_CTUSTART_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_1_MSR_CTUSTART_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_MSR_JABORTCHAIN (RO) */
#define RBA_REG_SARADC_1_MSR_JABORTCHAIN_POS                               RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_1_MSR_JABORTCHAIN_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_MSR_JSTART (RO) */
#define RBA_REG_SARADC_1_MSR_JSTART_POS                                    RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_1_MSR_JSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_MSR_NSTART (RO) */
#define RBA_REG_SARADC_1_MSR_NSTART_POS                                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_1_MSR_NSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_ISR_NECH (W1C) */
#define RBA_REG_SARADC_1_ISR_NECH_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ISR_NECH_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_ISR_NEOC (W1C) */
#define RBA_REG_SARADC_1_ISR_NEOC_POS                                      RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_1_ISR_NEOC_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_ISR_JECH (W1C) */
#define RBA_REG_SARADC_1_ISR_JECH_POS                                      RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_1_ISR_JECH_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_ISR_JEOC (W1C) */
#define RBA_REG_SARADC_1_ISR_JEOC_POS                                      RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_1_ISR_JEOC_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_ISR_EOCTU (W1C) */
#define RBA_REG_SARADC_1_ISR_EOCTU_POS                                     RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_1_ISR_EOCTU_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_ICIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_1_ICIPRx_EOC_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ICIPRx_EOC_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_IMR_MSKNECH (RW) */
#define RBA_REG_SARADC_1_IMR_MSKNECH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_IMR_MSKNECH_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_IMR_MSKNEOC (RW) */
#define RBA_REG_SARADC_1_IMR_MSKNEOC_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_1_IMR_MSKNEOC_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_IMR_MSKJECH (RW) */
#define RBA_REG_SARADC_1_IMR_MSKJECH_POS                                   RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_1_IMR_MSKJECH_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_IMR_MSKJEOC (RW) */
#define RBA_REG_SARADC_1_IMR_MSKJEOC_POS                                   RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_1_IMR_MSKJEOC_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_IMR_MSKEOCTU (RW) */
#define RBA_REG_SARADC_1_IMR_MSKEOCTU_POS                                  RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_1_IMR_MSKEOCTU_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_ICIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_1_ICIMRx_IM_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ICIMRx_IM_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_WTISR_WDG0L (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG0L_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_WTISR_WDG0L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG0H (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG0H_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_1_WTISR_WDG0H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG1L (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG1L_POS                                   RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_1_WTISR_WDG1L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG1H (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG1H_POS                                   RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_1_WTISR_WDG1H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG2L (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG2L_POS                                   RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_1_WTISR_WDG2L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG2H (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG2H_POS                                   RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_1_WTISR_WDG2H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG3L (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG3L_POS                                   RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_1_WTISR_WDG3L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG3H (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG3H_POS                                   RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_1_WTISR_WDG3H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG4L (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG4L_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_1_WTISR_WDG4L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG4H (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG4H_POS                                   RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_1_WTISR_WDG4H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG5L (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG5L_POS                                   RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_1_WTISR_WDG5L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG5H (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG5H_POS                                   RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_1_WTISR_WDG5H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG6L (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG6L_POS                                   RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_1_WTISR_WDG6L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG6H (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG6H_POS                                   RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_1_WTISR_WDG6H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG7L (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG7L_POS                                   RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_1_WTISR_WDG7L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG7H (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG7H_POS                                   RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_1_WTISR_WDG7H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG8L (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG8L_POS                                   RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_1_WTISR_WDG8L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG8H (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG8H_POS                                   RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_1_WTISR_WDG8H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG9L (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG9L_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_1_WTISR_WDG9L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG9H (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG9H_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_1_WTISR_WDG9H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG10L (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG10L_POS                                  RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_1_WTISR_WDG10L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG10H (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG10H_POS                                  RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_1_WTISR_WDG10H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG11L (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG11L_POS                                  RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_1_WTISR_WDG11L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG11H (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG11H_POS                                  RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_1_WTISR_WDG11H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG12L (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG12L_POS                                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_1_WTISR_WDG12L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG12H (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG12H_POS                                  RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_1_WTISR_WDG12H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG13L (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG13L_POS                                  RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_1_WTISR_WDG13L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG13H (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG13H_POS                                  RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_1_WTISR_WDG13H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG14L (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG14L_POS                                  RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_1_WTISR_WDG14L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG14H (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG14H_POS                                  RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_1_WTISR_WDG14H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG15L (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG15L_POS                                  RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_1_WTISR_WDG15L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTISR_WDG15H (W1C) */
#define RBA_REG_SARADC_1_WTISR_WDG15H_POS                                  RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_1_WTISR_WDG15H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG0L (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG0L_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG0L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG0H (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG0H_POS                                RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG0H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG1L (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG1L_POS                                RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG1L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG1H (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG1H_POS                                RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG1H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG2L (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG2L_POS                                RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG2L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG2H (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG2H_POS                                RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG2H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG3L (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG3L_POS                                RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG3L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG3H (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG3H_POS                                RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG3H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG4L (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG4L_POS                                RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG4L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG4H (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG4H_POS                                RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG4H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG5L (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG5L_POS                                RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG5L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG5H (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG5H_POS                                RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG5H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG6L (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG6L_POS                                RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG6L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG6H (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG6H_POS                                RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG6H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG7L (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG7L_POS                                RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG7L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG7H (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG7H_POS                                RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG7H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG8L (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG8L_POS                                RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG8L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG8H (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG8H_POS                                RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG8H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG9L (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG9L_POS                                RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG9L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG9H (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG9H_POS                                RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG9H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG10L (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG10L_POS                               RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG10L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG10H (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG10H_POS                               RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG10H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG11L (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG11L_POS                               RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG11L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG11H (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG11H_POS                               RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG11H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG12L (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG12L_POS                               RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG12L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG12H (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG12H_POS                               RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG12H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG13L (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG13L_POS                               RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG13L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG13H (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG13H_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG13H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG14L (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG14L_POS                               RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG14L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG14H (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG14H_POS                               RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG14H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG15L (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG15L_POS                               RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG15L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTIMR_MSKWDG15H (RW) */
#define RBA_REG_SARADC_1_WTIMR_MSKWDG15H_POS                               RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_1_WTIMR_MSKWDG15H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_DMAE_DMAEN (RW) */
#define RBA_REG_SARADC_1_DMAE_DMAEN_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_DMAE_DMAEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_DMAE_DCLR (RW) */
#define RBA_REG_SARADC_1_DMAE_DCLR_POS                                     RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_1_DMAE_DCLR_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_ICDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_1_ICDSRx_DS_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ICDSRx_DS_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_WTHRHLRAx_THRL (RW) */
#define RBA_REG_SARADC_1_WTHRHLRAx_THRL_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_WTHRHLRAx_THRL_LEN                                RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_1_WTHRHLRAx_THRH (RW) */
#define RBA_REG_SARADC_1_WTHRHLRAx_THRH_POS                                RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_1_WTHRHLRAx_THRH_LEN                                RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_1_CTRx_INPSAMP (RW) */
#define RBA_REG_SARADC_1_CTRx_INPSAMP_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_CTRx_INPSAMP_LEN                                  RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_1_CTRx_PRECHG (RW) */
#define RBA_REG_SARADC_1_CTRx_PRECHG_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_1_CTRx_PRECHG_LEN                                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ICNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_1_ICNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ICNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_ICJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_1_ICJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ICJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_PDEDR_PDED (RW) */
#define RBA_REG_SARADC_1_PDEDR_PDED_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_PDEDR_PDED_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_1_ICDRx_CDATA (RW) */
#define RBA_REG_SARADC_1_ICDRx_CDATA_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ICDRx_CDATA_LEN                                   RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_1_ICDRx_RESULT (RW) */
#define RBA_REG_SARADC_1_ICDRx_RESULT_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_1_ICDRx_RESULT_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_1_ICDRx_OVERW (RW) */
#define RBA_REG_SARADC_1_ICDRx_OVERW_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_1_ICDRx_OVERW_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_ICDRx_VALID (RW) */
#define RBA_REG_SARADC_1_ICDRx_VALID_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_1_ICDRx_VALID_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_ICDRx_CTSEL (RW) */
#define RBA_REG_SARADC_1_ICDRx_CTSEL_POS                                   RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_1_ICDRx_CTSEL_LEN                                   RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_1_ICDRx_PCE (RW) */
#define RBA_REG_SARADC_1_ICDRx_PCE_POS                                     RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_1_ICDRx_PCE_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_ICDRx_REFSEL (RW) */
#define RBA_REG_SARADC_1_ICDRx_REFSEL_POS                                  RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_1_ICDRx_REFSEL_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_WTHRHLRB4_15x_THRL (RW) */
#define RBA_REG_SARADC_1_WTHRHLRB4_15x_THRL_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_WTHRHLRB4_15x_THRL_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_1_WTHRHLRB4_15x_THRH (RW) */
#define RBA_REG_SARADC_1_WTHRHLRB4_15x_THRH_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_1_WTHRHLRB4_15x_THRH_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_1_ICWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_1_ICWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ICWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ICWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_1_ICWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_1_ICWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ICWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_1_ICWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_1_ICWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ICWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_1_ICWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_1_ICWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ICWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_1_ICWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_1_ICWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ICWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_1_ICWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_1_ICWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ICWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_1_ICWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_1_ICWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ICWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_1_ICWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_1_ICWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ICWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_1_ICWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ICWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_ICAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_1_ICAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ICAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_TCIPR_EOC_CH (RO) */
#define RBA_REG_SARADC_1_TCIPR_EOC_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_TCIPR_EOC_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_TCIMR_IM_CH (RW) */
#define RBA_REG_SARADC_1_TCIMR_IM_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_TCIMR_IM_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_TCDSR_DS_CH (RW) */
#define RBA_REG_SARADC_1_TCDSR_DS_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_TCDSR_DS_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_TCNCMR_NCE_CH (RW) */
#define RBA_REG_SARADC_1_TCNCMR_NCE_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_TCNCMR_NCE_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_TCJCMR_JCE_CH (RW) */
#define RBA_REG_SARADC_1_TCJCMR_JCE_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_TCJCMR_JCE_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_TCWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_TCWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_TCWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_TCWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_TCWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_TCWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_TCWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_TCWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_TCWENR_WEN_CH (RW) */
#define RBA_REG_SARADC_1_TCWENR_WEN_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_TCWENR_WEN_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_TCAWORR_AWOR_CH (RO) */
#define RBA_REG_SARADC_1_TCAWORR_AWOR_CH_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_TCAWORR_AWOR_CH_LEN                               RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_TCCAPRx_ICSEL_TCH0 (RW) */
#define RBA_REG_SARADC_1_TCCAPRx_ICSEL_TCH0_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_TCCAPRx_ICSEL_TCH0_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_1_TCCAPRx_ESIC_TCH0 (RW) */
#define RBA_REG_SARADC_1_TCCAPRx_ESIC_TCH0_POS                             RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_1_TCCAPRx_ESIC_TCH0_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_TCCAPRx_ICSEL_TCH1 (RW) */
#define RBA_REG_SARADC_1_TCCAPRx_ICSEL_TCH1_POS                            RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_1_TCCAPRx_ICSEL_TCH1_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_1_TCCAPRx_ESIC_TCH1 (RW) */
#define RBA_REG_SARADC_1_TCCAPRx_ESIC_TCH1_POS                             RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_1_TCCAPRx_ESIC_TCH1_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_TCCAPRx_ICSEL_TCH2 (RW) */
#define RBA_REG_SARADC_1_TCCAPRx_ICSEL_TCH2_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_1_TCCAPRx_ICSEL_TCH2_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_1_TCCAPRx_ESIC_TCH2 (RW) */
#define RBA_REG_SARADC_1_TCCAPRx_ESIC_TCH2_POS                             RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_1_TCCAPRx_ESIC_TCH2_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_TCCAPRx_ICSEL_TCH3 (RW) */
#define RBA_REG_SARADC_1_TCCAPRx_ICSEL_TCH3_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_1_TCCAPRx_ICSEL_TCH3_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_1_TCCAPRx_ESIC_TCH3 (RW) */
#define RBA_REG_SARADC_1_TCCAPRx_ESIC_TCH3_POS                             RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_1_TCCAPRx_ESIC_TCH3_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_TCDR96_127x_CDATA (RW) */
#define RBA_REG_SARADC_1_TCDR96_127x_CDATA_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_TCDR96_127x_CDATA_LEN                             RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_1_TCDR96_127x_RESULT (RW) */
#define RBA_REG_SARADC_1_TCDR96_127x_RESULT_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_1_TCDR96_127x_RESULT_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_1_TCDR96_127x_OVERW (RW) */
#define RBA_REG_SARADC_1_TCDR96_127x_OVERW_POS                             RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_1_TCDR96_127x_OVERW_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_TCDR96_127x_VALID (RW) */
#define RBA_REG_SARADC_1_TCDR96_127x_VALID_POS                             RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_1_TCDR96_127x_VALID_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_TCDR96_127x_CTSEL (RW) */
#define RBA_REG_SARADC_1_TCDR96_127x_CTSEL_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_1_TCDR96_127x_CTSEL_LEN                             RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_1_TCDR96_127x_PCE (RW) */
#define RBA_REG_SARADC_1_TCDR96_127x_PCE_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_1_TCDR96_127x_PCE_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_TCDR96_127x_REFSEL (RW) */
#define RBA_REG_SARADC_1_TCDR96_127x_REFSEL_POS                            RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_1_TCDR96_127x_REFSEL_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_ECDSD_DSD (RW) */
#define RBA_REG_SARADC_1_ECDSD_DSD_POS                                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ECDSD_DSD_LEN                                     RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_1_ECIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_1_ECIPRx_EOC_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ECIPRx_EOC_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_ECIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_1_ECIMRx_IM_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ECIMRx_IM_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_ECDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_1_ECDSRx_DS_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ECDSRx_DS_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_ECNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_1_ECNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ECNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_ECJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_1_ECJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ECJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_ECWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ECWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ECWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ECWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ECWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ECWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ECWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ECWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ECWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_1_ECWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ECWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_ECAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_1_ECAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ECAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_ECMICRx_ICSEL_ECH128_135 (RW) */
#define RBA_REG_SARADC_1_ECMICRx_ICSEL_ECH128_135_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ECMICRx_ICSEL_ECH128_135_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_1_ECMICRx_ICSEL_ECH136_143 (RW) */
#define RBA_REG_SARADC_1_ECMICRx_ICSEL_ECH136_143_POS                      RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_1_ECMICRx_ICSEL_ECH136_143_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_1_ECMICRx_ICSEL_ECH144_151 (RW) */
#define RBA_REG_SARADC_1_ECMICRx_ICSEL_ECH144_151_POS                      RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_1_ECMICRx_ICSEL_ECH144_151_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_1_ECMICRx_ICSEL_ECH152_159 (RW) */
#define RBA_REG_SARADC_1_ECMICRx_ICSEL_ECH152_159_POS                      RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_1_ECMICRx_ICSEL_ECH152_159_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_1_ECDR128_255x_CDATA (RW) */
#define RBA_REG_SARADC_1_ECDR128_255x_CDATA_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ECDR128_255x_CDATA_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_1_ECDR128_255x_RESULT (RW) */
#define RBA_REG_SARADC_1_ECDR128_255x_RESULT_POS                           RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_1_ECDR128_255x_RESULT_LEN                           RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_1_ECDR128_255x_OVERW (RW) */
#define RBA_REG_SARADC_1_ECDR128_255x_OVERW_POS                            RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_1_ECDR128_255x_OVERW_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_ECDR128_255x_VALID (RW) */
#define RBA_REG_SARADC_1_ECDR128_255x_VALID_POS                            RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_1_ECDR128_255x_VALID_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_ECDR128_255x_CTSEL (RW) */
#define RBA_REG_SARADC_1_ECDR128_255x_CTSEL_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_1_ECDR128_255x_CTSEL_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_1_ECDR128_255x_PCE (RW) */
#define RBA_REG_SARADC_1_ECDR128_255x_PCE_POS                              RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_1_ECDR128_255x_PCE_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_ECDR128_255x_REFSEL (RW) */
#define RBA_REG_SARADC_1_ECDR128_255x_REFSEL_POS                           RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_1_ECDR128_255x_REFSEL_LEN                           RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_MCR_PWDN (RW) */
#define RBA_REG_SARADC_3_MCR_PWDN_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_MCR_PWDN_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_MCR_EDCSELF (RW) */
#define RBA_REG_SARADC_3_MCR_EDCSELF_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_3_MCR_EDCSELF_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_MCR_FRZ (RW) */
#define RBA_REG_SARADC_3_MCR_FRZ_POS                                       RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_3_MCR_FRZ_LEN                                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_MCR_ABORT (RW) */
#define RBA_REG_SARADC_3_MCR_ABORT_POS                                     RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_3_MCR_ABORT_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_MCR_ABORTCHAIN (RW) */
#define RBA_REG_SARADC_3_MCR_ABORTCHAIN_POS                                RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_3_MCR_ABORTCHAIN_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_MCR_JTRGSEL (RW) */
#define RBA_REG_SARADC_3_MCR_JTRGSEL_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_3_MCR_JTRGSEL_LEN                                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_MCR_WTRIGOUT (RW) */
#define RBA_REG_SARADC_3_MCR_WTRIGOUT_POS                                  RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_3_MCR_WTRIGOUT_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_MCR_CTU_MODE (RW) */
#define RBA_REG_SARADC_3_MCR_CTU_MODE_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_3_MCR_CTU_MODE_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_MCR_CTUEN (RW) */
#define RBA_REG_SARADC_3_MCR_CTUEN_POS                                     RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_3_MCR_CTUEN_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_MCR_JTRGSEQ (RW) */
#define RBA_REG_SARADC_3_MCR_JTRGSEQ_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_3_MCR_JTRGSEQ_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_MCR_JEDGESEL (RW) */
#define RBA_REG_SARADC_3_MCR_JEDGESEL_POS                                  RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_3_MCR_JEDGESEL_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_3_MCR_JTRGEN (RW) */
#define RBA_REG_SARADC_3_MCR_JTRGEN_POS                                    RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_3_MCR_JTRGEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_MCR_JSTART (RW) */
#define RBA_REG_SARADC_3_MCR_JSTART_POS                                    RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_3_MCR_JSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_MCR_NEDGESEL (RW) */
#define RBA_REG_SARADC_3_MCR_NEDGESEL_POS                                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_3_MCR_NEDGESEL_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_3_MCR_NTRGEN (RW) */
#define RBA_REG_SARADC_3_MCR_NTRGEN_POS                                    RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_3_MCR_NTRGEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_MCR_NSTART (RW) */
#define RBA_REG_SARADC_3_MCR_NSTART_POS                                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_3_MCR_NSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_MCR_XSTRTEN (RW) */
#define RBA_REG_SARADC_3_MCR_XSTRTEN_POS                                   RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_3_MCR_XSTRTEN_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_MCR_MODE (RW) */
#define RBA_REG_SARADC_3_MCR_MODE_POS                                      RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_3_MCR_MODE_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_MCR_WLSIDE (RW) */
#define RBA_REG_SARADC_3_MCR_WLSIDE_POS                                    RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_3_MCR_WLSIDE_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_MCR_OWREN (RW) */
#define RBA_REG_SARADC_3_MCR_OWREN_POS                                     RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_3_MCR_OWREN_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_MSR_ADCSTATUS (RO) */
#define RBA_REG_SARADC_3_MSR_ADCSTATUS_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_MSR_ADCSTATUS_LEN                                 RBA_REG_SARADC_UL(3)

/* RBA_REG_SARADC_3_MSR_CHADDR (RO) */
#define RBA_REG_SARADC_3_MSR_CHADDR_POS                                    RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_3_MSR_CHADDR_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_3_MSR_CTUSTART (RO) */
#define RBA_REG_SARADC_3_MSR_CTUSTART_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_3_MSR_CTUSTART_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_MSR_JABORTCHAIN (RO) */
#define RBA_REG_SARADC_3_MSR_JABORTCHAIN_POS                               RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_3_MSR_JABORTCHAIN_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_MSR_JSTART (RO) */
#define RBA_REG_SARADC_3_MSR_JSTART_POS                                    RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_3_MSR_JSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_MSR_NSTART (RO) */
#define RBA_REG_SARADC_3_MSR_NSTART_POS                                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_3_MSR_NSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_ISR_NECH (W1C) */
#define RBA_REG_SARADC_3_ISR_NECH_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ISR_NECH_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_ISR_NEOC (W1C) */
#define RBA_REG_SARADC_3_ISR_NEOC_POS                                      RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_3_ISR_NEOC_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_ISR_JECH (W1C) */
#define RBA_REG_SARADC_3_ISR_JECH_POS                                      RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_3_ISR_JECH_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_ISR_JEOC (W1C) */
#define RBA_REG_SARADC_3_ISR_JEOC_POS                                      RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_3_ISR_JEOC_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_ISR_EOCTU (W1C) */
#define RBA_REG_SARADC_3_ISR_EOCTU_POS                                     RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_3_ISR_EOCTU_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_ICIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_3_ICIPRx_EOC_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ICIPRx_EOC_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_IMR_MSKNECH (RW) */
#define RBA_REG_SARADC_3_IMR_MSKNECH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_IMR_MSKNECH_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_IMR_MSKNEOC (RW) */
#define RBA_REG_SARADC_3_IMR_MSKNEOC_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_3_IMR_MSKNEOC_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_IMR_MSKJECH (RW) */
#define RBA_REG_SARADC_3_IMR_MSKJECH_POS                                   RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_3_IMR_MSKJECH_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_IMR_MSKJEOC (RW) */
#define RBA_REG_SARADC_3_IMR_MSKJEOC_POS                                   RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_3_IMR_MSKJEOC_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_IMR_MSKEOCTU (RW) */
#define RBA_REG_SARADC_3_IMR_MSKEOCTU_POS                                  RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_3_IMR_MSKEOCTU_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_ICIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_3_ICIMRx_IM_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ICIMRx_IM_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_WTISR_WDG0L (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG0L_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_WTISR_WDG0L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG0H (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG0H_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_3_WTISR_WDG0H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG1L (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG1L_POS                                   RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_3_WTISR_WDG1L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG1H (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG1H_POS                                   RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_3_WTISR_WDG1H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG2L (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG2L_POS                                   RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_3_WTISR_WDG2L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG2H (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG2H_POS                                   RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_3_WTISR_WDG2H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG3L (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG3L_POS                                   RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_3_WTISR_WDG3L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG3H (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG3H_POS                                   RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_3_WTISR_WDG3H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG4L (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG4L_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_3_WTISR_WDG4L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG4H (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG4H_POS                                   RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_3_WTISR_WDG4H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG5L (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG5L_POS                                   RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_3_WTISR_WDG5L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG5H (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG5H_POS                                   RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_3_WTISR_WDG5H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG6L (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG6L_POS                                   RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_3_WTISR_WDG6L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG6H (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG6H_POS                                   RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_3_WTISR_WDG6H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG7L (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG7L_POS                                   RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_3_WTISR_WDG7L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG7H (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG7H_POS                                   RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_3_WTISR_WDG7H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG8L (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG8L_POS                                   RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_3_WTISR_WDG8L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG8H (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG8H_POS                                   RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_3_WTISR_WDG8H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG9L (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG9L_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_3_WTISR_WDG9L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG9H (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG9H_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_3_WTISR_WDG9H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG10L (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG10L_POS                                  RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_3_WTISR_WDG10L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG10H (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG10H_POS                                  RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_3_WTISR_WDG10H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG11L (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG11L_POS                                  RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_3_WTISR_WDG11L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG11H (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG11H_POS                                  RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_3_WTISR_WDG11H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG12L (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG12L_POS                                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_3_WTISR_WDG12L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG12H (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG12H_POS                                  RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_3_WTISR_WDG12H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG13L (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG13L_POS                                  RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_3_WTISR_WDG13L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG13H (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG13H_POS                                  RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_3_WTISR_WDG13H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG14L (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG14L_POS                                  RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_3_WTISR_WDG14L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG14H (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG14H_POS                                  RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_3_WTISR_WDG14H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG15L (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG15L_POS                                  RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_3_WTISR_WDG15L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTISR_WDG15H (W1C) */
#define RBA_REG_SARADC_3_WTISR_WDG15H_POS                                  RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_3_WTISR_WDG15H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG0L (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG0L_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG0L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG0H (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG0H_POS                                RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG0H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG1L (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG1L_POS                                RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG1L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG1H (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG1H_POS                                RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG1H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG2L (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG2L_POS                                RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG2L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG2H (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG2H_POS                                RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG2H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG3L (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG3L_POS                                RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG3L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG3H (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG3H_POS                                RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG3H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG4L (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG4L_POS                                RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG4L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG4H (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG4H_POS                                RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG4H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG5L (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG5L_POS                                RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG5L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG5H (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG5H_POS                                RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG5H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG6L (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG6L_POS                                RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG6L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG6H (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG6H_POS                                RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG6H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG7L (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG7L_POS                                RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG7L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG7H (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG7H_POS                                RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG7H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG8L (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG8L_POS                                RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG8L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG8H (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG8H_POS                                RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG8H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG9L (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG9L_POS                                RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG9L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG9H (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG9H_POS                                RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG9H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG10L (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG10L_POS                               RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG10L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG10H (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG10H_POS                               RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG10H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG11L (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG11L_POS                               RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG11L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG11H (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG11H_POS                               RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG11H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG12L (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG12L_POS                               RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG12L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG12H (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG12H_POS                               RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG12H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG13L (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG13L_POS                               RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG13L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG13H (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG13H_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG13H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG14L (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG14L_POS                               RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG14L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG14H (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG14H_POS                               RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG14H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG15L (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG15L_POS                               RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG15L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTIMR_MSKWDG15H (RW) */
#define RBA_REG_SARADC_3_WTIMR_MSKWDG15H_POS                               RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_3_WTIMR_MSKWDG15H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_DMAE_DMAEN (RW) */
#define RBA_REG_SARADC_3_DMAE_DMAEN_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_DMAE_DMAEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_DMAE_DCLR (RW) */
#define RBA_REG_SARADC_3_DMAE_DCLR_POS                                     RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_3_DMAE_DCLR_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_ICDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_3_ICDSRx_DS_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ICDSRx_DS_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_WTHRHLRAx_THRL (RW) */
#define RBA_REG_SARADC_3_WTHRHLRAx_THRL_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_WTHRHLRAx_THRL_LEN                                RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_3_WTHRHLRAx_THRH (RW) */
#define RBA_REG_SARADC_3_WTHRHLRAx_THRH_POS                                RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_3_WTHRHLRAx_THRH_LEN                                RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_3_CTRx_INPSAMP (RW) */
#define RBA_REG_SARADC_3_CTRx_INPSAMP_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_CTRx_INPSAMP_LEN                                  RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_3_CTRx_PRECHG (RW) */
#define RBA_REG_SARADC_3_CTRx_PRECHG_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_3_CTRx_PRECHG_LEN                                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ICNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_3_ICNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ICNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_ICJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_3_ICJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ICJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_PDEDR_PDED (RW) */
#define RBA_REG_SARADC_3_PDEDR_PDED_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_PDEDR_PDED_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_3_ICDRx_CDATA (RW) */
#define RBA_REG_SARADC_3_ICDRx_CDATA_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ICDRx_CDATA_LEN                                   RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_3_ICDRx_RESULT (RW) */
#define RBA_REG_SARADC_3_ICDRx_RESULT_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_3_ICDRx_RESULT_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_3_ICDRx_OVERW (RW) */
#define RBA_REG_SARADC_3_ICDRx_OVERW_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_3_ICDRx_OVERW_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_ICDRx_VALID (RW) */
#define RBA_REG_SARADC_3_ICDRx_VALID_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_3_ICDRx_VALID_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_ICDRx_CTSEL (RW) */
#define RBA_REG_SARADC_3_ICDRx_CTSEL_POS                                   RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_3_ICDRx_CTSEL_LEN                                   RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_3_ICDRx_PCE (RW) */
#define RBA_REG_SARADC_3_ICDRx_PCE_POS                                     RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_3_ICDRx_PCE_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_ICDRx_REFSEL (RW) */
#define RBA_REG_SARADC_3_ICDRx_REFSEL_POS                                  RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_3_ICDRx_REFSEL_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_WTHRHLRB4_15x_THRL (RW) */
#define RBA_REG_SARADC_3_WTHRHLRB4_15x_THRL_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_WTHRHLRB4_15x_THRL_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_3_WTHRHLRB4_15x_THRH (RW) */
#define RBA_REG_SARADC_3_WTHRHLRB4_15x_THRH_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_3_WTHRHLRB4_15x_THRH_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_3_ICWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_3_ICWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ICWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ICWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_3_ICWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_3_ICWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ICWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_3_ICWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_3_ICWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ICWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_3_ICWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_3_ICWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ICWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_3_ICWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_3_ICWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ICWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_3_ICWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_3_ICWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ICWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_3_ICWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_3_ICWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ICWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_3_ICWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_3_ICWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ICWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_3_ICWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ICWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_ICAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_3_ICAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ICAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_TCIPR_EOC_CH (RO) */
#define RBA_REG_SARADC_3_TCIPR_EOC_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_TCIPR_EOC_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_TCIMR_IM_CH (RW) */
#define RBA_REG_SARADC_3_TCIMR_IM_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_TCIMR_IM_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_TCDSR_DS_CH (RW) */
#define RBA_REG_SARADC_3_TCDSR_DS_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_TCDSR_DS_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_TCNCMR_NCE_CH (RW) */
#define RBA_REG_SARADC_3_TCNCMR_NCE_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_TCNCMR_NCE_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_TCJCMR_JCE_CH (RW) */
#define RBA_REG_SARADC_3_TCJCMR_JCE_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_TCJCMR_JCE_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_TCWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_TCWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_TCWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_TCWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_TCWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_TCWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_TCWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_TCWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_TCWENR_WEN_CH (RW) */
#define RBA_REG_SARADC_3_TCWENR_WEN_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_TCWENR_WEN_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_TCAWORR_AWOR_CH (RO) */
#define RBA_REG_SARADC_3_TCAWORR_AWOR_CH_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_TCAWORR_AWOR_CH_LEN                               RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_TCCAPRx_ICSEL_TCH0 (RW) */
#define RBA_REG_SARADC_3_TCCAPRx_ICSEL_TCH0_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_TCCAPRx_ICSEL_TCH0_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_3_TCCAPRx_ESIC_TCH0 (RW) */
#define RBA_REG_SARADC_3_TCCAPRx_ESIC_TCH0_POS                             RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_3_TCCAPRx_ESIC_TCH0_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_TCCAPRx_ICSEL_TCH1 (RW) */
#define RBA_REG_SARADC_3_TCCAPRx_ICSEL_TCH1_POS                            RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_3_TCCAPRx_ICSEL_TCH1_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_3_TCCAPRx_ESIC_TCH1 (RW) */
#define RBA_REG_SARADC_3_TCCAPRx_ESIC_TCH1_POS                             RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_3_TCCAPRx_ESIC_TCH1_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_TCCAPRx_ICSEL_TCH2 (RW) */
#define RBA_REG_SARADC_3_TCCAPRx_ICSEL_TCH2_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_3_TCCAPRx_ICSEL_TCH2_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_3_TCCAPRx_ESIC_TCH2 (RW) */
#define RBA_REG_SARADC_3_TCCAPRx_ESIC_TCH2_POS                             RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_3_TCCAPRx_ESIC_TCH2_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_TCCAPRx_ICSEL_TCH3 (RW) */
#define RBA_REG_SARADC_3_TCCAPRx_ICSEL_TCH3_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_3_TCCAPRx_ICSEL_TCH3_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_3_TCCAPRx_ESIC_TCH3 (RW) */
#define RBA_REG_SARADC_3_TCCAPRx_ESIC_TCH3_POS                             RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_3_TCCAPRx_ESIC_TCH3_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_TCDR96_127x_CDATA (RW) */
#define RBA_REG_SARADC_3_TCDR96_127x_CDATA_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_TCDR96_127x_CDATA_LEN                             RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_3_TCDR96_127x_RESULT (RW) */
#define RBA_REG_SARADC_3_TCDR96_127x_RESULT_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_3_TCDR96_127x_RESULT_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_3_TCDR96_127x_OVERW (RW) */
#define RBA_REG_SARADC_3_TCDR96_127x_OVERW_POS                             RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_3_TCDR96_127x_OVERW_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_TCDR96_127x_VALID (RW) */
#define RBA_REG_SARADC_3_TCDR96_127x_VALID_POS                             RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_3_TCDR96_127x_VALID_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_TCDR96_127x_CTSEL (RW) */
#define RBA_REG_SARADC_3_TCDR96_127x_CTSEL_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_3_TCDR96_127x_CTSEL_LEN                             RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_3_TCDR96_127x_PCE (RW) */
#define RBA_REG_SARADC_3_TCDR96_127x_PCE_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_3_TCDR96_127x_PCE_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_TCDR96_127x_REFSEL (RW) */
#define RBA_REG_SARADC_3_TCDR96_127x_REFSEL_POS                            RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_3_TCDR96_127x_REFSEL_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_ECDSD_DSD (RW) */
#define RBA_REG_SARADC_3_ECDSD_DSD_POS                                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ECDSD_DSD_LEN                                     RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_3_ECIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_3_ECIPRx_EOC_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ECIPRx_EOC_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_ECIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_3_ECIMRx_IM_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ECIMRx_IM_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_ECDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_3_ECDSRx_DS_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ECDSRx_DS_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_ECNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_3_ECNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ECNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_ECJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_3_ECJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ECJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_ECWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ECWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ECWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ECWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ECWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ECWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ECWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ECWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ECWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_3_ECWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ECWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_ECAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_3_ECAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ECAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_ECMICRx_ICSEL_ECH128_135 (RW) */
#define RBA_REG_SARADC_3_ECMICRx_ICSEL_ECH128_135_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ECMICRx_ICSEL_ECH128_135_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_3_ECMICRx_ICSEL_ECH136_143 (RW) */
#define RBA_REG_SARADC_3_ECMICRx_ICSEL_ECH136_143_POS                      RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_3_ECMICRx_ICSEL_ECH136_143_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_3_ECMICRx_ICSEL_ECH144_151 (RW) */
#define RBA_REG_SARADC_3_ECMICRx_ICSEL_ECH144_151_POS                      RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_3_ECMICRx_ICSEL_ECH144_151_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_3_ECMICRx_ICSEL_ECH152_159 (RW) */
#define RBA_REG_SARADC_3_ECMICRx_ICSEL_ECH152_159_POS                      RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_3_ECMICRx_ICSEL_ECH152_159_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_3_ECDR128_255x_CDATA (RW) */
#define RBA_REG_SARADC_3_ECDR128_255x_CDATA_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ECDR128_255x_CDATA_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_3_ECDR128_255x_RESULT (RW) */
#define RBA_REG_SARADC_3_ECDR128_255x_RESULT_POS                           RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_3_ECDR128_255x_RESULT_LEN                           RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_3_ECDR128_255x_OVERW (RW) */
#define RBA_REG_SARADC_3_ECDR128_255x_OVERW_POS                            RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_3_ECDR128_255x_OVERW_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_ECDR128_255x_VALID (RW) */
#define RBA_REG_SARADC_3_ECDR128_255x_VALID_POS                            RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_3_ECDR128_255x_VALID_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_ECDR128_255x_CTSEL (RW) */
#define RBA_REG_SARADC_3_ECDR128_255x_CTSEL_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_3_ECDR128_255x_CTSEL_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_3_ECDR128_255x_PCE (RW) */
#define RBA_REG_SARADC_3_ECDR128_255x_PCE_POS                              RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_3_ECDR128_255x_PCE_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_ECDR128_255x_REFSEL (RW) */
#define RBA_REG_SARADC_3_ECDR128_255x_REFSEL_POS                           RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_3_ECDR128_255x_REFSEL_LEN                           RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_MCR_PWDN (RW) */
#define RBA_REG_SARADC_4_MCR_PWDN_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_MCR_PWDN_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_MCR_EDCSELF (RW) */
#define RBA_REG_SARADC_4_MCR_EDCSELF_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_4_MCR_EDCSELF_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_MCR_FRZ (RW) */
#define RBA_REG_SARADC_4_MCR_FRZ_POS                                       RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_4_MCR_FRZ_LEN                                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_MCR_ABORT (RW) */
#define RBA_REG_SARADC_4_MCR_ABORT_POS                                     RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_4_MCR_ABORT_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_MCR_ABORTCHAIN (RW) */
#define RBA_REG_SARADC_4_MCR_ABORTCHAIN_POS                                RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_4_MCR_ABORTCHAIN_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_MCR_JTRGSEL (RW) */
#define RBA_REG_SARADC_4_MCR_JTRGSEL_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_4_MCR_JTRGSEL_LEN                                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_MCR_WTRIGOUT (RW) */
#define RBA_REG_SARADC_4_MCR_WTRIGOUT_POS                                  RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_4_MCR_WTRIGOUT_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_MCR_CTU_MODE (RW) */
#define RBA_REG_SARADC_4_MCR_CTU_MODE_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_4_MCR_CTU_MODE_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_MCR_CTUEN (RW) */
#define RBA_REG_SARADC_4_MCR_CTUEN_POS                                     RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_4_MCR_CTUEN_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_MCR_JTRGSEQ (RW) */
#define RBA_REG_SARADC_4_MCR_JTRGSEQ_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_4_MCR_JTRGSEQ_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_MCR_JEDGESEL (RW) */
#define RBA_REG_SARADC_4_MCR_JEDGESEL_POS                                  RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_4_MCR_JEDGESEL_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_4_MCR_JTRGEN (RW) */
#define RBA_REG_SARADC_4_MCR_JTRGEN_POS                                    RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_4_MCR_JTRGEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_MCR_JSTART (RW) */
#define RBA_REG_SARADC_4_MCR_JSTART_POS                                    RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_4_MCR_JSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_MCR_NEDGESEL (RW) */
#define RBA_REG_SARADC_4_MCR_NEDGESEL_POS                                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_4_MCR_NEDGESEL_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_4_MCR_NTRGEN (RW) */
#define RBA_REG_SARADC_4_MCR_NTRGEN_POS                                    RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_4_MCR_NTRGEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_MCR_NSTART (RW) */
#define RBA_REG_SARADC_4_MCR_NSTART_POS                                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_4_MCR_NSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_MCR_XSTRTEN (RW) */
#define RBA_REG_SARADC_4_MCR_XSTRTEN_POS                                   RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_4_MCR_XSTRTEN_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_MCR_MODE (RW) */
#define RBA_REG_SARADC_4_MCR_MODE_POS                                      RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_4_MCR_MODE_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_MCR_WLSIDE (RW) */
#define RBA_REG_SARADC_4_MCR_WLSIDE_POS                                    RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_4_MCR_WLSIDE_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_MCR_OWREN (RW) */
#define RBA_REG_SARADC_4_MCR_OWREN_POS                                     RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_4_MCR_OWREN_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_MSR_ADCSTATUS (RO) */
#define RBA_REG_SARADC_4_MSR_ADCSTATUS_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_MSR_ADCSTATUS_LEN                                 RBA_REG_SARADC_UL(3)

/* RBA_REG_SARADC_4_MSR_CHADDR (RO) */
#define RBA_REG_SARADC_4_MSR_CHADDR_POS                                    RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_4_MSR_CHADDR_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_4_MSR_CTUSTART (RO) */
#define RBA_REG_SARADC_4_MSR_CTUSTART_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_4_MSR_CTUSTART_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_MSR_JABORTCHAIN (RO) */
#define RBA_REG_SARADC_4_MSR_JABORTCHAIN_POS                               RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_4_MSR_JABORTCHAIN_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_MSR_JSTART (RO) */
#define RBA_REG_SARADC_4_MSR_JSTART_POS                                    RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_4_MSR_JSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_MSR_NSTART (RO) */
#define RBA_REG_SARADC_4_MSR_NSTART_POS                                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_4_MSR_NSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_ISR_NECH (W1C) */
#define RBA_REG_SARADC_4_ISR_NECH_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_ISR_NECH_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_ISR_NEOC (W1C) */
#define RBA_REG_SARADC_4_ISR_NEOC_POS                                      RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_4_ISR_NEOC_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_ISR_JECH (W1C) */
#define RBA_REG_SARADC_4_ISR_JECH_POS                                      RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_4_ISR_JECH_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_ISR_JEOC (W1C) */
#define RBA_REG_SARADC_4_ISR_JEOC_POS                                      RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_4_ISR_JEOC_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_ISR_EOCTU (W1C) */
#define RBA_REG_SARADC_4_ISR_EOCTU_POS                                     RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_4_ISR_EOCTU_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_ICIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_4_ICIPRx_EOC_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_ICIPRx_EOC_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_4_IMR_MSKNECH (RW) */
#define RBA_REG_SARADC_4_IMR_MSKNECH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_IMR_MSKNECH_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_IMR_MSKNEOC (RW) */
#define RBA_REG_SARADC_4_IMR_MSKNEOC_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_4_IMR_MSKNEOC_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_IMR_MSKJECH (RW) */
#define RBA_REG_SARADC_4_IMR_MSKJECH_POS                                   RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_4_IMR_MSKJECH_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_IMR_MSKJEOC (RW) */
#define RBA_REG_SARADC_4_IMR_MSKJEOC_POS                                   RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_4_IMR_MSKJEOC_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_IMR_MSKEOCTU (RW) */
#define RBA_REG_SARADC_4_IMR_MSKEOCTU_POS                                  RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_4_IMR_MSKEOCTU_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_ICIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_4_ICIMRx_IM_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_ICIMRx_IM_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_4_WTISR_WDG0L (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG0L_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_WTISR_WDG0L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG0H (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG0H_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_4_WTISR_WDG0H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG1L (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG1L_POS                                   RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_4_WTISR_WDG1L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG1H (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG1H_POS                                   RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_4_WTISR_WDG1H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG2L (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG2L_POS                                   RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_4_WTISR_WDG2L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG2H (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG2H_POS                                   RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_4_WTISR_WDG2H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG3L (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG3L_POS                                   RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_4_WTISR_WDG3L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG3H (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG3H_POS                                   RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_4_WTISR_WDG3H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG4L (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG4L_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_4_WTISR_WDG4L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG4H (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG4H_POS                                   RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_4_WTISR_WDG4H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG5L (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG5L_POS                                   RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_4_WTISR_WDG5L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG5H (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG5H_POS                                   RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_4_WTISR_WDG5H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG6L (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG6L_POS                                   RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_4_WTISR_WDG6L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG6H (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG6H_POS                                   RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_4_WTISR_WDG6H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG7L (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG7L_POS                                   RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_4_WTISR_WDG7L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG7H (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG7H_POS                                   RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_4_WTISR_WDG7H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG8L (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG8L_POS                                   RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_4_WTISR_WDG8L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG8H (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG8H_POS                                   RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_4_WTISR_WDG8H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG9L (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG9L_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_4_WTISR_WDG9L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG9H (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG9H_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_4_WTISR_WDG9H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG10L (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG10L_POS                                  RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_4_WTISR_WDG10L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG10H (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG10H_POS                                  RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_4_WTISR_WDG10H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG11L (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG11L_POS                                  RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_4_WTISR_WDG11L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG11H (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG11H_POS                                  RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_4_WTISR_WDG11H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG12L (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG12L_POS                                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_4_WTISR_WDG12L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG12H (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG12H_POS                                  RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_4_WTISR_WDG12H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG13L (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG13L_POS                                  RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_4_WTISR_WDG13L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG13H (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG13H_POS                                  RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_4_WTISR_WDG13H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG14L (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG14L_POS                                  RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_4_WTISR_WDG14L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG14H (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG14H_POS                                  RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_4_WTISR_WDG14H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG15L (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG15L_POS                                  RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_4_WTISR_WDG15L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTISR_WDG15H (W1C) */
#define RBA_REG_SARADC_4_WTISR_WDG15H_POS                                  RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_4_WTISR_WDG15H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG0L (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG0L_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG0L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG0H (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG0H_POS                                RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG0H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG1L (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG1L_POS                                RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG1L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG1H (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG1H_POS                                RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG1H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG2L (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG2L_POS                                RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG2L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG2H (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG2H_POS                                RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG2H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG3L (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG3L_POS                                RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG3L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG3H (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG3H_POS                                RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG3H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG4L (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG4L_POS                                RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG4L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG4H (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG4H_POS                                RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG4H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG5L (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG5L_POS                                RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG5L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG5H (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG5H_POS                                RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG5H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG6L (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG6L_POS                                RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG6L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG6H (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG6H_POS                                RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG6H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG7L (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG7L_POS                                RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG7L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG7H (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG7H_POS                                RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG7H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG8L (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG8L_POS                                RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG8L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG8H (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG8H_POS                                RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG8H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG9L (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG9L_POS                                RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG9L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG9H (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG9H_POS                                RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG9H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG10L (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG10L_POS                               RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG10L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG10H (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG10H_POS                               RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG10H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG11L (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG11L_POS                               RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG11L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG11H (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG11H_POS                               RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG11H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG12L (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG12L_POS                               RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG12L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG12H (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG12H_POS                               RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG12H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG13L (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG13L_POS                               RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG13L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG13H (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG13H_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG13H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG14L (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG14L_POS                               RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG14L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG14H (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG14H_POS                               RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG14H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG15L (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG15L_POS                               RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG15L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTIMR_MSKWDG15H (RW) */
#define RBA_REG_SARADC_4_WTIMR_MSKWDG15H_POS                               RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_4_WTIMR_MSKWDG15H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_DMAE_DMAEN (RW) */
#define RBA_REG_SARADC_4_DMAE_DMAEN_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_DMAE_DMAEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_DMAE_DCLR (RW) */
#define RBA_REG_SARADC_4_DMAE_DCLR_POS                                     RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_4_DMAE_DCLR_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_ICDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_4_ICDSRx_DS_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_ICDSRx_DS_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_4_WTHRHLRAx_THRL (RW) */
#define RBA_REG_SARADC_4_WTHRHLRAx_THRL_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_WTHRHLRAx_THRL_LEN                                RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_4_WTHRHLRAx_THRH (RW) */
#define RBA_REG_SARADC_4_WTHRHLRAx_THRH_POS                                RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_4_WTHRHLRAx_THRH_LEN                                RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_4_CTRx_INPSAMP (RW) */
#define RBA_REG_SARADC_4_CTRx_INPSAMP_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_CTRx_INPSAMP_LEN                                  RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_4_CTRx_PRECHG (RW) */
#define RBA_REG_SARADC_4_CTRx_PRECHG_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_4_CTRx_PRECHG_LEN                                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_ICNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_4_ICNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_ICNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_4_ICJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_4_ICJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_ICJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_4_PDEDR_PDED (RW) */
#define RBA_REG_SARADC_4_PDEDR_PDED_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_PDEDR_PDED_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_4_ICDRx_CDATA (RW) */
#define RBA_REG_SARADC_4_ICDRx_CDATA_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_ICDRx_CDATA_LEN                                   RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_4_ICDRx_RESULT (RW) */
#define RBA_REG_SARADC_4_ICDRx_RESULT_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_4_ICDRx_RESULT_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_4_ICDRx_OVERW (RW) */
#define RBA_REG_SARADC_4_ICDRx_OVERW_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_4_ICDRx_OVERW_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_ICDRx_VALID (RW) */
#define RBA_REG_SARADC_4_ICDRx_VALID_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_4_ICDRx_VALID_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_ICDRx_CTSEL (RW) */
#define RBA_REG_SARADC_4_ICDRx_CTSEL_POS                                   RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_4_ICDRx_CTSEL_LEN                                   RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_4_ICDRx_PCE (RW) */
#define RBA_REG_SARADC_4_ICDRx_PCE_POS                                     RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_4_ICDRx_PCE_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_ICDRx_REFSEL (RW) */
#define RBA_REG_SARADC_4_ICDRx_REFSEL_POS                                  RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_4_ICDRx_REFSEL_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_WTHRHLRB4_15x_THRL (RW) */
#define RBA_REG_SARADC_4_WTHRHLRB4_15x_THRL_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_WTHRHLRB4_15x_THRL_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_4_WTHRHLRB4_15x_THRH (RW) */
#define RBA_REG_SARADC_4_WTHRHLRB4_15x_THRH_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_4_WTHRHLRB4_15x_THRH_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_4_ICWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_4_ICWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_ICWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_ICWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_4_ICWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_4_ICWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_ICWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_4_ICWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_4_ICWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_ICWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_4_ICWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_4_ICWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_ICWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_4_ICWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_4_ICWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_ICWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_4_ICWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_4_ICWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_ICWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_4_ICWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_4_ICWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_ICWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_4_ICWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_4_ICWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_ICWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_4_ICWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_ICWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_4_ICAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_4_ICAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_ICAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_4_TCIPR_EOC_CH (RO) */
#define RBA_REG_SARADC_4_TCIPR_EOC_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_TCIPR_EOC_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_4_TCIMR_IM_CH (RW) */
#define RBA_REG_SARADC_4_TCIMR_IM_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_TCIMR_IM_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_4_TCDSR_DS_CH (RW) */
#define RBA_REG_SARADC_4_TCDSR_DS_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_TCDSR_DS_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_4_TCNCMR_NCE_CH (RW) */
#define RBA_REG_SARADC_4_TCNCMR_NCE_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_TCNCMR_NCE_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_4_TCJCMR_JCE_CH (RW) */
#define RBA_REG_SARADC_4_TCJCMR_JCE_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_TCJCMR_JCE_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_4_TCWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_4_TCWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_TCWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_TCWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_4_TCWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_4_TCWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_TCWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_4_TCWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_4_TCWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_TCWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_4_TCWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_4_TCWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_TCWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_4_TCWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_4_TCWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_TCWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_4_TCWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_4_TCWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_TCWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_4_TCWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_4_TCWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_TCWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_4_TCWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_4_TCWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_TCWENR_WEN_CH (RW) */
#define RBA_REG_SARADC_4_TCWENR_WEN_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_TCWENR_WEN_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_4_TCAWORR_AWOR_CH (RO) */
#define RBA_REG_SARADC_4_TCAWORR_AWOR_CH_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_TCAWORR_AWOR_CH_LEN                               RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_4_TCCAPRx_ICSEL_TCH0 (RW) */
#define RBA_REG_SARADC_4_TCCAPRx_ICSEL_TCH0_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_TCCAPRx_ICSEL_TCH0_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_4_TCCAPRx_ESIC_TCH0 (RW) */
#define RBA_REG_SARADC_4_TCCAPRx_ESIC_TCH0_POS                             RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_4_TCCAPRx_ESIC_TCH0_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_TCCAPRx_ICSEL_TCH1 (RW) */
#define RBA_REG_SARADC_4_TCCAPRx_ICSEL_TCH1_POS                            RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_4_TCCAPRx_ICSEL_TCH1_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_4_TCCAPRx_ESIC_TCH1 (RW) */
#define RBA_REG_SARADC_4_TCCAPRx_ESIC_TCH1_POS                             RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_4_TCCAPRx_ESIC_TCH1_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_TCCAPRx_ICSEL_TCH2 (RW) */
#define RBA_REG_SARADC_4_TCCAPRx_ICSEL_TCH2_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_4_TCCAPRx_ICSEL_TCH2_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_4_TCCAPRx_ESIC_TCH2 (RW) */
#define RBA_REG_SARADC_4_TCCAPRx_ESIC_TCH2_POS                             RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_4_TCCAPRx_ESIC_TCH2_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_TCCAPRx_ICSEL_TCH3 (RW) */
#define RBA_REG_SARADC_4_TCCAPRx_ICSEL_TCH3_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_4_TCCAPRx_ICSEL_TCH3_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_4_TCCAPRx_ESIC_TCH3 (RW) */
#define RBA_REG_SARADC_4_TCCAPRx_ESIC_TCH3_POS                             RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_4_TCCAPRx_ESIC_TCH3_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_TCDR96_127x_CDATA (RW) */
#define RBA_REG_SARADC_4_TCDR96_127x_CDATA_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_TCDR96_127x_CDATA_LEN                             RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_4_TCDR96_127x_RESULT (RW) */
#define RBA_REG_SARADC_4_TCDR96_127x_RESULT_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_4_TCDR96_127x_RESULT_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_4_TCDR96_127x_OVERW (RW) */
#define RBA_REG_SARADC_4_TCDR96_127x_OVERW_POS                             RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_4_TCDR96_127x_OVERW_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_TCDR96_127x_VALID (RW) */
#define RBA_REG_SARADC_4_TCDR96_127x_VALID_POS                             RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_4_TCDR96_127x_VALID_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_TCDR96_127x_CTSEL (RW) */
#define RBA_REG_SARADC_4_TCDR96_127x_CTSEL_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_4_TCDR96_127x_CTSEL_LEN                             RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_4_TCDR96_127x_PCE (RW) */
#define RBA_REG_SARADC_4_TCDR96_127x_PCE_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_4_TCDR96_127x_PCE_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_TCDR96_127x_REFSEL (RW) */
#define RBA_REG_SARADC_4_TCDR96_127x_REFSEL_POS                            RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_4_TCDR96_127x_REFSEL_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_ECDSD_DSD (RW) */
#define RBA_REG_SARADC_4_ECDSD_DSD_POS                                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_ECDSD_DSD_LEN                                     RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_4_ECIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_4_ECIPRx_EOC_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_ECIPRx_EOC_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_4_ECIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_4_ECIMRx_IM_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_ECIMRx_IM_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_4_ECDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_4_ECDSRx_DS_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_ECDSRx_DS_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_4_ECNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_4_ECNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_ECNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_4_ECJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_4_ECJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_ECJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_4_ECWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_4_ECWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_ECWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_ECWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_4_ECWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_4_ECWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_ECWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_4_ECWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_4_ECWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_ECWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_4_ECWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_4_ECWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_ECWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_4_ECWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_4_ECWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_ECWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_4_ECWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_4_ECWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_ECWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_4_ECWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_4_ECWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_ECWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_4_ECWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_4_ECWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_4_ECWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_4_ECWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_ECWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_4_ECAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_4_ECAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_ECAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_4_ECMICRx_ICSEL_ECH128_135 (RW) */
#define RBA_REG_SARADC_4_ECMICRx_ICSEL_ECH128_135_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_ECMICRx_ICSEL_ECH128_135_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_4_ECMICRx_ICSEL_ECH136_143 (RW) */
#define RBA_REG_SARADC_4_ECMICRx_ICSEL_ECH136_143_POS                      RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_4_ECMICRx_ICSEL_ECH136_143_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_4_ECMICRx_ICSEL_ECH144_151 (RW) */
#define RBA_REG_SARADC_4_ECMICRx_ICSEL_ECH144_151_POS                      RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_4_ECMICRx_ICSEL_ECH144_151_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_4_ECMICRx_ICSEL_ECH152_159 (RW) */
#define RBA_REG_SARADC_4_ECMICRx_ICSEL_ECH152_159_POS                      RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_4_ECMICRx_ICSEL_ECH152_159_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_4_ECDR128_255x_CDATA (RW) */
#define RBA_REG_SARADC_4_ECDR128_255x_CDATA_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_4_ECDR128_255x_CDATA_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_4_ECDR128_255x_RESULT (RW) */
#define RBA_REG_SARADC_4_ECDR128_255x_RESULT_POS                           RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_4_ECDR128_255x_RESULT_LEN                           RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_4_ECDR128_255x_OVERW (RW) */
#define RBA_REG_SARADC_4_ECDR128_255x_OVERW_POS                            RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_4_ECDR128_255x_OVERW_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_ECDR128_255x_VALID (RW) */
#define RBA_REG_SARADC_4_ECDR128_255x_VALID_POS                            RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_4_ECDR128_255x_VALID_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_ECDR128_255x_CTSEL (RW) */
#define RBA_REG_SARADC_4_ECDR128_255x_CTSEL_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_4_ECDR128_255x_CTSEL_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_4_ECDR128_255x_PCE (RW) */
#define RBA_REG_SARADC_4_ECDR128_255x_PCE_POS                              RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_4_ECDR128_255x_PCE_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_4_ECDR128_255x_REFSEL (RW) */
#define RBA_REG_SARADC_4_ECDR128_255x_REFSEL_POS                           RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_4_ECDR128_255x_REFSEL_LEN                           RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_MCR_PWDN (RW) */
#define RBA_REG_SARADC_5_MCR_PWDN_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_MCR_PWDN_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_MCR_EDCSELF (RW) */
#define RBA_REG_SARADC_5_MCR_EDCSELF_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_5_MCR_EDCSELF_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_MCR_FRZ (RW) */
#define RBA_REG_SARADC_5_MCR_FRZ_POS                                       RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_5_MCR_FRZ_LEN                                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_MCR_ABORT (RW) */
#define RBA_REG_SARADC_5_MCR_ABORT_POS                                     RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_5_MCR_ABORT_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_MCR_ABORTCHAIN (RW) */
#define RBA_REG_SARADC_5_MCR_ABORTCHAIN_POS                                RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_5_MCR_ABORTCHAIN_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_MCR_JTRGSEL (RW) */
#define RBA_REG_SARADC_5_MCR_JTRGSEL_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_5_MCR_JTRGSEL_LEN                                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_MCR_WTRIGOUT (RW) */
#define RBA_REG_SARADC_5_MCR_WTRIGOUT_POS                                  RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_5_MCR_WTRIGOUT_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_MCR_CTU_MODE (RW) */
#define RBA_REG_SARADC_5_MCR_CTU_MODE_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_5_MCR_CTU_MODE_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_MCR_CTUEN (RW) */
#define RBA_REG_SARADC_5_MCR_CTUEN_POS                                     RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_5_MCR_CTUEN_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_MCR_JTRGSEQ (RW) */
#define RBA_REG_SARADC_5_MCR_JTRGSEQ_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_5_MCR_JTRGSEQ_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_MCR_JEDGESEL (RW) */
#define RBA_REG_SARADC_5_MCR_JEDGESEL_POS                                  RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_5_MCR_JEDGESEL_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_5_MCR_JTRGEN (RW) */
#define RBA_REG_SARADC_5_MCR_JTRGEN_POS                                    RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_5_MCR_JTRGEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_MCR_JSTART (RW) */
#define RBA_REG_SARADC_5_MCR_JSTART_POS                                    RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_5_MCR_JSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_MCR_NEDGESEL (RW) */
#define RBA_REG_SARADC_5_MCR_NEDGESEL_POS                                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_5_MCR_NEDGESEL_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_5_MCR_NTRGEN (RW) */
#define RBA_REG_SARADC_5_MCR_NTRGEN_POS                                    RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_5_MCR_NTRGEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_MCR_NSTART (RW) */
#define RBA_REG_SARADC_5_MCR_NSTART_POS                                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_5_MCR_NSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_MCR_XSTRTEN (RW) */
#define RBA_REG_SARADC_5_MCR_XSTRTEN_POS                                   RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_5_MCR_XSTRTEN_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_MCR_MODE (RW) */
#define RBA_REG_SARADC_5_MCR_MODE_POS                                      RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_5_MCR_MODE_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_MCR_WLSIDE (RW) */
#define RBA_REG_SARADC_5_MCR_WLSIDE_POS                                    RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_5_MCR_WLSIDE_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_MCR_OWREN (RW) */
#define RBA_REG_SARADC_5_MCR_OWREN_POS                                     RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_5_MCR_OWREN_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_MSR_ADCSTATUS (RO) */
#define RBA_REG_SARADC_5_MSR_ADCSTATUS_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_MSR_ADCSTATUS_LEN                                 RBA_REG_SARADC_UL(3)

/* RBA_REG_SARADC_5_MSR_CHADDR (RO) */
#define RBA_REG_SARADC_5_MSR_CHADDR_POS                                    RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_5_MSR_CHADDR_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_5_MSR_CTUSTART (RO) */
#define RBA_REG_SARADC_5_MSR_CTUSTART_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_5_MSR_CTUSTART_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_MSR_JABORTCHAIN (RO) */
#define RBA_REG_SARADC_5_MSR_JABORTCHAIN_POS                               RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_5_MSR_JABORTCHAIN_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_MSR_JSTART (RO) */
#define RBA_REG_SARADC_5_MSR_JSTART_POS                                    RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_5_MSR_JSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_MSR_NSTART (RO) */
#define RBA_REG_SARADC_5_MSR_NSTART_POS                                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_5_MSR_NSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_ISR_NECH (W1C) */
#define RBA_REG_SARADC_5_ISR_NECH_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_ISR_NECH_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_ISR_NEOC (W1C) */
#define RBA_REG_SARADC_5_ISR_NEOC_POS                                      RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_5_ISR_NEOC_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_ISR_JECH (W1C) */
#define RBA_REG_SARADC_5_ISR_JECH_POS                                      RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_5_ISR_JECH_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_ISR_JEOC (W1C) */
#define RBA_REG_SARADC_5_ISR_JEOC_POS                                      RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_5_ISR_JEOC_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_ISR_EOCTU (W1C) */
#define RBA_REG_SARADC_5_ISR_EOCTU_POS                                     RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_5_ISR_EOCTU_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_ICIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_5_ICIPRx_EOC_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_ICIPRx_EOC_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_5_IMR_MSKNECH (RW) */
#define RBA_REG_SARADC_5_IMR_MSKNECH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_IMR_MSKNECH_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_IMR_MSKNEOC (RW) */
#define RBA_REG_SARADC_5_IMR_MSKNEOC_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_5_IMR_MSKNEOC_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_IMR_MSKJECH (RW) */
#define RBA_REG_SARADC_5_IMR_MSKJECH_POS                                   RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_5_IMR_MSKJECH_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_IMR_MSKJEOC (RW) */
#define RBA_REG_SARADC_5_IMR_MSKJEOC_POS                                   RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_5_IMR_MSKJEOC_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_IMR_MSKEOCTU (RW) */
#define RBA_REG_SARADC_5_IMR_MSKEOCTU_POS                                  RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_5_IMR_MSKEOCTU_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_ICIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_5_ICIMRx_IM_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_ICIMRx_IM_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_5_WTISR_WDG0L (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG0L_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_WTISR_WDG0L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG0H (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG0H_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_5_WTISR_WDG0H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG1L (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG1L_POS                                   RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_5_WTISR_WDG1L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG1H (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG1H_POS                                   RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_5_WTISR_WDG1H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG2L (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG2L_POS                                   RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_5_WTISR_WDG2L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG2H (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG2H_POS                                   RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_5_WTISR_WDG2H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG3L (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG3L_POS                                   RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_5_WTISR_WDG3L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG3H (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG3H_POS                                   RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_5_WTISR_WDG3H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG4L (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG4L_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_5_WTISR_WDG4L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG4H (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG4H_POS                                   RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_5_WTISR_WDG4H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG5L (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG5L_POS                                   RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_5_WTISR_WDG5L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG5H (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG5H_POS                                   RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_5_WTISR_WDG5H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG6L (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG6L_POS                                   RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_5_WTISR_WDG6L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG6H (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG6H_POS                                   RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_5_WTISR_WDG6H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG7L (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG7L_POS                                   RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_5_WTISR_WDG7L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG7H (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG7H_POS                                   RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_5_WTISR_WDG7H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG8L (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG8L_POS                                   RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_5_WTISR_WDG8L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG8H (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG8H_POS                                   RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_5_WTISR_WDG8H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG9L (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG9L_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_5_WTISR_WDG9L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG9H (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG9H_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_5_WTISR_WDG9H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG10L (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG10L_POS                                  RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_5_WTISR_WDG10L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG10H (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG10H_POS                                  RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_5_WTISR_WDG10H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG11L (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG11L_POS                                  RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_5_WTISR_WDG11L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG11H (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG11H_POS                                  RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_5_WTISR_WDG11H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG12L (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG12L_POS                                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_5_WTISR_WDG12L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG12H (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG12H_POS                                  RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_5_WTISR_WDG12H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG13L (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG13L_POS                                  RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_5_WTISR_WDG13L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG13H (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG13H_POS                                  RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_5_WTISR_WDG13H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG14L (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG14L_POS                                  RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_5_WTISR_WDG14L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG14H (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG14H_POS                                  RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_5_WTISR_WDG14H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG15L (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG15L_POS                                  RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_5_WTISR_WDG15L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTISR_WDG15H (W1C) */
#define RBA_REG_SARADC_5_WTISR_WDG15H_POS                                  RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_5_WTISR_WDG15H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG0L (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG0L_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG0L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG0H (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG0H_POS                                RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG0H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG1L (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG1L_POS                                RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG1L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG1H (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG1H_POS                                RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG1H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG2L (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG2L_POS                                RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG2L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG2H (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG2H_POS                                RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG2H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG3L (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG3L_POS                                RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG3L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG3H (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG3H_POS                                RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG3H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG4L (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG4L_POS                                RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG4L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG4H (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG4H_POS                                RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG4H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG5L (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG5L_POS                                RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG5L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG5H (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG5H_POS                                RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG5H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG6L (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG6L_POS                                RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG6L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG6H (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG6H_POS                                RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG6H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG7L (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG7L_POS                                RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG7L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG7H (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG7H_POS                                RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG7H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG8L (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG8L_POS                                RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG8L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG8H (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG8H_POS                                RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG8H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG9L (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG9L_POS                                RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG9L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG9H (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG9H_POS                                RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG9H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG10L (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG10L_POS                               RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG10L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG10H (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG10H_POS                               RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG10H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG11L (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG11L_POS                               RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG11L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG11H (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG11H_POS                               RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG11H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG12L (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG12L_POS                               RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG12L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG12H (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG12H_POS                               RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG12H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG13L (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG13L_POS                               RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG13L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG13H (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG13H_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG13H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG14L (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG14L_POS                               RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG14L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG14H (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG14H_POS                               RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG14H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG15L (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG15L_POS                               RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG15L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTIMR_MSKWDG15H (RW) */
#define RBA_REG_SARADC_5_WTIMR_MSKWDG15H_POS                               RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_5_WTIMR_MSKWDG15H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_DMAE_DMAEN (RW) */
#define RBA_REG_SARADC_5_DMAE_DMAEN_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_DMAE_DMAEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_DMAE_DCLR (RW) */
#define RBA_REG_SARADC_5_DMAE_DCLR_POS                                     RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_5_DMAE_DCLR_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_ICDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_5_ICDSRx_DS_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_ICDSRx_DS_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_5_WTHRHLRAx_THRL (RW) */
#define RBA_REG_SARADC_5_WTHRHLRAx_THRL_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_WTHRHLRAx_THRL_LEN                                RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_5_WTHRHLRAx_THRH (RW) */
#define RBA_REG_SARADC_5_WTHRHLRAx_THRH_POS                                RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_5_WTHRHLRAx_THRH_LEN                                RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_5_CTRx_INPSAMP (RW) */
#define RBA_REG_SARADC_5_CTRx_INPSAMP_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_CTRx_INPSAMP_LEN                                  RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_5_CTRx_PRECHG (RW) */
#define RBA_REG_SARADC_5_CTRx_PRECHG_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_5_CTRx_PRECHG_LEN                                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_ICNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_5_ICNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_ICNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_5_ICJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_5_ICJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_ICJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_5_PDEDR_PDED (RW) */
#define RBA_REG_SARADC_5_PDEDR_PDED_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_PDEDR_PDED_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_5_ICDRx_CDATA (RW) */
#define RBA_REG_SARADC_5_ICDRx_CDATA_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_ICDRx_CDATA_LEN                                   RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_5_ICDRx_RESULT (RW) */
#define RBA_REG_SARADC_5_ICDRx_RESULT_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_5_ICDRx_RESULT_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_5_ICDRx_OVERW (RW) */
#define RBA_REG_SARADC_5_ICDRx_OVERW_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_5_ICDRx_OVERW_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_ICDRx_VALID (RW) */
#define RBA_REG_SARADC_5_ICDRx_VALID_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_5_ICDRx_VALID_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_ICDRx_CTSEL (RW) */
#define RBA_REG_SARADC_5_ICDRx_CTSEL_POS                                   RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_5_ICDRx_CTSEL_LEN                                   RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_5_ICDRx_PCE (RW) */
#define RBA_REG_SARADC_5_ICDRx_PCE_POS                                     RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_5_ICDRx_PCE_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_ICDRx_REFSEL (RW) */
#define RBA_REG_SARADC_5_ICDRx_REFSEL_POS                                  RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_5_ICDRx_REFSEL_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_WTHRHLRB4_15x_THRL (RW) */
#define RBA_REG_SARADC_5_WTHRHLRB4_15x_THRL_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_WTHRHLRB4_15x_THRL_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_5_WTHRHLRB4_15x_THRH (RW) */
#define RBA_REG_SARADC_5_WTHRHLRB4_15x_THRH_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_5_WTHRHLRB4_15x_THRH_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_5_ICWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_5_ICWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_ICWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_ICWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_5_ICWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_5_ICWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_ICWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_5_ICWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_5_ICWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_ICWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_5_ICWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_5_ICWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_ICWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_5_ICWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_5_ICWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_ICWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_5_ICWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_5_ICWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_ICWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_5_ICWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_5_ICWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_ICWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_5_ICWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_5_ICWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_ICWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_5_ICWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_ICWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_5_ICAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_5_ICAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_ICAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_5_TCIPR_EOC_CH (RO) */
#define RBA_REG_SARADC_5_TCIPR_EOC_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_TCIPR_EOC_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_5_TCIMR_IM_CH (RW) */
#define RBA_REG_SARADC_5_TCIMR_IM_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_TCIMR_IM_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_5_TCDSR_DS_CH (RW) */
#define RBA_REG_SARADC_5_TCDSR_DS_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_TCDSR_DS_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_5_TCNCMR_NCE_CH (RW) */
#define RBA_REG_SARADC_5_TCNCMR_NCE_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_TCNCMR_NCE_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_5_TCJCMR_JCE_CH (RW) */
#define RBA_REG_SARADC_5_TCJCMR_JCE_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_TCJCMR_JCE_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_5_TCWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_5_TCWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_TCWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_TCWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_5_TCWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_5_TCWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_TCWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_5_TCWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_5_TCWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_TCWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_5_TCWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_5_TCWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_TCWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_5_TCWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_5_TCWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_TCWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_5_TCWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_5_TCWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_TCWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_5_TCWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_5_TCWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_TCWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_5_TCWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_5_TCWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_TCWENR_WEN_CH (RW) */
#define RBA_REG_SARADC_5_TCWENR_WEN_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_TCWENR_WEN_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_5_TCAWORR_AWOR_CH (RO) */
#define RBA_REG_SARADC_5_TCAWORR_AWOR_CH_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_TCAWORR_AWOR_CH_LEN                               RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_5_TCCAPRx_ICSEL_TCH0 (RW) */
#define RBA_REG_SARADC_5_TCCAPRx_ICSEL_TCH0_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_TCCAPRx_ICSEL_TCH0_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_5_TCCAPRx_ESIC_TCH0 (RW) */
#define RBA_REG_SARADC_5_TCCAPRx_ESIC_TCH0_POS                             RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_5_TCCAPRx_ESIC_TCH0_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_TCCAPRx_ICSEL_TCH1 (RW) */
#define RBA_REG_SARADC_5_TCCAPRx_ICSEL_TCH1_POS                            RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_5_TCCAPRx_ICSEL_TCH1_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_5_TCCAPRx_ESIC_TCH1 (RW) */
#define RBA_REG_SARADC_5_TCCAPRx_ESIC_TCH1_POS                             RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_5_TCCAPRx_ESIC_TCH1_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_TCCAPRx_ICSEL_TCH2 (RW) */
#define RBA_REG_SARADC_5_TCCAPRx_ICSEL_TCH2_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_5_TCCAPRx_ICSEL_TCH2_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_5_TCCAPRx_ESIC_TCH2 (RW) */
#define RBA_REG_SARADC_5_TCCAPRx_ESIC_TCH2_POS                             RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_5_TCCAPRx_ESIC_TCH2_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_TCCAPRx_ICSEL_TCH3 (RW) */
#define RBA_REG_SARADC_5_TCCAPRx_ICSEL_TCH3_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_5_TCCAPRx_ICSEL_TCH3_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_5_TCCAPRx_ESIC_TCH3 (RW) */
#define RBA_REG_SARADC_5_TCCAPRx_ESIC_TCH3_POS                             RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_5_TCCAPRx_ESIC_TCH3_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_TCDR96_127x_CDATA (RW) */
#define RBA_REG_SARADC_5_TCDR96_127x_CDATA_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_TCDR96_127x_CDATA_LEN                             RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_5_TCDR96_127x_RESULT (RW) */
#define RBA_REG_SARADC_5_TCDR96_127x_RESULT_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_5_TCDR96_127x_RESULT_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_5_TCDR96_127x_OVERW (RW) */
#define RBA_REG_SARADC_5_TCDR96_127x_OVERW_POS                             RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_5_TCDR96_127x_OVERW_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_TCDR96_127x_VALID (RW) */
#define RBA_REG_SARADC_5_TCDR96_127x_VALID_POS                             RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_5_TCDR96_127x_VALID_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_TCDR96_127x_CTSEL (RW) */
#define RBA_REG_SARADC_5_TCDR96_127x_CTSEL_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_5_TCDR96_127x_CTSEL_LEN                             RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_5_TCDR96_127x_PCE (RW) */
#define RBA_REG_SARADC_5_TCDR96_127x_PCE_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_5_TCDR96_127x_PCE_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_TCDR96_127x_REFSEL (RW) */
#define RBA_REG_SARADC_5_TCDR96_127x_REFSEL_POS                            RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_5_TCDR96_127x_REFSEL_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_ECDSD_DSD (RW) */
#define RBA_REG_SARADC_5_ECDSD_DSD_POS                                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_ECDSD_DSD_LEN                                     RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_5_ECIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_5_ECIPRx_EOC_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_ECIPRx_EOC_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_5_ECIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_5_ECIMRx_IM_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_ECIMRx_IM_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_5_ECDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_5_ECDSRx_DS_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_ECDSRx_DS_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_5_ECNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_5_ECNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_ECNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_5_ECJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_5_ECJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_ECJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_5_ECWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_5_ECWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_ECWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_ECWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_5_ECWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_5_ECWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_ECWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_5_ECWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_5_ECWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_ECWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_5_ECWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_5_ECWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_ECWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_5_ECWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_5_ECWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_ECWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_5_ECWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_5_ECWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_ECWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_5_ECWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_5_ECWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_ECWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_5_ECWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_5_ECWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_5_ECWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_5_ECWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_ECWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_5_ECAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_5_ECAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_ECAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_5_ECMICRx_ICSEL_ECH128_135 (RW) */
#define RBA_REG_SARADC_5_ECMICRx_ICSEL_ECH128_135_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_ECMICRx_ICSEL_ECH128_135_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_5_ECMICRx_ICSEL_ECH136_143 (RW) */
#define RBA_REG_SARADC_5_ECMICRx_ICSEL_ECH136_143_POS                      RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_5_ECMICRx_ICSEL_ECH136_143_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_5_ECMICRx_ICSEL_ECH144_151 (RW) */
#define RBA_REG_SARADC_5_ECMICRx_ICSEL_ECH144_151_POS                      RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_5_ECMICRx_ICSEL_ECH144_151_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_5_ECMICRx_ICSEL_ECH152_159 (RW) */
#define RBA_REG_SARADC_5_ECMICRx_ICSEL_ECH152_159_POS                      RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_5_ECMICRx_ICSEL_ECH152_159_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_5_ECDR128_255x_CDATA (RW) */
#define RBA_REG_SARADC_5_ECDR128_255x_CDATA_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_5_ECDR128_255x_CDATA_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_5_ECDR128_255x_RESULT (RW) */
#define RBA_REG_SARADC_5_ECDR128_255x_RESULT_POS                           RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_5_ECDR128_255x_RESULT_LEN                           RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_5_ECDR128_255x_OVERW (RW) */
#define RBA_REG_SARADC_5_ECDR128_255x_OVERW_POS                            RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_5_ECDR128_255x_OVERW_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_ECDR128_255x_VALID (RW) */
#define RBA_REG_SARADC_5_ECDR128_255x_VALID_POS                            RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_5_ECDR128_255x_VALID_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_ECDR128_255x_CTSEL (RW) */
#define RBA_REG_SARADC_5_ECDR128_255x_CTSEL_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_5_ECDR128_255x_CTSEL_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_5_ECDR128_255x_PCE (RW) */
#define RBA_REG_SARADC_5_ECDR128_255x_PCE_POS                              RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_5_ECDR128_255x_PCE_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_5_ECDR128_255x_REFSEL (RW) */
#define RBA_REG_SARADC_5_ECDR128_255x_REFSEL_POS                           RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_5_ECDR128_255x_REFSEL_LEN                           RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_MCR_PWDN (RW) */
#define RBA_REG_SARADC_6_MCR_PWDN_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_MCR_PWDN_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_MCR_EDCSELF (RW) */
#define RBA_REG_SARADC_6_MCR_EDCSELF_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_6_MCR_EDCSELF_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_MCR_FRZ (RW) */
#define RBA_REG_SARADC_6_MCR_FRZ_POS                                       RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_6_MCR_FRZ_LEN                                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_MCR_ABORT (RW) */
#define RBA_REG_SARADC_6_MCR_ABORT_POS                                     RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_6_MCR_ABORT_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_MCR_ABORTCHAIN (RW) */
#define RBA_REG_SARADC_6_MCR_ABORTCHAIN_POS                                RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_6_MCR_ABORTCHAIN_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_MCR_JTRGSEL (RW) */
#define RBA_REG_SARADC_6_MCR_JTRGSEL_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_6_MCR_JTRGSEL_LEN                                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_MCR_WTRIGOUT (RW) */
#define RBA_REG_SARADC_6_MCR_WTRIGOUT_POS                                  RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_6_MCR_WTRIGOUT_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_MCR_CTU_MODE (RW) */
#define RBA_REG_SARADC_6_MCR_CTU_MODE_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_6_MCR_CTU_MODE_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_MCR_CTUEN (RW) */
#define RBA_REG_SARADC_6_MCR_CTUEN_POS                                     RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_6_MCR_CTUEN_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_MCR_JTRGSEQ (RW) */
#define RBA_REG_SARADC_6_MCR_JTRGSEQ_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_6_MCR_JTRGSEQ_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_MCR_JEDGESEL (RW) */
#define RBA_REG_SARADC_6_MCR_JEDGESEL_POS                                  RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_6_MCR_JEDGESEL_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_6_MCR_JTRGEN (RW) */
#define RBA_REG_SARADC_6_MCR_JTRGEN_POS                                    RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_6_MCR_JTRGEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_MCR_JSTART (RW) */
#define RBA_REG_SARADC_6_MCR_JSTART_POS                                    RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_6_MCR_JSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_MCR_NEDGESEL (RW) */
#define RBA_REG_SARADC_6_MCR_NEDGESEL_POS                                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_6_MCR_NEDGESEL_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_6_MCR_NTRGEN (RW) */
#define RBA_REG_SARADC_6_MCR_NTRGEN_POS                                    RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_6_MCR_NTRGEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_MCR_NSTART (RW) */
#define RBA_REG_SARADC_6_MCR_NSTART_POS                                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_6_MCR_NSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_MCR_XSTRTEN (RW) */
#define RBA_REG_SARADC_6_MCR_XSTRTEN_POS                                   RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_6_MCR_XSTRTEN_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_MCR_MODE (RW) */
#define RBA_REG_SARADC_6_MCR_MODE_POS                                      RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_6_MCR_MODE_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_MCR_WLSIDE (RW) */
#define RBA_REG_SARADC_6_MCR_WLSIDE_POS                                    RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_6_MCR_WLSIDE_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_MCR_OWREN (RW) */
#define RBA_REG_SARADC_6_MCR_OWREN_POS                                     RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_6_MCR_OWREN_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_MSR_ADCSTATUS (RO) */
#define RBA_REG_SARADC_6_MSR_ADCSTATUS_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_MSR_ADCSTATUS_LEN                                 RBA_REG_SARADC_UL(3)

/* RBA_REG_SARADC_6_MSR_CHADDR (RO) */
#define RBA_REG_SARADC_6_MSR_CHADDR_POS                                    RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_6_MSR_CHADDR_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_6_MSR_CTUSTART (RO) */
#define RBA_REG_SARADC_6_MSR_CTUSTART_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_6_MSR_CTUSTART_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_MSR_JABORTCHAIN (RO) */
#define RBA_REG_SARADC_6_MSR_JABORTCHAIN_POS                               RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_6_MSR_JABORTCHAIN_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_MSR_JSTART (RO) */
#define RBA_REG_SARADC_6_MSR_JSTART_POS                                    RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_6_MSR_JSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_MSR_NSTART (RO) */
#define RBA_REG_SARADC_6_MSR_NSTART_POS                                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_6_MSR_NSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_ISR_NECH (W1C) */
#define RBA_REG_SARADC_6_ISR_NECH_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_ISR_NECH_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_ISR_NEOC (W1C) */
#define RBA_REG_SARADC_6_ISR_NEOC_POS                                      RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_6_ISR_NEOC_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_ISR_JECH (W1C) */
#define RBA_REG_SARADC_6_ISR_JECH_POS                                      RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_6_ISR_JECH_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_ISR_JEOC (W1C) */
#define RBA_REG_SARADC_6_ISR_JEOC_POS                                      RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_6_ISR_JEOC_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_ISR_EOCTU (W1C) */
#define RBA_REG_SARADC_6_ISR_EOCTU_POS                                     RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_6_ISR_EOCTU_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_ICIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_6_ICIPRx_EOC_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_ICIPRx_EOC_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_6_IMR_MSKNECH (RW) */
#define RBA_REG_SARADC_6_IMR_MSKNECH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_IMR_MSKNECH_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_IMR_MSKNEOC (RW) */
#define RBA_REG_SARADC_6_IMR_MSKNEOC_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_6_IMR_MSKNEOC_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_IMR_MSKJECH (RW) */
#define RBA_REG_SARADC_6_IMR_MSKJECH_POS                                   RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_6_IMR_MSKJECH_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_IMR_MSKJEOC (RW) */
#define RBA_REG_SARADC_6_IMR_MSKJEOC_POS                                   RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_6_IMR_MSKJEOC_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_IMR_MSKEOCTU (RW) */
#define RBA_REG_SARADC_6_IMR_MSKEOCTU_POS                                  RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_6_IMR_MSKEOCTU_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_ICIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_6_ICIMRx_IM_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_ICIMRx_IM_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_6_WTISR_WDG0L (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG0L_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_WTISR_WDG0L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG0H (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG0H_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_6_WTISR_WDG0H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG1L (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG1L_POS                                   RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_6_WTISR_WDG1L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG1H (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG1H_POS                                   RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_6_WTISR_WDG1H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG2L (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG2L_POS                                   RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_6_WTISR_WDG2L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG2H (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG2H_POS                                   RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_6_WTISR_WDG2H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG3L (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG3L_POS                                   RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_6_WTISR_WDG3L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG3H (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG3H_POS                                   RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_6_WTISR_WDG3H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG4L (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG4L_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_6_WTISR_WDG4L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG4H (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG4H_POS                                   RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_6_WTISR_WDG4H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG5L (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG5L_POS                                   RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_6_WTISR_WDG5L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG5H (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG5H_POS                                   RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_6_WTISR_WDG5H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG6L (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG6L_POS                                   RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_6_WTISR_WDG6L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG6H (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG6H_POS                                   RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_6_WTISR_WDG6H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG7L (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG7L_POS                                   RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_6_WTISR_WDG7L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG7H (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG7H_POS                                   RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_6_WTISR_WDG7H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG8L (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG8L_POS                                   RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_6_WTISR_WDG8L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG8H (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG8H_POS                                   RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_6_WTISR_WDG8H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG9L (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG9L_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_6_WTISR_WDG9L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG9H (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG9H_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_6_WTISR_WDG9H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG10L (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG10L_POS                                  RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_6_WTISR_WDG10L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG10H (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG10H_POS                                  RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_6_WTISR_WDG10H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG11L (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG11L_POS                                  RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_6_WTISR_WDG11L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG11H (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG11H_POS                                  RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_6_WTISR_WDG11H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG12L (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG12L_POS                                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_6_WTISR_WDG12L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG12H (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG12H_POS                                  RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_6_WTISR_WDG12H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG13L (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG13L_POS                                  RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_6_WTISR_WDG13L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG13H (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG13H_POS                                  RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_6_WTISR_WDG13H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG14L (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG14L_POS                                  RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_6_WTISR_WDG14L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG14H (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG14H_POS                                  RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_6_WTISR_WDG14H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG15L (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG15L_POS                                  RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_6_WTISR_WDG15L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTISR_WDG15H (W1C) */
#define RBA_REG_SARADC_6_WTISR_WDG15H_POS                                  RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_6_WTISR_WDG15H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG0L (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG0L_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG0L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG0H (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG0H_POS                                RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG0H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG1L (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG1L_POS                                RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG1L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG1H (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG1H_POS                                RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG1H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG2L (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG2L_POS                                RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG2L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG2H (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG2H_POS                                RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG2H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG3L (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG3L_POS                                RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG3L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG3H (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG3H_POS                                RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG3H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG4L (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG4L_POS                                RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG4L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG4H (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG4H_POS                                RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG4H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG5L (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG5L_POS                                RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG5L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG5H (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG5H_POS                                RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG5H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG6L (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG6L_POS                                RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG6L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG6H (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG6H_POS                                RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG6H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG7L (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG7L_POS                                RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG7L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG7H (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG7H_POS                                RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG7H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG8L (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG8L_POS                                RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG8L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG8H (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG8H_POS                                RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG8H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG9L (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG9L_POS                                RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG9L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG9H (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG9H_POS                                RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG9H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG10L (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG10L_POS                               RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG10L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG10H (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG10H_POS                               RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG10H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG11L (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG11L_POS                               RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG11L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG11H (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG11H_POS                               RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG11H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG12L (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG12L_POS                               RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG12L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG12H (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG12H_POS                               RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG12H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG13L (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG13L_POS                               RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG13L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG13H (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG13H_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG13H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG14L (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG14L_POS                               RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG14L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG14H (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG14H_POS                               RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG14H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG15L (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG15L_POS                               RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG15L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTIMR_MSKWDG15H (RW) */
#define RBA_REG_SARADC_6_WTIMR_MSKWDG15H_POS                               RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_6_WTIMR_MSKWDG15H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_DMAE_DMAEN (RW) */
#define RBA_REG_SARADC_6_DMAE_DMAEN_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_DMAE_DMAEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_DMAE_DCLR (RW) */
#define RBA_REG_SARADC_6_DMAE_DCLR_POS                                     RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_6_DMAE_DCLR_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_ICDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_6_ICDSRx_DS_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_ICDSRx_DS_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_6_WTHRHLRAx_THRL (RW) */
#define RBA_REG_SARADC_6_WTHRHLRAx_THRL_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_WTHRHLRAx_THRL_LEN                                RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_6_WTHRHLRAx_THRH (RW) */
#define RBA_REG_SARADC_6_WTHRHLRAx_THRH_POS                                RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_6_WTHRHLRAx_THRH_LEN                                RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_6_CTRx_INPSAMP (RW) */
#define RBA_REG_SARADC_6_CTRx_INPSAMP_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_CTRx_INPSAMP_LEN                                  RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_6_CTRx_PRECHG (RW) */
#define RBA_REG_SARADC_6_CTRx_PRECHG_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_6_CTRx_PRECHG_LEN                                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_ICNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_6_ICNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_ICNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_6_ICJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_6_ICJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_ICJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_6_PDEDR_PDED (RW) */
#define RBA_REG_SARADC_6_PDEDR_PDED_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_PDEDR_PDED_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_6_ICDRx_CDATA (RW) */
#define RBA_REG_SARADC_6_ICDRx_CDATA_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_ICDRx_CDATA_LEN                                   RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_6_ICDRx_RESULT (RW) */
#define RBA_REG_SARADC_6_ICDRx_RESULT_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_6_ICDRx_RESULT_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_6_ICDRx_OVERW (RW) */
#define RBA_REG_SARADC_6_ICDRx_OVERW_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_6_ICDRx_OVERW_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_ICDRx_VALID (RW) */
#define RBA_REG_SARADC_6_ICDRx_VALID_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_6_ICDRx_VALID_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_ICDRx_CTSEL (RW) */
#define RBA_REG_SARADC_6_ICDRx_CTSEL_POS                                   RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_6_ICDRx_CTSEL_LEN                                   RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_6_ICDRx_PCE (RW) */
#define RBA_REG_SARADC_6_ICDRx_PCE_POS                                     RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_6_ICDRx_PCE_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_ICDRx_REFSEL (RW) */
#define RBA_REG_SARADC_6_ICDRx_REFSEL_POS                                  RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_6_ICDRx_REFSEL_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_WTHRHLRB4_15x_THRL (RW) */
#define RBA_REG_SARADC_6_WTHRHLRB4_15x_THRL_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_WTHRHLRB4_15x_THRL_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_6_WTHRHLRB4_15x_THRH (RW) */
#define RBA_REG_SARADC_6_WTHRHLRB4_15x_THRH_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_6_WTHRHLRB4_15x_THRH_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_6_ICWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_6_ICWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_ICWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_ICWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_6_ICWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_6_ICWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_ICWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_6_ICWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_6_ICWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_ICWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_6_ICWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_6_ICWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_ICWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_6_ICWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_6_ICWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_ICWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_6_ICWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_6_ICWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_ICWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_6_ICWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_6_ICWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_ICWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_6_ICWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_6_ICWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_ICWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_6_ICWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_ICWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_6_ICAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_6_ICAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_ICAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_6_TCIPR_EOC_CH (RO) */
#define RBA_REG_SARADC_6_TCIPR_EOC_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_TCIPR_EOC_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_6_TCIMR_IM_CH (RW) */
#define RBA_REG_SARADC_6_TCIMR_IM_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_TCIMR_IM_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_6_TCDSR_DS_CH (RW) */
#define RBA_REG_SARADC_6_TCDSR_DS_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_TCDSR_DS_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_6_TCNCMR_NCE_CH (RW) */
#define RBA_REG_SARADC_6_TCNCMR_NCE_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_TCNCMR_NCE_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_6_TCJCMR_JCE_CH (RW) */
#define RBA_REG_SARADC_6_TCJCMR_JCE_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_TCJCMR_JCE_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_6_TCWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_6_TCWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_TCWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_TCWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_6_TCWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_6_TCWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_TCWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_6_TCWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_6_TCWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_TCWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_6_TCWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_6_TCWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_TCWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_6_TCWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_6_TCWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_TCWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_6_TCWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_6_TCWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_TCWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_6_TCWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_6_TCWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_TCWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_6_TCWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_6_TCWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_TCWENR_WEN_CH (RW) */
#define RBA_REG_SARADC_6_TCWENR_WEN_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_TCWENR_WEN_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_6_TCAWORR_AWOR_CH (RO) */
#define RBA_REG_SARADC_6_TCAWORR_AWOR_CH_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_TCAWORR_AWOR_CH_LEN                               RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_6_TCCAPRx_ICSEL_TCH0 (RW) */
#define RBA_REG_SARADC_6_TCCAPRx_ICSEL_TCH0_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_TCCAPRx_ICSEL_TCH0_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_6_TCCAPRx_ESIC_TCH0 (RW) */
#define RBA_REG_SARADC_6_TCCAPRx_ESIC_TCH0_POS                             RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_6_TCCAPRx_ESIC_TCH0_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_TCCAPRx_ICSEL_TCH1 (RW) */
#define RBA_REG_SARADC_6_TCCAPRx_ICSEL_TCH1_POS                            RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_6_TCCAPRx_ICSEL_TCH1_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_6_TCCAPRx_ESIC_TCH1 (RW) */
#define RBA_REG_SARADC_6_TCCAPRx_ESIC_TCH1_POS                             RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_6_TCCAPRx_ESIC_TCH1_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_TCCAPRx_ICSEL_TCH2 (RW) */
#define RBA_REG_SARADC_6_TCCAPRx_ICSEL_TCH2_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_6_TCCAPRx_ICSEL_TCH2_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_6_TCCAPRx_ESIC_TCH2 (RW) */
#define RBA_REG_SARADC_6_TCCAPRx_ESIC_TCH2_POS                             RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_6_TCCAPRx_ESIC_TCH2_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_TCCAPRx_ICSEL_TCH3 (RW) */
#define RBA_REG_SARADC_6_TCCAPRx_ICSEL_TCH3_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_6_TCCAPRx_ICSEL_TCH3_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_6_TCCAPRx_ESIC_TCH3 (RW) */
#define RBA_REG_SARADC_6_TCCAPRx_ESIC_TCH3_POS                             RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_6_TCCAPRx_ESIC_TCH3_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_TCDR96_127x_CDATA (RW) */
#define RBA_REG_SARADC_6_TCDR96_127x_CDATA_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_TCDR96_127x_CDATA_LEN                             RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_6_TCDR96_127x_RESULT (RW) */
#define RBA_REG_SARADC_6_TCDR96_127x_RESULT_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_6_TCDR96_127x_RESULT_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_6_TCDR96_127x_OVERW (RW) */
#define RBA_REG_SARADC_6_TCDR96_127x_OVERW_POS                             RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_6_TCDR96_127x_OVERW_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_TCDR96_127x_VALID (RW) */
#define RBA_REG_SARADC_6_TCDR96_127x_VALID_POS                             RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_6_TCDR96_127x_VALID_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_TCDR96_127x_CTSEL (RW) */
#define RBA_REG_SARADC_6_TCDR96_127x_CTSEL_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_6_TCDR96_127x_CTSEL_LEN                             RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_6_TCDR96_127x_PCE (RW) */
#define RBA_REG_SARADC_6_TCDR96_127x_PCE_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_6_TCDR96_127x_PCE_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_TCDR96_127x_REFSEL (RW) */
#define RBA_REG_SARADC_6_TCDR96_127x_REFSEL_POS                            RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_6_TCDR96_127x_REFSEL_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_ECDSD_DSD (RW) */
#define RBA_REG_SARADC_6_ECDSD_DSD_POS                                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_ECDSD_DSD_LEN                                     RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_6_ECIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_6_ECIPRx_EOC_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_ECIPRx_EOC_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_6_ECIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_6_ECIMRx_IM_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_ECIMRx_IM_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_6_ECDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_6_ECDSRx_DS_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_ECDSRx_DS_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_6_ECNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_6_ECNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_ECNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_6_ECJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_6_ECJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_ECJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_6_ECWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_6_ECWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_ECWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_ECWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_6_ECWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_6_ECWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_ECWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_6_ECWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_6_ECWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_ECWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_6_ECWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_6_ECWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_ECWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_6_ECWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_6_ECWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_ECWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_6_ECWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_6_ECWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_ECWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_6_ECWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_6_ECWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_ECWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_6_ECWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_6_ECWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_6_ECWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_6_ECWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_ECWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_6_ECAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_6_ECAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_ECAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_6_ECMICRx_ICSEL_ECH128_135 (RW) */
#define RBA_REG_SARADC_6_ECMICRx_ICSEL_ECH128_135_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_ECMICRx_ICSEL_ECH128_135_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_6_ECMICRx_ICSEL_ECH136_143 (RW) */
#define RBA_REG_SARADC_6_ECMICRx_ICSEL_ECH136_143_POS                      RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_6_ECMICRx_ICSEL_ECH136_143_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_6_ECMICRx_ICSEL_ECH144_151 (RW) */
#define RBA_REG_SARADC_6_ECMICRx_ICSEL_ECH144_151_POS                      RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_6_ECMICRx_ICSEL_ECH144_151_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_6_ECMICRx_ICSEL_ECH152_159 (RW) */
#define RBA_REG_SARADC_6_ECMICRx_ICSEL_ECH152_159_POS                      RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_6_ECMICRx_ICSEL_ECH152_159_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_6_ECDR128_255x_CDATA (RW) */
#define RBA_REG_SARADC_6_ECDR128_255x_CDATA_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_6_ECDR128_255x_CDATA_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_6_ECDR128_255x_RESULT (RW) */
#define RBA_REG_SARADC_6_ECDR128_255x_RESULT_POS                           RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_6_ECDR128_255x_RESULT_LEN                           RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_6_ECDR128_255x_OVERW (RW) */
#define RBA_REG_SARADC_6_ECDR128_255x_OVERW_POS                            RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_6_ECDR128_255x_OVERW_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_ECDR128_255x_VALID (RW) */
#define RBA_REG_SARADC_6_ECDR128_255x_VALID_POS                            RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_6_ECDR128_255x_VALID_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_ECDR128_255x_CTSEL (RW) */
#define RBA_REG_SARADC_6_ECDR128_255x_CTSEL_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_6_ECDR128_255x_CTSEL_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_6_ECDR128_255x_PCE (RW) */
#define RBA_REG_SARADC_6_ECDR128_255x_PCE_POS                              RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_6_ECDR128_255x_PCE_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_6_ECDR128_255x_REFSEL (RW) */
#define RBA_REG_SARADC_6_ECDR128_255x_REFSEL_POS                           RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_6_ECDR128_255x_REFSEL_LEN                           RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_MCR_PWDN (RW) */
#define RBA_REG_SARADC_7_MCR_PWDN_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_MCR_PWDN_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_MCR_EDCSELF (RW) */
#define RBA_REG_SARADC_7_MCR_EDCSELF_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_7_MCR_EDCSELF_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_MCR_FRZ (RW) */
#define RBA_REG_SARADC_7_MCR_FRZ_POS                                       RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_7_MCR_FRZ_LEN                                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_MCR_ABORT (RW) */
#define RBA_REG_SARADC_7_MCR_ABORT_POS                                     RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_7_MCR_ABORT_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_MCR_ABORTCHAIN (RW) */
#define RBA_REG_SARADC_7_MCR_ABORTCHAIN_POS                                RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_7_MCR_ABORTCHAIN_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_MCR_JTRGSEL (RW) */
#define RBA_REG_SARADC_7_MCR_JTRGSEL_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_7_MCR_JTRGSEL_LEN                                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_MCR_WTRIGOUT (RW) */
#define RBA_REG_SARADC_7_MCR_WTRIGOUT_POS                                  RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_7_MCR_WTRIGOUT_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_MCR_CTU_MODE (RW) */
#define RBA_REG_SARADC_7_MCR_CTU_MODE_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_7_MCR_CTU_MODE_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_MCR_CTUEN (RW) */
#define RBA_REG_SARADC_7_MCR_CTUEN_POS                                     RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_7_MCR_CTUEN_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_MCR_JTRGSEQ (RW) */
#define RBA_REG_SARADC_7_MCR_JTRGSEQ_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_7_MCR_JTRGSEQ_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_MCR_JEDGESEL (RW) */
#define RBA_REG_SARADC_7_MCR_JEDGESEL_POS                                  RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_7_MCR_JEDGESEL_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_7_MCR_JTRGEN (RW) */
#define RBA_REG_SARADC_7_MCR_JTRGEN_POS                                    RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_7_MCR_JTRGEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_MCR_JSTART (RW) */
#define RBA_REG_SARADC_7_MCR_JSTART_POS                                    RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_7_MCR_JSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_MCR_NEDGESEL (RW) */
#define RBA_REG_SARADC_7_MCR_NEDGESEL_POS                                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_7_MCR_NEDGESEL_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_7_MCR_NTRGEN (RW) */
#define RBA_REG_SARADC_7_MCR_NTRGEN_POS                                    RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_7_MCR_NTRGEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_MCR_NSTART (RW) */
#define RBA_REG_SARADC_7_MCR_NSTART_POS                                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_7_MCR_NSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_MCR_XSTRTEN (RW) */
#define RBA_REG_SARADC_7_MCR_XSTRTEN_POS                                   RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_7_MCR_XSTRTEN_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_MCR_MODE (RW) */
#define RBA_REG_SARADC_7_MCR_MODE_POS                                      RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_7_MCR_MODE_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_MCR_WLSIDE (RW) */
#define RBA_REG_SARADC_7_MCR_WLSIDE_POS                                    RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_7_MCR_WLSIDE_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_MCR_OWREN (RW) */
#define RBA_REG_SARADC_7_MCR_OWREN_POS                                     RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_7_MCR_OWREN_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_MSR_ADCSTATUS (RO) */
#define RBA_REG_SARADC_7_MSR_ADCSTATUS_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_MSR_ADCSTATUS_LEN                                 RBA_REG_SARADC_UL(3)

/* RBA_REG_SARADC_7_MSR_CHADDR (RO) */
#define RBA_REG_SARADC_7_MSR_CHADDR_POS                                    RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_7_MSR_CHADDR_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_7_MSR_CTUSTART (RO) */
#define RBA_REG_SARADC_7_MSR_CTUSTART_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_7_MSR_CTUSTART_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_MSR_JABORTCHAIN (RO) */
#define RBA_REG_SARADC_7_MSR_JABORTCHAIN_POS                               RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_7_MSR_JABORTCHAIN_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_MSR_JSTART (RO) */
#define RBA_REG_SARADC_7_MSR_JSTART_POS                                    RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_7_MSR_JSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_MSR_NSTART (RO) */
#define RBA_REG_SARADC_7_MSR_NSTART_POS                                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_7_MSR_NSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_ISR_NECH (W1C) */
#define RBA_REG_SARADC_7_ISR_NECH_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_ISR_NECH_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_ISR_NEOC (W1C) */
#define RBA_REG_SARADC_7_ISR_NEOC_POS                                      RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_7_ISR_NEOC_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_ISR_JECH (W1C) */
#define RBA_REG_SARADC_7_ISR_JECH_POS                                      RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_7_ISR_JECH_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_ISR_JEOC (W1C) */
#define RBA_REG_SARADC_7_ISR_JEOC_POS                                      RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_7_ISR_JEOC_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_ISR_EOCTU (W1C) */
#define RBA_REG_SARADC_7_ISR_EOCTU_POS                                     RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_7_ISR_EOCTU_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_ICIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_7_ICIPRx_EOC_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_ICIPRx_EOC_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_7_IMR_MSKNECH (RW) */
#define RBA_REG_SARADC_7_IMR_MSKNECH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_IMR_MSKNECH_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_IMR_MSKNEOC (RW) */
#define RBA_REG_SARADC_7_IMR_MSKNEOC_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_7_IMR_MSKNEOC_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_IMR_MSKJECH (RW) */
#define RBA_REG_SARADC_7_IMR_MSKJECH_POS                                   RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_7_IMR_MSKJECH_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_IMR_MSKJEOC (RW) */
#define RBA_REG_SARADC_7_IMR_MSKJEOC_POS                                   RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_7_IMR_MSKJEOC_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_IMR_MSKEOCTU (RW) */
#define RBA_REG_SARADC_7_IMR_MSKEOCTU_POS                                  RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_7_IMR_MSKEOCTU_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_ICIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_7_ICIMRx_IM_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_ICIMRx_IM_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_7_WTISR_WDG0L (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG0L_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_WTISR_WDG0L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG0H (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG0H_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_7_WTISR_WDG0H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG1L (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG1L_POS                                   RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_7_WTISR_WDG1L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG1H (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG1H_POS                                   RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_7_WTISR_WDG1H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG2L (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG2L_POS                                   RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_7_WTISR_WDG2L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG2H (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG2H_POS                                   RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_7_WTISR_WDG2H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG3L (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG3L_POS                                   RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_7_WTISR_WDG3L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG3H (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG3H_POS                                   RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_7_WTISR_WDG3H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG4L (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG4L_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_7_WTISR_WDG4L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG4H (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG4H_POS                                   RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_7_WTISR_WDG4H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG5L (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG5L_POS                                   RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_7_WTISR_WDG5L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG5H (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG5H_POS                                   RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_7_WTISR_WDG5H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG6L (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG6L_POS                                   RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_7_WTISR_WDG6L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG6H (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG6H_POS                                   RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_7_WTISR_WDG6H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG7L (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG7L_POS                                   RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_7_WTISR_WDG7L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG7H (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG7H_POS                                   RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_7_WTISR_WDG7H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG8L (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG8L_POS                                   RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_7_WTISR_WDG8L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG8H (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG8H_POS                                   RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_7_WTISR_WDG8H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG9L (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG9L_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_7_WTISR_WDG9L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG9H (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG9H_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_7_WTISR_WDG9H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG10L (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG10L_POS                                  RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_7_WTISR_WDG10L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG10H (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG10H_POS                                  RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_7_WTISR_WDG10H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG11L (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG11L_POS                                  RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_7_WTISR_WDG11L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG11H (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG11H_POS                                  RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_7_WTISR_WDG11H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG12L (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG12L_POS                                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_7_WTISR_WDG12L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG12H (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG12H_POS                                  RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_7_WTISR_WDG12H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG13L (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG13L_POS                                  RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_7_WTISR_WDG13L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG13H (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG13H_POS                                  RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_7_WTISR_WDG13H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG14L (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG14L_POS                                  RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_7_WTISR_WDG14L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG14H (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG14H_POS                                  RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_7_WTISR_WDG14H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG15L (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG15L_POS                                  RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_7_WTISR_WDG15L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTISR_WDG15H (W1C) */
#define RBA_REG_SARADC_7_WTISR_WDG15H_POS                                  RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_7_WTISR_WDG15H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG0L (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG0L_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG0L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG0H (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG0H_POS                                RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG0H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG1L (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG1L_POS                                RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG1L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG1H (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG1H_POS                                RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG1H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG2L (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG2L_POS                                RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG2L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG2H (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG2H_POS                                RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG2H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG3L (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG3L_POS                                RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG3L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG3H (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG3H_POS                                RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG3H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG4L (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG4L_POS                                RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG4L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG4H (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG4H_POS                                RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG4H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG5L (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG5L_POS                                RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG5L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG5H (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG5H_POS                                RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG5H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG6L (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG6L_POS                                RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG6L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG6H (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG6H_POS                                RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG6H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG7L (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG7L_POS                                RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG7L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG7H (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG7H_POS                                RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG7H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG8L (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG8L_POS                                RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG8L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG8H (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG8H_POS                                RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG8H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG9L (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG9L_POS                                RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG9L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG9H (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG9H_POS                                RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG9H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG10L (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG10L_POS                               RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG10L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG10H (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG10H_POS                               RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG10H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG11L (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG11L_POS                               RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG11L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG11H (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG11H_POS                               RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG11H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG12L (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG12L_POS                               RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG12L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG12H (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG12H_POS                               RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG12H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG13L (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG13L_POS                               RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG13L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG13H (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG13H_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG13H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG14L (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG14L_POS                               RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG14L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG14H (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG14H_POS                               RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG14H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG15L (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG15L_POS                               RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG15L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTIMR_MSKWDG15H (RW) */
#define RBA_REG_SARADC_7_WTIMR_MSKWDG15H_POS                               RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_7_WTIMR_MSKWDG15H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_DMAE_DMAEN (RW) */
#define RBA_REG_SARADC_7_DMAE_DMAEN_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_DMAE_DMAEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_DMAE_DCLR (RW) */
#define RBA_REG_SARADC_7_DMAE_DCLR_POS                                     RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_7_DMAE_DCLR_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_ICDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_7_ICDSRx_DS_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_ICDSRx_DS_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_7_WTHRHLRAx_THRL (RW) */
#define RBA_REG_SARADC_7_WTHRHLRAx_THRL_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_WTHRHLRAx_THRL_LEN                                RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_7_WTHRHLRAx_THRH (RW) */
#define RBA_REG_SARADC_7_WTHRHLRAx_THRH_POS                                RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_7_WTHRHLRAx_THRH_LEN                                RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_7_CTRx_INPSAMP (RW) */
#define RBA_REG_SARADC_7_CTRx_INPSAMP_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_CTRx_INPSAMP_LEN                                  RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_7_CTRx_PRECHG (RW) */
#define RBA_REG_SARADC_7_CTRx_PRECHG_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_7_CTRx_PRECHG_LEN                                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_ICNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_7_ICNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_ICNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_7_ICJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_7_ICJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_ICJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_7_PDEDR_PDED (RW) */
#define RBA_REG_SARADC_7_PDEDR_PDED_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_PDEDR_PDED_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_7_ICDRx_CDATA (RW) */
#define RBA_REG_SARADC_7_ICDRx_CDATA_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_ICDRx_CDATA_LEN                                   RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_7_ICDRx_RESULT (RW) */
#define RBA_REG_SARADC_7_ICDRx_RESULT_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_7_ICDRx_RESULT_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_7_ICDRx_OVERW (RW) */
#define RBA_REG_SARADC_7_ICDRx_OVERW_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_7_ICDRx_OVERW_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_ICDRx_VALID (RW) */
#define RBA_REG_SARADC_7_ICDRx_VALID_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_7_ICDRx_VALID_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_ICDRx_CTSEL (RW) */
#define RBA_REG_SARADC_7_ICDRx_CTSEL_POS                                   RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_7_ICDRx_CTSEL_LEN                                   RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_7_ICDRx_PCE (RW) */
#define RBA_REG_SARADC_7_ICDRx_PCE_POS                                     RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_7_ICDRx_PCE_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_ICDRx_REFSEL (RW) */
#define RBA_REG_SARADC_7_ICDRx_REFSEL_POS                                  RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_7_ICDRx_REFSEL_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_WTHRHLRB4_15x_THRL (RW) */
#define RBA_REG_SARADC_7_WTHRHLRB4_15x_THRL_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_WTHRHLRB4_15x_THRL_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_7_WTHRHLRB4_15x_THRH (RW) */
#define RBA_REG_SARADC_7_WTHRHLRB4_15x_THRH_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_7_WTHRHLRB4_15x_THRH_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_7_ICWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_7_ICWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_ICWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_ICWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_7_ICWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_7_ICWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_ICWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_7_ICWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_7_ICWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_ICWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_7_ICWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_7_ICWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_ICWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_7_ICWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_7_ICWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_ICWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_7_ICWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_7_ICWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_ICWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_7_ICWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_7_ICWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_ICWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_7_ICWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_7_ICWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_ICWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_7_ICWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_ICWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_7_ICAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_7_ICAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_ICAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_7_TCIPR_EOC_CH (RO) */
#define RBA_REG_SARADC_7_TCIPR_EOC_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_TCIPR_EOC_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_7_TCIMR_IM_CH (RW) */
#define RBA_REG_SARADC_7_TCIMR_IM_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_TCIMR_IM_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_7_TCDSR_DS_CH (RW) */
#define RBA_REG_SARADC_7_TCDSR_DS_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_TCDSR_DS_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_7_TCNCMR_NCE_CH (RW) */
#define RBA_REG_SARADC_7_TCNCMR_NCE_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_TCNCMR_NCE_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_7_TCJCMR_JCE_CH (RW) */
#define RBA_REG_SARADC_7_TCJCMR_JCE_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_TCJCMR_JCE_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_7_TCWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_7_TCWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_TCWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_TCWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_7_TCWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_7_TCWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_TCWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_7_TCWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_7_TCWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_TCWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_7_TCWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_7_TCWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_TCWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_7_TCWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_7_TCWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_TCWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_7_TCWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_7_TCWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_TCWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_7_TCWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_7_TCWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_TCWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_7_TCWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_7_TCWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_TCWENR_WEN_CH (RW) */
#define RBA_REG_SARADC_7_TCWENR_WEN_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_TCWENR_WEN_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_7_TCAWORR_AWOR_CH (RO) */
#define RBA_REG_SARADC_7_TCAWORR_AWOR_CH_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_TCAWORR_AWOR_CH_LEN                               RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_7_TCCAPRx_ICSEL_TCH0 (RW) */
#define RBA_REG_SARADC_7_TCCAPRx_ICSEL_TCH0_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_TCCAPRx_ICSEL_TCH0_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_7_TCCAPRx_ESIC_TCH0 (RW) */
#define RBA_REG_SARADC_7_TCCAPRx_ESIC_TCH0_POS                             RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_7_TCCAPRx_ESIC_TCH0_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_TCCAPRx_ICSEL_TCH1 (RW) */
#define RBA_REG_SARADC_7_TCCAPRx_ICSEL_TCH1_POS                            RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_7_TCCAPRx_ICSEL_TCH1_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_7_TCCAPRx_ESIC_TCH1 (RW) */
#define RBA_REG_SARADC_7_TCCAPRx_ESIC_TCH1_POS                             RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_7_TCCAPRx_ESIC_TCH1_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_TCCAPRx_ICSEL_TCH2 (RW) */
#define RBA_REG_SARADC_7_TCCAPRx_ICSEL_TCH2_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_7_TCCAPRx_ICSEL_TCH2_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_7_TCCAPRx_ESIC_TCH2 (RW) */
#define RBA_REG_SARADC_7_TCCAPRx_ESIC_TCH2_POS                             RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_7_TCCAPRx_ESIC_TCH2_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_TCCAPRx_ICSEL_TCH3 (RW) */
#define RBA_REG_SARADC_7_TCCAPRx_ICSEL_TCH3_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_7_TCCAPRx_ICSEL_TCH3_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_7_TCCAPRx_ESIC_TCH3 (RW) */
#define RBA_REG_SARADC_7_TCCAPRx_ESIC_TCH3_POS                             RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_7_TCCAPRx_ESIC_TCH3_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_TCDR96_127x_CDATA (RW) */
#define RBA_REG_SARADC_7_TCDR96_127x_CDATA_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_TCDR96_127x_CDATA_LEN                             RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_7_TCDR96_127x_RESULT (RW) */
#define RBA_REG_SARADC_7_TCDR96_127x_RESULT_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_7_TCDR96_127x_RESULT_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_7_TCDR96_127x_OVERW (RW) */
#define RBA_REG_SARADC_7_TCDR96_127x_OVERW_POS                             RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_7_TCDR96_127x_OVERW_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_TCDR96_127x_VALID (RW) */
#define RBA_REG_SARADC_7_TCDR96_127x_VALID_POS                             RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_7_TCDR96_127x_VALID_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_TCDR96_127x_CTSEL (RW) */
#define RBA_REG_SARADC_7_TCDR96_127x_CTSEL_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_7_TCDR96_127x_CTSEL_LEN                             RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_7_TCDR96_127x_PCE (RW) */
#define RBA_REG_SARADC_7_TCDR96_127x_PCE_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_7_TCDR96_127x_PCE_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_TCDR96_127x_REFSEL (RW) */
#define RBA_REG_SARADC_7_TCDR96_127x_REFSEL_POS                            RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_7_TCDR96_127x_REFSEL_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_ECDSD_DSD (RW) */
#define RBA_REG_SARADC_7_ECDSD_DSD_POS                                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_ECDSD_DSD_LEN                                     RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_7_ECIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_7_ECIPRx_EOC_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_ECIPRx_EOC_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_7_ECIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_7_ECIMRx_IM_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_ECIMRx_IM_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_7_ECDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_7_ECDSRx_DS_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_ECDSRx_DS_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_7_ECNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_7_ECNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_ECNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_7_ECJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_7_ECJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_ECJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_7_ECWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_7_ECWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_ECWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_ECWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_7_ECWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_7_ECWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_ECWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_7_ECWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_7_ECWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_ECWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_7_ECWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_7_ECWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_ECWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_7_ECWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_7_ECWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_ECWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_7_ECWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_7_ECWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_ECWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_7_ECWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_7_ECWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_ECWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_7_ECWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_7_ECWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_7_ECWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_7_ECWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_ECWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_7_ECAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_7_ECAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_ECAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_7_ECMICRx_ICSEL_ECH128_135 (RW) */
#define RBA_REG_SARADC_7_ECMICRx_ICSEL_ECH128_135_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_ECMICRx_ICSEL_ECH128_135_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_7_ECMICRx_ICSEL_ECH136_143 (RW) */
#define RBA_REG_SARADC_7_ECMICRx_ICSEL_ECH136_143_POS                      RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_7_ECMICRx_ICSEL_ECH136_143_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_7_ECMICRx_ICSEL_ECH144_151 (RW) */
#define RBA_REG_SARADC_7_ECMICRx_ICSEL_ECH144_151_POS                      RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_7_ECMICRx_ICSEL_ECH144_151_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_7_ECMICRx_ICSEL_ECH152_159 (RW) */
#define RBA_REG_SARADC_7_ECMICRx_ICSEL_ECH152_159_POS                      RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_7_ECMICRx_ICSEL_ECH152_159_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_7_ECDR128_255x_CDATA (RW) */
#define RBA_REG_SARADC_7_ECDR128_255x_CDATA_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_7_ECDR128_255x_CDATA_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_7_ECDR128_255x_RESULT (RW) */
#define RBA_REG_SARADC_7_ECDR128_255x_RESULT_POS                           RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_7_ECDR128_255x_RESULT_LEN                           RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_7_ECDR128_255x_OVERW (RW) */
#define RBA_REG_SARADC_7_ECDR128_255x_OVERW_POS                            RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_7_ECDR128_255x_OVERW_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_ECDR128_255x_VALID (RW) */
#define RBA_REG_SARADC_7_ECDR128_255x_VALID_POS                            RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_7_ECDR128_255x_VALID_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_ECDR128_255x_CTSEL (RW) */
#define RBA_REG_SARADC_7_ECDR128_255x_CTSEL_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_7_ECDR128_255x_CTSEL_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_7_ECDR128_255x_PCE (RW) */
#define RBA_REG_SARADC_7_ECDR128_255x_PCE_POS                              RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_7_ECDR128_255x_PCE_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_7_ECDR128_255x_REFSEL (RW) */
#define RBA_REG_SARADC_7_ECDR128_255x_REFSEL_POS                           RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_7_ECDR128_255x_REFSEL_LEN                           RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_MCR_PWDN (RW) */
#define RBA_REG_SARADC_8_MCR_PWDN_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_MCR_PWDN_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_MCR_EDCSELF (RW) */
#define RBA_REG_SARADC_8_MCR_EDCSELF_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_8_MCR_EDCSELF_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_MCR_FRZ (RW) */
#define RBA_REG_SARADC_8_MCR_FRZ_POS                                       RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_8_MCR_FRZ_LEN                                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_MCR_ABORT (RW) */
#define RBA_REG_SARADC_8_MCR_ABORT_POS                                     RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_8_MCR_ABORT_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_MCR_ABORTCHAIN (RW) */
#define RBA_REG_SARADC_8_MCR_ABORTCHAIN_POS                                RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_8_MCR_ABORTCHAIN_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_MCR_JTRGSEL (RW) */
#define RBA_REG_SARADC_8_MCR_JTRGSEL_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_8_MCR_JTRGSEL_LEN                                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_MCR_WTRIGOUT (RW) */
#define RBA_REG_SARADC_8_MCR_WTRIGOUT_POS                                  RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_8_MCR_WTRIGOUT_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_MCR_CTU_MODE (RW) */
#define RBA_REG_SARADC_8_MCR_CTU_MODE_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_8_MCR_CTU_MODE_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_MCR_CTUEN (RW) */
#define RBA_REG_SARADC_8_MCR_CTUEN_POS                                     RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_8_MCR_CTUEN_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_MCR_JTRGSEQ (RW) */
#define RBA_REG_SARADC_8_MCR_JTRGSEQ_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_8_MCR_JTRGSEQ_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_MCR_JEDGESEL (RW) */
#define RBA_REG_SARADC_8_MCR_JEDGESEL_POS                                  RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_8_MCR_JEDGESEL_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_8_MCR_JTRGEN (RW) */
#define RBA_REG_SARADC_8_MCR_JTRGEN_POS                                    RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_8_MCR_JTRGEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_MCR_JSTART (RW) */
#define RBA_REG_SARADC_8_MCR_JSTART_POS                                    RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_8_MCR_JSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_MCR_NEDGESEL (RW) */
#define RBA_REG_SARADC_8_MCR_NEDGESEL_POS                                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_8_MCR_NEDGESEL_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_8_MCR_NTRGEN (RW) */
#define RBA_REG_SARADC_8_MCR_NTRGEN_POS                                    RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_8_MCR_NTRGEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_MCR_NSTART (RW) */
#define RBA_REG_SARADC_8_MCR_NSTART_POS                                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_8_MCR_NSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_MCR_XSTRTEN (RW) */
#define RBA_REG_SARADC_8_MCR_XSTRTEN_POS                                   RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_8_MCR_XSTRTEN_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_MCR_MODE (RW) */
#define RBA_REG_SARADC_8_MCR_MODE_POS                                      RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_8_MCR_MODE_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_MCR_WLSIDE (RW) */
#define RBA_REG_SARADC_8_MCR_WLSIDE_POS                                    RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_8_MCR_WLSIDE_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_MCR_OWREN (RW) */
#define RBA_REG_SARADC_8_MCR_OWREN_POS                                     RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_8_MCR_OWREN_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_MSR_ADCSTATUS (RO) */
#define RBA_REG_SARADC_8_MSR_ADCSTATUS_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_MSR_ADCSTATUS_LEN                                 RBA_REG_SARADC_UL(3)

/* RBA_REG_SARADC_8_MSR_CHADDR (RO) */
#define RBA_REG_SARADC_8_MSR_CHADDR_POS                                    RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_8_MSR_CHADDR_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_8_MSR_CTUSTART (RO) */
#define RBA_REG_SARADC_8_MSR_CTUSTART_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_8_MSR_CTUSTART_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_MSR_JABORTCHAIN (RO) */
#define RBA_REG_SARADC_8_MSR_JABORTCHAIN_POS                               RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_8_MSR_JABORTCHAIN_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_MSR_JSTART (RO) */
#define RBA_REG_SARADC_8_MSR_JSTART_POS                                    RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_8_MSR_JSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_MSR_NSTART (RO) */
#define RBA_REG_SARADC_8_MSR_NSTART_POS                                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_8_MSR_NSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_ISR_NECH (W1C) */
#define RBA_REG_SARADC_8_ISR_NECH_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_ISR_NECH_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_ISR_NEOC (W1C) */
#define RBA_REG_SARADC_8_ISR_NEOC_POS                                      RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_8_ISR_NEOC_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_ISR_JECH (W1C) */
#define RBA_REG_SARADC_8_ISR_JECH_POS                                      RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_8_ISR_JECH_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_ISR_JEOC (W1C) */
#define RBA_REG_SARADC_8_ISR_JEOC_POS                                      RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_8_ISR_JEOC_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_ISR_EOCTU (W1C) */
#define RBA_REG_SARADC_8_ISR_EOCTU_POS                                     RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_8_ISR_EOCTU_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_ICIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_8_ICIPRx_EOC_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_ICIPRx_EOC_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_8_IMR_MSKNECH (RW) */
#define RBA_REG_SARADC_8_IMR_MSKNECH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_IMR_MSKNECH_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_IMR_MSKNEOC (RW) */
#define RBA_REG_SARADC_8_IMR_MSKNEOC_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_8_IMR_MSKNEOC_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_IMR_MSKJECH (RW) */
#define RBA_REG_SARADC_8_IMR_MSKJECH_POS                                   RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_8_IMR_MSKJECH_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_IMR_MSKJEOC (RW) */
#define RBA_REG_SARADC_8_IMR_MSKJEOC_POS                                   RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_8_IMR_MSKJEOC_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_IMR_MSKEOCTU (RW) */
#define RBA_REG_SARADC_8_IMR_MSKEOCTU_POS                                  RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_8_IMR_MSKEOCTU_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_ICIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_8_ICIMRx_IM_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_ICIMRx_IM_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_8_WTISR_WDG0L (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG0L_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_WTISR_WDG0L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG0H (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG0H_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_8_WTISR_WDG0H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG1L (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG1L_POS                                   RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_8_WTISR_WDG1L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG1H (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG1H_POS                                   RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_8_WTISR_WDG1H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG2L (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG2L_POS                                   RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_8_WTISR_WDG2L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG2H (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG2H_POS                                   RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_8_WTISR_WDG2H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG3L (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG3L_POS                                   RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_8_WTISR_WDG3L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG3H (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG3H_POS                                   RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_8_WTISR_WDG3H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG4L (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG4L_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_8_WTISR_WDG4L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG4H (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG4H_POS                                   RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_8_WTISR_WDG4H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG5L (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG5L_POS                                   RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_8_WTISR_WDG5L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG5H (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG5H_POS                                   RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_8_WTISR_WDG5H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG6L (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG6L_POS                                   RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_8_WTISR_WDG6L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG6H (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG6H_POS                                   RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_8_WTISR_WDG6H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG7L (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG7L_POS                                   RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_8_WTISR_WDG7L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG7H (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG7H_POS                                   RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_8_WTISR_WDG7H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG8L (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG8L_POS                                   RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_8_WTISR_WDG8L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG8H (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG8H_POS                                   RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_8_WTISR_WDG8H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG9L (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG9L_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_8_WTISR_WDG9L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG9H (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG9H_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_8_WTISR_WDG9H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG10L (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG10L_POS                                  RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_8_WTISR_WDG10L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG10H (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG10H_POS                                  RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_8_WTISR_WDG10H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG11L (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG11L_POS                                  RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_8_WTISR_WDG11L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG11H (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG11H_POS                                  RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_8_WTISR_WDG11H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG12L (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG12L_POS                                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_8_WTISR_WDG12L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG12H (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG12H_POS                                  RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_8_WTISR_WDG12H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG13L (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG13L_POS                                  RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_8_WTISR_WDG13L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG13H (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG13H_POS                                  RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_8_WTISR_WDG13H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG14L (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG14L_POS                                  RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_8_WTISR_WDG14L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG14H (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG14H_POS                                  RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_8_WTISR_WDG14H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG15L (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG15L_POS                                  RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_8_WTISR_WDG15L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTISR_WDG15H (W1C) */
#define RBA_REG_SARADC_8_WTISR_WDG15H_POS                                  RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_8_WTISR_WDG15H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG0L (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG0L_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG0L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG0H (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG0H_POS                                RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG0H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG1L (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG1L_POS                                RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG1L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG1H (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG1H_POS                                RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG1H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG2L (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG2L_POS                                RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG2L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG2H (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG2H_POS                                RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG2H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG3L (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG3L_POS                                RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG3L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG3H (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG3H_POS                                RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG3H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG4L (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG4L_POS                                RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG4L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG4H (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG4H_POS                                RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG4H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG5L (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG5L_POS                                RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG5L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG5H (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG5H_POS                                RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG5H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG6L (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG6L_POS                                RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG6L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG6H (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG6H_POS                                RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG6H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG7L (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG7L_POS                                RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG7L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG7H (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG7H_POS                                RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG7H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG8L (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG8L_POS                                RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG8L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG8H (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG8H_POS                                RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG8H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG9L (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG9L_POS                                RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG9L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG9H (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG9H_POS                                RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG9H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG10L (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG10L_POS                               RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG10L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG10H (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG10H_POS                               RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG10H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG11L (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG11L_POS                               RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG11L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG11H (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG11H_POS                               RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG11H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG12L (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG12L_POS                               RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG12L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG12H (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG12H_POS                               RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG12H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG13L (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG13L_POS                               RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG13L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG13H (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG13H_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG13H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG14L (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG14L_POS                               RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG14L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG14H (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG14H_POS                               RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG14H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG15L (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG15L_POS                               RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG15L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTIMR_MSKWDG15H (RW) */
#define RBA_REG_SARADC_8_WTIMR_MSKWDG15H_POS                               RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_8_WTIMR_MSKWDG15H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_DMAE_DMAEN (RW) */
#define RBA_REG_SARADC_8_DMAE_DMAEN_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_DMAE_DMAEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_DMAE_DCLR (RW) */
#define RBA_REG_SARADC_8_DMAE_DCLR_POS                                     RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_8_DMAE_DCLR_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_ICDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_8_ICDSRx_DS_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_ICDSRx_DS_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_8_WTHRHLRAx_THRL (RW) */
#define RBA_REG_SARADC_8_WTHRHLRAx_THRL_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_WTHRHLRAx_THRL_LEN                                RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_8_WTHRHLRAx_THRH (RW) */
#define RBA_REG_SARADC_8_WTHRHLRAx_THRH_POS                                RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_8_WTHRHLRAx_THRH_LEN                                RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_8_CTRx_INPSAMP (RW) */
#define RBA_REG_SARADC_8_CTRx_INPSAMP_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_CTRx_INPSAMP_LEN                                  RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_8_CTRx_PRECHG (RW) */
#define RBA_REG_SARADC_8_CTRx_PRECHG_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_8_CTRx_PRECHG_LEN                                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_ICNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_8_ICNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_ICNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_8_ICJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_8_ICJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_ICJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_8_PDEDR_PDED (RW) */
#define RBA_REG_SARADC_8_PDEDR_PDED_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_PDEDR_PDED_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_8_ICDRx_CDATA (RW) */
#define RBA_REG_SARADC_8_ICDRx_CDATA_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_ICDRx_CDATA_LEN                                   RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_8_ICDRx_RESULT (RW) */
#define RBA_REG_SARADC_8_ICDRx_RESULT_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_8_ICDRx_RESULT_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_8_ICDRx_OVERW (RW) */
#define RBA_REG_SARADC_8_ICDRx_OVERW_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_8_ICDRx_OVERW_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_ICDRx_VALID (RW) */
#define RBA_REG_SARADC_8_ICDRx_VALID_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_8_ICDRx_VALID_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_ICDRx_CTSEL (RW) */
#define RBA_REG_SARADC_8_ICDRx_CTSEL_POS                                   RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_8_ICDRx_CTSEL_LEN                                   RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_8_ICDRx_PCE (RW) */
#define RBA_REG_SARADC_8_ICDRx_PCE_POS                                     RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_8_ICDRx_PCE_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_ICDRx_REFSEL (RW) */
#define RBA_REG_SARADC_8_ICDRx_REFSEL_POS                                  RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_8_ICDRx_REFSEL_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_WTHRHLRB4_15x_THRL (RW) */
#define RBA_REG_SARADC_8_WTHRHLRB4_15x_THRL_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_WTHRHLRB4_15x_THRL_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_8_WTHRHLRB4_15x_THRH (RW) */
#define RBA_REG_SARADC_8_WTHRHLRB4_15x_THRH_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_8_WTHRHLRB4_15x_THRH_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_8_ICWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_8_ICWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_ICWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_ICWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_8_ICWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_8_ICWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_ICWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_8_ICWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_8_ICWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_ICWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_8_ICWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_8_ICWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_ICWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_8_ICWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_8_ICWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_ICWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_8_ICWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_8_ICWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_ICWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_8_ICWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_8_ICWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_ICWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_8_ICWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_8_ICWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_ICWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_8_ICWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_ICWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_8_ICAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_8_ICAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_ICAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_8_TCIPR_EOC_CH (RO) */
#define RBA_REG_SARADC_8_TCIPR_EOC_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_TCIPR_EOC_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_8_TCIMR_IM_CH (RW) */
#define RBA_REG_SARADC_8_TCIMR_IM_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_TCIMR_IM_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_8_TCDSR_DS_CH (RW) */
#define RBA_REG_SARADC_8_TCDSR_DS_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_TCDSR_DS_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_8_TCNCMR_NCE_CH (RW) */
#define RBA_REG_SARADC_8_TCNCMR_NCE_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_TCNCMR_NCE_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_8_TCJCMR_JCE_CH (RW) */
#define RBA_REG_SARADC_8_TCJCMR_JCE_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_TCJCMR_JCE_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_8_TCWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_8_TCWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_TCWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_TCWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_8_TCWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_8_TCWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_TCWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_8_TCWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_8_TCWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_TCWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_8_TCWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_8_TCWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_TCWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_8_TCWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_8_TCWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_TCWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_8_TCWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_8_TCWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_TCWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_8_TCWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_8_TCWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_TCWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_8_TCWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_8_TCWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_TCWENR_WEN_CH (RW) */
#define RBA_REG_SARADC_8_TCWENR_WEN_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_TCWENR_WEN_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_8_TCAWORR_AWOR_CH (RO) */
#define RBA_REG_SARADC_8_TCAWORR_AWOR_CH_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_TCAWORR_AWOR_CH_LEN                               RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_8_TCCAPRx_ICSEL_TCH0 (RW) */
#define RBA_REG_SARADC_8_TCCAPRx_ICSEL_TCH0_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_TCCAPRx_ICSEL_TCH0_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_8_TCCAPRx_ESIC_TCH0 (RW) */
#define RBA_REG_SARADC_8_TCCAPRx_ESIC_TCH0_POS                             RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_8_TCCAPRx_ESIC_TCH0_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_TCCAPRx_ICSEL_TCH1 (RW) */
#define RBA_REG_SARADC_8_TCCAPRx_ICSEL_TCH1_POS                            RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_8_TCCAPRx_ICSEL_TCH1_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_8_TCCAPRx_ESIC_TCH1 (RW) */
#define RBA_REG_SARADC_8_TCCAPRx_ESIC_TCH1_POS                             RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_8_TCCAPRx_ESIC_TCH1_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_TCCAPRx_ICSEL_TCH2 (RW) */
#define RBA_REG_SARADC_8_TCCAPRx_ICSEL_TCH2_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_8_TCCAPRx_ICSEL_TCH2_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_8_TCCAPRx_ESIC_TCH2 (RW) */
#define RBA_REG_SARADC_8_TCCAPRx_ESIC_TCH2_POS                             RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_8_TCCAPRx_ESIC_TCH2_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_TCCAPRx_ICSEL_TCH3 (RW) */
#define RBA_REG_SARADC_8_TCCAPRx_ICSEL_TCH3_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_8_TCCAPRx_ICSEL_TCH3_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_8_TCCAPRx_ESIC_TCH3 (RW) */
#define RBA_REG_SARADC_8_TCCAPRx_ESIC_TCH3_POS                             RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_8_TCCAPRx_ESIC_TCH3_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_TCDR96_127x_CDATA (RW) */
#define RBA_REG_SARADC_8_TCDR96_127x_CDATA_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_TCDR96_127x_CDATA_LEN                             RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_8_TCDR96_127x_RESULT (RW) */
#define RBA_REG_SARADC_8_TCDR96_127x_RESULT_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_8_TCDR96_127x_RESULT_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_8_TCDR96_127x_OVERW (RW) */
#define RBA_REG_SARADC_8_TCDR96_127x_OVERW_POS                             RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_8_TCDR96_127x_OVERW_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_TCDR96_127x_VALID (RW) */
#define RBA_REG_SARADC_8_TCDR96_127x_VALID_POS                             RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_8_TCDR96_127x_VALID_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_TCDR96_127x_CTSEL (RW) */
#define RBA_REG_SARADC_8_TCDR96_127x_CTSEL_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_8_TCDR96_127x_CTSEL_LEN                             RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_8_TCDR96_127x_PCE (RW) */
#define RBA_REG_SARADC_8_TCDR96_127x_PCE_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_8_TCDR96_127x_PCE_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_TCDR96_127x_REFSEL (RW) */
#define RBA_REG_SARADC_8_TCDR96_127x_REFSEL_POS                            RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_8_TCDR96_127x_REFSEL_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_ECDSD_DSD (RW) */
#define RBA_REG_SARADC_8_ECDSD_DSD_POS                                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_ECDSD_DSD_LEN                                     RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_8_ECIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_8_ECIPRx_EOC_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_ECIPRx_EOC_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_8_ECIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_8_ECIMRx_IM_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_ECIMRx_IM_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_8_ECDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_8_ECDSRx_DS_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_ECDSRx_DS_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_8_ECNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_8_ECNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_ECNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_8_ECJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_8_ECJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_ECJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_8_ECWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_8_ECWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_ECWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_ECWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_8_ECWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_8_ECWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_ECWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_8_ECWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_8_ECWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_ECWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_8_ECWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_8_ECWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_ECWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_8_ECWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_8_ECWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_ECWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_8_ECWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_8_ECWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_ECWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_8_ECWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_8_ECWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_ECWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_8_ECWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_8_ECWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_8_ECWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_8_ECWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_ECWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_8_ECAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_8_ECAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_ECAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_8_ECMICRx_ICSEL_ECH128_135 (RW) */
#define RBA_REG_SARADC_8_ECMICRx_ICSEL_ECH128_135_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_ECMICRx_ICSEL_ECH128_135_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_8_ECMICRx_ICSEL_ECH136_143 (RW) */
#define RBA_REG_SARADC_8_ECMICRx_ICSEL_ECH136_143_POS                      RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_8_ECMICRx_ICSEL_ECH136_143_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_8_ECMICRx_ICSEL_ECH144_151 (RW) */
#define RBA_REG_SARADC_8_ECMICRx_ICSEL_ECH144_151_POS                      RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_8_ECMICRx_ICSEL_ECH144_151_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_8_ECMICRx_ICSEL_ECH152_159 (RW) */
#define RBA_REG_SARADC_8_ECMICRx_ICSEL_ECH152_159_POS                      RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_8_ECMICRx_ICSEL_ECH152_159_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_8_ECDR128_255x_CDATA (RW) */
#define RBA_REG_SARADC_8_ECDR128_255x_CDATA_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_8_ECDR128_255x_CDATA_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_8_ECDR128_255x_RESULT (RW) */
#define RBA_REG_SARADC_8_ECDR128_255x_RESULT_POS                           RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_8_ECDR128_255x_RESULT_LEN                           RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_8_ECDR128_255x_OVERW (RW) */
#define RBA_REG_SARADC_8_ECDR128_255x_OVERW_POS                            RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_8_ECDR128_255x_OVERW_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_ECDR128_255x_VALID (RW) */
#define RBA_REG_SARADC_8_ECDR128_255x_VALID_POS                            RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_8_ECDR128_255x_VALID_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_ECDR128_255x_CTSEL (RW) */
#define RBA_REG_SARADC_8_ECDR128_255x_CTSEL_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_8_ECDR128_255x_CTSEL_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_8_ECDR128_255x_PCE (RW) */
#define RBA_REG_SARADC_8_ECDR128_255x_PCE_POS                              RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_8_ECDR128_255x_PCE_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_8_ECDR128_255x_REFSEL (RW) */
#define RBA_REG_SARADC_8_ECDR128_255x_REFSEL_POS                           RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_8_ECDR128_255x_REFSEL_LEN                           RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_MCR_PWDN (RW) */
#define RBA_REG_SARADC_9_MCR_PWDN_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_MCR_PWDN_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_MCR_EDCSELF (RW) */
#define RBA_REG_SARADC_9_MCR_EDCSELF_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_9_MCR_EDCSELF_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_MCR_FRZ (RW) */
#define RBA_REG_SARADC_9_MCR_FRZ_POS                                       RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_9_MCR_FRZ_LEN                                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_MCR_ABORT (RW) */
#define RBA_REG_SARADC_9_MCR_ABORT_POS                                     RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_9_MCR_ABORT_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_MCR_ABORTCHAIN (RW) */
#define RBA_REG_SARADC_9_MCR_ABORTCHAIN_POS                                RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_9_MCR_ABORTCHAIN_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_MCR_JTRGSEL (RW) */
#define RBA_REG_SARADC_9_MCR_JTRGSEL_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_9_MCR_JTRGSEL_LEN                                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_MCR_WTRIGOUT (RW) */
#define RBA_REG_SARADC_9_MCR_WTRIGOUT_POS                                  RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_9_MCR_WTRIGOUT_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_MCR_CTU_MODE (RW) */
#define RBA_REG_SARADC_9_MCR_CTU_MODE_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_9_MCR_CTU_MODE_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_MCR_CTUEN (RW) */
#define RBA_REG_SARADC_9_MCR_CTUEN_POS                                     RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_9_MCR_CTUEN_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_MCR_JTRGSEQ (RW) */
#define RBA_REG_SARADC_9_MCR_JTRGSEQ_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_9_MCR_JTRGSEQ_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_MCR_JEDGESEL (RW) */
#define RBA_REG_SARADC_9_MCR_JEDGESEL_POS                                  RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_9_MCR_JEDGESEL_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_9_MCR_JTRGEN (RW) */
#define RBA_REG_SARADC_9_MCR_JTRGEN_POS                                    RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_9_MCR_JTRGEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_MCR_JSTART (RW) */
#define RBA_REG_SARADC_9_MCR_JSTART_POS                                    RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_9_MCR_JSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_MCR_NEDGESEL (RW) */
#define RBA_REG_SARADC_9_MCR_NEDGESEL_POS                                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_9_MCR_NEDGESEL_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_9_MCR_NTRGEN (RW) */
#define RBA_REG_SARADC_9_MCR_NTRGEN_POS                                    RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_9_MCR_NTRGEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_MCR_NSTART (RW) */
#define RBA_REG_SARADC_9_MCR_NSTART_POS                                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_9_MCR_NSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_MCR_XSTRTEN (RW) */
#define RBA_REG_SARADC_9_MCR_XSTRTEN_POS                                   RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_9_MCR_XSTRTEN_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_MCR_MODE (RW) */
#define RBA_REG_SARADC_9_MCR_MODE_POS                                      RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_9_MCR_MODE_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_MCR_WLSIDE (RW) */
#define RBA_REG_SARADC_9_MCR_WLSIDE_POS                                    RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_9_MCR_WLSIDE_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_MCR_OWREN (RW) */
#define RBA_REG_SARADC_9_MCR_OWREN_POS                                     RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_9_MCR_OWREN_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_MSR_ADCSTATUS (RO) */
#define RBA_REG_SARADC_9_MSR_ADCSTATUS_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_MSR_ADCSTATUS_LEN                                 RBA_REG_SARADC_UL(3)

/* RBA_REG_SARADC_9_MSR_CHADDR (RO) */
#define RBA_REG_SARADC_9_MSR_CHADDR_POS                                    RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_9_MSR_CHADDR_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_9_MSR_CTUSTART (RO) */
#define RBA_REG_SARADC_9_MSR_CTUSTART_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_9_MSR_CTUSTART_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_MSR_JABORTCHAIN (RO) */
#define RBA_REG_SARADC_9_MSR_JABORTCHAIN_POS                               RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_9_MSR_JABORTCHAIN_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_MSR_JSTART (RO) */
#define RBA_REG_SARADC_9_MSR_JSTART_POS                                    RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_9_MSR_JSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_MSR_NSTART (RO) */
#define RBA_REG_SARADC_9_MSR_NSTART_POS                                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_9_MSR_NSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_ISR_NECH (W1C) */
#define RBA_REG_SARADC_9_ISR_NECH_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_ISR_NECH_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_ISR_NEOC (W1C) */
#define RBA_REG_SARADC_9_ISR_NEOC_POS                                      RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_9_ISR_NEOC_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_ISR_JECH (W1C) */
#define RBA_REG_SARADC_9_ISR_JECH_POS                                      RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_9_ISR_JECH_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_ISR_JEOC (W1C) */
#define RBA_REG_SARADC_9_ISR_JEOC_POS                                      RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_9_ISR_JEOC_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_ISR_EOCTU (W1C) */
#define RBA_REG_SARADC_9_ISR_EOCTU_POS                                     RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_9_ISR_EOCTU_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_ICIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_9_ICIPRx_EOC_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_ICIPRx_EOC_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_9_IMR_MSKNECH (RW) */
#define RBA_REG_SARADC_9_IMR_MSKNECH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_IMR_MSKNECH_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_IMR_MSKNEOC (RW) */
#define RBA_REG_SARADC_9_IMR_MSKNEOC_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_9_IMR_MSKNEOC_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_IMR_MSKJECH (RW) */
#define RBA_REG_SARADC_9_IMR_MSKJECH_POS                                   RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_9_IMR_MSKJECH_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_IMR_MSKJEOC (RW) */
#define RBA_REG_SARADC_9_IMR_MSKJEOC_POS                                   RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_9_IMR_MSKJEOC_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_IMR_MSKEOCTU (RW) */
#define RBA_REG_SARADC_9_IMR_MSKEOCTU_POS                                  RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_9_IMR_MSKEOCTU_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_ICIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_9_ICIMRx_IM_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_ICIMRx_IM_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_9_WTISR_WDG0L (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG0L_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_WTISR_WDG0L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG0H (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG0H_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_9_WTISR_WDG0H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG1L (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG1L_POS                                   RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_9_WTISR_WDG1L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG1H (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG1H_POS                                   RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_9_WTISR_WDG1H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG2L (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG2L_POS                                   RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_9_WTISR_WDG2L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG2H (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG2H_POS                                   RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_9_WTISR_WDG2H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG3L (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG3L_POS                                   RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_9_WTISR_WDG3L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG3H (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG3H_POS                                   RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_9_WTISR_WDG3H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG4L (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG4L_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_9_WTISR_WDG4L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG4H (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG4H_POS                                   RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_9_WTISR_WDG4H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG5L (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG5L_POS                                   RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_9_WTISR_WDG5L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG5H (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG5H_POS                                   RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_9_WTISR_WDG5H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG6L (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG6L_POS                                   RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_9_WTISR_WDG6L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG6H (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG6H_POS                                   RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_9_WTISR_WDG6H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG7L (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG7L_POS                                   RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_9_WTISR_WDG7L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG7H (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG7H_POS                                   RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_9_WTISR_WDG7H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG8L (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG8L_POS                                   RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_9_WTISR_WDG8L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG8H (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG8H_POS                                   RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_9_WTISR_WDG8H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG9L (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG9L_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_9_WTISR_WDG9L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG9H (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG9H_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_9_WTISR_WDG9H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG10L (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG10L_POS                                  RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_9_WTISR_WDG10L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG10H (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG10H_POS                                  RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_9_WTISR_WDG10H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG11L (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG11L_POS                                  RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_9_WTISR_WDG11L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG11H (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG11H_POS                                  RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_9_WTISR_WDG11H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG12L (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG12L_POS                                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_9_WTISR_WDG12L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG12H (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG12H_POS                                  RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_9_WTISR_WDG12H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG13L (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG13L_POS                                  RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_9_WTISR_WDG13L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG13H (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG13H_POS                                  RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_9_WTISR_WDG13H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG14L (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG14L_POS                                  RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_9_WTISR_WDG14L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG14H (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG14H_POS                                  RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_9_WTISR_WDG14H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG15L (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG15L_POS                                  RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_9_WTISR_WDG15L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTISR_WDG15H (W1C) */
#define RBA_REG_SARADC_9_WTISR_WDG15H_POS                                  RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_9_WTISR_WDG15H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG0L (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG0L_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG0L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG0H (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG0H_POS                                RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG0H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG1L (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG1L_POS                                RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG1L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG1H (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG1H_POS                                RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG1H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG2L (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG2L_POS                                RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG2L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG2H (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG2H_POS                                RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG2H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG3L (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG3L_POS                                RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG3L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG3H (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG3H_POS                                RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG3H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG4L (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG4L_POS                                RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG4L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG4H (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG4H_POS                                RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG4H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG5L (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG5L_POS                                RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG5L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG5H (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG5H_POS                                RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG5H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG6L (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG6L_POS                                RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG6L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG6H (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG6H_POS                                RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG6H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG7L (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG7L_POS                                RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG7L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG7H (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG7H_POS                                RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG7H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG8L (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG8L_POS                                RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG8L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG8H (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG8H_POS                                RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG8H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG9L (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG9L_POS                                RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG9L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG9H (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG9H_POS                                RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG9H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG10L (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG10L_POS                               RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG10L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG10H (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG10H_POS                               RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG10H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG11L (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG11L_POS                               RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG11L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG11H (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG11H_POS                               RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG11H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG12L (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG12L_POS                               RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG12L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG12H (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG12H_POS                               RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG12H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG13L (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG13L_POS                               RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG13L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG13H (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG13H_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG13H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG14L (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG14L_POS                               RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG14L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG14H (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG14H_POS                               RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG14H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG15L (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG15L_POS                               RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG15L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTIMR_MSKWDG15H (RW) */
#define RBA_REG_SARADC_9_WTIMR_MSKWDG15H_POS                               RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_9_WTIMR_MSKWDG15H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_DMAE_DMAEN (RW) */
#define RBA_REG_SARADC_9_DMAE_DMAEN_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_DMAE_DMAEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_DMAE_DCLR (RW) */
#define RBA_REG_SARADC_9_DMAE_DCLR_POS                                     RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_9_DMAE_DCLR_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_ICDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_9_ICDSRx_DS_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_ICDSRx_DS_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_9_WTHRHLRAx_THRL (RW) */
#define RBA_REG_SARADC_9_WTHRHLRAx_THRL_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_WTHRHLRAx_THRL_LEN                                RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_9_WTHRHLRAx_THRH (RW) */
#define RBA_REG_SARADC_9_WTHRHLRAx_THRH_POS                                RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_9_WTHRHLRAx_THRH_LEN                                RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_9_CTRx_INPSAMP (RW) */
#define RBA_REG_SARADC_9_CTRx_INPSAMP_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_CTRx_INPSAMP_LEN                                  RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_9_CTRx_PRECHG (RW) */
#define RBA_REG_SARADC_9_CTRx_PRECHG_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_9_CTRx_PRECHG_LEN                                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_ICNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_9_ICNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_ICNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_9_ICJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_9_ICJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_ICJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_9_PDEDR_PDED (RW) */
#define RBA_REG_SARADC_9_PDEDR_PDED_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_PDEDR_PDED_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_9_ICDRx_CDATA (RW) */
#define RBA_REG_SARADC_9_ICDRx_CDATA_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_ICDRx_CDATA_LEN                                   RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_9_ICDRx_RESULT (RW) */
#define RBA_REG_SARADC_9_ICDRx_RESULT_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_9_ICDRx_RESULT_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_9_ICDRx_OVERW (RW) */
#define RBA_REG_SARADC_9_ICDRx_OVERW_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_9_ICDRx_OVERW_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_ICDRx_VALID (RW) */
#define RBA_REG_SARADC_9_ICDRx_VALID_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_9_ICDRx_VALID_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_ICDRx_CTSEL (RW) */
#define RBA_REG_SARADC_9_ICDRx_CTSEL_POS                                   RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_9_ICDRx_CTSEL_LEN                                   RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_9_ICDRx_PCE (RW) */
#define RBA_REG_SARADC_9_ICDRx_PCE_POS                                     RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_9_ICDRx_PCE_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_ICDRx_REFSEL (RW) */
#define RBA_REG_SARADC_9_ICDRx_REFSEL_POS                                  RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_9_ICDRx_REFSEL_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_WTHRHLRB4_15x_THRL (RW) */
#define RBA_REG_SARADC_9_WTHRHLRB4_15x_THRL_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_WTHRHLRB4_15x_THRL_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_9_WTHRHLRB4_15x_THRH (RW) */
#define RBA_REG_SARADC_9_WTHRHLRB4_15x_THRH_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_9_WTHRHLRB4_15x_THRH_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_9_ICWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_9_ICWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_ICWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_ICWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_9_ICWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_9_ICWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_ICWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_9_ICWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_9_ICWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_ICWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_9_ICWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_9_ICWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_ICWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_9_ICWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_9_ICWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_ICWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_9_ICWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_9_ICWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_ICWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_9_ICWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_9_ICWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_ICWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_9_ICWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_9_ICWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_ICWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_9_ICWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_ICWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_9_ICAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_9_ICAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_ICAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_9_TCIPR_EOC_CH (RO) */
#define RBA_REG_SARADC_9_TCIPR_EOC_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_TCIPR_EOC_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_9_TCIMR_IM_CH (RW) */
#define RBA_REG_SARADC_9_TCIMR_IM_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_TCIMR_IM_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_9_TCDSR_DS_CH (RW) */
#define RBA_REG_SARADC_9_TCDSR_DS_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_TCDSR_DS_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_9_TCNCMR_NCE_CH (RW) */
#define RBA_REG_SARADC_9_TCNCMR_NCE_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_TCNCMR_NCE_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_9_TCJCMR_JCE_CH (RW) */
#define RBA_REG_SARADC_9_TCJCMR_JCE_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_TCJCMR_JCE_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_9_TCWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_9_TCWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_TCWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_TCWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_9_TCWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_9_TCWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_TCWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_9_TCWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_9_TCWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_TCWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_9_TCWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_9_TCWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_TCWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_9_TCWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_9_TCWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_TCWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_9_TCWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_9_TCWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_TCWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_9_TCWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_9_TCWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_TCWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_9_TCWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_9_TCWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_TCWENR_WEN_CH (RW) */
#define RBA_REG_SARADC_9_TCWENR_WEN_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_TCWENR_WEN_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_9_TCAWORR_AWOR_CH (RO) */
#define RBA_REG_SARADC_9_TCAWORR_AWOR_CH_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_TCAWORR_AWOR_CH_LEN                               RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_9_TCCAPRx_ICSEL_TCH0 (RW) */
#define RBA_REG_SARADC_9_TCCAPRx_ICSEL_TCH0_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_TCCAPRx_ICSEL_TCH0_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_9_TCCAPRx_ESIC_TCH0 (RW) */
#define RBA_REG_SARADC_9_TCCAPRx_ESIC_TCH0_POS                             RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_9_TCCAPRx_ESIC_TCH0_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_TCCAPRx_ICSEL_TCH1 (RW) */
#define RBA_REG_SARADC_9_TCCAPRx_ICSEL_TCH1_POS                            RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_9_TCCAPRx_ICSEL_TCH1_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_9_TCCAPRx_ESIC_TCH1 (RW) */
#define RBA_REG_SARADC_9_TCCAPRx_ESIC_TCH1_POS                             RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_9_TCCAPRx_ESIC_TCH1_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_TCCAPRx_ICSEL_TCH2 (RW) */
#define RBA_REG_SARADC_9_TCCAPRx_ICSEL_TCH2_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_9_TCCAPRx_ICSEL_TCH2_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_9_TCCAPRx_ESIC_TCH2 (RW) */
#define RBA_REG_SARADC_9_TCCAPRx_ESIC_TCH2_POS                             RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_9_TCCAPRx_ESIC_TCH2_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_TCCAPRx_ICSEL_TCH3 (RW) */
#define RBA_REG_SARADC_9_TCCAPRx_ICSEL_TCH3_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_9_TCCAPRx_ICSEL_TCH3_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_9_TCCAPRx_ESIC_TCH3 (RW) */
#define RBA_REG_SARADC_9_TCCAPRx_ESIC_TCH3_POS                             RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_9_TCCAPRx_ESIC_TCH3_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_TCDR96_127x_CDATA (RW) */
#define RBA_REG_SARADC_9_TCDR96_127x_CDATA_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_TCDR96_127x_CDATA_LEN                             RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_9_TCDR96_127x_RESULT (RW) */
#define RBA_REG_SARADC_9_TCDR96_127x_RESULT_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_9_TCDR96_127x_RESULT_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_9_TCDR96_127x_OVERW (RW) */
#define RBA_REG_SARADC_9_TCDR96_127x_OVERW_POS                             RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_9_TCDR96_127x_OVERW_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_TCDR96_127x_VALID (RW) */
#define RBA_REG_SARADC_9_TCDR96_127x_VALID_POS                             RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_9_TCDR96_127x_VALID_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_TCDR96_127x_CTSEL (RW) */
#define RBA_REG_SARADC_9_TCDR96_127x_CTSEL_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_9_TCDR96_127x_CTSEL_LEN                             RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_9_TCDR96_127x_PCE (RW) */
#define RBA_REG_SARADC_9_TCDR96_127x_PCE_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_9_TCDR96_127x_PCE_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_TCDR96_127x_REFSEL (RW) */
#define RBA_REG_SARADC_9_TCDR96_127x_REFSEL_POS                            RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_9_TCDR96_127x_REFSEL_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_ECDSD_DSD (RW) */
#define RBA_REG_SARADC_9_ECDSD_DSD_POS                                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_ECDSD_DSD_LEN                                     RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_9_ECIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_9_ECIPRx_EOC_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_ECIPRx_EOC_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_9_ECIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_9_ECIMRx_IM_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_ECIMRx_IM_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_9_ECDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_9_ECDSRx_DS_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_ECDSRx_DS_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_9_ECNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_9_ECNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_ECNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_9_ECJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_9_ECJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_ECJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_9_ECWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_9_ECWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_ECWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_ECWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_9_ECWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_9_ECWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_ECWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_9_ECWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_9_ECWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_ECWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_9_ECWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_9_ECWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_ECWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_9_ECWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_9_ECWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_ECWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_9_ECWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_9_ECWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_ECWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_9_ECWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_9_ECWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_ECWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_9_ECWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_9_ECWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_9_ECWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_9_ECWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_ECWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_9_ECAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_9_ECAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_ECAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_9_ECMICRx_ICSEL_ECH128_135 (RW) */
#define RBA_REG_SARADC_9_ECMICRx_ICSEL_ECH128_135_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_ECMICRx_ICSEL_ECH128_135_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_9_ECMICRx_ICSEL_ECH136_143 (RW) */
#define RBA_REG_SARADC_9_ECMICRx_ICSEL_ECH136_143_POS                      RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_9_ECMICRx_ICSEL_ECH136_143_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_9_ECMICRx_ICSEL_ECH144_151 (RW) */
#define RBA_REG_SARADC_9_ECMICRx_ICSEL_ECH144_151_POS                      RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_9_ECMICRx_ICSEL_ECH144_151_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_9_ECMICRx_ICSEL_ECH152_159 (RW) */
#define RBA_REG_SARADC_9_ECMICRx_ICSEL_ECH152_159_POS                      RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_9_ECMICRx_ICSEL_ECH152_159_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_9_ECDR128_255x_CDATA (RW) */
#define RBA_REG_SARADC_9_ECDR128_255x_CDATA_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_9_ECDR128_255x_CDATA_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_9_ECDR128_255x_RESULT (RW) */
#define RBA_REG_SARADC_9_ECDR128_255x_RESULT_POS                           RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_9_ECDR128_255x_RESULT_LEN                           RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_9_ECDR128_255x_OVERW (RW) */
#define RBA_REG_SARADC_9_ECDR128_255x_OVERW_POS                            RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_9_ECDR128_255x_OVERW_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_ECDR128_255x_VALID (RW) */
#define RBA_REG_SARADC_9_ECDR128_255x_VALID_POS                            RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_9_ECDR128_255x_VALID_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_ECDR128_255x_CTSEL (RW) */
#define RBA_REG_SARADC_9_ECDR128_255x_CTSEL_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_9_ECDR128_255x_CTSEL_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_9_ECDR128_255x_PCE (RW) */
#define RBA_REG_SARADC_9_ECDR128_255x_PCE_POS                              RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_9_ECDR128_255x_PCE_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_9_ECDR128_255x_REFSEL (RW) */
#define RBA_REG_SARADC_9_ECDR128_255x_REFSEL_POS                           RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_9_ECDR128_255x_REFSEL_LEN                           RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_MCR_PWDN (RW) */
#define RBA_REG_SARADC_10_MCR_PWDN_POS                                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_MCR_PWDN_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_MCR_EDCSELF (RW) */
#define RBA_REG_SARADC_10_MCR_EDCSELF_POS                                  RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_10_MCR_EDCSELF_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_MCR_FRZ (RW) */
#define RBA_REG_SARADC_10_MCR_FRZ_POS                                      RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10_MCR_FRZ_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_MCR_ABORT (RW) */
#define RBA_REG_SARADC_10_MCR_ABORT_POS                                    RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_10_MCR_ABORT_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_MCR_ABORTCHAIN (RW) */
#define RBA_REG_SARADC_10_MCR_ABORTCHAIN_POS                               RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_10_MCR_ABORTCHAIN_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_MCR_JTRGSEL (RW) */
#define RBA_REG_SARADC_10_MCR_JTRGSEL_POS                                  RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10_MCR_JTRGSEL_LEN                                  RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_MCR_WTRIGOUT (RW) */
#define RBA_REG_SARADC_10_MCR_WTRIGOUT_POS                                 RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_10_MCR_WTRIGOUT_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_MCR_CTU_MODE (RW) */
#define RBA_REG_SARADC_10_MCR_CTU_MODE_POS                                 RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10_MCR_CTU_MODE_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_MCR_CTUEN (RW) */
#define RBA_REG_SARADC_10_MCR_CTUEN_POS                                    RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_10_MCR_CTUEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_MCR_JTRGSEQ (RW) */
#define RBA_REG_SARADC_10_MCR_JTRGSEQ_POS                                  RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_10_MCR_JTRGSEQ_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_MCR_JEDGESEL (RW) */
#define RBA_REG_SARADC_10_MCR_JEDGESEL_POS                                 RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10_MCR_JEDGESEL_LEN                                 RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10_MCR_JTRGEN (RW) */
#define RBA_REG_SARADC_10_MCR_JTRGEN_POS                                   RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_10_MCR_JTRGEN_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_MCR_JSTART (RW) */
#define RBA_REG_SARADC_10_MCR_JSTART_POS                                   RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_10_MCR_JSTART_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_MCR_NEDGESEL (RW) */
#define RBA_REG_SARADC_10_MCR_NEDGESEL_POS                                 RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10_MCR_NEDGESEL_LEN                                 RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10_MCR_NTRGEN (RW) */
#define RBA_REG_SARADC_10_MCR_NTRGEN_POS                                   RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_10_MCR_NTRGEN_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_MCR_NSTART (RW) */
#define RBA_REG_SARADC_10_MCR_NSTART_POS                                   RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10_MCR_NSTART_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_MCR_XSTRTEN (RW) */
#define RBA_REG_SARADC_10_MCR_XSTRTEN_POS                                  RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_10_MCR_XSTRTEN_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_MCR_MODE (RW) */
#define RBA_REG_SARADC_10_MCR_MODE_POS                                     RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_10_MCR_MODE_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_MCR_WLSIDE (RW) */
#define RBA_REG_SARADC_10_MCR_WLSIDE_POS                                   RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_10_MCR_WLSIDE_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_MCR_OWREN (RW) */
#define RBA_REG_SARADC_10_MCR_OWREN_POS                                    RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_10_MCR_OWREN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_MSR_ADCSTATUS (RO) */
#define RBA_REG_SARADC_10_MSR_ADCSTATUS_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_MSR_ADCSTATUS_LEN                                RBA_REG_SARADC_UL(3)

/* RBA_REG_SARADC_10_MSR_CHADDR (RO) */
#define RBA_REG_SARADC_10_MSR_CHADDR_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10_MSR_CHADDR_LEN                                   RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_10_MSR_CTUSTART (RO) */
#define RBA_REG_SARADC_10_MSR_CTUSTART_POS                                 RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10_MSR_CTUSTART_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_MSR_JABORTCHAIN (RO) */
#define RBA_REG_SARADC_10_MSR_JABORTCHAIN_POS                              RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_10_MSR_JABORTCHAIN_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_MSR_JSTART (RO) */
#define RBA_REG_SARADC_10_MSR_JSTART_POS                                   RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_10_MSR_JSTART_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_MSR_NSTART (RO) */
#define RBA_REG_SARADC_10_MSR_NSTART_POS                                   RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10_MSR_NSTART_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_ISR_NECH (W1C) */
#define RBA_REG_SARADC_10_ISR_NECH_POS                                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_ISR_NECH_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_ISR_NEOC (W1C) */
#define RBA_REG_SARADC_10_ISR_NEOC_POS                                     RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_10_ISR_NEOC_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_ISR_JECH (W1C) */
#define RBA_REG_SARADC_10_ISR_JECH_POS                                     RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_10_ISR_JECH_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_ISR_JEOC (W1C) */
#define RBA_REG_SARADC_10_ISR_JEOC_POS                                     RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_10_ISR_JEOC_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_ISR_EOCTU (W1C) */
#define RBA_REG_SARADC_10_ISR_EOCTU_POS                                    RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10_ISR_EOCTU_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_ICIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_10_ICIPRx_EOC_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_ICIPRx_EOC_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10_IMR_MSKNECH (RW) */
#define RBA_REG_SARADC_10_IMR_MSKNECH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_IMR_MSKNECH_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_IMR_MSKNEOC (RW) */
#define RBA_REG_SARADC_10_IMR_MSKNEOC_POS                                  RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_10_IMR_MSKNEOC_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_IMR_MSKJECH (RW) */
#define RBA_REG_SARADC_10_IMR_MSKJECH_POS                                  RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_10_IMR_MSKJECH_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_IMR_MSKJEOC (RW) */
#define RBA_REG_SARADC_10_IMR_MSKJEOC_POS                                  RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_10_IMR_MSKJEOC_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_IMR_MSKEOCTU (RW) */
#define RBA_REG_SARADC_10_IMR_MSKEOCTU_POS                                 RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10_IMR_MSKEOCTU_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_ICIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_10_ICIMRx_IM_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_ICIMRx_IM_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10_WTISR_WDG0L (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG0L_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_WTISR_WDG0L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG0H (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG0H_POS                                  RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_10_WTISR_WDG0H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG1L (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG1L_POS                                  RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_10_WTISR_WDG1L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG1H (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG1H_POS                                  RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_10_WTISR_WDG1H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG2L (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG2L_POS                                  RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10_WTISR_WDG2L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG2H (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG2H_POS                                  RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_10_WTISR_WDG2H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG3L (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG3L_POS                                  RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_10_WTISR_WDG3L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG3H (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG3H_POS                                  RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_10_WTISR_WDG3H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG4L (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG4L_POS                                  RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10_WTISR_WDG4L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG4H (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG4H_POS                                  RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_10_WTISR_WDG4H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG5L (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG5L_POS                                  RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_10_WTISR_WDG5L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG5H (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG5H_POS                                  RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_10_WTISR_WDG5H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG6L (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG6L_POS                                  RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_10_WTISR_WDG6L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG6H (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG6H_POS                                  RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_10_WTISR_WDG6H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG7L (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG7L_POS                                  RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_10_WTISR_WDG7L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG7H (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG7H_POS                                  RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_10_WTISR_WDG7H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG8L (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG8L_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10_WTISR_WDG8L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG8H (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG8H_POS                                  RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_10_WTISR_WDG8H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG9L (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG9L_POS                                  RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_10_WTISR_WDG9L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG9H (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG9H_POS                                  RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_10_WTISR_WDG9H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG10L (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG10L_POS                                 RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10_WTISR_WDG10L_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG10H (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG10H_POS                                 RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_10_WTISR_WDG10H_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG11L (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG11L_POS                                 RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_10_WTISR_WDG11L_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG11H (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG11H_POS                                 RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_10_WTISR_WDG11H_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG12L (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG12L_POS                                 RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10_WTISR_WDG12L_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG12H (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG12H_POS                                 RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_10_WTISR_WDG12H_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG13L (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG13L_POS                                 RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_10_WTISR_WDG13L_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG13H (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG13H_POS                                 RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10_WTISR_WDG13H_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG14L (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG14L_POS                                 RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_10_WTISR_WDG14L_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG14H (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG14H_POS                                 RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_10_WTISR_WDG14H_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG15L (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG15L_POS                                 RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_10_WTISR_WDG15L_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTISR_WDG15H (W1C) */
#define RBA_REG_SARADC_10_WTISR_WDG15H_POS                                 RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_10_WTISR_WDG15H_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG0L (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG0L_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG0L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG0H (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG0H_POS                               RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG0H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG1L (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG1L_POS                               RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG1L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG1H (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG1H_POS                               RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG1H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG2L (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG2L_POS                               RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG2L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG2H (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG2H_POS                               RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG2H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG3L (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG3L_POS                               RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG3L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG3H (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG3H_POS                               RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG3H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG4L (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG4L_POS                               RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG4L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG4H (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG4H_POS                               RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG4H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG5L (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG5L_POS                               RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG5L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG5H (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG5H_POS                               RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG5H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG6L (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG6L_POS                               RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG6L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG6H (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG6H_POS                               RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG6H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG7L (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG7L_POS                               RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG7L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG7H (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG7H_POS                               RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG7H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG8L (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG8L_POS                               RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG8L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG8H (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG8H_POS                               RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG8H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG9L (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG9L_POS                               RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG9L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG9H (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG9H_POS                               RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG9H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG10L (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG10L_POS                              RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG10L_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG10H (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG10H_POS                              RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG10H_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG11L (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG11L_POS                              RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG11L_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG11H (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG11H_POS                              RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG11H_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG12L (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG12L_POS                              RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG12L_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG12H (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG12H_POS                              RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG12H_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG13L (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG13L_POS                              RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG13L_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG13H (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG13H_POS                              RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG13H_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG14L (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG14L_POS                              RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG14L_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG14H (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG14H_POS                              RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG14H_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG15L (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG15L_POS                              RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG15L_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTIMR_MSKWDG15H (RW) */
#define RBA_REG_SARADC_10_WTIMR_MSKWDG15H_POS                              RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_10_WTIMR_MSKWDG15H_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_DMAE_DMAEN (RW) */
#define RBA_REG_SARADC_10_DMAE_DMAEN_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_DMAE_DMAEN_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_DMAE_DCLR (RW) */
#define RBA_REG_SARADC_10_DMAE_DCLR_POS                                    RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_10_DMAE_DCLR_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_ICDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_10_ICDSRx_DS_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_ICDSRx_DS_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10_WTHRHLRAx_THRL (RW) */
#define RBA_REG_SARADC_10_WTHRHLRAx_THRL_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_WTHRHLRAx_THRL_LEN                               RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_10_WTHRHLRAx_THRH (RW) */
#define RBA_REG_SARADC_10_WTHRHLRAx_THRH_POS                               RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10_WTHRHLRAx_THRH_LEN                               RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_10_CTRx_INPSAMP (RW) */
#define RBA_REG_SARADC_10_CTRx_INPSAMP_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_CTRx_INPSAMP_LEN                                 RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_10_CTRx_PRECHG (RW) */
#define RBA_REG_SARADC_10_CTRx_PRECHG_POS                                  RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10_CTRx_PRECHG_LEN                                  RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_ICNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_10_ICNCMRx_NCE_CH_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_ICNCMRx_NCE_CH_LEN                               RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10_ICJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_10_ICJCMRx_JCE_CH_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_ICJCMRx_JCE_CH_LEN                               RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10_PDEDR_PDED (RW) */
#define RBA_REG_SARADC_10_PDEDR_PDED_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_PDEDR_PDED_LEN                                   RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_10_ICDRx_CDATA (RW) */
#define RBA_REG_SARADC_10_ICDRx_CDATA_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_ICDRx_CDATA_LEN                                  RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_10_ICDRx_RESULT (RW) */
#define RBA_REG_SARADC_10_ICDRx_RESULT_POS                                 RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10_ICDRx_RESULT_LEN                                 RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10_ICDRx_OVERW (RW) */
#define RBA_REG_SARADC_10_ICDRx_OVERW_POS                                  RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_10_ICDRx_OVERW_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_ICDRx_VALID (RW) */
#define RBA_REG_SARADC_10_ICDRx_VALID_POS                                  RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_10_ICDRx_VALID_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_ICDRx_CTSEL (RW) */
#define RBA_REG_SARADC_10_ICDRx_CTSEL_POS                                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10_ICDRx_CTSEL_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10_ICDRx_PCE (RW) */
#define RBA_REG_SARADC_10_ICDRx_PCE_POS                                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10_ICDRx_PCE_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_ICDRx_REFSEL (RW) */
#define RBA_REG_SARADC_10_ICDRx_REFSEL_POS                                 RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_10_ICDRx_REFSEL_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_WTHRHLRB4_15x_THRL (RW) */
#define RBA_REG_SARADC_10_WTHRHLRB4_15x_THRL_POS                           RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_WTHRHLRB4_15x_THRL_LEN                           RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_10_WTHRHLRB4_15x_THRH (RW) */
#define RBA_REG_SARADC_10_WTHRHLRB4_15x_THRH_POS                           RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10_WTHRHLRB4_15x_THRH_LEN                           RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_10_ICWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_10_ICWSELRx_WSEL_CH0_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_ICWSELRx_WSEL_CH0_LEN                            RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_ICWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_10_ICWSELRx_WSEL_CH1_POS                            RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10_ICWSELRx_WSEL_CH1_LEN                            RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_ICWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_10_ICWSELRx_WSEL_CH2_POS                            RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10_ICWSELRx_WSEL_CH2_LEN                            RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_ICWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_10_ICWSELRx_WSEL_CH3_POS                            RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_10_ICWSELRx_WSEL_CH3_LEN                            RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_ICWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_10_ICWSELRx_WSEL_CH4_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10_ICWSELRx_WSEL_CH4_LEN                            RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_ICWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_10_ICWSELRx_WSEL_CH5_POS                            RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10_ICWSELRx_WSEL_CH5_LEN                            RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_ICWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_10_ICWSELRx_WSEL_CH6_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10_ICWSELRx_WSEL_CH6_LEN                            RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_ICWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_10_ICWSELRx_WSEL_CH7_POS                            RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_10_ICWSELRx_WSEL_CH7_LEN                            RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_ICWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_10_ICWENRx_WEN_CH_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_ICWENRx_WEN_CH_LEN                               RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10_ICAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_10_ICAWORRx_AWOR_CH_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_ICAWORRx_AWOR_CH_LEN                             RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10_TCIPR_EOC_CH (RO) */
#define RBA_REG_SARADC_10_TCIPR_EOC_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_TCIPR_EOC_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10_TCIMR_IM_CH (RW) */
#define RBA_REG_SARADC_10_TCIMR_IM_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_TCIMR_IM_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10_TCDSR_DS_CH (RW) */
#define RBA_REG_SARADC_10_TCDSR_DS_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_TCDSR_DS_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10_TCNCMR_NCE_CH (RW) */
#define RBA_REG_SARADC_10_TCNCMR_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_TCNCMR_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10_TCJCMR_JCE_CH (RW) */
#define RBA_REG_SARADC_10_TCJCMR_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_TCJCMR_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10_TCWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_10_TCWSELRx_WSEL_CH0_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_TCWSELRx_WSEL_CH0_LEN                            RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_TCWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_10_TCWSELRx_WSEL_CH1_POS                            RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10_TCWSELRx_WSEL_CH1_LEN                            RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_TCWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_10_TCWSELRx_WSEL_CH2_POS                            RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10_TCWSELRx_WSEL_CH2_LEN                            RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_TCWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_10_TCWSELRx_WSEL_CH3_POS                            RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_10_TCWSELRx_WSEL_CH3_LEN                            RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_TCWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_10_TCWSELRx_WSEL_CH4_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10_TCWSELRx_WSEL_CH4_LEN                            RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_TCWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_10_TCWSELRx_WSEL_CH5_POS                            RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10_TCWSELRx_WSEL_CH5_LEN                            RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_TCWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_10_TCWSELRx_WSEL_CH6_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10_TCWSELRx_WSEL_CH6_LEN                            RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_TCWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_10_TCWSELRx_WSEL_CH7_POS                            RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_10_TCWSELRx_WSEL_CH7_LEN                            RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_TCWENR_WEN_CH (RW) */
#define RBA_REG_SARADC_10_TCWENR_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_TCWENR_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10_TCAWORR_AWOR_CH (RO) */
#define RBA_REG_SARADC_10_TCAWORR_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_TCAWORR_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10_TCCAPRx_ICSEL_TCH0 (RW) */
#define RBA_REG_SARADC_10_TCCAPRx_ICSEL_TCH0_POS                           RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_TCCAPRx_ICSEL_TCH0_LEN                           RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10_TCCAPRx_ESIC_TCH0 (RW) */
#define RBA_REG_SARADC_10_TCCAPRx_ESIC_TCH0_POS                            RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_10_TCCAPRx_ESIC_TCH0_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_TCCAPRx_ICSEL_TCH1 (RW) */
#define RBA_REG_SARADC_10_TCCAPRx_ICSEL_TCH1_POS                           RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10_TCCAPRx_ICSEL_TCH1_LEN                           RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10_TCCAPRx_ESIC_TCH1 (RW) */
#define RBA_REG_SARADC_10_TCCAPRx_ESIC_TCH1_POS                            RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_10_TCCAPRx_ESIC_TCH1_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_TCCAPRx_ICSEL_TCH2 (RW) */
#define RBA_REG_SARADC_10_TCCAPRx_ICSEL_TCH2_POS                           RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10_TCCAPRx_ICSEL_TCH2_LEN                           RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10_TCCAPRx_ESIC_TCH2 (RW) */
#define RBA_REG_SARADC_10_TCCAPRx_ESIC_TCH2_POS                            RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_10_TCCAPRx_ESIC_TCH2_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_TCCAPRx_ICSEL_TCH3 (RW) */
#define RBA_REG_SARADC_10_TCCAPRx_ICSEL_TCH3_POS                           RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10_TCCAPRx_ICSEL_TCH3_LEN                           RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10_TCCAPRx_ESIC_TCH3 (RW) */
#define RBA_REG_SARADC_10_TCCAPRx_ESIC_TCH3_POS                            RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_10_TCCAPRx_ESIC_TCH3_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_TCDR96_127x_CDATA (RW) */
#define RBA_REG_SARADC_10_TCDR96_127x_CDATA_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_TCDR96_127x_CDATA_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_10_TCDR96_127x_RESULT (RW) */
#define RBA_REG_SARADC_10_TCDR96_127x_RESULT_POS                           RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10_TCDR96_127x_RESULT_LEN                           RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10_TCDR96_127x_OVERW (RW) */
#define RBA_REG_SARADC_10_TCDR96_127x_OVERW_POS                            RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_10_TCDR96_127x_OVERW_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_TCDR96_127x_VALID (RW) */
#define RBA_REG_SARADC_10_TCDR96_127x_VALID_POS                            RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_10_TCDR96_127x_VALID_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_TCDR96_127x_CTSEL (RW) */
#define RBA_REG_SARADC_10_TCDR96_127x_CTSEL_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10_TCDR96_127x_CTSEL_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10_TCDR96_127x_PCE (RW) */
#define RBA_REG_SARADC_10_TCDR96_127x_PCE_POS                              RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10_TCDR96_127x_PCE_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_TCDR96_127x_REFSEL (RW) */
#define RBA_REG_SARADC_10_TCDR96_127x_REFSEL_POS                           RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_10_TCDR96_127x_REFSEL_LEN                           RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_ECDSD_DSD (RW) */
#define RBA_REG_SARADC_10_ECDSD_DSD_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_ECDSD_DSD_LEN                                    RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_10_ECIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_10_ECIPRx_EOC_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_ECIPRx_EOC_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10_ECIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_10_ECIMRx_IM_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_ECIMRx_IM_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10_ECDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_10_ECDSRx_DS_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_ECDSRx_DS_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10_ECNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_10_ECNCMRx_NCE_CH_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_ECNCMRx_NCE_CH_LEN                               RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10_ECJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_10_ECJCMRx_JCE_CH_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_ECJCMRx_JCE_CH_LEN                               RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10_ECWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_10_ECWSELRx_WSEL_CH0_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_ECWSELRx_WSEL_CH0_LEN                            RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_ECWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_10_ECWSELRx_WSEL_CH1_POS                            RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10_ECWSELRx_WSEL_CH1_LEN                            RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_ECWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_10_ECWSELRx_WSEL_CH2_POS                            RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10_ECWSELRx_WSEL_CH2_LEN                            RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_ECWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_10_ECWSELRx_WSEL_CH3_POS                            RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_10_ECWSELRx_WSEL_CH3_LEN                            RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_ECWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_10_ECWSELRx_WSEL_CH4_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10_ECWSELRx_WSEL_CH4_LEN                            RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_ECWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_10_ECWSELRx_WSEL_CH5_POS                            RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10_ECWSELRx_WSEL_CH5_LEN                            RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_ECWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_10_ECWSELRx_WSEL_CH6_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10_ECWSELRx_WSEL_CH6_LEN                            RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_ECWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_10_ECWSELRx_WSEL_CH7_POS                            RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_10_ECWSELRx_WSEL_CH7_LEN                            RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10_ECWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_10_ECWENRx_WEN_CH_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_ECWENRx_WEN_CH_LEN                               RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10_ECAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_10_ECAWORRx_AWOR_CH_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_ECAWORRx_AWOR_CH_LEN                             RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10_ECMICRx_ICSEL_ECH128_135 (RW) */
#define RBA_REG_SARADC_10_ECMICRx_ICSEL_ECH128_135_POS                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_ECMICRx_ICSEL_ECH128_135_LEN                     RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10_ECMICRx_ICSEL_ECH136_143 (RW) */
#define RBA_REG_SARADC_10_ECMICRx_ICSEL_ECH136_143_POS                     RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10_ECMICRx_ICSEL_ECH136_143_LEN                     RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10_ECMICRx_ICSEL_ECH144_151 (RW) */
#define RBA_REG_SARADC_10_ECMICRx_ICSEL_ECH144_151_POS                     RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10_ECMICRx_ICSEL_ECH144_151_LEN                     RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10_ECMICRx_ICSEL_ECH152_159 (RW) */
#define RBA_REG_SARADC_10_ECMICRx_ICSEL_ECH152_159_POS                     RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10_ECMICRx_ICSEL_ECH152_159_LEN                     RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10_ECDR128_255x_CDATA (RW) */
#define RBA_REG_SARADC_10_ECDR128_255x_CDATA_POS                           RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10_ECDR128_255x_CDATA_LEN                           RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_10_ECDR128_255x_RESULT (RW) */
#define RBA_REG_SARADC_10_ECDR128_255x_RESULT_POS                          RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10_ECDR128_255x_RESULT_LEN                          RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10_ECDR128_255x_OVERW (RW) */
#define RBA_REG_SARADC_10_ECDR128_255x_OVERW_POS                           RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_10_ECDR128_255x_OVERW_LEN                           RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_ECDR128_255x_VALID (RW) */
#define RBA_REG_SARADC_10_ECDR128_255x_VALID_POS                           RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_10_ECDR128_255x_VALID_LEN                           RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_ECDR128_255x_CTSEL (RW) */
#define RBA_REG_SARADC_10_ECDR128_255x_CTSEL_POS                           RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10_ECDR128_255x_CTSEL_LEN                           RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10_ECDR128_255x_PCE (RW) */
#define RBA_REG_SARADC_10_ECDR128_255x_PCE_POS                             RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10_ECDR128_255x_PCE_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10_ECDR128_255x_REFSEL (RW) */
#define RBA_REG_SARADC_10_ECDR128_255x_REFSEL_POS                          RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_10_ECDR128_255x_REFSEL_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_MCR_PWDN (RW) */
#define RBA_REG_SARADC_B_MCR_PWDN_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_MCR_PWDN_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_MCR_EDCSELF (RW) */
#define RBA_REG_SARADC_B_MCR_EDCSELF_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_B_MCR_EDCSELF_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_MCR_FRZ (RW) */
#define RBA_REG_SARADC_B_MCR_FRZ_POS                                       RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_B_MCR_FRZ_LEN                                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_MCR_ABORT (RW) */
#define RBA_REG_SARADC_B_MCR_ABORT_POS                                     RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_B_MCR_ABORT_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_MCR_ABORTCHAIN (RW) */
#define RBA_REG_SARADC_B_MCR_ABORTCHAIN_POS                                RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_B_MCR_ABORTCHAIN_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_MCR_JTRGSEL (RW) */
#define RBA_REG_SARADC_B_MCR_JTRGSEL_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_B_MCR_JTRGSEL_LEN                                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_MCR_WTRIGOUT (RW) */
#define RBA_REG_SARADC_B_MCR_WTRIGOUT_POS                                  RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_B_MCR_WTRIGOUT_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_MCR_CTU_MODE (RW) */
#define RBA_REG_SARADC_B_MCR_CTU_MODE_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_B_MCR_CTU_MODE_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_MCR_CTUEN (RW) */
#define RBA_REG_SARADC_B_MCR_CTUEN_POS                                     RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_B_MCR_CTUEN_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_MCR_JTRGSEQ (RW) */
#define RBA_REG_SARADC_B_MCR_JTRGSEQ_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_B_MCR_JTRGSEQ_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_MCR_JEDGESEL (RW) */
#define RBA_REG_SARADC_B_MCR_JEDGESEL_POS                                  RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_B_MCR_JEDGESEL_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_B_MCR_JTRGEN (RW) */
#define RBA_REG_SARADC_B_MCR_JTRGEN_POS                                    RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_B_MCR_JTRGEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_MCR_JSTART (RW) */
#define RBA_REG_SARADC_B_MCR_JSTART_POS                                    RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_B_MCR_JSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_MCR_NEDGESEL (RW) */
#define RBA_REG_SARADC_B_MCR_NEDGESEL_POS                                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_B_MCR_NEDGESEL_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_B_MCR_NTRGEN (RW) */
#define RBA_REG_SARADC_B_MCR_NTRGEN_POS                                    RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_B_MCR_NTRGEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_MCR_NSTART (RW) */
#define RBA_REG_SARADC_B_MCR_NSTART_POS                                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_B_MCR_NSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_MCR_XSTRTEN (RW) */
#define RBA_REG_SARADC_B_MCR_XSTRTEN_POS                                   RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_B_MCR_XSTRTEN_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_MCR_MODE (RW) */
#define RBA_REG_SARADC_B_MCR_MODE_POS                                      RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_B_MCR_MODE_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_MCR_WLSIDE (RW) */
#define RBA_REG_SARADC_B_MCR_WLSIDE_POS                                    RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_B_MCR_WLSIDE_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_MCR_OWREN (RW) */
#define RBA_REG_SARADC_B_MCR_OWREN_POS                                     RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_B_MCR_OWREN_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_MSR_ADCSTATUS (RO) */
#define RBA_REG_SARADC_B_MSR_ADCSTATUS_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_MSR_ADCSTATUS_LEN                                 RBA_REG_SARADC_UL(3)

/* RBA_REG_SARADC_B_MSR_CHADDR (RO) */
#define RBA_REG_SARADC_B_MSR_CHADDR_POS                                    RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_B_MSR_CHADDR_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_B_MSR_CTUSTART (RO) */
#define RBA_REG_SARADC_B_MSR_CTUSTART_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_B_MSR_CTUSTART_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_MSR_JABORTCHAIN (RO) */
#define RBA_REG_SARADC_B_MSR_JABORTCHAIN_POS                               RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_B_MSR_JABORTCHAIN_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_MSR_JSTART (RO) */
#define RBA_REG_SARADC_B_MSR_JSTART_POS                                    RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_B_MSR_JSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_MSR_NSTART (RO) */
#define RBA_REG_SARADC_B_MSR_NSTART_POS                                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_B_MSR_NSTART_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_ISR_NECH (W1C) */
#define RBA_REG_SARADC_B_ISR_NECH_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ISR_NECH_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_ISR_NEOC (W1C) */
#define RBA_REG_SARADC_B_ISR_NEOC_POS                                      RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_B_ISR_NEOC_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_ISR_JECH (W1C) */
#define RBA_REG_SARADC_B_ISR_JECH_POS                                      RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_B_ISR_JECH_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_ISR_JEOC (W1C) */
#define RBA_REG_SARADC_B_ISR_JEOC_POS                                      RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_B_ISR_JEOC_LEN                                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_ISR_EOCTU (W1C) */
#define RBA_REG_SARADC_B_ISR_EOCTU_POS                                     RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_B_ISR_EOCTU_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_ICIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_B_ICIPRx_EOC_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ICIPRx_EOC_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_IMR_MSKNECH (RW) */
#define RBA_REG_SARADC_B_IMR_MSKNECH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_IMR_MSKNECH_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_IMR_MSKNEOC (RW) */
#define RBA_REG_SARADC_B_IMR_MSKNEOC_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_B_IMR_MSKNEOC_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_IMR_MSKJECH (RW) */
#define RBA_REG_SARADC_B_IMR_MSKJECH_POS                                   RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_B_IMR_MSKJECH_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_IMR_MSKJEOC (RW) */
#define RBA_REG_SARADC_B_IMR_MSKJEOC_POS                                   RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_B_IMR_MSKJEOC_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_IMR_MSKEOCTU (RW) */
#define RBA_REG_SARADC_B_IMR_MSKEOCTU_POS                                  RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_B_IMR_MSKEOCTU_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_ICIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_B_ICIMRx_IM_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ICIMRx_IM_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_WTISR_WDG0L (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG0L_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_WTISR_WDG0L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG0H (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG0H_POS                                   RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_B_WTISR_WDG0H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG1L (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG1L_POS                                   RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_B_WTISR_WDG1L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG1H (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG1H_POS                                   RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_B_WTISR_WDG1H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG2L (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG2L_POS                                   RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_B_WTISR_WDG2L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG2H (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG2H_POS                                   RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_B_WTISR_WDG2H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG3L (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG3L_POS                                   RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_B_WTISR_WDG3L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG3H (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG3H_POS                                   RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_B_WTISR_WDG3H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG4L (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG4L_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_B_WTISR_WDG4L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG4H (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG4H_POS                                   RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_B_WTISR_WDG4H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG5L (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG5L_POS                                   RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_B_WTISR_WDG5L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG5H (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG5H_POS                                   RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_B_WTISR_WDG5H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG6L (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG6L_POS                                   RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_B_WTISR_WDG6L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG6H (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG6H_POS                                   RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_B_WTISR_WDG6H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG7L (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG7L_POS                                   RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_B_WTISR_WDG7L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG7H (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG7H_POS                                   RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_B_WTISR_WDG7H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG8L (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG8L_POS                                   RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_B_WTISR_WDG8L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG8H (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG8H_POS                                   RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_B_WTISR_WDG8H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG9L (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG9L_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_B_WTISR_WDG9L_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG9H (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG9H_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_B_WTISR_WDG9H_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG10L (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG10L_POS                                  RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_B_WTISR_WDG10L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG10H (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG10H_POS                                  RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_B_WTISR_WDG10H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG11L (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG11L_POS                                  RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_B_WTISR_WDG11L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG11H (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG11H_POS                                  RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_B_WTISR_WDG11H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG12L (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG12L_POS                                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_B_WTISR_WDG12L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG12H (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG12H_POS                                  RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_B_WTISR_WDG12H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG13L (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG13L_POS                                  RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_B_WTISR_WDG13L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG13H (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG13H_POS                                  RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_B_WTISR_WDG13H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG14L (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG14L_POS                                  RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_B_WTISR_WDG14L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG14H (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG14H_POS                                  RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_B_WTISR_WDG14H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG15L (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG15L_POS                                  RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_B_WTISR_WDG15L_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTISR_WDG15H (W1C) */
#define RBA_REG_SARADC_B_WTISR_WDG15H_POS                                  RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_B_WTISR_WDG15H_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG0L (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG0L_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG0L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG0H (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG0H_POS                                RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG0H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG1L (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG1L_POS                                RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG1L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG1H (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG1H_POS                                RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG1H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG2L (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG2L_POS                                RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG2L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG2H (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG2H_POS                                RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG2H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG3L (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG3L_POS                                RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG3L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG3H (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG3H_POS                                RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG3H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG4L (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG4L_POS                                RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG4L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG4H (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG4H_POS                                RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG4H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG5L (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG5L_POS                                RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG5L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG5H (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG5H_POS                                RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG5H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG6L (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG6L_POS                                RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG6L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG6H (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG6H_POS                                RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG6H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG7L (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG7L_POS                                RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG7L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG7H (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG7H_POS                                RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG7H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG8L (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG8L_POS                                RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG8L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG8H (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG8H_POS                                RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG8H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG9L (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG9L_POS                                RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG9L_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG9H (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG9H_POS                                RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG9H_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG10L (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG10L_POS                               RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG10L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG10H (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG10H_POS                               RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG10H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG11L (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG11L_POS                               RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG11L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG11H (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG11H_POS                               RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG11H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG12L (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG12L_POS                               RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG12L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG12H (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG12H_POS                               RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG12H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG13L (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG13L_POS                               RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG13L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG13H (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG13H_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG13H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG14L (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG14L_POS                               RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG14L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG14H (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG14H_POS                               RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG14H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG15L (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG15L_POS                               RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG15L_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTIMR_MSKWDG15H (RW) */
#define RBA_REG_SARADC_B_WTIMR_MSKWDG15H_POS                               RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_B_WTIMR_MSKWDG15H_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_DMAE_DMAEN (RW) */
#define RBA_REG_SARADC_B_DMAE_DMAEN_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_DMAE_DMAEN_LEN                                    RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_DMAE_DCLR (RW) */
#define RBA_REG_SARADC_B_DMAE_DCLR_POS                                     RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_B_DMAE_DCLR_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_ICDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_B_ICDSRx_DS_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ICDSRx_DS_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_WTHRHLRAx_THRL (RW) */
#define RBA_REG_SARADC_B_WTHRHLRAx_THRL_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_WTHRHLRAx_THRL_LEN                                RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_B_WTHRHLRAx_THRH (RW) */
#define RBA_REG_SARADC_B_WTHRHLRAx_THRH_POS                                RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_B_WTHRHLRAx_THRH_LEN                                RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_B_CTRx_INPSAMP (RW) */
#define RBA_REG_SARADC_B_CTRx_INPSAMP_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_CTRx_INPSAMP_LEN                                  RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_B_CTRx_PRECHG (RW) */
#define RBA_REG_SARADC_B_CTRx_PRECHG_POS                                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_B_CTRx_PRECHG_LEN                                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ICNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_B_ICNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ICNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_ICJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_B_ICJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ICJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_PDEDR_PDED (RW) */
#define RBA_REG_SARADC_B_PDEDR_PDED_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_PDEDR_PDED_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_B_ICDRx_CDATA (RW) */
#define RBA_REG_SARADC_B_ICDRx_CDATA_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ICDRx_CDATA_LEN                                   RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_B_ICDRx_RESULT (RW) */
#define RBA_REG_SARADC_B_ICDRx_RESULT_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_B_ICDRx_RESULT_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_B_ICDRx_OVERW (RW) */
#define RBA_REG_SARADC_B_ICDRx_OVERW_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_B_ICDRx_OVERW_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_ICDRx_VALID (RW) */
#define RBA_REG_SARADC_B_ICDRx_VALID_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_B_ICDRx_VALID_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_ICDRx_CTSEL (RW) */
#define RBA_REG_SARADC_B_ICDRx_CTSEL_POS                                   RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_B_ICDRx_CTSEL_LEN                                   RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_B_ICDRx_PCE (RW) */
#define RBA_REG_SARADC_B_ICDRx_PCE_POS                                     RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_B_ICDRx_PCE_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_ICDRx_REFSEL (RW) */
#define RBA_REG_SARADC_B_ICDRx_REFSEL_POS                                  RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_B_ICDRx_REFSEL_LEN                                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_WTHRHLRB4_15x_THRL (RW) */
#define RBA_REG_SARADC_B_WTHRHLRB4_15x_THRL_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_WTHRHLRB4_15x_THRL_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_B_WTHRHLRB4_15x_THRH (RW) */
#define RBA_REG_SARADC_B_WTHRHLRB4_15x_THRH_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_B_WTHRHLRB4_15x_THRH_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_B_ICWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_B_ICWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ICWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ICWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_B_ICWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_B_ICWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ICWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_B_ICWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_B_ICWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ICWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_B_ICWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_B_ICWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ICWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_B_ICWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_B_ICWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ICWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_B_ICWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_B_ICWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ICWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_B_ICWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_B_ICWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ICWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_B_ICWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_B_ICWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ICWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_B_ICWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ICWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_ICAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_B_ICAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ICAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_TCIPR_EOC_CH (RO) */
#define RBA_REG_SARADC_B_TCIPR_EOC_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_TCIPR_EOC_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_TCIMR_IM_CH (RW) */
#define RBA_REG_SARADC_B_TCIMR_IM_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_TCIMR_IM_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_TCDSR_DS_CH (RW) */
#define RBA_REG_SARADC_B_TCDSR_DS_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_TCDSR_DS_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_TCNCMR_NCE_CH (RW) */
#define RBA_REG_SARADC_B_TCNCMR_NCE_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_TCNCMR_NCE_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_TCJCMR_JCE_CH (RW) */
#define RBA_REG_SARADC_B_TCJCMR_JCE_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_TCJCMR_JCE_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_TCWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_TCWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_TCWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_TCWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_TCWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_TCWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_TCWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_TCWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_TCWENR_WEN_CH (RW) */
#define RBA_REG_SARADC_B_TCWENR_WEN_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_TCWENR_WEN_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_TCAWORR_AWOR_CH (RO) */
#define RBA_REG_SARADC_B_TCAWORR_AWOR_CH_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_TCAWORR_AWOR_CH_LEN                               RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_TCCAPRx_ICSEL_TCH0 (RW) */
#define RBA_REG_SARADC_B_TCCAPRx_ICSEL_TCH0_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_TCCAPRx_ICSEL_TCH0_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_B_TCCAPRx_ESIC_TCH0 (RW) */
#define RBA_REG_SARADC_B_TCCAPRx_ESIC_TCH0_POS                             RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_B_TCCAPRx_ESIC_TCH0_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_TCCAPRx_ICSEL_TCH1 (RW) */
#define RBA_REG_SARADC_B_TCCAPRx_ICSEL_TCH1_POS                            RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_B_TCCAPRx_ICSEL_TCH1_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_B_TCCAPRx_ESIC_TCH1 (RW) */
#define RBA_REG_SARADC_B_TCCAPRx_ESIC_TCH1_POS                             RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_B_TCCAPRx_ESIC_TCH1_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_TCCAPRx_ICSEL_TCH2 (RW) */
#define RBA_REG_SARADC_B_TCCAPRx_ICSEL_TCH2_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_B_TCCAPRx_ICSEL_TCH2_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_B_TCCAPRx_ESIC_TCH2 (RW) */
#define RBA_REG_SARADC_B_TCCAPRx_ESIC_TCH2_POS                             RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_B_TCCAPRx_ESIC_TCH2_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_TCCAPRx_ICSEL_TCH3 (RW) */
#define RBA_REG_SARADC_B_TCCAPRx_ICSEL_TCH3_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_B_TCCAPRx_ICSEL_TCH3_LEN                            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_B_TCCAPRx_ESIC_TCH3 (RW) */
#define RBA_REG_SARADC_B_TCCAPRx_ESIC_TCH3_POS                             RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_B_TCCAPRx_ESIC_TCH3_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_TCDR96_127x_CDATA (RW) */
#define RBA_REG_SARADC_B_TCDR96_127x_CDATA_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_TCDR96_127x_CDATA_LEN                             RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_B_TCDR96_127x_RESULT (RW) */
#define RBA_REG_SARADC_B_TCDR96_127x_RESULT_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_B_TCDR96_127x_RESULT_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_B_TCDR96_127x_OVERW (RW) */
#define RBA_REG_SARADC_B_TCDR96_127x_OVERW_POS                             RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_B_TCDR96_127x_OVERW_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_TCDR96_127x_VALID (RW) */
#define RBA_REG_SARADC_B_TCDR96_127x_VALID_POS                             RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_B_TCDR96_127x_VALID_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_TCDR96_127x_CTSEL (RW) */
#define RBA_REG_SARADC_B_TCDR96_127x_CTSEL_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_B_TCDR96_127x_CTSEL_LEN                             RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_B_TCDR96_127x_PCE (RW) */
#define RBA_REG_SARADC_B_TCDR96_127x_PCE_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_B_TCDR96_127x_PCE_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_TCDR96_127x_REFSEL (RW) */
#define RBA_REG_SARADC_B_TCDR96_127x_REFSEL_POS                            RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_B_TCDR96_127x_REFSEL_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_ECDSD_DSD (RW) */
#define RBA_REG_SARADC_B_ECDSD_DSD_POS                                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ECDSD_DSD_LEN                                     RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_B_ECIPRx_EOC_CH (RO) */
#define RBA_REG_SARADC_B_ECIPRx_EOC_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ECIPRx_EOC_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_ECIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_B_ECIMRx_IM_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ECIMRx_IM_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_ECDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_B_ECDSRx_DS_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ECDSRx_DS_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_ECNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_B_ECNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ECNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_ECJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_B_ECJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ECJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_ECWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CH0_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CH0_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ECWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CH1_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CH1_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ECWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CH2_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CH2_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ECWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CH3_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CH3_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ECWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CH4_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CH4_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ECWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CH5_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CH5_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ECWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CH6_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CH6_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ECWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CH7_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CH7_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ECWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_B_ECWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ECWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_ECAWORRx_AWOR_CH (RO) */
#define RBA_REG_SARADC_B_ECAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ECAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_ECMICRx_ICSEL_ECH128_135 (RW) */
#define RBA_REG_SARADC_B_ECMICRx_ICSEL_ECH128_135_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ECMICRx_ICSEL_ECH128_135_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_B_ECMICRx_ICSEL_ECH136_143 (RW) */
#define RBA_REG_SARADC_B_ECMICRx_ICSEL_ECH136_143_POS                      RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_B_ECMICRx_ICSEL_ECH136_143_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_B_ECMICRx_ICSEL_ECH144_151 (RW) */
#define RBA_REG_SARADC_B_ECMICRx_ICSEL_ECH144_151_POS                      RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_B_ECMICRx_ICSEL_ECH144_151_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_B_ECMICRx_ICSEL_ECH152_159 (RW) */
#define RBA_REG_SARADC_B_ECMICRx_ICSEL_ECH152_159_POS                      RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_B_ECMICRx_ICSEL_ECH152_159_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_B_ECDR128_255x_CDATA (RW) */
#define RBA_REG_SARADC_B_ECDR128_255x_CDATA_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ECDR128_255x_CDATA_LEN                            RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_B_ECDR128_255x_RESULT (RW) */
#define RBA_REG_SARADC_B_ECDR128_255x_RESULT_POS                           RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_B_ECDR128_255x_RESULT_LEN                           RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_B_ECDR128_255x_OVERW (RW) */
#define RBA_REG_SARADC_B_ECDR128_255x_OVERW_POS                            RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_B_ECDR128_255x_OVERW_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_ECDR128_255x_VALID (RW) */
#define RBA_REG_SARADC_B_ECDR128_255x_VALID_POS                            RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_B_ECDR128_255x_VALID_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_ECDR128_255x_CTSEL (RW) */
#define RBA_REG_SARADC_B_ECDR128_255x_CTSEL_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_B_ECDR128_255x_CTSEL_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_B_ECDR128_255x_PCE (RW) */
#define RBA_REG_SARADC_B_ECDR128_255x_PCE_POS                              RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_B_ECDR128_255x_PCE_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_ECDR128_255x_REFSEL (RW) */
#define RBA_REG_SARADC_B_ECDR128_255x_REFSEL_POS                           RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_B_ECDR128_255x_REFSEL_LEN                           RBA_REG_SARADC_UL(1)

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