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

#ifndef RBA_SARADC_ST_DEV3PLUS_C1_H
#define RBA_SARADC_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_SARADC_UL(x) x##UL

#define RBA_REG_SARADC_NUM_CHL  (16)
#define RBA_REG_SARADC_NUM_UNIT    (8)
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
    volatile uint32 WTHRHLRB4_15[12];                                //[0xFFE3C280...0xFFE3C2AF] : Watchdog Threshold Register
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

extern rba_Reg_SARADC_tst SARADC_2               RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SARADC_tst SARADC_0               RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SARADC_tst SARADC_B               RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SARADC_tst SARADC_3               RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SARADC_tst SARADC_1               RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SARADC_tst SARADC_10BIT_0         RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SARADC_tst SARADC_10BIT_1         RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SARADC_tst SARADC_10BIT_STDBY     RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_SARADC_ISR_CTUTRGERR (W1C) */
#define RBA_REG_SARADC_ISR_CTUTRGERR_POS                                   RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_ISR_CTUTRGERR_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_ICIPRx_EOC_CH (W1C) */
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

/* RBA_REG_SARADC_CTRx_CRES (RW) */
#define RBA_REG_SARADC_CTRx_CRES_POS                                       RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_CTRx_CRES_LEN                                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_ICNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_ICNCMRx_NCE_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ICNCMRx_NCE_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_ICJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_ICJCMRx_JCE_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ICJCMRx_JCE_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_PDEDR_PDED (RW) */
#define RBA_REG_SARADC_PDEDR_PDED_POS                                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_PDEDR_PDED_LEN                                      RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_ICDRx_CDATA (RO) */
#define RBA_REG_SARADC_ICDRx_CDATA_POS                                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ICDRx_CDATA_LEN                                     RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_ICDRx_RESULT (RW) */
#define RBA_REG_SARADC_ICDRx_RESULT_POS                                    RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_ICDRx_RESULT_LEN                                    RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_ICDRx_OVERW (RW) */
#define RBA_REG_SARADC_ICDRx_OVERW_POS                                     RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_ICDRx_OVERW_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_ICDRx_VALID (RW) */
#define RBA_REG_SARADC_ICDRx_VALID_POS                                     RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_ICDRx_VALID_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_ICDRx_FCERR (RW) */
#define RBA_REG_SARADC_ICDRx_FCERR_POS                                     RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_ICDRx_FCERR_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_ICDRx_CTSEL (RW) */
#define RBA_REG_SARADC_ICDRx_CTSEL_POS                                     RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_ICDRx_CTSEL_LEN                                     RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_ICDRx_PCE (RW) */
#define RBA_REG_SARADC_ICDRx_PCE_POS                                       RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_ICDRx_PCE_LEN                                       RBA_REG_SARADC_UL(1)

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

/* RBA_REG_SARADC_ICAWORRx_AWOR_CH (W1C) */
#define RBA_REG_SARADC_ICAWORRx_AWOR_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ICAWORRx_AWOR_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_TCIPR_EOC_CH (W1C) */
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

/* RBA_REG_SARADC_TCWSELRx_WSEL_CHH (RW) */
#define RBA_REG_SARADC_TCWSELRx_WSEL_CHH_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_TCWSELRx_WSEL_CHH_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_TCWSELRx_WSEL_CHG (RW) */
#define RBA_REG_SARADC_TCWSELRx_WSEL_CHG_POS                               RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_TCWSELRx_WSEL_CHG_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_TCWSELRx_WSEL_CHF (RW) */
#define RBA_REG_SARADC_TCWSELRx_WSEL_CHF_POS                               RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_TCWSELRx_WSEL_CHF_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_TCWSELRx_WSEL_CHE (RW) */
#define RBA_REG_SARADC_TCWSELRx_WSEL_CHE_POS                               RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_TCWSELRx_WSEL_CHE_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_TCWSELRx_WSEL_CHD (RW) */
#define RBA_REG_SARADC_TCWSELRx_WSEL_CHD_POS                               RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_TCWSELRx_WSEL_CHD_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_TCWSELRx_WSEL_CHC (RW) */
#define RBA_REG_SARADC_TCWSELRx_WSEL_CHC_POS                               RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_TCWSELRx_WSEL_CHC_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_TCWSELRx_WSEL_CHB (RW) */
#define RBA_REG_SARADC_TCWSELRx_WSEL_CHB_POS                               RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_TCWSELRx_WSEL_CHB_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_TCWSELRx_WSEL_CHA (RW) */
#define RBA_REG_SARADC_TCWSELRx_WSEL_CHA_POS                               RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_TCWSELRx_WSEL_CHA_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_TCWENR_WEN_CH (RW) */
#define RBA_REG_SARADC_TCWENR_WEN_CH_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_TCWENR_WEN_CH_LEN                                   RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_TCAWORR_AWOR_CH (W1C) */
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

/* RBA_REG_SARADC_TCDR96_127x_CDATA (RO) */
#define RBA_REG_SARADC_TCDR96_127x_CDATA_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_TCDR96_127x_CDATA_LEN                               RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_TCDR96_127x_RESULT (RW) */
#define RBA_REG_SARADC_TCDR96_127x_RESULT_POS                              RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_TCDR96_127x_RESULT_LEN                              RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_TCDR96_127x_OVERW (RW) */
#define RBA_REG_SARADC_TCDR96_127x_OVERW_POS                               RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_TCDR96_127x_OVERW_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_TCDR96_127x_VALID (RW) */
#define RBA_REG_SARADC_TCDR96_127x_VALID_POS                               RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_TCDR96_127x_VALID_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_TCDR96_127x_FCERR (RW) */
#define RBA_REG_SARADC_TCDR96_127x_FCERR_POS                               RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_TCDR96_127x_FCERR_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_TCDR96_127x_CTSEL (RW) */
#define RBA_REG_SARADC_TCDR96_127x_CTSEL_POS                               RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_TCDR96_127x_CTSEL_LEN                               RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_TCDR96_127x_PCE (RW) */
#define RBA_REG_SARADC_TCDR96_127x_PCE_POS                                 RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_TCDR96_127x_PCE_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_ECDSD_DSD (RW) */
#define RBA_REG_SARADC_ECDSD_DSD_POS                                       RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ECDSD_DSD_LEN                                       RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_ECIPRx_EOC_CH (W1C) */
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

/* RBA_REG_SARADC_ECWSELRx_WSEL_CHH (RW) */
#define RBA_REG_SARADC_ECWSELRx_WSEL_CHH_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ECWSELRx_WSEL_CHH_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ECWSELRx_WSEL_CHG (RW) */
#define RBA_REG_SARADC_ECWSELRx_WSEL_CHG_POS                               RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_ECWSELRx_WSEL_CHG_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ECWSELRx_WSEL_CHF (RW) */
#define RBA_REG_SARADC_ECWSELRx_WSEL_CHF_POS                               RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_ECWSELRx_WSEL_CHF_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ECWSELRx_WSEL_CHE (RW) */
#define RBA_REG_SARADC_ECWSELRx_WSEL_CHE_POS                               RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_ECWSELRx_WSEL_CHE_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ECWSELRx_WSEL_CHD (RW) */
#define RBA_REG_SARADC_ECWSELRx_WSEL_CHD_POS                               RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_ECWSELRx_WSEL_CHD_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ECWSELRx_WSEL_CHC (RW) */
#define RBA_REG_SARADC_ECWSELRx_WSEL_CHC_POS                               RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_ECWSELRx_WSEL_CHC_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ECWSELRx_WSEL_CHB (RW) */
#define RBA_REG_SARADC_ECWSELRx_WSEL_CHB_POS                               RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_ECWSELRx_WSEL_CHB_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ECWSELRx_WSEL_CHA (RW) */
#define RBA_REG_SARADC_ECWSELRx_WSEL_CHA_POS                               RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_ECWSELRx_WSEL_CHA_LEN                               RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_ECWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_ECWENRx_WEN_CH_POS                                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ECWENRx_WEN_CH_LEN                                  RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_ECAWORRx_AWOR_CH (W1C) */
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

/* RBA_REG_SARADC_ECDR128_255x_CDATA (RO) */
#define RBA_REG_SARADC_ECDR128_255x_CDATA_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_ECDR128_255x_CDATA_LEN                              RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_ECDR128_255x_RESULT (RW) */
#define RBA_REG_SARADC_ECDR128_255x_RESULT_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_ECDR128_255x_RESULT_LEN                             RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_ECDR128_255x_OVERW (RW) */
#define RBA_REG_SARADC_ECDR128_255x_OVERW_POS                              RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_ECDR128_255x_OVERW_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_ECDR128_255x_VALID (RW) */
#define RBA_REG_SARADC_ECDR128_255x_VALID_POS                              RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_ECDR128_255x_VALID_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_ECDR128_255x_FCERR (RW) */
#define RBA_REG_SARADC_ECDR128_255x_FCERR_POS                              RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_ECDR128_255x_FCERR_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_ECDR128_255x_CTSEL (RW) */
#define RBA_REG_SARADC_ECDR128_255x_CTSEL_POS                              RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_ECDR128_255x_CTSEL_LEN                              RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_ECDR128_255x_PCE (RW) */
#define RBA_REG_SARADC_ECDR128_255x_PCE_POS                                RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_ECDR128_255x_PCE_LEN                                RBA_REG_SARADC_UL(1)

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

/* RBA_REG_SARADC_0_ISR_CTUTRGERR (W1C) */
#define RBA_REG_SARADC_0_ISR_CTUTRGERR_POS                                 RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_0_ISR_CTUTRGERR_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_ICIPRx_EOC_CH (W1C) */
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

/* RBA_REG_SARADC_0_CTRx_CRES (RW) */
#define RBA_REG_SARADC_0_CTRx_CRES_POS                                     RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_0_CTRx_CRES_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_ICNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_0_ICNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ICNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_ICJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_0_ICJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ICJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_PDEDR_PDED (RW) */
#define RBA_REG_SARADC_0_PDEDR_PDED_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_PDEDR_PDED_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_0_ICDRx_CDATA (RO) */
#define RBA_REG_SARADC_0_ICDRx_CDATA_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ICDRx_CDATA_LEN                                   RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_0_ICDRx_RESULT (RW) */
#define RBA_REG_SARADC_0_ICDRx_RESULT_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_0_ICDRx_RESULT_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_0_ICDRx_OVERW (RW) */
#define RBA_REG_SARADC_0_ICDRx_OVERW_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_0_ICDRx_OVERW_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_ICDRx_VALID (RW) */
#define RBA_REG_SARADC_0_ICDRx_VALID_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_0_ICDRx_VALID_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_ICDRx_FCERR (RW) */
#define RBA_REG_SARADC_0_ICDRx_FCERR_POS                                   RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_0_ICDRx_FCERR_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_ICDRx_CTSEL (RW) */
#define RBA_REG_SARADC_0_ICDRx_CTSEL_POS                                   RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_0_ICDRx_CTSEL_LEN                                   RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_0_ICDRx_PCE (RW) */
#define RBA_REG_SARADC_0_ICDRx_PCE_POS                                     RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_0_ICDRx_PCE_LEN                                     RBA_REG_SARADC_UL(1)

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

/* RBA_REG_SARADC_0_ICAWORRx_AWOR_CH (W1C) */
#define RBA_REG_SARADC_0_ICAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ICAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_TCIPR_EOC_CH (W1C) */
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

/* RBA_REG_SARADC_0_TCWSELRx_WSEL_CHH (RW) */
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CHH_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CHH_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_TCWSELRx_WSEL_CHG (RW) */
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CHG_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CHG_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_TCWSELRx_WSEL_CHF (RW) */
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CHF_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CHF_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_TCWSELRx_WSEL_CHE (RW) */
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CHE_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CHE_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_TCWSELRx_WSEL_CHD (RW) */
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CHD_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CHD_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_TCWSELRx_WSEL_CHC (RW) */
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CHC_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CHC_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_TCWSELRx_WSEL_CHB (RW) */
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CHB_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CHB_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_TCWSELRx_WSEL_CHA (RW) */
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CHA_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_0_TCWSELRx_WSEL_CHA_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_TCWENR_WEN_CH (RW) */
#define RBA_REG_SARADC_0_TCWENR_WEN_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_TCWENR_WEN_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_TCAWORR_AWOR_CH (W1C) */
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

/* RBA_REG_SARADC_0_TCDR96_127x_CDATA (RO) */
#define RBA_REG_SARADC_0_TCDR96_127x_CDATA_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_TCDR96_127x_CDATA_LEN                             RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_0_TCDR96_127x_RESULT (RW) */
#define RBA_REG_SARADC_0_TCDR96_127x_RESULT_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_0_TCDR96_127x_RESULT_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_0_TCDR96_127x_OVERW (RW) */
#define RBA_REG_SARADC_0_TCDR96_127x_OVERW_POS                             RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_0_TCDR96_127x_OVERW_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_TCDR96_127x_VALID (RW) */
#define RBA_REG_SARADC_0_TCDR96_127x_VALID_POS                             RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_0_TCDR96_127x_VALID_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_TCDR96_127x_FCERR (RW) */
#define RBA_REG_SARADC_0_TCDR96_127x_FCERR_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_0_TCDR96_127x_FCERR_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_TCDR96_127x_CTSEL (RW) */
#define RBA_REG_SARADC_0_TCDR96_127x_CTSEL_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_0_TCDR96_127x_CTSEL_LEN                             RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_0_TCDR96_127x_PCE (RW) */
#define RBA_REG_SARADC_0_TCDR96_127x_PCE_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_0_TCDR96_127x_PCE_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_ECDSD_DSD (RW) */
#define RBA_REG_SARADC_0_ECDSD_DSD_POS                                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ECDSD_DSD_LEN                                     RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_0_ECIPRx_EOC_CH (W1C) */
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

/* RBA_REG_SARADC_0_ECWSELRx_WSEL_CHH (RW) */
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CHH_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CHH_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ECWSELRx_WSEL_CHG (RW) */
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CHG_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CHG_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ECWSELRx_WSEL_CHF (RW) */
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CHF_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CHF_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ECWSELRx_WSEL_CHE (RW) */
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CHE_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CHE_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ECWSELRx_WSEL_CHD (RW) */
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CHD_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CHD_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ECWSELRx_WSEL_CHC (RW) */
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CHC_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CHC_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ECWSELRx_WSEL_CHB (RW) */
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CHB_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CHB_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ECWSELRx_WSEL_CHA (RW) */
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CHA_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_0_ECWSELRx_WSEL_CHA_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_0_ECWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_0_ECWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ECWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_0_ECAWORRx_AWOR_CH (W1C) */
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

/* RBA_REG_SARADC_0_ECDR128_255x_CDATA (RO) */
#define RBA_REG_SARADC_0_ECDR128_255x_CDATA_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_0_ECDR128_255x_CDATA_LEN                            RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_0_ECDR128_255x_RESULT (RW) */
#define RBA_REG_SARADC_0_ECDR128_255x_RESULT_POS                           RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_0_ECDR128_255x_RESULT_LEN                           RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_0_ECDR128_255x_OVERW (RW) */
#define RBA_REG_SARADC_0_ECDR128_255x_OVERW_POS                            RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_0_ECDR128_255x_OVERW_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_ECDR128_255x_VALID (RW) */
#define RBA_REG_SARADC_0_ECDR128_255x_VALID_POS                            RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_0_ECDR128_255x_VALID_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_ECDR128_255x_FCERR (RW) */
#define RBA_REG_SARADC_0_ECDR128_255x_FCERR_POS                            RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_0_ECDR128_255x_FCERR_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_0_ECDR128_255x_CTSEL (RW) */
#define RBA_REG_SARADC_0_ECDR128_255x_CTSEL_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_0_ECDR128_255x_CTSEL_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_0_ECDR128_255x_PCE (RW) */
#define RBA_REG_SARADC_0_ECDR128_255x_PCE_POS                              RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_0_ECDR128_255x_PCE_LEN                              RBA_REG_SARADC_UL(1)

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

/* RBA_REG_SARADC_1_ISR_CTUTRGERR (W1C) */
#define RBA_REG_SARADC_1_ISR_CTUTRGERR_POS                                 RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_1_ISR_CTUTRGERR_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_ICIPRx_EOC_CH (W1C) */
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

/* RBA_REG_SARADC_1_CTRx_CRES (RW) */
#define RBA_REG_SARADC_1_CTRx_CRES_POS                                     RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_1_CTRx_CRES_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_ICNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_1_ICNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ICNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_ICJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_1_ICJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ICJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_PDEDR_PDED (RW) */
#define RBA_REG_SARADC_1_PDEDR_PDED_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_PDEDR_PDED_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_1_ICDRx_CDATA (RO) */
#define RBA_REG_SARADC_1_ICDRx_CDATA_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ICDRx_CDATA_LEN                                   RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_1_ICDRx_RESULT (RW) */
#define RBA_REG_SARADC_1_ICDRx_RESULT_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_1_ICDRx_RESULT_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_1_ICDRx_OVERW (RW) */
#define RBA_REG_SARADC_1_ICDRx_OVERW_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_1_ICDRx_OVERW_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_ICDRx_VALID (RW) */
#define RBA_REG_SARADC_1_ICDRx_VALID_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_1_ICDRx_VALID_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_ICDRx_FCERR (RW) */
#define RBA_REG_SARADC_1_ICDRx_FCERR_POS                                   RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_1_ICDRx_FCERR_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_ICDRx_CTSEL (RW) */
#define RBA_REG_SARADC_1_ICDRx_CTSEL_POS                                   RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_1_ICDRx_CTSEL_LEN                                   RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_1_ICDRx_PCE (RW) */
#define RBA_REG_SARADC_1_ICDRx_PCE_POS                                     RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_1_ICDRx_PCE_LEN                                     RBA_REG_SARADC_UL(1)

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

/* RBA_REG_SARADC_1_ICAWORRx_AWOR_CH (W1C) */
#define RBA_REG_SARADC_1_ICAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ICAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_TCIPR_EOC_CH (W1C) */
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

/* RBA_REG_SARADC_1_TCWSELRx_WSEL_CHH (RW) */
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CHH_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CHH_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_TCWSELRx_WSEL_CHG (RW) */
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CHG_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CHG_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_TCWSELRx_WSEL_CHF (RW) */
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CHF_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CHF_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_TCWSELRx_WSEL_CHE (RW) */
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CHE_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CHE_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_TCWSELRx_WSEL_CHD (RW) */
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CHD_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CHD_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_TCWSELRx_WSEL_CHC (RW) */
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CHC_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CHC_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_TCWSELRx_WSEL_CHB (RW) */
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CHB_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CHB_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_TCWSELRx_WSEL_CHA (RW) */
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CHA_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_1_TCWSELRx_WSEL_CHA_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_TCWENR_WEN_CH (RW) */
#define RBA_REG_SARADC_1_TCWENR_WEN_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_TCWENR_WEN_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_TCAWORR_AWOR_CH (W1C) */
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

/* RBA_REG_SARADC_1_TCDR96_127x_CDATA (RO) */
#define RBA_REG_SARADC_1_TCDR96_127x_CDATA_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_TCDR96_127x_CDATA_LEN                             RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_1_TCDR96_127x_RESULT (RW) */
#define RBA_REG_SARADC_1_TCDR96_127x_RESULT_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_1_TCDR96_127x_RESULT_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_1_TCDR96_127x_OVERW (RW) */
#define RBA_REG_SARADC_1_TCDR96_127x_OVERW_POS                             RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_1_TCDR96_127x_OVERW_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_TCDR96_127x_VALID (RW) */
#define RBA_REG_SARADC_1_TCDR96_127x_VALID_POS                             RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_1_TCDR96_127x_VALID_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_TCDR96_127x_FCERR (RW) */
#define RBA_REG_SARADC_1_TCDR96_127x_FCERR_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_1_TCDR96_127x_FCERR_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_TCDR96_127x_CTSEL (RW) */
#define RBA_REG_SARADC_1_TCDR96_127x_CTSEL_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_1_TCDR96_127x_CTSEL_LEN                             RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_1_TCDR96_127x_PCE (RW) */
#define RBA_REG_SARADC_1_TCDR96_127x_PCE_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_1_TCDR96_127x_PCE_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_ECDSD_DSD (RW) */
#define RBA_REG_SARADC_1_ECDSD_DSD_POS                                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ECDSD_DSD_LEN                                     RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_1_ECIPRx_EOC_CH (W1C) */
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

/* RBA_REG_SARADC_1_ECWSELRx_WSEL_CHH (RW) */
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CHH_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CHH_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ECWSELRx_WSEL_CHG (RW) */
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CHG_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CHG_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ECWSELRx_WSEL_CHF (RW) */
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CHF_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CHF_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ECWSELRx_WSEL_CHE (RW) */
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CHE_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CHE_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ECWSELRx_WSEL_CHD (RW) */
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CHD_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CHD_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ECWSELRx_WSEL_CHC (RW) */
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CHC_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CHC_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ECWSELRx_WSEL_CHB (RW) */
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CHB_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CHB_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ECWSELRx_WSEL_CHA (RW) */
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CHA_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_1_ECWSELRx_WSEL_CHA_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_1_ECWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_1_ECWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ECWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_1_ECAWORRx_AWOR_CH (W1C) */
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

/* RBA_REG_SARADC_1_ECDR128_255x_CDATA (RO) */
#define RBA_REG_SARADC_1_ECDR128_255x_CDATA_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_1_ECDR128_255x_CDATA_LEN                            RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_1_ECDR128_255x_RESULT (RW) */
#define RBA_REG_SARADC_1_ECDR128_255x_RESULT_POS                           RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_1_ECDR128_255x_RESULT_LEN                           RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_1_ECDR128_255x_OVERW (RW) */
#define RBA_REG_SARADC_1_ECDR128_255x_OVERW_POS                            RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_1_ECDR128_255x_OVERW_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_ECDR128_255x_VALID (RW) */
#define RBA_REG_SARADC_1_ECDR128_255x_VALID_POS                            RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_1_ECDR128_255x_VALID_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_ECDR128_255x_FCERR (RW) */
#define RBA_REG_SARADC_1_ECDR128_255x_FCERR_POS                            RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_1_ECDR128_255x_FCERR_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_1_ECDR128_255x_CTSEL (RW) */
#define RBA_REG_SARADC_1_ECDR128_255x_CTSEL_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_1_ECDR128_255x_CTSEL_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_1_ECDR128_255x_PCE (RW) */
#define RBA_REG_SARADC_1_ECDR128_255x_PCE_POS                              RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_1_ECDR128_255x_PCE_LEN                              RBA_REG_SARADC_UL(1)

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

/* RBA_REG_SARADC_2_ISR_CTUTRGERR (W1C) */
#define RBA_REG_SARADC_2_ISR_CTUTRGERR_POS                                 RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_2_ISR_CTUTRGERR_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_ICIPRx_EOC_CH (W1C) */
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

/* RBA_REG_SARADC_2_CTRx_CRES (RW) */
#define RBA_REG_SARADC_2_CTRx_CRES_POS                                     RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_2_CTRx_CRES_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_ICNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_2_ICNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ICNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_ICJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_2_ICJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ICJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_PDEDR_PDED (RW) */
#define RBA_REG_SARADC_2_PDEDR_PDED_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_PDEDR_PDED_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_2_ICDRx_CDATA (RO) */
#define RBA_REG_SARADC_2_ICDRx_CDATA_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ICDRx_CDATA_LEN                                   RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_2_ICDRx_RESULT (RW) */
#define RBA_REG_SARADC_2_ICDRx_RESULT_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_2_ICDRx_RESULT_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_2_ICDRx_OVERW (RW) */
#define RBA_REG_SARADC_2_ICDRx_OVERW_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_2_ICDRx_OVERW_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_ICDRx_VALID (RW) */
#define RBA_REG_SARADC_2_ICDRx_VALID_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_2_ICDRx_VALID_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_ICDRx_FCERR (RW) */
#define RBA_REG_SARADC_2_ICDRx_FCERR_POS                                   RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_2_ICDRx_FCERR_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_ICDRx_CTSEL (RW) */
#define RBA_REG_SARADC_2_ICDRx_CTSEL_POS                                   RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_2_ICDRx_CTSEL_LEN                                   RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_2_ICDRx_PCE (RW) */
#define RBA_REG_SARADC_2_ICDRx_PCE_POS                                     RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_2_ICDRx_PCE_LEN                                     RBA_REG_SARADC_UL(1)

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

/* RBA_REG_SARADC_2_ICAWORRx_AWOR_CH (W1C) */
#define RBA_REG_SARADC_2_ICAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ICAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_TCIPR_EOC_CH (W1C) */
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

/* RBA_REG_SARADC_2_TCWSELRx_WSEL_CHH (RW) */
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CHH_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CHH_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_TCWSELRx_WSEL_CHG (RW) */
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CHG_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CHG_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_TCWSELRx_WSEL_CHF (RW) */
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CHF_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CHF_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_TCWSELRx_WSEL_CHE (RW) */
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CHE_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CHE_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_TCWSELRx_WSEL_CHD (RW) */
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CHD_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CHD_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_TCWSELRx_WSEL_CHC (RW) */
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CHC_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CHC_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_TCWSELRx_WSEL_CHB (RW) */
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CHB_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CHB_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_TCWSELRx_WSEL_CHA (RW) */
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CHA_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_2_TCWSELRx_WSEL_CHA_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_TCWENR_WEN_CH (RW) */
#define RBA_REG_SARADC_2_TCWENR_WEN_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_TCWENR_WEN_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_TCAWORR_AWOR_CH (W1C) */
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

/* RBA_REG_SARADC_2_TCDR96_127x_CDATA (RO) */
#define RBA_REG_SARADC_2_TCDR96_127x_CDATA_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_TCDR96_127x_CDATA_LEN                             RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_2_TCDR96_127x_RESULT (RW) */
#define RBA_REG_SARADC_2_TCDR96_127x_RESULT_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_2_TCDR96_127x_RESULT_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_2_TCDR96_127x_OVERW (RW) */
#define RBA_REG_SARADC_2_TCDR96_127x_OVERW_POS                             RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_2_TCDR96_127x_OVERW_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_TCDR96_127x_VALID (RW) */
#define RBA_REG_SARADC_2_TCDR96_127x_VALID_POS                             RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_2_TCDR96_127x_VALID_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_TCDR96_127x_FCERR (RW) */
#define RBA_REG_SARADC_2_TCDR96_127x_FCERR_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_2_TCDR96_127x_FCERR_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_TCDR96_127x_CTSEL (RW) */
#define RBA_REG_SARADC_2_TCDR96_127x_CTSEL_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_2_TCDR96_127x_CTSEL_LEN                             RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_2_TCDR96_127x_PCE (RW) */
#define RBA_REG_SARADC_2_TCDR96_127x_PCE_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_2_TCDR96_127x_PCE_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_ECDSD_DSD (RW) */
#define RBA_REG_SARADC_2_ECDSD_DSD_POS                                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ECDSD_DSD_LEN                                     RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_2_ECIPRx_EOC_CH (W1C) */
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

/* RBA_REG_SARADC_2_ECWSELRx_WSEL_CHH (RW) */
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CHH_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CHH_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ECWSELRx_WSEL_CHG (RW) */
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CHG_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CHG_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ECWSELRx_WSEL_CHF (RW) */
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CHF_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CHF_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ECWSELRx_WSEL_CHE (RW) */
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CHE_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CHE_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ECWSELRx_WSEL_CHD (RW) */
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CHD_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CHD_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ECWSELRx_WSEL_CHC (RW) */
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CHC_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CHC_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ECWSELRx_WSEL_CHB (RW) */
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CHB_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CHB_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ECWSELRx_WSEL_CHA (RW) */
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CHA_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_2_ECWSELRx_WSEL_CHA_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_2_ECWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_2_ECWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ECWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_2_ECAWORRx_AWOR_CH (W1C) */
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

/* RBA_REG_SARADC_2_ECDR128_255x_CDATA (RO) */
#define RBA_REG_SARADC_2_ECDR128_255x_CDATA_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_2_ECDR128_255x_CDATA_LEN                            RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_2_ECDR128_255x_RESULT (RW) */
#define RBA_REG_SARADC_2_ECDR128_255x_RESULT_POS                           RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_2_ECDR128_255x_RESULT_LEN                           RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_2_ECDR128_255x_OVERW (RW) */
#define RBA_REG_SARADC_2_ECDR128_255x_OVERW_POS                            RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_2_ECDR128_255x_OVERW_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_ECDR128_255x_VALID (RW) */
#define RBA_REG_SARADC_2_ECDR128_255x_VALID_POS                            RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_2_ECDR128_255x_VALID_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_ECDR128_255x_FCERR (RW) */
#define RBA_REG_SARADC_2_ECDR128_255x_FCERR_POS                            RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_2_ECDR128_255x_FCERR_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_2_ECDR128_255x_CTSEL (RW) */
#define RBA_REG_SARADC_2_ECDR128_255x_CTSEL_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_2_ECDR128_255x_CTSEL_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_2_ECDR128_255x_PCE (RW) */
#define RBA_REG_SARADC_2_ECDR128_255x_PCE_POS                              RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_2_ECDR128_255x_PCE_LEN                              RBA_REG_SARADC_UL(1)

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

/* RBA_REG_SARADC_3_ISR_CTUTRGERR (W1C) */
#define RBA_REG_SARADC_3_ISR_CTUTRGERR_POS                                 RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_3_ISR_CTUTRGERR_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_ICIPRx_EOC_CH (W1C) */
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

/* RBA_REG_SARADC_3_CTRx_CRES (RW) */
#define RBA_REG_SARADC_3_CTRx_CRES_POS                                     RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_3_CTRx_CRES_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_ICNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_3_ICNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ICNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_ICJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_3_ICJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ICJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_PDEDR_PDED (RW) */
#define RBA_REG_SARADC_3_PDEDR_PDED_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_PDEDR_PDED_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_3_ICDRx_CDATA (RO) */
#define RBA_REG_SARADC_3_ICDRx_CDATA_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ICDRx_CDATA_LEN                                   RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_3_ICDRx_RESULT (RW) */
#define RBA_REG_SARADC_3_ICDRx_RESULT_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_3_ICDRx_RESULT_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_3_ICDRx_OVERW (RW) */
#define RBA_REG_SARADC_3_ICDRx_OVERW_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_3_ICDRx_OVERW_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_ICDRx_VALID (RW) */
#define RBA_REG_SARADC_3_ICDRx_VALID_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_3_ICDRx_VALID_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_ICDRx_FCERR (RW) */
#define RBA_REG_SARADC_3_ICDRx_FCERR_POS                                   RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_3_ICDRx_FCERR_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_ICDRx_CTSEL (RW) */
#define RBA_REG_SARADC_3_ICDRx_CTSEL_POS                                   RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_3_ICDRx_CTSEL_LEN                                   RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_3_ICDRx_PCE (RW) */
#define RBA_REG_SARADC_3_ICDRx_PCE_POS                                     RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_3_ICDRx_PCE_LEN                                     RBA_REG_SARADC_UL(1)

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

/* RBA_REG_SARADC_3_ICAWORRx_AWOR_CH (W1C) */
#define RBA_REG_SARADC_3_ICAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ICAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_TCIPR_EOC_CH (W1C) */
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

/* RBA_REG_SARADC_3_TCWSELRx_WSEL_CHH (RW) */
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CHH_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CHH_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_TCWSELRx_WSEL_CHG (RW) */
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CHG_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CHG_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_TCWSELRx_WSEL_CHF (RW) */
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CHF_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CHF_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_TCWSELRx_WSEL_CHE (RW) */
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CHE_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CHE_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_TCWSELRx_WSEL_CHD (RW) */
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CHD_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CHD_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_TCWSELRx_WSEL_CHC (RW) */
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CHC_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CHC_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_TCWSELRx_WSEL_CHB (RW) */
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CHB_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CHB_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_TCWSELRx_WSEL_CHA (RW) */
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CHA_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_3_TCWSELRx_WSEL_CHA_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_TCWENR_WEN_CH (RW) */
#define RBA_REG_SARADC_3_TCWENR_WEN_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_TCWENR_WEN_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_TCAWORR_AWOR_CH (W1C) */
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

/* RBA_REG_SARADC_3_TCDR96_127x_CDATA (RO) */
#define RBA_REG_SARADC_3_TCDR96_127x_CDATA_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_TCDR96_127x_CDATA_LEN                             RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_3_TCDR96_127x_RESULT (RW) */
#define RBA_REG_SARADC_3_TCDR96_127x_RESULT_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_3_TCDR96_127x_RESULT_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_3_TCDR96_127x_OVERW (RW) */
#define RBA_REG_SARADC_3_TCDR96_127x_OVERW_POS                             RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_3_TCDR96_127x_OVERW_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_TCDR96_127x_VALID (RW) */
#define RBA_REG_SARADC_3_TCDR96_127x_VALID_POS                             RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_3_TCDR96_127x_VALID_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_TCDR96_127x_FCERR (RW) */
#define RBA_REG_SARADC_3_TCDR96_127x_FCERR_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_3_TCDR96_127x_FCERR_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_TCDR96_127x_CTSEL (RW) */
#define RBA_REG_SARADC_3_TCDR96_127x_CTSEL_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_3_TCDR96_127x_CTSEL_LEN                             RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_3_TCDR96_127x_PCE (RW) */
#define RBA_REG_SARADC_3_TCDR96_127x_PCE_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_3_TCDR96_127x_PCE_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_ECDSD_DSD (RW) */
#define RBA_REG_SARADC_3_ECDSD_DSD_POS                                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ECDSD_DSD_LEN                                     RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_3_ECIPRx_EOC_CH (W1C) */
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

/* RBA_REG_SARADC_3_ECWSELRx_WSEL_CHH (RW) */
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CHH_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CHH_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ECWSELRx_WSEL_CHG (RW) */
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CHG_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CHG_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ECWSELRx_WSEL_CHF (RW) */
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CHF_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CHF_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ECWSELRx_WSEL_CHE (RW) */
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CHE_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CHE_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ECWSELRx_WSEL_CHD (RW) */
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CHD_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CHD_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ECWSELRx_WSEL_CHC (RW) */
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CHC_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CHC_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ECWSELRx_WSEL_CHB (RW) */
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CHB_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CHB_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ECWSELRx_WSEL_CHA (RW) */
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CHA_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_3_ECWSELRx_WSEL_CHA_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_3_ECWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_3_ECWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ECWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_3_ECAWORRx_AWOR_CH (W1C) */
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

/* RBA_REG_SARADC_3_ECDR128_255x_CDATA (RO) */
#define RBA_REG_SARADC_3_ECDR128_255x_CDATA_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_3_ECDR128_255x_CDATA_LEN                            RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_3_ECDR128_255x_RESULT (RW) */
#define RBA_REG_SARADC_3_ECDR128_255x_RESULT_POS                           RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_3_ECDR128_255x_RESULT_LEN                           RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_3_ECDR128_255x_OVERW (RW) */
#define RBA_REG_SARADC_3_ECDR128_255x_OVERW_POS                            RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_3_ECDR128_255x_OVERW_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_ECDR128_255x_VALID (RW) */
#define RBA_REG_SARADC_3_ECDR128_255x_VALID_POS                            RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_3_ECDR128_255x_VALID_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_ECDR128_255x_FCERR (RW) */
#define RBA_REG_SARADC_3_ECDR128_255x_FCERR_POS                            RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_3_ECDR128_255x_FCERR_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_3_ECDR128_255x_CTSEL (RW) */
#define RBA_REG_SARADC_3_ECDR128_255x_CTSEL_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_3_ECDR128_255x_CTSEL_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_3_ECDR128_255x_PCE (RW) */
#define RBA_REG_SARADC_3_ECDR128_255x_PCE_POS                              RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_3_ECDR128_255x_PCE_LEN                              RBA_REG_SARADC_UL(1)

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

/* RBA_REG_SARADC_B_ISR_CTUTRGERR (W1C) */
#define RBA_REG_SARADC_B_ISR_CTUTRGERR_POS                                 RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_B_ISR_CTUTRGERR_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_ICIPRx_EOC_CH (W1C) */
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

/* RBA_REG_SARADC_B_CTRx_CRES (RW) */
#define RBA_REG_SARADC_B_CTRx_CRES_POS                                     RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_B_CTRx_CRES_LEN                                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_ICNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_B_ICNCMRx_NCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ICNCMRx_NCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_ICJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_B_ICJCMRx_JCE_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ICJCMRx_JCE_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_PDEDR_PDED (RW) */
#define RBA_REG_SARADC_B_PDEDR_PDED_POS                                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_PDEDR_PDED_LEN                                    RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_B_ICDRx_CDATA (RO) */
#define RBA_REG_SARADC_B_ICDRx_CDATA_POS                                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ICDRx_CDATA_LEN                                   RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_B_ICDRx_RESULT (RW) */
#define RBA_REG_SARADC_B_ICDRx_RESULT_POS                                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_B_ICDRx_RESULT_LEN                                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_B_ICDRx_OVERW (RW) */
#define RBA_REG_SARADC_B_ICDRx_OVERW_POS                                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_B_ICDRx_OVERW_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_ICDRx_VALID (RW) */
#define RBA_REG_SARADC_B_ICDRx_VALID_POS                                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_B_ICDRx_VALID_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_ICDRx_FCERR (RW) */
#define RBA_REG_SARADC_B_ICDRx_FCERR_POS                                   RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_B_ICDRx_FCERR_LEN                                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_ICDRx_CTSEL (RW) */
#define RBA_REG_SARADC_B_ICDRx_CTSEL_POS                                   RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_B_ICDRx_CTSEL_LEN                                   RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_B_ICDRx_PCE (RW) */
#define RBA_REG_SARADC_B_ICDRx_PCE_POS                                     RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_B_ICDRx_PCE_LEN                                     RBA_REG_SARADC_UL(1)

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

/* RBA_REG_SARADC_B_ICAWORRx_AWOR_CH (W1C) */
#define RBA_REG_SARADC_B_ICAWORRx_AWOR_CH_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ICAWORRx_AWOR_CH_LEN                              RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_TCIPR_EOC_CH (W1C) */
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

/* RBA_REG_SARADC_B_TCWSELRx_WSEL_CHH (RW) */
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CHH_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CHH_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_TCWSELRx_WSEL_CHG (RW) */
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CHG_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CHG_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_TCWSELRx_WSEL_CHF (RW) */
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CHF_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CHF_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_TCWSELRx_WSEL_CHE (RW) */
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CHE_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CHE_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_TCWSELRx_WSEL_CHD (RW) */
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CHD_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CHD_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_TCWSELRx_WSEL_CHC (RW) */
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CHC_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CHC_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_TCWSELRx_WSEL_CHB (RW) */
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CHB_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CHB_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_TCWSELRx_WSEL_CHA (RW) */
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CHA_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_B_TCWSELRx_WSEL_CHA_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_TCWENR_WEN_CH (RW) */
#define RBA_REG_SARADC_B_TCWENR_WEN_CH_POS                                 RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_TCWENR_WEN_CH_LEN                                 RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_TCAWORR_AWOR_CH (W1C) */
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

/* RBA_REG_SARADC_B_TCDR96_127x_CDATA (RO) */
#define RBA_REG_SARADC_B_TCDR96_127x_CDATA_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_TCDR96_127x_CDATA_LEN                             RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_B_TCDR96_127x_RESULT (RW) */
#define RBA_REG_SARADC_B_TCDR96_127x_RESULT_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_B_TCDR96_127x_RESULT_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_B_TCDR96_127x_OVERW (RW) */
#define RBA_REG_SARADC_B_TCDR96_127x_OVERW_POS                             RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_B_TCDR96_127x_OVERW_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_TCDR96_127x_VALID (RW) */
#define RBA_REG_SARADC_B_TCDR96_127x_VALID_POS                             RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_B_TCDR96_127x_VALID_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_TCDR96_127x_FCERR (RW) */
#define RBA_REG_SARADC_B_TCDR96_127x_FCERR_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_B_TCDR96_127x_FCERR_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_TCDR96_127x_CTSEL (RW) */
#define RBA_REG_SARADC_B_TCDR96_127x_CTSEL_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_B_TCDR96_127x_CTSEL_LEN                             RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_B_TCDR96_127x_PCE (RW) */
#define RBA_REG_SARADC_B_TCDR96_127x_PCE_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_B_TCDR96_127x_PCE_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_ECDSD_DSD (RW) */
#define RBA_REG_SARADC_B_ECDSD_DSD_POS                                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ECDSD_DSD_LEN                                     RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_B_ECIPRx_EOC_CH (W1C) */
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

/* RBA_REG_SARADC_B_ECWSELRx_WSEL_CHH (RW) */
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CHH_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CHH_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ECWSELRx_WSEL_CHG (RW) */
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CHG_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CHG_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ECWSELRx_WSEL_CHF (RW) */
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CHF_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CHF_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ECWSELRx_WSEL_CHE (RW) */
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CHE_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CHE_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ECWSELRx_WSEL_CHD (RW) */
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CHD_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CHD_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ECWSELRx_WSEL_CHC (RW) */
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CHC_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CHC_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ECWSELRx_WSEL_CHB (RW) */
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CHB_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CHB_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ECWSELRx_WSEL_CHA (RW) */
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CHA_POS                             RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_B_ECWSELRx_WSEL_CHA_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_B_ECWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_B_ECWENRx_WEN_CH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ECWENRx_WEN_CH_LEN                                RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_B_ECAWORRx_AWOR_CH (W1C) */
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

/* RBA_REG_SARADC_B_ECDR128_255x_CDATA (RO) */
#define RBA_REG_SARADC_B_ECDR128_255x_CDATA_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_B_ECDR128_255x_CDATA_LEN                            RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_B_ECDR128_255x_RESULT (RW) */
#define RBA_REG_SARADC_B_ECDR128_255x_RESULT_POS                           RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_B_ECDR128_255x_RESULT_LEN                           RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_B_ECDR128_255x_OVERW (RW) */
#define RBA_REG_SARADC_B_ECDR128_255x_OVERW_POS                            RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_B_ECDR128_255x_OVERW_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_ECDR128_255x_VALID (RW) */
#define RBA_REG_SARADC_B_ECDR128_255x_VALID_POS                            RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_B_ECDR128_255x_VALID_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_ECDR128_255x_FCERR (RW) */
#define RBA_REG_SARADC_B_ECDR128_255x_FCERR_POS                            RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_B_ECDR128_255x_FCERR_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_B_ECDR128_255x_CTSEL (RW) */
#define RBA_REG_SARADC_B_ECDR128_255x_CTSEL_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_B_ECDR128_255x_CTSEL_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_B_ECDR128_255x_PCE (RW) */
#define RBA_REG_SARADC_B_ECDR128_255x_PCE_POS                              RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_B_ECDR128_255x_PCE_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_MCR_PWDN (RW) */
#define RBA_REG_SARADC_10BIT_0_MCR_PWDN_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_MCR_PWDN_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_MCR_EDCSELF (RW) */
#define RBA_REG_SARADC_10BIT_0_MCR_EDCSELF_POS                             RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_10BIT_0_MCR_EDCSELF_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_MCR_FRZ (RW) */
#define RBA_REG_SARADC_10BIT_0_MCR_FRZ_POS                                 RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10BIT_0_MCR_FRZ_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_MCR_ABORT (RW) */
#define RBA_REG_SARADC_10BIT_0_MCR_ABORT_POS                               RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_10BIT_0_MCR_ABORT_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_MCR_ABORTCHAIN (RW) */
#define RBA_REG_SARADC_10BIT_0_MCR_ABORTCHAIN_POS                          RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_10BIT_0_MCR_ABORTCHAIN_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_MCR_JTRGSEL (RW) */
#define RBA_REG_SARADC_10BIT_0_MCR_JTRGSEL_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_0_MCR_JTRGSEL_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_MCR_WTRIGOUT (RW) */
#define RBA_REG_SARADC_10BIT_0_MCR_WTRIGOUT_POS                            RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_10BIT_0_MCR_WTRIGOUT_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_MCR_CTU_MODE (RW) */
#define RBA_REG_SARADC_10BIT_0_MCR_CTU_MODE_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_0_MCR_CTU_MODE_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_MCR_CTUEN (RW) */
#define RBA_REG_SARADC_10BIT_0_MCR_CTUEN_POS                               RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_10BIT_0_MCR_CTUEN_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_MCR_JTRGSEQ (RW) */
#define RBA_REG_SARADC_10BIT_0_MCR_JTRGSEQ_POS                             RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_10BIT_0_MCR_JTRGSEQ_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_MCR_JEDGESEL (RW) */
#define RBA_REG_SARADC_10BIT_0_MCR_JEDGESEL_POS                            RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_0_MCR_JEDGESEL_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10BIT_0_MCR_JTRGEN (RW) */
#define RBA_REG_SARADC_10BIT_0_MCR_JTRGEN_POS                              RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_10BIT_0_MCR_JTRGEN_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_MCR_JSTART (RW) */
#define RBA_REG_SARADC_10BIT_0_MCR_JSTART_POS                              RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_10BIT_0_MCR_JSTART_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_MCR_NEDGESEL (RW) */
#define RBA_REG_SARADC_10BIT_0_MCR_NEDGESEL_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_0_MCR_NEDGESEL_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10BIT_0_MCR_NTRGEN (RW) */
#define RBA_REG_SARADC_10BIT_0_MCR_NTRGEN_POS                              RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_10BIT_0_MCR_NTRGEN_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_MCR_NSTART (RW) */
#define RBA_REG_SARADC_10BIT_0_MCR_NSTART_POS                              RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10BIT_0_MCR_NSTART_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_MCR_MODE (RW) */
#define RBA_REG_SARADC_10BIT_0_MCR_MODE_POS                                RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_10BIT_0_MCR_MODE_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_MCR_WLSIDE (RW) */
#define RBA_REG_SARADC_10BIT_0_MCR_WLSIDE_POS                              RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_10BIT_0_MCR_WLSIDE_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_MCR_OWREN (RW) */
#define RBA_REG_SARADC_10BIT_0_MCR_OWREN_POS                               RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_10BIT_0_MCR_OWREN_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_MSR_ADCSTATUS (RO) */
#define RBA_REG_SARADC_10BIT_0_MSR_ADCSTATUS_POS                           RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_MSR_ADCSTATUS_LEN                           RBA_REG_SARADC_UL(3)

/* RBA_REG_SARADC_10BIT_0_MSR_CHADDR (RO) */
#define RBA_REG_SARADC_10BIT_0_MSR_CHADDR_POS                              RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_0_MSR_CHADDR_LEN                              RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_10BIT_0_MSR_CTUSTART (RO) */
#define RBA_REG_SARADC_10BIT_0_MSR_CTUSTART_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_0_MSR_CTUSTART_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_MSR_JABORTCHAIN (RO) */
#define RBA_REG_SARADC_10BIT_0_MSR_JABORTCHAIN_POS                         RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_10BIT_0_MSR_JABORTCHAIN_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_MSR_JSTART (RO) */
#define RBA_REG_SARADC_10BIT_0_MSR_JSTART_POS                              RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_10BIT_0_MSR_JSTART_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_MSR_NSTART (RO) */
#define RBA_REG_SARADC_10BIT_0_MSR_NSTART_POS                              RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10BIT_0_MSR_NSTART_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_ISR_NECH (W1C) */
#define RBA_REG_SARADC_10BIT_0_ISR_NECH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_ISR_NECH_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_ISR_NEOC (W1C) */
#define RBA_REG_SARADC_10BIT_0_ISR_NEOC_POS                                RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_10BIT_0_ISR_NEOC_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_ISR_JECH (W1C) */
#define RBA_REG_SARADC_10BIT_0_ISR_JECH_POS                                RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_10BIT_0_ISR_JECH_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_ISR_JEOC (W1C) */
#define RBA_REG_SARADC_10BIT_0_ISR_JEOC_POS                                RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_10BIT_0_ISR_JEOC_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_ISR_EOCTU (W1C) */
#define RBA_REG_SARADC_10BIT_0_ISR_EOCTU_POS                               RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10BIT_0_ISR_EOCTU_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_ISR_CTUTRGERR (W1C) */
#define RBA_REG_SARADC_10BIT_0_ISR_CTUTRGERR_POS                           RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_10BIT_0_ISR_CTUTRGERR_LEN                           RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_ICIPRx_EOC_CH (W1C) */
#define RBA_REG_SARADC_10BIT_0_ICIPRx_EOC_CH_POS                           RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_ICIPRx_EOC_CH_LEN                           RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_0_IMR_MSKNECH (RW) */
#define RBA_REG_SARADC_10BIT_0_IMR_MSKNECH_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_IMR_MSKNECH_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_IMR_MSKNEOC (RW) */
#define RBA_REG_SARADC_10BIT_0_IMR_MSKNEOC_POS                             RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_10BIT_0_IMR_MSKNEOC_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_IMR_MSKJECH (RW) */
#define RBA_REG_SARADC_10BIT_0_IMR_MSKJECH_POS                             RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_10BIT_0_IMR_MSKJECH_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_IMR_MSKJEOC (RW) */
#define RBA_REG_SARADC_10BIT_0_IMR_MSKJEOC_POS                             RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_10BIT_0_IMR_MSKJEOC_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_IMR_MSKEOCTU (RW) */
#define RBA_REG_SARADC_10BIT_0_IMR_MSKEOCTU_POS                            RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10BIT_0_IMR_MSKEOCTU_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_ICIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_10BIT_0_ICIMRx_IM_CH_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_ICIMRx_IM_CH_LEN                            RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG0L (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG0L_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG0L_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG0H (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG0H_POS                             RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG0H_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG1L (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG1L_POS                             RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG1L_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG1H (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG1H_POS                             RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG1H_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG2L (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG2L_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG2L_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG2H (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG2H_POS                             RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG2H_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG3L (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG3L_POS                             RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG3L_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG3H (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG3H_POS                             RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG3H_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG4L (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG4L_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG4L_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG4H (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG4H_POS                             RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG4H_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG5L (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG5L_POS                             RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG5L_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG5H (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG5H_POS                             RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG5H_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG6L (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG6L_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG6L_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG6H (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG6H_POS                             RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG6H_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG7L (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG7L_POS                             RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG7L_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG7H (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG7H_POS                             RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG7H_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG8L (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG8L_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG8L_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG8H (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG8H_POS                             RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG8H_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG9L (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG9L_POS                             RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG9L_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG9H (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG9H_POS                             RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG9H_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG10L (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG10L_POS                            RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG10L_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG10H (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG10H_POS                            RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG10H_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG11L (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG11L_POS                            RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG11L_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG11H (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG11H_POS                            RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG11H_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG12L (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG12L_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG12L_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG12H (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG12H_POS                            RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG12H_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG13L (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG13L_POS                            RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG13L_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG13H (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG13H_POS                            RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG13H_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG14L (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG14L_POS                            RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG14L_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG14H (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG14H_POS                            RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG14H_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG15L (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG15L_POS                            RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG15L_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTISR_WDG15H (W1C) */
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG15H_POS                            RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_10BIT_0_WTISR_WDG15H_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG0L (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG0L_POS                          RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG0L_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG0H (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG0H_POS                          RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG0H_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG1L (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG1L_POS                          RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG1L_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG1H (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG1H_POS                          RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG1H_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG2L (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG2L_POS                          RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG2L_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG2H (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG2H_POS                          RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG2H_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG3L (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG3L_POS                          RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG3L_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG3H (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG3H_POS                          RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG3H_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG4L (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG4L_POS                          RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG4L_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG4H (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG4H_POS                          RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG4H_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG5L (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG5L_POS                          RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG5L_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG5H (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG5H_POS                          RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG5H_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG6L (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG6L_POS                          RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG6L_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG6H (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG6H_POS                          RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG6H_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG7L (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG7L_POS                          RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG7L_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG7H (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG7H_POS                          RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG7H_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG8L (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG8L_POS                          RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG8L_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG8H (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG8H_POS                          RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG8H_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG9L (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG9L_POS                          RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG9L_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG9H (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG9H_POS                          RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG9H_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG10L (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG10L_POS                         RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG10L_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG10H (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG10H_POS                         RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG10H_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG11L (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG11L_POS                         RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG11L_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG11H (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG11H_POS                         RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG11H_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG12L (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG12L_POS                         RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG12L_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG12H (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG12H_POS                         RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG12H_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG13L (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG13L_POS                         RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG13L_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG13H (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG13H_POS                         RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG13H_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG14L (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG14L_POS                         RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG14L_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG14H (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG14H_POS                         RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG14H_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG15L (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG15L_POS                         RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG15L_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG15H (RW) */
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG15H_POS                         RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_10BIT_0_WTIMR_MSKWDG15H_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_DMAE_DMAEN (RW) */
#define RBA_REG_SARADC_10BIT_0_DMAE_DMAEN_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_DMAE_DMAEN_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_DMAE_DCLR (RW) */
#define RBA_REG_SARADC_10BIT_0_DMAE_DCLR_POS                               RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_10BIT_0_DMAE_DCLR_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_ICDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_10BIT_0_ICDSRx_DS_CH_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_ICDSRx_DS_CH_LEN                            RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_0_WTHRHLRAx_THRL (RW) */
#define RBA_REG_SARADC_10BIT_0_WTHRHLRAx_THRL_POS                          RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_WTHRHLRAx_THRL_LEN                          RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_10BIT_0_WTHRHLRAx_THRH (RW) */
#define RBA_REG_SARADC_10BIT_0_WTHRHLRAx_THRH_POS                          RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_0_WTHRHLRAx_THRH_LEN                          RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_10BIT_0_CTRx_INPSAMP (RW) */
#define RBA_REG_SARADC_10BIT_0_CTRx_INPSAMP_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_CTRx_INPSAMP_LEN                            RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_10BIT_0_CTRx_PRECHG (RW) */
#define RBA_REG_SARADC_10BIT_0_CTRx_PRECHG_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_0_CTRx_PRECHG_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_CTRx_CRES (RW) */
#define RBA_REG_SARADC_10BIT_0_CTRx_CRES_POS                               RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_10BIT_0_CTRx_CRES_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_ICNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_10BIT_0_ICNCMRx_NCE_CH_POS                          RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_ICNCMRx_NCE_CH_LEN                          RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_0_ICJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_10BIT_0_ICJCMRx_JCE_CH_POS                          RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_ICJCMRx_JCE_CH_LEN                          RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_0_PDEDR_PDED (RW) */
#define RBA_REG_SARADC_10BIT_0_PDEDR_PDED_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_PDEDR_PDED_LEN                              RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_10BIT_0_ICDRx_CDATA (RO) */
#define RBA_REG_SARADC_10BIT_0_ICDRx_CDATA_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_ICDRx_CDATA_LEN                             RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_10BIT_0_ICDRx_RESULT (RW) */
#define RBA_REG_SARADC_10BIT_0_ICDRx_RESULT_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_0_ICDRx_RESULT_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10BIT_0_ICDRx_OVERW (RW) */
#define RBA_REG_SARADC_10BIT_0_ICDRx_OVERW_POS                             RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_10BIT_0_ICDRx_OVERW_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_ICDRx_VALID (RW) */
#define RBA_REG_SARADC_10BIT_0_ICDRx_VALID_POS                             RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_10BIT_0_ICDRx_VALID_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_ICDRx_FCERR (RW) */
#define RBA_REG_SARADC_10BIT_0_ICDRx_FCERR_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_0_ICDRx_FCERR_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_ICDRx_CTSEL (RW) */
#define RBA_REG_SARADC_10BIT_0_ICDRx_CTSEL_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_0_ICDRx_CTSEL_LEN                             RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10BIT_0_ICDRx_PCE (RW) */
#define RBA_REG_SARADC_10BIT_0_ICDRx_PCE_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10BIT_0_ICDRx_PCE_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_WTHRHLRB4_15x_THRL (RW) */
#define RBA_REG_SARADC_10BIT_0_WTHRHLRB4_15x_THRL_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_WTHRHLRB4_15x_THRL_LEN                      RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_10BIT_0_WTHRHLRB4_15x_THRH (RW) */
#define RBA_REG_SARADC_10BIT_0_WTHRHLRB4_15x_THRH_POS                      RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_0_WTHRHLRB4_15x_THRH_LEN                      RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_10BIT_0_ICWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_10BIT_0_ICWSELRx_WSEL_CH0_POS                       RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_ICWSELRx_WSEL_CH0_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_ICWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_10BIT_0_ICWSELRx_WSEL_CH1_POS                       RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10BIT_0_ICWSELRx_WSEL_CH1_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_ICWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_10BIT_0_ICWSELRx_WSEL_CH2_POS                       RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_0_ICWSELRx_WSEL_CH2_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_ICWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_10BIT_0_ICWSELRx_WSEL_CH3_POS                       RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_10BIT_0_ICWSELRx_WSEL_CH3_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_ICWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_10BIT_0_ICWSELRx_WSEL_CH4_POS                       RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_0_ICWSELRx_WSEL_CH4_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_ICWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_10BIT_0_ICWSELRx_WSEL_CH5_POS                       RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_0_ICWSELRx_WSEL_CH5_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_ICWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_10BIT_0_ICWSELRx_WSEL_CH6_POS                       RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_0_ICWSELRx_WSEL_CH6_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_ICWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_10BIT_0_ICWSELRx_WSEL_CH7_POS                       RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_10BIT_0_ICWSELRx_WSEL_CH7_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_ICWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_10BIT_0_ICWENRx_WEN_CH_POS                          RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_ICWENRx_WEN_CH_LEN                          RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_0_ICAWORRx_AWOR_CH (W1C) */
#define RBA_REG_SARADC_10BIT_0_ICAWORRx_AWOR_CH_POS                        RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_ICAWORRx_AWOR_CH_LEN                        RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_0_TCIPR_EOC_CH (W1C) */
#define RBA_REG_SARADC_10BIT_0_TCIPR_EOC_CH_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_TCIPR_EOC_CH_LEN                            RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_0_TCIMR_IM_CH (RW) */
#define RBA_REG_SARADC_10BIT_0_TCIMR_IM_CH_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_TCIMR_IM_CH_LEN                             RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_0_TCDSR_DS_CH (RW) */
#define RBA_REG_SARADC_10BIT_0_TCDSR_DS_CH_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_TCDSR_DS_CH_LEN                             RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_0_TCNCMR_NCE_CH (RW) */
#define RBA_REG_SARADC_10BIT_0_TCNCMR_NCE_CH_POS                           RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_TCNCMR_NCE_CH_LEN                           RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_0_TCJCMR_JCE_CH (RW) */
#define RBA_REG_SARADC_10BIT_0_TCJCMR_JCE_CH_POS                           RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_TCJCMR_JCE_CH_LEN                           RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_0_TCWSELRx_WSEL_CHH (RW) */
#define RBA_REG_SARADC_10BIT_0_TCWSELRx_WSEL_CHH_POS                       RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_TCWSELRx_WSEL_CHH_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_TCWSELRx_WSEL_CHG (RW) */
#define RBA_REG_SARADC_10BIT_0_TCWSELRx_WSEL_CHG_POS                       RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10BIT_0_TCWSELRx_WSEL_CHG_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_TCWSELRx_WSEL_CHF (RW) */
#define RBA_REG_SARADC_10BIT_0_TCWSELRx_WSEL_CHF_POS                       RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_0_TCWSELRx_WSEL_CHF_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_TCWSELRx_WSEL_CHE (RW) */
#define RBA_REG_SARADC_10BIT_0_TCWSELRx_WSEL_CHE_POS                       RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_10BIT_0_TCWSELRx_WSEL_CHE_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_TCWSELRx_WSEL_CHD (RW) */
#define RBA_REG_SARADC_10BIT_0_TCWSELRx_WSEL_CHD_POS                       RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_0_TCWSELRx_WSEL_CHD_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_TCWSELRx_WSEL_CHC (RW) */
#define RBA_REG_SARADC_10BIT_0_TCWSELRx_WSEL_CHC_POS                       RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_0_TCWSELRx_WSEL_CHC_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_TCWSELRx_WSEL_CHB (RW) */
#define RBA_REG_SARADC_10BIT_0_TCWSELRx_WSEL_CHB_POS                       RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_0_TCWSELRx_WSEL_CHB_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_TCWSELRx_WSEL_CHA (RW) */
#define RBA_REG_SARADC_10BIT_0_TCWSELRx_WSEL_CHA_POS                       RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_10BIT_0_TCWSELRx_WSEL_CHA_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_TCWENR_WEN_CH (RW) */
#define RBA_REG_SARADC_10BIT_0_TCWENR_WEN_CH_POS                           RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_TCWENR_WEN_CH_LEN                           RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_0_TCAWORR_AWOR_CH (W1C) */
#define RBA_REG_SARADC_10BIT_0_TCAWORR_AWOR_CH_POS                         RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_TCAWORR_AWOR_CH_LEN                         RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_0_TCCAPRx_ICSEL_TCH0 (RW) */
#define RBA_REG_SARADC_10BIT_0_TCCAPRx_ICSEL_TCH0_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_TCCAPRx_ICSEL_TCH0_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10BIT_0_TCCAPRx_ESIC_TCH0 (RW) */
#define RBA_REG_SARADC_10BIT_0_TCCAPRx_ESIC_TCH0_POS                       RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_10BIT_0_TCCAPRx_ESIC_TCH0_LEN                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_TCCAPRx_ICSEL_TCH1 (RW) */
#define RBA_REG_SARADC_10BIT_0_TCCAPRx_ICSEL_TCH1_POS                      RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_0_TCCAPRx_ICSEL_TCH1_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10BIT_0_TCCAPRx_ESIC_TCH1 (RW) */
#define RBA_REG_SARADC_10BIT_0_TCCAPRx_ESIC_TCH1_POS                       RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_10BIT_0_TCCAPRx_ESIC_TCH1_LEN                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_TCCAPRx_ICSEL_TCH2 (RW) */
#define RBA_REG_SARADC_10BIT_0_TCCAPRx_ICSEL_TCH2_POS                      RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_0_TCCAPRx_ICSEL_TCH2_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10BIT_0_TCCAPRx_ESIC_TCH2 (RW) */
#define RBA_REG_SARADC_10BIT_0_TCCAPRx_ESIC_TCH2_POS                       RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_10BIT_0_TCCAPRx_ESIC_TCH2_LEN                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_TCCAPRx_ICSEL_TCH3 (RW) */
#define RBA_REG_SARADC_10BIT_0_TCCAPRx_ICSEL_TCH3_POS                      RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_0_TCCAPRx_ICSEL_TCH3_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10BIT_0_TCCAPRx_ESIC_TCH3 (RW) */
#define RBA_REG_SARADC_10BIT_0_TCCAPRx_ESIC_TCH3_POS                       RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_10BIT_0_TCCAPRx_ESIC_TCH3_LEN                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_TCDR96_127x_CDATA (RO) */
#define RBA_REG_SARADC_10BIT_0_TCDR96_127x_CDATA_POS                       RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_TCDR96_127x_CDATA_LEN                       RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_10BIT_0_TCDR96_127x_RESULT (RW) */
#define RBA_REG_SARADC_10BIT_0_TCDR96_127x_RESULT_POS                      RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_0_TCDR96_127x_RESULT_LEN                      RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10BIT_0_TCDR96_127x_OVERW (RW) */
#define RBA_REG_SARADC_10BIT_0_TCDR96_127x_OVERW_POS                       RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_10BIT_0_TCDR96_127x_OVERW_LEN                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_TCDR96_127x_VALID (RW) */
#define RBA_REG_SARADC_10BIT_0_TCDR96_127x_VALID_POS                       RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_10BIT_0_TCDR96_127x_VALID_LEN                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_TCDR96_127x_FCERR (RW) */
#define RBA_REG_SARADC_10BIT_0_TCDR96_127x_FCERR_POS                       RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_0_TCDR96_127x_FCERR_LEN                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_TCDR96_127x_CTSEL (RW) */
#define RBA_REG_SARADC_10BIT_0_TCDR96_127x_CTSEL_POS                       RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_0_TCDR96_127x_CTSEL_LEN                       RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10BIT_0_TCDR96_127x_PCE (RW) */
#define RBA_REG_SARADC_10BIT_0_TCDR96_127x_PCE_POS                         RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10BIT_0_TCDR96_127x_PCE_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_ECDSD_DSD (RW) */
#define RBA_REG_SARADC_10BIT_0_ECDSD_DSD_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_ECDSD_DSD_LEN                               RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_10BIT_0_ECIPRx_EOC_CH (W1C) */
#define RBA_REG_SARADC_10BIT_0_ECIPRx_EOC_CH_POS                           RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_ECIPRx_EOC_CH_LEN                           RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_0_ECIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_10BIT_0_ECIMRx_IM_CH_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_ECIMRx_IM_CH_LEN                            RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_0_ECDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_10BIT_0_ECDSRx_DS_CH_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_ECDSRx_DS_CH_LEN                            RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_0_ECNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_10BIT_0_ECNCMRx_NCE_CH_POS                          RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_ECNCMRx_NCE_CH_LEN                          RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_0_ECJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_10BIT_0_ECJCMRx_JCE_CH_POS                          RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_ECJCMRx_JCE_CH_LEN                          RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_0_ECWSELRx_WSEL_CHH (RW) */
#define RBA_REG_SARADC_10BIT_0_ECWSELRx_WSEL_CHH_POS                       RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_ECWSELRx_WSEL_CHH_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_ECWSELRx_WSEL_CHG (RW) */
#define RBA_REG_SARADC_10BIT_0_ECWSELRx_WSEL_CHG_POS                       RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10BIT_0_ECWSELRx_WSEL_CHG_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_ECWSELRx_WSEL_CHF (RW) */
#define RBA_REG_SARADC_10BIT_0_ECWSELRx_WSEL_CHF_POS                       RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_0_ECWSELRx_WSEL_CHF_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_ECWSELRx_WSEL_CHE (RW) */
#define RBA_REG_SARADC_10BIT_0_ECWSELRx_WSEL_CHE_POS                       RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_10BIT_0_ECWSELRx_WSEL_CHE_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_ECWSELRx_WSEL_CHD (RW) */
#define RBA_REG_SARADC_10BIT_0_ECWSELRx_WSEL_CHD_POS                       RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_0_ECWSELRx_WSEL_CHD_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_ECWSELRx_WSEL_CHC (RW) */
#define RBA_REG_SARADC_10BIT_0_ECWSELRx_WSEL_CHC_POS                       RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_0_ECWSELRx_WSEL_CHC_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_ECWSELRx_WSEL_CHB (RW) */
#define RBA_REG_SARADC_10BIT_0_ECWSELRx_WSEL_CHB_POS                       RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_0_ECWSELRx_WSEL_CHB_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_ECWSELRx_WSEL_CHA (RW) */
#define RBA_REG_SARADC_10BIT_0_ECWSELRx_WSEL_CHA_POS                       RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_10BIT_0_ECWSELRx_WSEL_CHA_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_0_ECWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_10BIT_0_ECWENRx_WEN_CH_POS                          RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_ECWENRx_WEN_CH_LEN                          RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_0_ECAWORRx_AWOR_CH (W1C) */
#define RBA_REG_SARADC_10BIT_0_ECAWORRx_AWOR_CH_POS                        RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_ECAWORRx_AWOR_CH_LEN                        RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_0_ECMICRx_ICSEL_ECH128_135 (RW) */
#define RBA_REG_SARADC_10BIT_0_ECMICRx_ICSEL_ECH128_135_POS                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_ECMICRx_ICSEL_ECH128_135_LEN                RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10BIT_0_ECMICRx_ICSEL_ECH136_143 (RW) */
#define RBA_REG_SARADC_10BIT_0_ECMICRx_ICSEL_ECH136_143_POS                RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_0_ECMICRx_ICSEL_ECH136_143_LEN                RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10BIT_0_ECMICRx_ICSEL_ECH144_151 (RW) */
#define RBA_REG_SARADC_10BIT_0_ECMICRx_ICSEL_ECH144_151_POS                RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_0_ECMICRx_ICSEL_ECH144_151_LEN                RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10BIT_0_ECMICRx_ICSEL_ECH152_159 (RW) */
#define RBA_REG_SARADC_10BIT_0_ECMICRx_ICSEL_ECH152_159_POS                RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_0_ECMICRx_ICSEL_ECH152_159_LEN                RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10BIT_0_ECDR128_255x_CDATA (RO) */
#define RBA_REG_SARADC_10BIT_0_ECDR128_255x_CDATA_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_0_ECDR128_255x_CDATA_LEN                      RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_10BIT_0_ECDR128_255x_RESULT (RW) */
#define RBA_REG_SARADC_10BIT_0_ECDR128_255x_RESULT_POS                     RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_0_ECDR128_255x_RESULT_LEN                     RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10BIT_0_ECDR128_255x_OVERW (RW) */
#define RBA_REG_SARADC_10BIT_0_ECDR128_255x_OVERW_POS                      RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_10BIT_0_ECDR128_255x_OVERW_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_ECDR128_255x_VALID (RW) */
#define RBA_REG_SARADC_10BIT_0_ECDR128_255x_VALID_POS                      RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_10BIT_0_ECDR128_255x_VALID_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_ECDR128_255x_FCERR (RW) */
#define RBA_REG_SARADC_10BIT_0_ECDR128_255x_FCERR_POS                      RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_0_ECDR128_255x_FCERR_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_0_ECDR128_255x_CTSEL (RW) */
#define RBA_REG_SARADC_10BIT_0_ECDR128_255x_CTSEL_POS                      RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_0_ECDR128_255x_CTSEL_LEN                      RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10BIT_0_ECDR128_255x_PCE (RW) */
#define RBA_REG_SARADC_10BIT_0_ECDR128_255x_PCE_POS                        RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10BIT_0_ECDR128_255x_PCE_LEN                        RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_MCR_PWDN (RW) */
#define RBA_REG_SARADC_10BIT_1_MCR_PWDN_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_MCR_PWDN_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_MCR_EDCSELF (RW) */
#define RBA_REG_SARADC_10BIT_1_MCR_EDCSELF_POS                             RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_10BIT_1_MCR_EDCSELF_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_MCR_FRZ (RW) */
#define RBA_REG_SARADC_10BIT_1_MCR_FRZ_POS                                 RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10BIT_1_MCR_FRZ_LEN                                 RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_MCR_ABORT (RW) */
#define RBA_REG_SARADC_10BIT_1_MCR_ABORT_POS                               RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_10BIT_1_MCR_ABORT_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_MCR_ABORTCHAIN (RW) */
#define RBA_REG_SARADC_10BIT_1_MCR_ABORTCHAIN_POS                          RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_10BIT_1_MCR_ABORTCHAIN_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_MCR_JTRGSEL (RW) */
#define RBA_REG_SARADC_10BIT_1_MCR_JTRGSEL_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_1_MCR_JTRGSEL_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_MCR_WTRIGOUT (RW) */
#define RBA_REG_SARADC_10BIT_1_MCR_WTRIGOUT_POS                            RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_10BIT_1_MCR_WTRIGOUT_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_MCR_CTU_MODE (RW) */
#define RBA_REG_SARADC_10BIT_1_MCR_CTU_MODE_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_1_MCR_CTU_MODE_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_MCR_CTUEN (RW) */
#define RBA_REG_SARADC_10BIT_1_MCR_CTUEN_POS                               RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_10BIT_1_MCR_CTUEN_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_MCR_JTRGSEQ (RW) */
#define RBA_REG_SARADC_10BIT_1_MCR_JTRGSEQ_POS                             RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_10BIT_1_MCR_JTRGSEQ_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_MCR_JEDGESEL (RW) */
#define RBA_REG_SARADC_10BIT_1_MCR_JEDGESEL_POS                            RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_1_MCR_JEDGESEL_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10BIT_1_MCR_JTRGEN (RW) */
#define RBA_REG_SARADC_10BIT_1_MCR_JTRGEN_POS                              RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_10BIT_1_MCR_JTRGEN_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_MCR_JSTART (RW) */
#define RBA_REG_SARADC_10BIT_1_MCR_JSTART_POS                              RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_10BIT_1_MCR_JSTART_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_MCR_NEDGESEL (RW) */
#define RBA_REG_SARADC_10BIT_1_MCR_NEDGESEL_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_1_MCR_NEDGESEL_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10BIT_1_MCR_NTRGEN (RW) */
#define RBA_REG_SARADC_10BIT_1_MCR_NTRGEN_POS                              RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_10BIT_1_MCR_NTRGEN_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_MCR_NSTART (RW) */
#define RBA_REG_SARADC_10BIT_1_MCR_NSTART_POS                              RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10BIT_1_MCR_NSTART_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_MCR_MODE (RW) */
#define RBA_REG_SARADC_10BIT_1_MCR_MODE_POS                                RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_10BIT_1_MCR_MODE_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_MCR_WLSIDE (RW) */
#define RBA_REG_SARADC_10BIT_1_MCR_WLSIDE_POS                              RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_10BIT_1_MCR_WLSIDE_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_MCR_OWREN (RW) */
#define RBA_REG_SARADC_10BIT_1_MCR_OWREN_POS                               RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_10BIT_1_MCR_OWREN_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_MSR_ADCSTATUS (RO) */
#define RBA_REG_SARADC_10BIT_1_MSR_ADCSTATUS_POS                           RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_MSR_ADCSTATUS_LEN                           RBA_REG_SARADC_UL(3)

/* RBA_REG_SARADC_10BIT_1_MSR_CHADDR (RO) */
#define RBA_REG_SARADC_10BIT_1_MSR_CHADDR_POS                              RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_1_MSR_CHADDR_LEN                              RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_10BIT_1_MSR_CTUSTART (RO) */
#define RBA_REG_SARADC_10BIT_1_MSR_CTUSTART_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_1_MSR_CTUSTART_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_MSR_JABORTCHAIN (RO) */
#define RBA_REG_SARADC_10BIT_1_MSR_JABORTCHAIN_POS                         RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_10BIT_1_MSR_JABORTCHAIN_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_MSR_JSTART (RO) */
#define RBA_REG_SARADC_10BIT_1_MSR_JSTART_POS                              RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_10BIT_1_MSR_JSTART_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_MSR_NSTART (RO) */
#define RBA_REG_SARADC_10BIT_1_MSR_NSTART_POS                              RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10BIT_1_MSR_NSTART_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_ISR_NECH (W1C) */
#define RBA_REG_SARADC_10BIT_1_ISR_NECH_POS                                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_ISR_NECH_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_ISR_NEOC (W1C) */
#define RBA_REG_SARADC_10BIT_1_ISR_NEOC_POS                                RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_10BIT_1_ISR_NEOC_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_ISR_JECH (W1C) */
#define RBA_REG_SARADC_10BIT_1_ISR_JECH_POS                                RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_10BIT_1_ISR_JECH_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_ISR_JEOC (W1C) */
#define RBA_REG_SARADC_10BIT_1_ISR_JEOC_POS                                RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_10BIT_1_ISR_JEOC_LEN                                RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_ISR_EOCTU (W1C) */
#define RBA_REG_SARADC_10BIT_1_ISR_EOCTU_POS                               RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10BIT_1_ISR_EOCTU_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_ISR_CTUTRGERR (W1C) */
#define RBA_REG_SARADC_10BIT_1_ISR_CTUTRGERR_POS                           RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_10BIT_1_ISR_CTUTRGERR_LEN                           RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_ICIPRx_EOC_CH (W1C) */
#define RBA_REG_SARADC_10BIT_1_ICIPRx_EOC_CH_POS                           RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_ICIPRx_EOC_CH_LEN                           RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_1_IMR_MSKNECH (RW) */
#define RBA_REG_SARADC_10BIT_1_IMR_MSKNECH_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_IMR_MSKNECH_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_IMR_MSKNEOC (RW) */
#define RBA_REG_SARADC_10BIT_1_IMR_MSKNEOC_POS                             RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_10BIT_1_IMR_MSKNEOC_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_IMR_MSKJECH (RW) */
#define RBA_REG_SARADC_10BIT_1_IMR_MSKJECH_POS                             RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_10BIT_1_IMR_MSKJECH_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_IMR_MSKJEOC (RW) */
#define RBA_REG_SARADC_10BIT_1_IMR_MSKJEOC_POS                             RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_10BIT_1_IMR_MSKJEOC_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_IMR_MSKEOCTU (RW) */
#define RBA_REG_SARADC_10BIT_1_IMR_MSKEOCTU_POS                            RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10BIT_1_IMR_MSKEOCTU_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_ICIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_10BIT_1_ICIMRx_IM_CH_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_ICIMRx_IM_CH_LEN                            RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG0L (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG0L_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG0L_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG0H (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG0H_POS                             RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG0H_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG1L (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG1L_POS                             RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG1L_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG1H (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG1H_POS                             RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG1H_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG2L (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG2L_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG2L_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG2H (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG2H_POS                             RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG2H_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG3L (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG3L_POS                             RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG3L_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG3H (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG3H_POS                             RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG3H_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG4L (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG4L_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG4L_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG4H (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG4H_POS                             RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG4H_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG5L (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG5L_POS                             RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG5L_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG5H (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG5H_POS                             RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG5H_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG6L (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG6L_POS                             RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG6L_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG6H (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG6H_POS                             RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG6H_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG7L (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG7L_POS                             RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG7L_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG7H (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG7H_POS                             RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG7H_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG8L (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG8L_POS                             RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG8L_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG8H (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG8H_POS                             RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG8H_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG9L (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG9L_POS                             RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG9L_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG9H (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG9H_POS                             RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG9H_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG10L (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG10L_POS                            RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG10L_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG10H (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG10H_POS                            RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG10H_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG11L (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG11L_POS                            RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG11L_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG11H (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG11H_POS                            RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG11H_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG12L (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG12L_POS                            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG12L_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG12H (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG12H_POS                            RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG12H_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG13L (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG13L_POS                            RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG13L_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG13H (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG13H_POS                            RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG13H_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG14L (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG14L_POS                            RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG14L_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG14H (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG14H_POS                            RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG14H_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG15L (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG15L_POS                            RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG15L_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTISR_WDG15H (W1C) */
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG15H_POS                            RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_10BIT_1_WTISR_WDG15H_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG0L (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG0L_POS                          RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG0L_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG0H (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG0H_POS                          RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG0H_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG1L (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG1L_POS                          RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG1L_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG1H (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG1H_POS                          RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG1H_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG2L (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG2L_POS                          RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG2L_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG2H (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG2H_POS                          RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG2H_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG3L (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG3L_POS                          RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG3L_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG3H (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG3H_POS                          RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG3H_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG4L (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG4L_POS                          RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG4L_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG4H (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG4H_POS                          RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG4H_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG5L (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG5L_POS                          RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG5L_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG5H (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG5H_POS                          RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG5H_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG6L (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG6L_POS                          RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG6L_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG6H (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG6H_POS                          RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG6H_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG7L (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG7L_POS                          RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG7L_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG7H (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG7H_POS                          RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG7H_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG8L (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG8L_POS                          RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG8L_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG8H (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG8H_POS                          RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG8H_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG9L (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG9L_POS                          RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG9L_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG9H (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG9H_POS                          RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG9H_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG10L (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG10L_POS                         RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG10L_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG10H (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG10H_POS                         RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG10H_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG11L (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG11L_POS                         RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG11L_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG11H (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG11H_POS                         RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG11H_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG12L (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG12L_POS                         RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG12L_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG12H (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG12H_POS                         RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG12H_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG13L (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG13L_POS                         RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG13L_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG13H (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG13H_POS                         RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG13H_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG14L (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG14L_POS                         RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG14L_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG14H (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG14H_POS                         RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG14H_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG15L (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG15L_POS                         RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG15L_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG15H (RW) */
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG15H_POS                         RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_10BIT_1_WTIMR_MSKWDG15H_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_DMAE_DMAEN (RW) */
#define RBA_REG_SARADC_10BIT_1_DMAE_DMAEN_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_DMAE_DMAEN_LEN                              RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_DMAE_DCLR (RW) */
#define RBA_REG_SARADC_10BIT_1_DMAE_DCLR_POS                               RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_10BIT_1_DMAE_DCLR_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_ICDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_10BIT_1_ICDSRx_DS_CH_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_ICDSRx_DS_CH_LEN                            RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_1_WTHRHLRAx_THRL (RW) */
#define RBA_REG_SARADC_10BIT_1_WTHRHLRAx_THRL_POS                          RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_WTHRHLRAx_THRL_LEN                          RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_10BIT_1_WTHRHLRAx_THRH (RW) */
#define RBA_REG_SARADC_10BIT_1_WTHRHLRAx_THRH_POS                          RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_1_WTHRHLRAx_THRH_LEN                          RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_10BIT_1_CTRx_INPSAMP (RW) */
#define RBA_REG_SARADC_10BIT_1_CTRx_INPSAMP_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_CTRx_INPSAMP_LEN                            RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_10BIT_1_CTRx_PRECHG (RW) */
#define RBA_REG_SARADC_10BIT_1_CTRx_PRECHG_POS                             RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_1_CTRx_PRECHG_LEN                             RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_CTRx_CRES (RW) */
#define RBA_REG_SARADC_10BIT_1_CTRx_CRES_POS                               RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_10BIT_1_CTRx_CRES_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_ICNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_10BIT_1_ICNCMRx_NCE_CH_POS                          RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_ICNCMRx_NCE_CH_LEN                          RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_1_ICJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_10BIT_1_ICJCMRx_JCE_CH_POS                          RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_ICJCMRx_JCE_CH_LEN                          RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_1_PDEDR_PDED (RW) */
#define RBA_REG_SARADC_10BIT_1_PDEDR_PDED_POS                              RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_PDEDR_PDED_LEN                              RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_10BIT_1_ICDRx_CDATA (RO) */
#define RBA_REG_SARADC_10BIT_1_ICDRx_CDATA_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_ICDRx_CDATA_LEN                             RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_10BIT_1_ICDRx_RESULT (RW) */
#define RBA_REG_SARADC_10BIT_1_ICDRx_RESULT_POS                            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_1_ICDRx_RESULT_LEN                            RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10BIT_1_ICDRx_OVERW (RW) */
#define RBA_REG_SARADC_10BIT_1_ICDRx_OVERW_POS                             RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_10BIT_1_ICDRx_OVERW_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_ICDRx_VALID (RW) */
#define RBA_REG_SARADC_10BIT_1_ICDRx_VALID_POS                             RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_10BIT_1_ICDRx_VALID_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_ICDRx_FCERR (RW) */
#define RBA_REG_SARADC_10BIT_1_ICDRx_FCERR_POS                             RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_1_ICDRx_FCERR_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_ICDRx_CTSEL (RW) */
#define RBA_REG_SARADC_10BIT_1_ICDRx_CTSEL_POS                             RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_1_ICDRx_CTSEL_LEN                             RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10BIT_1_ICDRx_PCE (RW) */
#define RBA_REG_SARADC_10BIT_1_ICDRx_PCE_POS                               RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10BIT_1_ICDRx_PCE_LEN                               RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_WTHRHLRB4_15x_THRL (RW) */
#define RBA_REG_SARADC_10BIT_1_WTHRHLRB4_15x_THRL_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_WTHRHLRB4_15x_THRL_LEN                      RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_10BIT_1_WTHRHLRB4_15x_THRH (RW) */
#define RBA_REG_SARADC_10BIT_1_WTHRHLRB4_15x_THRH_POS                      RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_1_WTHRHLRB4_15x_THRH_LEN                      RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_10BIT_1_ICWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_10BIT_1_ICWSELRx_WSEL_CH0_POS                       RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_ICWSELRx_WSEL_CH0_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_ICWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_10BIT_1_ICWSELRx_WSEL_CH1_POS                       RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10BIT_1_ICWSELRx_WSEL_CH1_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_ICWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_10BIT_1_ICWSELRx_WSEL_CH2_POS                       RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_1_ICWSELRx_WSEL_CH2_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_ICWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_10BIT_1_ICWSELRx_WSEL_CH3_POS                       RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_10BIT_1_ICWSELRx_WSEL_CH3_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_ICWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_10BIT_1_ICWSELRx_WSEL_CH4_POS                       RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_1_ICWSELRx_WSEL_CH4_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_ICWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_10BIT_1_ICWSELRx_WSEL_CH5_POS                       RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_1_ICWSELRx_WSEL_CH5_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_ICWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_10BIT_1_ICWSELRx_WSEL_CH6_POS                       RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_1_ICWSELRx_WSEL_CH6_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_ICWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_10BIT_1_ICWSELRx_WSEL_CH7_POS                       RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_10BIT_1_ICWSELRx_WSEL_CH7_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_ICWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_10BIT_1_ICWENRx_WEN_CH_POS                          RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_ICWENRx_WEN_CH_LEN                          RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_1_ICAWORRx_AWOR_CH (W1C) */
#define RBA_REG_SARADC_10BIT_1_ICAWORRx_AWOR_CH_POS                        RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_ICAWORRx_AWOR_CH_LEN                        RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_1_TCIPR_EOC_CH (W1C) */
#define RBA_REG_SARADC_10BIT_1_TCIPR_EOC_CH_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_TCIPR_EOC_CH_LEN                            RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_1_TCIMR_IM_CH (RW) */
#define RBA_REG_SARADC_10BIT_1_TCIMR_IM_CH_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_TCIMR_IM_CH_LEN                             RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_1_TCDSR_DS_CH (RW) */
#define RBA_REG_SARADC_10BIT_1_TCDSR_DS_CH_POS                             RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_TCDSR_DS_CH_LEN                             RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_1_TCNCMR_NCE_CH (RW) */
#define RBA_REG_SARADC_10BIT_1_TCNCMR_NCE_CH_POS                           RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_TCNCMR_NCE_CH_LEN                           RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_1_TCJCMR_JCE_CH (RW) */
#define RBA_REG_SARADC_10BIT_1_TCJCMR_JCE_CH_POS                           RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_TCJCMR_JCE_CH_LEN                           RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_1_TCWSELRx_WSEL_CHH (RW) */
#define RBA_REG_SARADC_10BIT_1_TCWSELRx_WSEL_CHH_POS                       RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_TCWSELRx_WSEL_CHH_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_TCWSELRx_WSEL_CHG (RW) */
#define RBA_REG_SARADC_10BIT_1_TCWSELRx_WSEL_CHG_POS                       RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10BIT_1_TCWSELRx_WSEL_CHG_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_TCWSELRx_WSEL_CHF (RW) */
#define RBA_REG_SARADC_10BIT_1_TCWSELRx_WSEL_CHF_POS                       RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_1_TCWSELRx_WSEL_CHF_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_TCWSELRx_WSEL_CHE (RW) */
#define RBA_REG_SARADC_10BIT_1_TCWSELRx_WSEL_CHE_POS                       RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_10BIT_1_TCWSELRx_WSEL_CHE_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_TCWSELRx_WSEL_CHD (RW) */
#define RBA_REG_SARADC_10BIT_1_TCWSELRx_WSEL_CHD_POS                       RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_1_TCWSELRx_WSEL_CHD_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_TCWSELRx_WSEL_CHC (RW) */
#define RBA_REG_SARADC_10BIT_1_TCWSELRx_WSEL_CHC_POS                       RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_1_TCWSELRx_WSEL_CHC_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_TCWSELRx_WSEL_CHB (RW) */
#define RBA_REG_SARADC_10BIT_1_TCWSELRx_WSEL_CHB_POS                       RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_1_TCWSELRx_WSEL_CHB_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_TCWSELRx_WSEL_CHA (RW) */
#define RBA_REG_SARADC_10BIT_1_TCWSELRx_WSEL_CHA_POS                       RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_10BIT_1_TCWSELRx_WSEL_CHA_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_TCWENR_WEN_CH (RW) */
#define RBA_REG_SARADC_10BIT_1_TCWENR_WEN_CH_POS                           RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_TCWENR_WEN_CH_LEN                           RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_1_TCAWORR_AWOR_CH (W1C) */
#define RBA_REG_SARADC_10BIT_1_TCAWORR_AWOR_CH_POS                         RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_TCAWORR_AWOR_CH_LEN                         RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_1_TCCAPRx_ICSEL_TCH0 (RW) */
#define RBA_REG_SARADC_10BIT_1_TCCAPRx_ICSEL_TCH0_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_TCCAPRx_ICSEL_TCH0_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10BIT_1_TCCAPRx_ESIC_TCH0 (RW) */
#define RBA_REG_SARADC_10BIT_1_TCCAPRx_ESIC_TCH0_POS                       RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_10BIT_1_TCCAPRx_ESIC_TCH0_LEN                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_TCCAPRx_ICSEL_TCH1 (RW) */
#define RBA_REG_SARADC_10BIT_1_TCCAPRx_ICSEL_TCH1_POS                      RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_1_TCCAPRx_ICSEL_TCH1_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10BIT_1_TCCAPRx_ESIC_TCH1 (RW) */
#define RBA_REG_SARADC_10BIT_1_TCCAPRx_ESIC_TCH1_POS                       RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_10BIT_1_TCCAPRx_ESIC_TCH1_LEN                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_TCCAPRx_ICSEL_TCH2 (RW) */
#define RBA_REG_SARADC_10BIT_1_TCCAPRx_ICSEL_TCH2_POS                      RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_1_TCCAPRx_ICSEL_TCH2_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10BIT_1_TCCAPRx_ESIC_TCH2 (RW) */
#define RBA_REG_SARADC_10BIT_1_TCCAPRx_ESIC_TCH2_POS                       RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_10BIT_1_TCCAPRx_ESIC_TCH2_LEN                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_TCCAPRx_ICSEL_TCH3 (RW) */
#define RBA_REG_SARADC_10BIT_1_TCCAPRx_ICSEL_TCH3_POS                      RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_1_TCCAPRx_ICSEL_TCH3_LEN                      RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10BIT_1_TCCAPRx_ESIC_TCH3 (RW) */
#define RBA_REG_SARADC_10BIT_1_TCCAPRx_ESIC_TCH3_POS                       RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_10BIT_1_TCCAPRx_ESIC_TCH3_LEN                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_TCDR96_127x_CDATA (RO) */
#define RBA_REG_SARADC_10BIT_1_TCDR96_127x_CDATA_POS                       RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_TCDR96_127x_CDATA_LEN                       RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_10BIT_1_TCDR96_127x_RESULT (RW) */
#define RBA_REG_SARADC_10BIT_1_TCDR96_127x_RESULT_POS                      RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_1_TCDR96_127x_RESULT_LEN                      RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10BIT_1_TCDR96_127x_OVERW (RW) */
#define RBA_REG_SARADC_10BIT_1_TCDR96_127x_OVERW_POS                       RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_10BIT_1_TCDR96_127x_OVERW_LEN                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_TCDR96_127x_VALID (RW) */
#define RBA_REG_SARADC_10BIT_1_TCDR96_127x_VALID_POS                       RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_10BIT_1_TCDR96_127x_VALID_LEN                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_TCDR96_127x_FCERR (RW) */
#define RBA_REG_SARADC_10BIT_1_TCDR96_127x_FCERR_POS                       RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_1_TCDR96_127x_FCERR_LEN                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_TCDR96_127x_CTSEL (RW) */
#define RBA_REG_SARADC_10BIT_1_TCDR96_127x_CTSEL_POS                       RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_1_TCDR96_127x_CTSEL_LEN                       RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10BIT_1_TCDR96_127x_PCE (RW) */
#define RBA_REG_SARADC_10BIT_1_TCDR96_127x_PCE_POS                         RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10BIT_1_TCDR96_127x_PCE_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_ECDSD_DSD (RW) */
#define RBA_REG_SARADC_10BIT_1_ECDSD_DSD_POS                               RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_ECDSD_DSD_LEN                               RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_10BIT_1_ECIPRx_EOC_CH (W1C) */
#define RBA_REG_SARADC_10BIT_1_ECIPRx_EOC_CH_POS                           RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_ECIPRx_EOC_CH_LEN                           RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_1_ECIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_10BIT_1_ECIMRx_IM_CH_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_ECIMRx_IM_CH_LEN                            RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_1_ECDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_10BIT_1_ECDSRx_DS_CH_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_ECDSRx_DS_CH_LEN                            RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_1_ECNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_10BIT_1_ECNCMRx_NCE_CH_POS                          RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_ECNCMRx_NCE_CH_LEN                          RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_1_ECJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_10BIT_1_ECJCMRx_JCE_CH_POS                          RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_ECJCMRx_JCE_CH_LEN                          RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_1_ECWSELRx_WSEL_CHH (RW) */
#define RBA_REG_SARADC_10BIT_1_ECWSELRx_WSEL_CHH_POS                       RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_ECWSELRx_WSEL_CHH_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_ECWSELRx_WSEL_CHG (RW) */
#define RBA_REG_SARADC_10BIT_1_ECWSELRx_WSEL_CHG_POS                       RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10BIT_1_ECWSELRx_WSEL_CHG_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_ECWSELRx_WSEL_CHF (RW) */
#define RBA_REG_SARADC_10BIT_1_ECWSELRx_WSEL_CHF_POS                       RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_1_ECWSELRx_WSEL_CHF_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_ECWSELRx_WSEL_CHE (RW) */
#define RBA_REG_SARADC_10BIT_1_ECWSELRx_WSEL_CHE_POS                       RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_10BIT_1_ECWSELRx_WSEL_CHE_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_ECWSELRx_WSEL_CHD (RW) */
#define RBA_REG_SARADC_10BIT_1_ECWSELRx_WSEL_CHD_POS                       RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_1_ECWSELRx_WSEL_CHD_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_ECWSELRx_WSEL_CHC (RW) */
#define RBA_REG_SARADC_10BIT_1_ECWSELRx_WSEL_CHC_POS                       RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_1_ECWSELRx_WSEL_CHC_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_ECWSELRx_WSEL_CHB (RW) */
#define RBA_REG_SARADC_10BIT_1_ECWSELRx_WSEL_CHB_POS                       RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_1_ECWSELRx_WSEL_CHB_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_ECWSELRx_WSEL_CHA (RW) */
#define RBA_REG_SARADC_10BIT_1_ECWSELRx_WSEL_CHA_POS                       RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_10BIT_1_ECWSELRx_WSEL_CHA_LEN                       RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_1_ECWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_10BIT_1_ECWENRx_WEN_CH_POS                          RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_ECWENRx_WEN_CH_LEN                          RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_1_ECAWORRx_AWOR_CH (W1C) */
#define RBA_REG_SARADC_10BIT_1_ECAWORRx_AWOR_CH_POS                        RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_ECAWORRx_AWOR_CH_LEN                        RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_1_ECMICRx_ICSEL_ECH128_135 (RW) */
#define RBA_REG_SARADC_10BIT_1_ECMICRx_ICSEL_ECH128_135_POS                RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_ECMICRx_ICSEL_ECH128_135_LEN                RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10BIT_1_ECMICRx_ICSEL_ECH136_143 (RW) */
#define RBA_REG_SARADC_10BIT_1_ECMICRx_ICSEL_ECH136_143_POS                RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_1_ECMICRx_ICSEL_ECH136_143_LEN                RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10BIT_1_ECMICRx_ICSEL_ECH144_151 (RW) */
#define RBA_REG_SARADC_10BIT_1_ECMICRx_ICSEL_ECH144_151_POS                RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_1_ECMICRx_ICSEL_ECH144_151_LEN                RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10BIT_1_ECMICRx_ICSEL_ECH152_159 (RW) */
#define RBA_REG_SARADC_10BIT_1_ECMICRx_ICSEL_ECH152_159_POS                RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_1_ECMICRx_ICSEL_ECH152_159_LEN                RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10BIT_1_ECDR128_255x_CDATA (RO) */
#define RBA_REG_SARADC_10BIT_1_ECDR128_255x_CDATA_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_1_ECDR128_255x_CDATA_LEN                      RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_10BIT_1_ECDR128_255x_RESULT (RW) */
#define RBA_REG_SARADC_10BIT_1_ECDR128_255x_RESULT_POS                     RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_1_ECDR128_255x_RESULT_LEN                     RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10BIT_1_ECDR128_255x_OVERW (RW) */
#define RBA_REG_SARADC_10BIT_1_ECDR128_255x_OVERW_POS                      RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_10BIT_1_ECDR128_255x_OVERW_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_ECDR128_255x_VALID (RW) */
#define RBA_REG_SARADC_10BIT_1_ECDR128_255x_VALID_POS                      RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_10BIT_1_ECDR128_255x_VALID_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_ECDR128_255x_FCERR (RW) */
#define RBA_REG_SARADC_10BIT_1_ECDR128_255x_FCERR_POS                      RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_1_ECDR128_255x_FCERR_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_1_ECDR128_255x_CTSEL (RW) */
#define RBA_REG_SARADC_10BIT_1_ECDR128_255x_CTSEL_POS                      RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_1_ECDR128_255x_CTSEL_LEN                      RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10BIT_1_ECDR128_255x_PCE (RW) */
#define RBA_REG_SARADC_10BIT_1_ECDR128_255x_PCE_POS                        RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10BIT_1_ECDR128_255x_PCE_LEN                        RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_MCR_PWDN (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_MCR_PWDN_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_MCR_PWDN_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_MCR_EDCSELF (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_MCR_EDCSELF_POS                         RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_10BIT_STDBY_MCR_EDCSELF_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_MCR_FRZ (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_MCR_FRZ_POS                             RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10BIT_STDBY_MCR_FRZ_LEN                             RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_MCR_ABORT (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_MCR_ABORT_POS                           RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_10BIT_STDBY_MCR_ABORT_LEN                           RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_MCR_ABORTCHAIN (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_MCR_ABORTCHAIN_POS                      RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_10BIT_STDBY_MCR_ABORTCHAIN_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_MCR_JTRGSEL (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_MCR_JTRGSEL_POS                         RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_STDBY_MCR_JTRGSEL_LEN                         RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_MCR_WTRIGOUT (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_MCR_WTRIGOUT_POS                        RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_10BIT_STDBY_MCR_WTRIGOUT_LEN                        RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_MCR_CTU_MODE (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_MCR_CTU_MODE_POS                        RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_STDBY_MCR_CTU_MODE_LEN                        RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_MCR_CTUEN (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_MCR_CTUEN_POS                           RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_10BIT_STDBY_MCR_CTUEN_LEN                           RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_MCR_JTRGSEQ (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_MCR_JTRGSEQ_POS                         RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_10BIT_STDBY_MCR_JTRGSEQ_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_MCR_JEDGESEL (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_MCR_JEDGESEL_POS                        RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_STDBY_MCR_JEDGESEL_LEN                        RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10BIT_STDBY_MCR_JTRGEN (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_MCR_JTRGEN_POS                          RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_10BIT_STDBY_MCR_JTRGEN_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_MCR_JSTART (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_MCR_JSTART_POS                          RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_10BIT_STDBY_MCR_JSTART_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_MCR_NEDGESEL (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_MCR_NEDGESEL_POS                        RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_STDBY_MCR_NEDGESEL_LEN                        RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10BIT_STDBY_MCR_NTRGEN (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_MCR_NTRGEN_POS                          RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_10BIT_STDBY_MCR_NTRGEN_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_MCR_NSTART (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_MCR_NSTART_POS                          RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10BIT_STDBY_MCR_NSTART_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_MCR_MODE (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_MCR_MODE_POS                            RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_10BIT_STDBY_MCR_MODE_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_MCR_WLSIDE (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_MCR_WLSIDE_POS                          RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_10BIT_STDBY_MCR_WLSIDE_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_MCR_OWREN (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_MCR_OWREN_POS                           RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_10BIT_STDBY_MCR_OWREN_LEN                           RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_MSR_ADCSTATUS (RO) */
#define RBA_REG_SARADC_10BIT_STDBY_MSR_ADCSTATUS_POS                       RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_MSR_ADCSTATUS_LEN                       RBA_REG_SARADC_UL(3)

/* RBA_REG_SARADC_10BIT_STDBY_MSR_CHADDR (RO) */
#define RBA_REG_SARADC_10BIT_STDBY_MSR_CHADDR_POS                          RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_STDBY_MSR_CHADDR_LEN                          RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_10BIT_STDBY_MSR_CTUSTART (RO) */
#define RBA_REG_SARADC_10BIT_STDBY_MSR_CTUSTART_POS                        RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_STDBY_MSR_CTUSTART_LEN                        RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_MSR_JABORTCHAIN (RO) */
#define RBA_REG_SARADC_10BIT_STDBY_MSR_JABORTCHAIN_POS                     RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_10BIT_STDBY_MSR_JABORTCHAIN_LEN                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_MSR_JSTART (RO) */
#define RBA_REG_SARADC_10BIT_STDBY_MSR_JSTART_POS                          RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_10BIT_STDBY_MSR_JSTART_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_MSR_NSTART (RO) */
#define RBA_REG_SARADC_10BIT_STDBY_MSR_NSTART_POS                          RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10BIT_STDBY_MSR_NSTART_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_ISR_NECH (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_ISR_NECH_POS                            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_ISR_NECH_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_ISR_NEOC (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_ISR_NEOC_POS                            RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_10BIT_STDBY_ISR_NEOC_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_ISR_JECH (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_ISR_JECH_POS                            RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_10BIT_STDBY_ISR_JECH_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_ISR_JEOC (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_ISR_JEOC_POS                            RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_10BIT_STDBY_ISR_JEOC_LEN                            RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_ISR_EOCTU (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_ISR_EOCTU_POS                           RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10BIT_STDBY_ISR_EOCTU_LEN                           RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_ISR_CTUTRGERR (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_ISR_CTUTRGERR_POS                       RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_10BIT_STDBY_ISR_CTUTRGERR_LEN                       RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_ICIPRx_EOC_CH (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_ICIPRx_EOC_CH_POS                       RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_ICIPRx_EOC_CH_LEN                       RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_STDBY_IMR_MSKNECH (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_IMR_MSKNECH_POS                         RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_IMR_MSKNECH_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_IMR_MSKNEOC (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_IMR_MSKNEOC_POS                         RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_10BIT_STDBY_IMR_MSKNEOC_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_IMR_MSKJECH (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_IMR_MSKJECH_POS                         RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_10BIT_STDBY_IMR_MSKJECH_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_IMR_MSKJEOC (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_IMR_MSKJEOC_POS                         RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_10BIT_STDBY_IMR_MSKJEOC_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_IMR_MSKEOCTU (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_IMR_MSKEOCTU_POS                        RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10BIT_STDBY_IMR_MSKEOCTU_LEN                        RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_ICIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ICIMRx_IM_CH_POS                        RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_ICIMRx_IM_CH_LEN                        RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG0L (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG0L_POS                         RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG0L_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG0H (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG0H_POS                         RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG0H_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG1L (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG1L_POS                         RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG1L_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG1H (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG1H_POS                         RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG1H_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG2L (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG2L_POS                         RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG2L_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG2H (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG2H_POS                         RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG2H_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG3L (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG3L_POS                         RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG3L_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG3H (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG3H_POS                         RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG3H_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG4L (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG4L_POS                         RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG4L_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG4H (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG4H_POS                         RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG4H_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG5L (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG5L_POS                         RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG5L_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG5H (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG5H_POS                         RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG5H_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG6L (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG6L_POS                         RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG6L_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG6H (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG6H_POS                         RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG6H_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG7L (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG7L_POS                         RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG7L_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG7H (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG7H_POS                         RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG7H_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG8L (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG8L_POS                         RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG8L_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG8H (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG8H_POS                         RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG8H_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG9L (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG9L_POS                         RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG9L_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG9H (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG9H_POS                         RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG9H_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG10L (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG10L_POS                        RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG10L_LEN                        RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG10H (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG10H_POS                        RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG10H_LEN                        RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG11L (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG11L_POS                        RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG11L_LEN                        RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG11H (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG11H_POS                        RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG11H_LEN                        RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG12L (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG12L_POS                        RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG12L_LEN                        RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG12H (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG12H_POS                        RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG12H_LEN                        RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG13L (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG13L_POS                        RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG13L_LEN                        RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG13H (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG13H_POS                        RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG13H_LEN                        RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG14L (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG14L_POS                        RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG14L_LEN                        RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG14H (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG14H_POS                        RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG14H_LEN                        RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG15L (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG15L_POS                        RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG15L_LEN                        RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG15H (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG15H_POS                        RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_10BIT_STDBY_WTISR_WDG15H_LEN                        RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG0L (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG0L_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG0L_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG0H (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG0H_POS                      RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG0H_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG1L (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG1L_POS                      RBA_REG_SARADC_UL(2)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG1L_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG1H (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG1H_POS                      RBA_REG_SARADC_UL(3)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG1H_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG2L (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG2L_POS                      RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG2L_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG2H (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG2H_POS                      RBA_REG_SARADC_UL(5)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG2H_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG3L (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG3L_POS                      RBA_REG_SARADC_UL(6)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG3L_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG3H (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG3H_POS                      RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG3H_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG4L (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG4L_POS                      RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG4L_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG4H (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG4H_POS                      RBA_REG_SARADC_UL(9)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG4H_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG5L (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG5L_POS                      RBA_REG_SARADC_UL(10)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG5L_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG5H (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG5H_POS                      RBA_REG_SARADC_UL(11)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG5H_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG6L (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG6L_POS                      RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG6L_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG6H (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG6H_POS                      RBA_REG_SARADC_UL(13)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG6H_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG7L (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG7L_POS                      RBA_REG_SARADC_UL(14)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG7L_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG7H (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG7H_POS                      RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG7H_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG8L (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG8L_POS                      RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG8L_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG8H (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG8H_POS                      RBA_REG_SARADC_UL(17)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG8H_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG9L (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG9L_POS                      RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG9L_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG9H (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG9H_POS                      RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG9H_LEN                      RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG10L (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG10L_POS                     RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG10L_LEN                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG10H (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG10H_POS                     RBA_REG_SARADC_UL(21)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG10H_LEN                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG11L (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG11L_POS                     RBA_REG_SARADC_UL(22)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG11L_LEN                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG11H (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG11H_POS                     RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG11H_LEN                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG12L (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG12L_POS                     RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG12L_LEN                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG12H (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG12H_POS                     RBA_REG_SARADC_UL(25)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG12H_LEN                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG13L (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG13L_POS                     RBA_REG_SARADC_UL(26)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG13L_LEN                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG13H (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG13H_POS                     RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG13H_LEN                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG14L (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG14L_POS                     RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG14L_LEN                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG14H (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG14H_POS                     RBA_REG_SARADC_UL(29)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG14H_LEN                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG15L (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG15L_POS                     RBA_REG_SARADC_UL(30)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG15L_LEN                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG15H (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG15H_POS                     RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_10BIT_STDBY_WTIMR_MSKWDG15H_LEN                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_DMAE_DMAEN (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_DMAE_DMAEN_POS                          RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_DMAE_DMAEN_LEN                          RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_DMAE_DCLR (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_DMAE_DCLR_POS                           RBA_REG_SARADC_UL(1)
#define RBA_REG_SARADC_10BIT_STDBY_DMAE_DCLR_LEN                           RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_ICDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ICDSRx_DS_CH_POS                        RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_ICDSRx_DS_CH_LEN                        RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_STDBY_WTHRHLRAx_THRL (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTHRHLRAx_THRL_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_WTHRHLRAx_THRL_LEN                      RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_10BIT_STDBY_WTHRHLRAx_THRH (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTHRHLRAx_THRH_POS                      RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_STDBY_WTHRHLRAx_THRH_LEN                      RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_10BIT_STDBY_CTRx_INPSAMP (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_CTRx_INPSAMP_POS                        RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_CTRx_INPSAMP_LEN                        RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_10BIT_STDBY_CTRx_PRECHG (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_CTRx_PRECHG_POS                         RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_STDBY_CTRx_PRECHG_LEN                         RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_CTRx_CRES (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_CTRx_CRES_POS                           RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_10BIT_STDBY_CTRx_CRES_LEN                           RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_ICNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ICNCMRx_NCE_CH_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_ICNCMRx_NCE_CH_LEN                      RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_STDBY_ICJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ICJCMRx_JCE_CH_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_ICJCMRx_JCE_CH_LEN                      RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_STDBY_PDEDR_PDED (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_PDEDR_PDED_POS                          RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_PDEDR_PDED_LEN                          RBA_REG_SARADC_UL(8)

/* RBA_REG_SARADC_10BIT_STDBY_ICDRx_CDATA (RO) */
#define RBA_REG_SARADC_10BIT_STDBY_ICDRx_CDATA_POS                         RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_ICDRx_CDATA_LEN                         RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_10BIT_STDBY_ICDRx_RESULT (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ICDRx_RESULT_POS                        RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_STDBY_ICDRx_RESULT_LEN                        RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10BIT_STDBY_ICDRx_OVERW (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ICDRx_OVERW_POS                         RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_10BIT_STDBY_ICDRx_OVERW_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_ICDRx_VALID (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ICDRx_VALID_POS                         RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_10BIT_STDBY_ICDRx_VALID_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_ICDRx_FCERR (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ICDRx_FCERR_POS                         RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_STDBY_ICDRx_FCERR_LEN                         RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_ICDRx_CTSEL (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ICDRx_CTSEL_POS                         RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_STDBY_ICDRx_CTSEL_LEN                         RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10BIT_STDBY_ICDRx_PCE (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ICDRx_PCE_POS                           RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10BIT_STDBY_ICDRx_PCE_LEN                           RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_WTHRHLRB4_15x_THRL (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTHRHLRB4_15x_THRL_POS                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_WTHRHLRB4_15x_THRL_LEN                  RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_10BIT_STDBY_WTHRHLRB4_15x_THRH (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_WTHRHLRB4_15x_THRH_POS                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_STDBY_WTHRHLRB4_15x_THRH_LEN                  RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_10BIT_STDBY_ICWSELRx_WSEL_CH0 (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ICWSELRx_WSEL_CH0_POS                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_ICWSELRx_WSEL_CH0_LEN                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_ICWSELRx_WSEL_CH1 (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ICWSELRx_WSEL_CH1_POS                   RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10BIT_STDBY_ICWSELRx_WSEL_CH1_LEN                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_ICWSELRx_WSEL_CH2 (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ICWSELRx_WSEL_CH2_POS                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_STDBY_ICWSELRx_WSEL_CH2_LEN                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_ICWSELRx_WSEL_CH3 (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ICWSELRx_WSEL_CH3_POS                   RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_10BIT_STDBY_ICWSELRx_WSEL_CH3_LEN                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_ICWSELRx_WSEL_CH4 (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ICWSELRx_WSEL_CH4_POS                   RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_STDBY_ICWSELRx_WSEL_CH4_LEN                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_ICWSELRx_WSEL_CH5 (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ICWSELRx_WSEL_CH5_POS                   RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_STDBY_ICWSELRx_WSEL_CH5_LEN                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_ICWSELRx_WSEL_CH6 (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ICWSELRx_WSEL_CH6_POS                   RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_STDBY_ICWSELRx_WSEL_CH6_LEN                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_ICWSELRx_WSEL_CH7 (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ICWSELRx_WSEL_CH7_POS                   RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_10BIT_STDBY_ICWSELRx_WSEL_CH7_LEN                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_ICWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ICWENRx_WEN_CH_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_ICWENRx_WEN_CH_LEN                      RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_STDBY_ICAWORRx_AWOR_CH (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_ICAWORRx_AWOR_CH_POS                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_ICAWORRx_AWOR_CH_LEN                    RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_STDBY_TCIPR_EOC_CH (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_TCIPR_EOC_CH_POS                        RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_TCIPR_EOC_CH_LEN                        RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_STDBY_TCIMR_IM_CH (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCIMR_IM_CH_POS                         RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_TCIMR_IM_CH_LEN                         RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_STDBY_TCDSR_DS_CH (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCDSR_DS_CH_POS                         RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_TCDSR_DS_CH_LEN                         RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_STDBY_TCNCMR_NCE_CH (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCNCMR_NCE_CH_POS                       RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_TCNCMR_NCE_CH_LEN                       RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_STDBY_TCJCMR_JCE_CH (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCJCMR_JCE_CH_POS                       RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_TCJCMR_JCE_CH_LEN                       RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_STDBY_TCWSELRx_WSEL_CHH (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCWSELRx_WSEL_CHH_POS                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_TCWSELRx_WSEL_CHH_LEN                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_TCWSELRx_WSEL_CHG (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCWSELRx_WSEL_CHG_POS                   RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10BIT_STDBY_TCWSELRx_WSEL_CHG_LEN                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_TCWSELRx_WSEL_CHF (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCWSELRx_WSEL_CHF_POS                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_STDBY_TCWSELRx_WSEL_CHF_LEN                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_TCWSELRx_WSEL_CHE (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCWSELRx_WSEL_CHE_POS                   RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_10BIT_STDBY_TCWSELRx_WSEL_CHE_LEN                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_TCWSELRx_WSEL_CHD (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCWSELRx_WSEL_CHD_POS                   RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_STDBY_TCWSELRx_WSEL_CHD_LEN                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_TCWSELRx_WSEL_CHC (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCWSELRx_WSEL_CHC_POS                   RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_STDBY_TCWSELRx_WSEL_CHC_LEN                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_TCWSELRx_WSEL_CHB (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCWSELRx_WSEL_CHB_POS                   RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_STDBY_TCWSELRx_WSEL_CHB_LEN                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_TCWSELRx_WSEL_CHA (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCWSELRx_WSEL_CHA_POS                   RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_10BIT_STDBY_TCWSELRx_WSEL_CHA_LEN                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_TCWENR_WEN_CH (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCWENR_WEN_CH_POS                       RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_TCWENR_WEN_CH_LEN                       RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_STDBY_TCAWORR_AWOR_CH (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_TCAWORR_AWOR_CH_POS                     RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_TCAWORR_AWOR_CH_LEN                     RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_STDBY_TCCAPRx_ICSEL_TCH0 (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCCAPRx_ICSEL_TCH0_POS                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_TCCAPRx_ICSEL_TCH0_LEN                  RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10BIT_STDBY_TCCAPRx_ESIC_TCH0 (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCCAPRx_ESIC_TCH0_POS                   RBA_REG_SARADC_UL(7)
#define RBA_REG_SARADC_10BIT_STDBY_TCCAPRx_ESIC_TCH0_LEN                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_TCCAPRx_ICSEL_TCH1 (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCCAPRx_ICSEL_TCH1_POS                  RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_STDBY_TCCAPRx_ICSEL_TCH1_LEN                  RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10BIT_STDBY_TCCAPRx_ESIC_TCH1 (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCCAPRx_ESIC_TCH1_POS                   RBA_REG_SARADC_UL(15)
#define RBA_REG_SARADC_10BIT_STDBY_TCCAPRx_ESIC_TCH1_LEN                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_TCCAPRx_ICSEL_TCH2 (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCCAPRx_ICSEL_TCH2_POS                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_STDBY_TCCAPRx_ICSEL_TCH2_LEN                  RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10BIT_STDBY_TCCAPRx_ESIC_TCH2 (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCCAPRx_ESIC_TCH2_POS                   RBA_REG_SARADC_UL(23)
#define RBA_REG_SARADC_10BIT_STDBY_TCCAPRx_ESIC_TCH2_LEN                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_TCCAPRx_ICSEL_TCH3 (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCCAPRx_ICSEL_TCH3_POS                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_STDBY_TCCAPRx_ICSEL_TCH3_LEN                  RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10BIT_STDBY_TCCAPRx_ESIC_TCH3 (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCCAPRx_ESIC_TCH3_POS                   RBA_REG_SARADC_UL(31)
#define RBA_REG_SARADC_10BIT_STDBY_TCCAPRx_ESIC_TCH3_LEN                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_TCDR96_127x_CDATA (RO) */
#define RBA_REG_SARADC_10BIT_STDBY_TCDR96_127x_CDATA_POS                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_TCDR96_127x_CDATA_LEN                   RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_10BIT_STDBY_TCDR96_127x_RESULT (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCDR96_127x_RESULT_POS                  RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_STDBY_TCDR96_127x_RESULT_LEN                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10BIT_STDBY_TCDR96_127x_OVERW (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCDR96_127x_OVERW_POS                   RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_10BIT_STDBY_TCDR96_127x_OVERW_LEN                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_TCDR96_127x_VALID (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCDR96_127x_VALID_POS                   RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_10BIT_STDBY_TCDR96_127x_VALID_LEN                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_TCDR96_127x_FCERR (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCDR96_127x_FCERR_POS                   RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_STDBY_TCDR96_127x_FCERR_LEN                   RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_TCDR96_127x_CTSEL (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCDR96_127x_CTSEL_POS                   RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_STDBY_TCDR96_127x_CTSEL_LEN                   RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10BIT_STDBY_TCDR96_127x_PCE (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_TCDR96_127x_PCE_POS                     RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10BIT_STDBY_TCDR96_127x_PCE_LEN                     RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_ECDSD_DSD (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ECDSD_DSD_POS                           RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_ECDSD_DSD_LEN                           RBA_REG_SARADC_UL(12)

/* RBA_REG_SARADC_10BIT_STDBY_ECIPRx_EOC_CH (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_ECIPRx_EOC_CH_POS                       RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_ECIPRx_EOC_CH_LEN                       RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_STDBY_ECIMRx_IM_CH (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ECIMRx_IM_CH_POS                        RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_ECIMRx_IM_CH_LEN                        RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_STDBY_ECDSRx_DS_CH (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ECDSRx_DS_CH_POS                        RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_ECDSRx_DS_CH_LEN                        RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_STDBY_ECNCMRx_NCE_CH (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ECNCMRx_NCE_CH_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_ECNCMRx_NCE_CH_LEN                      RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_STDBY_ECJCMRx_JCE_CH (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ECJCMRx_JCE_CH_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_ECJCMRx_JCE_CH_LEN                      RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_STDBY_ECWSELRx_WSEL_CHH (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ECWSELRx_WSEL_CHH_POS                   RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_ECWSELRx_WSEL_CHH_LEN                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_ECWSELRx_WSEL_CHG (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ECWSELRx_WSEL_CHG_POS                   RBA_REG_SARADC_UL(4)
#define RBA_REG_SARADC_10BIT_STDBY_ECWSELRx_WSEL_CHG_LEN                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_ECWSELRx_WSEL_CHF (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ECWSELRx_WSEL_CHF_POS                   RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_STDBY_ECWSELRx_WSEL_CHF_LEN                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_ECWSELRx_WSEL_CHE (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ECWSELRx_WSEL_CHE_POS                   RBA_REG_SARADC_UL(12)
#define RBA_REG_SARADC_10BIT_STDBY_ECWSELRx_WSEL_CHE_LEN                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_ECWSELRx_WSEL_CHD (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ECWSELRx_WSEL_CHD_POS                   RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_STDBY_ECWSELRx_WSEL_CHD_LEN                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_ECWSELRx_WSEL_CHC (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ECWSELRx_WSEL_CHC_POS                   RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_STDBY_ECWSELRx_WSEL_CHC_LEN                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_ECWSELRx_WSEL_CHB (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ECWSELRx_WSEL_CHB_POS                   RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_STDBY_ECWSELRx_WSEL_CHB_LEN                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_ECWSELRx_WSEL_CHA (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ECWSELRx_WSEL_CHA_POS                   RBA_REG_SARADC_UL(28)
#define RBA_REG_SARADC_10BIT_STDBY_ECWSELRx_WSEL_CHA_LEN                   RBA_REG_SARADC_UL(4)

/* RBA_REG_SARADC_10BIT_STDBY_ECWENRx_WEN_CH (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ECWENRx_WEN_CH_POS                      RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_ECWENRx_WEN_CH_LEN                      RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_STDBY_ECAWORRx_AWOR_CH (W1C) */
#define RBA_REG_SARADC_10BIT_STDBY_ECAWORRx_AWOR_CH_POS                    RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_ECAWORRx_AWOR_CH_LEN                    RBA_REG_SARADC_UL(32)

/* RBA_REG_SARADC_10BIT_STDBY_ECMICRx_ICSEL_ECH128_135 (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ECMICRx_ICSEL_ECH128_135_POS            RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_ECMICRx_ICSEL_ECH128_135_LEN            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10BIT_STDBY_ECMICRx_ICSEL_ECH136_143 (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ECMICRx_ICSEL_ECH136_143_POS            RBA_REG_SARADC_UL(8)
#define RBA_REG_SARADC_10BIT_STDBY_ECMICRx_ICSEL_ECH136_143_LEN            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10BIT_STDBY_ECMICRx_ICSEL_ECH144_151 (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ECMICRx_ICSEL_ECH144_151_POS            RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_STDBY_ECMICRx_ICSEL_ECH144_151_LEN            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10BIT_STDBY_ECMICRx_ICSEL_ECH152_159 (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ECMICRx_ICSEL_ECH152_159_POS            RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_STDBY_ECMICRx_ICSEL_ECH152_159_LEN            RBA_REG_SARADC_UL(7)

/* RBA_REG_SARADC_10BIT_STDBY_ECDR128_255x_CDATA (RO) */
#define RBA_REG_SARADC_10BIT_STDBY_ECDR128_255x_CDATA_POS                  RBA_REG_SARADC_UL(0)
#define RBA_REG_SARADC_10BIT_STDBY_ECDR128_255x_CDATA_LEN                  RBA_REG_SARADC_UL(16)

/* RBA_REG_SARADC_10BIT_STDBY_ECDR128_255x_RESULT (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ECDR128_255x_RESULT_POS                 RBA_REG_SARADC_UL(16)
#define RBA_REG_SARADC_10BIT_STDBY_ECDR128_255x_RESULT_LEN                 RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10BIT_STDBY_ECDR128_255x_OVERW (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ECDR128_255x_OVERW_POS                  RBA_REG_SARADC_UL(18)
#define RBA_REG_SARADC_10BIT_STDBY_ECDR128_255x_OVERW_LEN                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_ECDR128_255x_VALID (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ECDR128_255x_VALID_POS                  RBA_REG_SARADC_UL(19)
#define RBA_REG_SARADC_10BIT_STDBY_ECDR128_255x_VALID_LEN                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_ECDR128_255x_FCERR (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ECDR128_255x_FCERR_POS                  RBA_REG_SARADC_UL(20)
#define RBA_REG_SARADC_10BIT_STDBY_ECDR128_255x_FCERR_LEN                  RBA_REG_SARADC_UL(1)

/* RBA_REG_SARADC_10BIT_STDBY_ECDR128_255x_CTSEL (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ECDR128_255x_CTSEL_POS                  RBA_REG_SARADC_UL(24)
#define RBA_REG_SARADC_10BIT_STDBY_ECDR128_255x_CTSEL_LEN                  RBA_REG_SARADC_UL(2)

/* RBA_REG_SARADC_10BIT_STDBY_ECDR128_255x_PCE (RW) */
#define RBA_REG_SARADC_10BIT_STDBY_ECDR128_255x_PCE_POS                    RBA_REG_SARADC_UL(27)
#define RBA_REG_SARADC_10BIT_STDBY_ECDR128_255x_PCE_LEN                    RBA_REG_SARADC_UL(1)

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
