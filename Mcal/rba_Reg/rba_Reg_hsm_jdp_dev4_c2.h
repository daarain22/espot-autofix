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

 #ifndef RBA_HSM_JDP_DEV4_C2_H
 #define RBA_HSM_JDP_DEV4_C2_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_HSM_UL(x) x##UL

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module HSM on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 CR;                                              //[0xA3F84000] : Control Register
    volatile uint32 CONF;                                            //[0xA3F84004] : Configuration Register
    volatile uint32 SR;                                              //[0xA3F84008] : Status Register
    volatile uint32 IF;                                              //[0xA3F8400C] : Internal Flags Register
    volatile uint32 IE;                                              //[0xA3F84010] : Internal Interrupt Enable Register
    volatile uint32 NSIF;                                            //[0xA3F84014] : Non Secure Interrupt Flags Register
    volatile uint32 NSIE;                                            //[0xA3F84018] : Non Secure Interrupt Flags Register
    volatile uint32 ESTS;                                            //[0xA3F8401C] : External Sensor Triggers Status Register
    volatile uint32 ESIE;                                            //[0xA3F84020] : External Sensors Interrupt Enable Register
    volatile uint32 RESERVED0[7];                                    //[0xA3F84024...0xA3F8403F] : reserved space
    volatile uint32 ECCSR;                                           //[0xA3F84040] : ECC Status Register
    volatile uint32 ECCIE;                                           //[0xA3F84044] : ECC Interrupt Enable Register
    volatile uint32 PRECCA;                                          //[0xA3F84048] : Platform RAM ECC Address Register
    volatile uint32 ICECCA;                                          //[0xA3F8404C] : Instruction Cache ECC Address Register
    volatile uint32 RESERVED1[4];                                    //[0xA3F84050...0xA3F8405F] : reserved space
    volatile uint32 IOCTL;                                           //[0xA3F84060] : IO Control Register
    volatile uint32 RESERVED2[3];                                    //[0xA3F84064...0xA3F8406F] : reserved space
    volatile uint32 RESCR;                                           //[0xA3F84070] : Reset Control Register
    volatile uint32 RESERVED3[3];                                    //[0xA3F84074...0xA3F8407F] : reserved space
    volatile uint32 ICKCTL;                                          //[0xA3F84080] : Internal Clock Control
    volatile uint32 RESERVED4[1];                                    //[0xA3F84084...0xA3F84087] : reserved space
    volatile uint32 CKDIV0;                                          //[0xA3F84088...0xA3F8408C] : Clock Divider 0 Register
    volatile uint32 CKDIV1;                                          //[0xA3F84088...0xA3F8408C] : Clock Divider 0 Register
    volatile uint32 RESERVED5[4060];                                 //[0xA3F84090...0xA3F87FFF] : reserved space
    volatile uint32 HSM2HTF;                                         //[0xA3F88000] : HSM to Host Flags Register
    volatile uint32 HSM2HTIE;                                        //[0xA3F88004] : HSM to Host Interrupt Enable Register
    volatile uint32 HT2HSMF;                                         //[0xA3F88008] : Host to HSM Flags Register
    volatile uint32 HT2HSMIE;                                        //[0xA3F8800C] : Host to HSM Interrupt Enable Register
    volatile uint32 HSM2HTS;                                         //[0xA3F88010] : HSM to Host Status Register
    volatile uint32 HT2HSMS;                                         //[0xA3F88014] : Host to HSM Status Register
} rba_Reg_HSM_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_HSM_tst HSM              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_HSM_CR_MDUR (RW) */
#define RBA_REG_HSM_CR_MDUR_POS                                            RBA_REG_HSM_UL(1)
#define RBA_REG_HSM_CR_MDUR_LEN                                            RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_CR_HSMDUR (RW) */
#define RBA_REG_HSM_CR_HSMDUR_POS                                          RBA_REG_HSM_UL(2)
#define RBA_REG_HSM_CR_HSMDUR_LEN                                          RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_CR_HSMTUR (RW) */
#define RBA_REG_HSM_CR_HSMTUR_POS                                          RBA_REG_HSM_UL(3)
#define RBA_REG_HSM_CR_HSMTUR_LEN                                          RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_CONF_HSM_CODE_EX (RO) */
#define RBA_REG_HSM_CONF_HSM_CODE_EX_POS                                   RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_CONF_HSM_CODE_EX_LEN                                   RBA_REG_HSM_UL(7)

/* RBA_REG_HSM_CONF_HSM_DATA_EX (RO) */
#define RBA_REG_HSM_CONF_HSM_DATA_EX_POS                                   RBA_REG_HSM_UL(7)
#define RBA_REG_HSM_CONF_HSM_DATA_EX_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_CONF_HSM_CODE_AF (RO) */
#define RBA_REG_HSM_CONF_HSM_CODE_AF_POS                                   RBA_REG_HSM_UL(8)
#define RBA_REG_HSM_CONF_HSM_CODE_AF_LEN                                   RBA_REG_HSM_UL(7)

/* RBA_REG_HSM_CONF_HSM_DATA_AF (RO) */
#define RBA_REG_HSM_CONF_HSM_DATA_AF_POS                                   RBA_REG_HSM_UL(15)
#define RBA_REG_HSM_CONF_HSM_DATA_AF_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_SR_AD_ON (RO) */
#define RBA_REG_HSM_SR_AD_ON_POS                                           RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_SR_AD_ON_LEN                                           RBA_REG_HSM_UL(2)

/* RBA_REG_HSM_SR_ID_ON (RO) */
#define RBA_REG_HSM_SR_ID_ON_POS                                           RBA_REG_HSM_UL(2)
#define RBA_REG_HSM_SR_ID_ON_LEN                                           RBA_REG_HSM_UL(2)

/* RBA_REG_HSM_SR_RIE (RO) */
#define RBA_REG_HSM_SR_RIE_POS                                             RBA_REG_HSM_UL(8)
#define RBA_REG_HSM_SR_RIE_LEN                                             RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IF_DREQ (W1C) */
#define RBA_REG_HSM_IF_DREQ_POS                                            RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_IF_DREQ_LEN                                            RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IF_ME_TRAN (W1C) */
#define RBA_REG_HSM_IF_ME_TRAN_POS                                         RBA_REG_HSM_UL(8)
#define RBA_REG_HSM_IF_ME_TRAN_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IE_IE0 (RW) */
#define RBA_REG_HSM_IE_IE0_POS                                             RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_IE_IE0_LEN                                             RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IE_IE (RW) - Old Define of IE0 */
#define RBA_REG_HSM_IE_IE_POS                                              RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_IE_IE_LEN                                              RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IE_IE8 (RW) */
#define RBA_REG_HSM_IE_IE8_POS                                             RBA_REG_HSM_UL(8)
#define RBA_REG_HSM_IE_IE8_LEN                                             RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF (RW) - Old defintion of NSIF */
#define RBA_REG_HSM_NSIF_NSIF_POS                                          RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_NSIF_NSIF_LEN                                          RBA_REG_HSM_UL(32)

/* RBA_REG_HSM_NSIF_NSIF0 (RW) */
#define RBA_REG_HSM_NSIF_NSIF0_POS                                         RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_NSIF_NSIF0_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF1 (RW) */
#define RBA_REG_HSM_NSIF_NSIF1_POS                                         RBA_REG_HSM_UL(1)
#define RBA_REG_HSM_NSIF_NSIF1_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF2 (RW) */
#define RBA_REG_HSM_NSIF_NSIF2_POS                                         RBA_REG_HSM_UL(2)
#define RBA_REG_HSM_NSIF_NSIF2_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF3 (RW) */
#define RBA_REG_HSM_NSIF_NSIF3_POS                                         RBA_REG_HSM_UL(3)
#define RBA_REG_HSM_NSIF_NSIF3_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF4 (RW) */
#define RBA_REG_HSM_NSIF_NSIF4_POS                                         RBA_REG_HSM_UL(4)
#define RBA_REG_HSM_NSIF_NSIF4_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF5 (RW) */
#define RBA_REG_HSM_NSIF_NSIF5_POS                                         RBA_REG_HSM_UL(5)
#define RBA_REG_HSM_NSIF_NSIF5_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF6 (RW) */
#define RBA_REG_HSM_NSIF_NSIF6_POS                                         RBA_REG_HSM_UL(6)
#define RBA_REG_HSM_NSIF_NSIF6_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF7 (RW) */
#define RBA_REG_HSM_NSIF_NSIF7_POS                                         RBA_REG_HSM_UL(7)
#define RBA_REG_HSM_NSIF_NSIF7_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF8 (RW) */
#define RBA_REG_HSM_NSIF_NSIF8_POS                                         RBA_REG_HSM_UL(8)
#define RBA_REG_HSM_NSIF_NSIF8_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF9 (RW) */
#define RBA_REG_HSM_NSIF_NSIF9_POS                                         RBA_REG_HSM_UL(9)
#define RBA_REG_HSM_NSIF_NSIF9_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF10 (RW) */
#define RBA_REG_HSM_NSIF_NSIF10_POS                                        RBA_REG_HSM_UL(10)
#define RBA_REG_HSM_NSIF_NSIF10_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF11 (RW) */
#define RBA_REG_HSM_NSIF_NSIF11_POS                                        RBA_REG_HSM_UL(11)
#define RBA_REG_HSM_NSIF_NSIF11_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF12 (RW) */
#define RBA_REG_HSM_NSIF_NSIF12_POS                                        RBA_REG_HSM_UL(12)
#define RBA_REG_HSM_NSIF_NSIF12_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF13 (RW) */
#define RBA_REG_HSM_NSIF_NSIF13_POS                                        RBA_REG_HSM_UL(13)
#define RBA_REG_HSM_NSIF_NSIF13_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF14 (RW) */
#define RBA_REG_HSM_NSIF_NSIF14_POS                                        RBA_REG_HSM_UL(14)
#define RBA_REG_HSM_NSIF_NSIF14_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF15 (RW) */
#define RBA_REG_HSM_NSIF_NSIF15_POS                                        RBA_REG_HSM_UL(15)
#define RBA_REG_HSM_NSIF_NSIF15_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF16 (RW) */
#define RBA_REG_HSM_NSIF_NSIF16_POS                                        RBA_REG_HSM_UL(16)
#define RBA_REG_HSM_NSIF_NSIF16_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF17 (RW) */
#define RBA_REG_HSM_NSIF_NSIF17_POS                                        RBA_REG_HSM_UL(17)
#define RBA_REG_HSM_NSIF_NSIF17_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF18 (RW) */
#define RBA_REG_HSM_NSIF_NSIF18_POS                                        RBA_REG_HSM_UL(18)
#define RBA_REG_HSM_NSIF_NSIF18_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF19 (RW) */
#define RBA_REG_HSM_NSIF_NSIF19_POS                                        RBA_REG_HSM_UL(19)
#define RBA_REG_HSM_NSIF_NSIF19_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF20 (RW) */
#define RBA_REG_HSM_NSIF_NSIF20_POS                                        RBA_REG_HSM_UL(20)
#define RBA_REG_HSM_NSIF_NSIF20_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF21 (RW) */
#define RBA_REG_HSM_NSIF_NSIF21_POS                                        RBA_REG_HSM_UL(21)
#define RBA_REG_HSM_NSIF_NSIF21_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF22 (RW) */
#define RBA_REG_HSM_NSIF_NSIF22_POS                                        RBA_REG_HSM_UL(22)
#define RBA_REG_HSM_NSIF_NSIF22_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF23 (RW) */
#define RBA_REG_HSM_NSIF_NSIF23_POS                                        RBA_REG_HSM_UL(23)
#define RBA_REG_HSM_NSIF_NSIF23_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF24 (RW) */
#define RBA_REG_HSM_NSIF_NSIF24_POS                                        RBA_REG_HSM_UL(24)
#define RBA_REG_HSM_NSIF_NSIF24_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF25 (RW) */
#define RBA_REG_HSM_NSIF_NSIF25_POS                                        RBA_REG_HSM_UL(25)
#define RBA_REG_HSM_NSIF_NSIF25_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF26 (RW) */
#define RBA_REG_HSM_NSIF_NSIF26_POS                                        RBA_REG_HSM_UL(26)
#define RBA_REG_HSM_NSIF_NSIF26_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF27 (RW) */
#define RBA_REG_HSM_NSIF_NSIF27_POS                                        RBA_REG_HSM_UL(27)
#define RBA_REG_HSM_NSIF_NSIF27_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF28 (RW) */
#define RBA_REG_HSM_NSIF_NSIF28_POS                                        RBA_REG_HSM_UL(28)
#define RBA_REG_HSM_NSIF_NSIF28_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF29 (RW) */
#define RBA_REG_HSM_NSIF_NSIF29_POS                                        RBA_REG_HSM_UL(29)
#define RBA_REG_HSM_NSIF_NSIF29_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF30 (RW) */
#define RBA_REG_HSM_NSIF_NSIF30_POS                                        RBA_REG_HSM_UL(30)
#define RBA_REG_HSM_NSIF_NSIF30_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF31 (RW) */
#define RBA_REG_HSM_NSIF_NSIF31_POS                                        RBA_REG_HSM_UL(31)
#define RBA_REG_HSM_NSIF_NSIF31_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE (RW) - old defintion of NSIE */
#define RBA_REG_HSM_NSIE_NSIE_POS                                          RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_NSIE_NSIE_LEN                                          RBA_REG_HSM_UL(32)

/* RBA_REG_HSM_NSIE_NSIE0 (RW) */
#define RBA_REG_HSM_NSIE_NSIE0_POS                                         RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_NSIE_NSIE0_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE1 (RW) */
#define RBA_REG_HSM_NSIE_NSIE1_POS                                         RBA_REG_HSM_UL(1)
#define RBA_REG_HSM_NSIE_NSIE1_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE2 (RW) */
#define RBA_REG_HSM_NSIE_NSIE2_POS                                         RBA_REG_HSM_UL(2)
#define RBA_REG_HSM_NSIE_NSIE2_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE3 (RW) */
#define RBA_REG_HSM_NSIE_NSIE3_POS                                         RBA_REG_HSM_UL(3)
#define RBA_REG_HSM_NSIE_NSIE3_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE4 (RW) */
#define RBA_REG_HSM_NSIE_NSIE4_POS                                         RBA_REG_HSM_UL(4)
#define RBA_REG_HSM_NSIE_NSIE4_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE5 (RW) */
#define RBA_REG_HSM_NSIE_NSIE5_POS                                         RBA_REG_HSM_UL(5)
#define RBA_REG_HSM_NSIE_NSIE5_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE6 (RW) */
#define RBA_REG_HSM_NSIE_NSIE6_POS                                         RBA_REG_HSM_UL(6)
#define RBA_REG_HSM_NSIE_NSIE6_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE7 (RW) */
#define RBA_REG_HSM_NSIE_NSIE7_POS                                         RBA_REG_HSM_UL(7)
#define RBA_REG_HSM_NSIE_NSIE7_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE8 (RW) */
#define RBA_REG_HSM_NSIE_NSIE8_POS                                         RBA_REG_HSM_UL(8)
#define RBA_REG_HSM_NSIE_NSIE8_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE9 (RW) */
#define RBA_REG_HSM_NSIE_NSIE9_POS                                         RBA_REG_HSM_UL(9)
#define RBA_REG_HSM_NSIE_NSIE9_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE10 (RW) */
#define RBA_REG_HSM_NSIE_NSIE10_POS                                        RBA_REG_HSM_UL(10)
#define RBA_REG_HSM_NSIE_NSIE10_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE11 (RW) */
#define RBA_REG_HSM_NSIE_NSIE11_POS                                        RBA_REG_HSM_UL(11)
#define RBA_REG_HSM_NSIE_NSIE11_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE12 (RW) */
#define RBA_REG_HSM_NSIE_NSIE12_POS                                        RBA_REG_HSM_UL(12)
#define RBA_REG_HSM_NSIE_NSIE12_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE13 (RW) */
#define RBA_REG_HSM_NSIE_NSIE13_POS                                        RBA_REG_HSM_UL(13)
#define RBA_REG_HSM_NSIE_NSIE13_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE14 (RW) */
#define RBA_REG_HSM_NSIE_NSIE14_POS                                        RBA_REG_HSM_UL(14)
#define RBA_REG_HSM_NSIE_NSIE14_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE15 (RW) */
#define RBA_REG_HSM_NSIE_NSIE15_POS                                        RBA_REG_HSM_UL(15)
#define RBA_REG_HSM_NSIE_NSIE15_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE16 (RW) */
#define RBA_REG_HSM_NSIE_NSIE16_POS                                        RBA_REG_HSM_UL(16)
#define RBA_REG_HSM_NSIE_NSIE16_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE17 (RW) */
#define RBA_REG_HSM_NSIE_NSIE17_POS                                        RBA_REG_HSM_UL(17)
#define RBA_REG_HSM_NSIE_NSIE17_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE18 (RW) */
#define RBA_REG_HSM_NSIE_NSIE18_POS                                        RBA_REG_HSM_UL(18)
#define RBA_REG_HSM_NSIE_NSIE18_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE19 (RW) */
#define RBA_REG_HSM_NSIE_NSIE19_POS                                        RBA_REG_HSM_UL(19)
#define RBA_REG_HSM_NSIE_NSIE19_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE20 (RW) */
#define RBA_REG_HSM_NSIE_NSIE20_POS                                        RBA_REG_HSM_UL(20)
#define RBA_REG_HSM_NSIE_NSIE20_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE21 (RW) */
#define RBA_REG_HSM_NSIE_NSIE21_POS                                        RBA_REG_HSM_UL(21)
#define RBA_REG_HSM_NSIE_NSIE21_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE22 (RW) */
#define RBA_REG_HSM_NSIE_NSIE22_POS                                        RBA_REG_HSM_UL(22)
#define RBA_REG_HSM_NSIE_NSIE22_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE23 (RW) */
#define RBA_REG_HSM_NSIE_NSIE23_POS                                        RBA_REG_HSM_UL(23)
#define RBA_REG_HSM_NSIE_NSIE23_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE24 (RW) */
#define RBA_REG_HSM_NSIE_NSIE24_POS                                        RBA_REG_HSM_UL(24)
#define RBA_REG_HSM_NSIE_NSIE24_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE25 (RW) */
#define RBA_REG_HSM_NSIE_NSIE25_POS                                        RBA_REG_HSM_UL(25)
#define RBA_REG_HSM_NSIE_NSIE25_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE26 (RW) */
#define RBA_REG_HSM_NSIE_NSIE26_POS                                        RBA_REG_HSM_UL(26)
#define RBA_REG_HSM_NSIE_NSIE26_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE27 (RW) */
#define RBA_REG_HSM_NSIE_NSIE27_POS                                        RBA_REG_HSM_UL(27)
#define RBA_REG_HSM_NSIE_NSIE27_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE28 (RW) */
#define RBA_REG_HSM_NSIE_NSIE28_POS                                        RBA_REG_HSM_UL(28)
#define RBA_REG_HSM_NSIE_NSIE28_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE29 (RW) */
#define RBA_REG_HSM_NSIE_NSIE29_POS                                        RBA_REG_HSM_UL(29)
#define RBA_REG_HSM_NSIE_NSIE29_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE30 (RW) */
#define RBA_REG_HSM_NSIE_NSIE30_POS                                        RBA_REG_HSM_UL(30)
#define RBA_REG_HSM_NSIE_NSIE30_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIE_NSIE31 (RW) */
#define RBA_REG_HSM_NSIE_NSIE31_POS                                        RBA_REG_HSM_UL(31)
#define RBA_REG_HSM_NSIE_NSIE31_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ESTS_HVD_E (W1C) */
#define RBA_REG_HSM_ESTS_HVD_E_POS                                         RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_ESTS_HVD_E_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ESTS_TC_H (W1C) */
#define RBA_REG_HSM_ESTS_TC_H_POS                                          RBA_REG_HSM_UL(1)
#define RBA_REG_HSM_ESTS_TC_H_LEN                                          RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ESTS_TC_L (W1C) */
#define RBA_REG_HSM_ESTS_TC_L_POS                                          RBA_REG_HSM_UL(2)
#define RBA_REG_HSM_ESTS_TC_L_LEN                                          RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ESIE_ESIE (RW) -old definition*/
#define RBA_REG_HSM_ESIE_ESIE_POS                                          RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_ESIE_ESIE_LEN                                          RBA_REG_HSM_UL(3)

/* RBA_REG_HSM_ESIE_ESIE0 (RW) */
#define RBA_REG_HSM_ESIE_ESIE0_POS                                         RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_ESIE_ESIE0_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ESIE_ESIE1 (RW) */
#define RBA_REG_HSM_ESIE_ESIE1_POS                                         RBA_REG_HSM_UL(1)
#define RBA_REG_HSM_ESIE_ESIE1_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ESIE_ESIE2 (RW) */
#define RBA_REG_HSM_ESIE_ESIE2_POS                                         RBA_REG_HSM_UL(2)
#define RBA_REG_HSM_ESIE_ESIE2_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ECCSR_PR_ECC1BIT (W1C) */
#define RBA_REG_HSM_ECCSR_PR_ECC1BIT_POS                                   RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_ECCSR_PR_ECC1BIT_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ECCSR_PR_ECC2BIT (W1C) */
#define RBA_REG_HSM_ECCSR_PR_ECC2BIT_POS                                   RBA_REG_HSM_UL(1)
#define RBA_REG_HSM_ECCSR_PR_ECC2BIT_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ECCSR_PR_ECCAERR (W1C) */
#define RBA_REG_HSM_ECCSR_PR_ECCAERR_POS                                   RBA_REG_HSM_UL(2)
#define RBA_REG_HSM_ECCSR_PR_ECCAERR_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ECCSR_IC_ECC1BIT (W1C) */
#define RBA_REG_HSM_ECCSR_IC_ECC1BIT_POS                                   RBA_REG_HSM_UL(4)
#define RBA_REG_HSM_ECCSR_IC_ECC1BIT_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ECCSR_IC_ECC2BIT (W1C) */
#define RBA_REG_HSM_ECCSR_IC_ECC2BIT_POS                                   RBA_REG_HSM_UL(5)
#define RBA_REG_HSM_ECCSR_IC_ECC2BIT_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ECCSR_IC_ECCAERR (W1C) */
#define RBA_REG_HSM_ECCSR_IC_ECCAERR_POS                                   RBA_REG_HSM_UL(6)
#define RBA_REG_HSM_ECCSR_IC_ECCAERR_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ECCIE_ECCIE0 (RW) */
#define RBA_REG_HSM_ECCIE_ECCIE0_POS                                       RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_ECCIE_ECCIE0_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ECCIE_ECCIE1 (RW) */
#define RBA_REG_HSM_ECCIE_ECCIE1_POS                                       RBA_REG_HSM_UL(1)
#define RBA_REG_HSM_ECCIE_ECCIE1_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ECCIE_ECCIE2 (RW) */
#define RBA_REG_HSM_ECCIE_ECCIE2_POS                                       RBA_REG_HSM_UL(2)
#define RBA_REG_HSM_ECCIE_ECCIE2_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ECCIE_ECCIE4 (RW) */
#define RBA_REG_HSM_ECCIE_ECCIE4_POS                                       RBA_REG_HSM_UL(4)
#define RBA_REG_HSM_ECCIE_ECCIE4_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ECCIE_ECCIE5 (RW) */
#define RBA_REG_HSM_ECCIE_ECCIE5_POS                                       RBA_REG_HSM_UL(5)
#define RBA_REG_HSM_ECCIE_ECCIE5_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ECCIE_ECCIE6 (RW) */
#define RBA_REG_HSM_ECCIE_ECCIE6_POS                                       RBA_REG_HSM_UL(6)
#define RBA_REG_HSM_ECCIE_ECCIE6_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_PRECCA_PRECCA (RO) */
#define RBA_REG_HSM_PRECCA_PRECCA_POS                                      RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_PRECCA_PRECCA_LEN                                      RBA_REG_HSM_UL(32)

/* RBA_REG_HSM_ICECCA_ICECCA (RO) */
#define RBA_REG_HSM_ICECCA_ICECCA_POS                                      RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_ICECCA_ICECCA_LEN                                      RBA_REG_HSM_UL(32)

/* RBA_REG_HSM_IOCTL_DO (RW) */
#define RBA_REG_HSM_IOCTL_DO_POS                                           RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_IOCTL_DO_LEN                                           RBA_REG_HSM_UL(16)

/* RBA_REG_HSM_IOCTL_DO0 (RW) */
#define RBA_REG_HSM_IOCTL_DO0_POS                                          RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_IOCTL_DO0_LEN                                          RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO1 (RW) */
#define RBA_REG_HSM_IOCTL_DO1_POS                                          RBA_REG_HSM_UL(1)
#define RBA_REG_HSM_IOCTL_DO1_LEN                                          RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO2 (RW) */
#define RBA_REG_HSM_IOCTL_DO2_POS                                          RBA_REG_HSM_UL(2)
#define RBA_REG_HSM_IOCTL_DO2_LEN                                          RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO3 (RW) */
#define RBA_REG_HSM_IOCTL_DO3_POS                                          RBA_REG_HSM_UL(3)
#define RBA_REG_HSM_IOCTL_DO3_LEN                                          RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO4 (RW) */
#define RBA_REG_HSM_IOCTL_DO4_POS                                          RBA_REG_HSM_UL(4)
#define RBA_REG_HSM_IOCTL_DO4_LEN                                          RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO5 (RW) */
#define RBA_REG_HSM_IOCTL_DO5_POS                                          RBA_REG_HSM_UL(5)
#define RBA_REG_HSM_IOCTL_DO5_LEN                                          RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO6 (RW) */
#define RBA_REG_HSM_IOCTL_DO6_POS                                          RBA_REG_HSM_UL(6)
#define RBA_REG_HSM_IOCTL_DO6_LEN                                          RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO7 (RW) */
#define RBA_REG_HSM_IOCTL_DO7_POS                                          RBA_REG_HSM_UL(7)
#define RBA_REG_HSM_IOCTL_DO7_LEN                                          RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO8 (RW) */
#define RBA_REG_HSM_IOCTL_DO8_POS                                          RBA_REG_HSM_UL(8)
#define RBA_REG_HSM_IOCTL_DO8_LEN                                          RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO9 (RW) */
#define RBA_REG_HSM_IOCTL_DO9_POS                                          RBA_REG_HSM_UL(9)
#define RBA_REG_HSM_IOCTL_DO9_LEN                                          RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO10 (RW) */
#define RBA_REG_HSM_IOCTL_DO10_POS                                         RBA_REG_HSM_UL(10)
#define RBA_REG_HSM_IOCTL_DO10_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO11 (RW) */
#define RBA_REG_HSM_IOCTL_DO11_POS                                         RBA_REG_HSM_UL(11)
#define RBA_REG_HSM_IOCTL_DO11_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO12 (RW) */
#define RBA_REG_HSM_IOCTL_DO12_POS                                         RBA_REG_HSM_UL(12)
#define RBA_REG_HSM_IOCTL_DO12_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO13 (RW) */
#define RBA_REG_HSM_IOCTL_DO13_POS                                         RBA_REG_HSM_UL(13)
#define RBA_REG_HSM_IOCTL_DO13_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO14 (RW) */
#define RBA_REG_HSM_IOCTL_DO14_POS                                         RBA_REG_HSM_UL(14)
#define RBA_REG_HSM_IOCTL_DO14_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO15 (RW) */
#define RBA_REG_HSM_IOCTL_DO15_POS                                         RBA_REG_HSM_UL(15)
#define RBA_REG_HSM_IOCTL_DO15_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO_EN0 (RW) */
#define RBA_REG_HSM_IOCTL_DO_EN0_POS                                       RBA_REG_HSM_UL(16)
#define RBA_REG_HSM_IOCTL_DO_EN0_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO_EN1 (RW) */
#define RBA_REG_HSM_IOCTL_DO_EN1_POS                                       RBA_REG_HSM_UL(17)
#define RBA_REG_HSM_IOCTL_DO_EN1_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO_EN2 (RW) */
#define RBA_REG_HSM_IOCTL_DO_EN2_POS                                       RBA_REG_HSM_UL(18)
#define RBA_REG_HSM_IOCTL_DO_EN2_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO_EN3 (RW) */
#define RBA_REG_HSM_IOCTL_DO_EN3_POS                                       RBA_REG_HSM_UL(19)
#define RBA_REG_HSM_IOCTL_DO_EN3_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO_EN4 (RW) */
#define RBA_REG_HSM_IOCTL_DO_EN4_POS                                       RBA_REG_HSM_UL(20)
#define RBA_REG_HSM_IOCTL_DO_EN4_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO_EN5 (RW) */
#define RBA_REG_HSM_IOCTL_DO_EN5_POS                                       RBA_REG_HSM_UL(21)
#define RBA_REG_HSM_IOCTL_DO_EN5_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO_EN6 (RW) */
#define RBA_REG_HSM_IOCTL_DO_EN6_POS                                       RBA_REG_HSM_UL(22)
#define RBA_REG_HSM_IOCTL_DO_EN6_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO_EN7 (RW) */
#define RBA_REG_HSM_IOCTL_DO_EN7_POS                                       RBA_REG_HSM_UL(23)
#define RBA_REG_HSM_IOCTL_DO_EN7_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO_EN8 (RW) */
#define RBA_REG_HSM_IOCTL_DO_EN8_POS                                       RBA_REG_HSM_UL(24)
#define RBA_REG_HSM_IOCTL_DO_EN8_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO_EN9 (RW) */
#define RBA_REG_HSM_IOCTL_DO_EN9_POS                                       RBA_REG_HSM_UL(25)
#define RBA_REG_HSM_IOCTL_DO_EN9_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO_EN10 (RW) */
#define RBA_REG_HSM_IOCTL_DO_EN10_POS                                      RBA_REG_HSM_UL(26)
#define RBA_REG_HSM_IOCTL_DO_EN10_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO_EN11 (RW) */
#define RBA_REG_HSM_IOCTL_DO_EN11_POS                                      RBA_REG_HSM_UL(27)
#define RBA_REG_HSM_IOCTL_DO_EN11_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO_EN12 (RW) */
#define RBA_REG_HSM_IOCTL_DO_EN12_POS                                      RBA_REG_HSM_UL(28)
#define RBA_REG_HSM_IOCTL_DO_EN12_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO_EN13 (RW) */
#define RBA_REG_HSM_IOCTL_DO_EN13_POS                                      RBA_REG_HSM_UL(29)
#define RBA_REG_HSM_IOCTL_DO_EN13_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO_EN14 (RW) */
#define RBA_REG_HSM_IOCTL_DO_EN14_POS                                      RBA_REG_HSM_UL(30)
#define RBA_REG_HSM_IOCTL_DO_EN14_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_IOCTL_DO_EN15 (RW) */
#define RBA_REG_HSM_IOCTL_DO_EN15_POS                                      RBA_REG_HSM_UL(31)
#define RBA_REG_HSM_IOCTL_DO_EN15_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_RESCR_HSM_DRES (RW) */
#define RBA_REG_HSM_RESCR_HSM_DRES_POS                                     RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_RESCR_HSM_DRES_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_RESCR_HSM_FRES (RW) */
#define RBA_REG_HSM_RESCR_HSM_FRES_POS                                     RBA_REG_HSM_UL(1)
#define RBA_REG_HSM_RESCR_HSM_FRES_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_RESCR_HSM_ASO (RW) */
#define RBA_REG_HSM_RESCR_HSM_ASO_POS                                      RBA_REG_HSM_UL(16)
#define RBA_REG_HSM_RESCR_HSM_ASO_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ICKCTL_PCKG (RW) -old defintion */
#define RBA_REG_HSM_ICKCTL_PCKG_POS                                        RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_ICKCTL_PCKG_LEN                                        RBA_REG_HSM_UL(16)

/* RBA_REG_HSM_ICKCTL_PCKG0 (RW) */
#define RBA_REG_HSM_ICKCTL_PCKG0_POS                                       RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_ICKCTL_PCKG0_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ICKCTL_PCKG1 (RW) */
#define RBA_REG_HSM_ICKCTL_PCKG1_POS                                       RBA_REG_HSM_UL(1)
#define RBA_REG_HSM_ICKCTL_PCKG1_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ICKCTL_PCKG2 (RW) */
#define RBA_REG_HSM_ICKCTL_PCKG2_POS                                       RBA_REG_HSM_UL(2)
#define RBA_REG_HSM_ICKCTL_PCKG2_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ICKCTL_PCKG3 (RW) */
#define RBA_REG_HSM_ICKCTL_PCKG3_POS                                       RBA_REG_HSM_UL(3)
#define RBA_REG_HSM_ICKCTL_PCKG3_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ICKCTL_PCKG4 (RW) */
#define RBA_REG_HSM_ICKCTL_PCKG4_POS                                       RBA_REG_HSM_UL(4)
#define RBA_REG_HSM_ICKCTL_PCKG4_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ICKCTL_PCKG5 (RW) */
#define RBA_REG_HSM_ICKCTL_PCKG5_POS                                       RBA_REG_HSM_UL(5)
#define RBA_REG_HSM_ICKCTL_PCKG5_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ICKCTL_PCKG6 (RW) */
#define RBA_REG_HSM_ICKCTL_PCKG6_POS                                       RBA_REG_HSM_UL(6)
#define RBA_REG_HSM_ICKCTL_PCKG6_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ICKCTL_PCKG7 (RW) */
#define RBA_REG_HSM_ICKCTL_PCKG7_POS                                       RBA_REG_HSM_UL(7)
#define RBA_REG_HSM_ICKCTL_PCKG7_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ICKCTL_PCKG8 (RW) */
#define RBA_REG_HSM_ICKCTL_PCKG8_POS                                       RBA_REG_HSM_UL(8)
#define RBA_REG_HSM_ICKCTL_PCKG8_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ICKCTL_PCKG9 (RW) */
#define RBA_REG_HSM_ICKCTL_PCKG9_POS                                       RBA_REG_HSM_UL(9)
#define RBA_REG_HSM_ICKCTL_PCKG9_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ICKCTL_PCKG10 (RW) */
#define RBA_REG_HSM_ICKCTL_PCKG10_POS                                      RBA_REG_HSM_UL(10)
#define RBA_REG_HSM_ICKCTL_PCKG10_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ICKCTL_PCKG11 (RW) */
#define RBA_REG_HSM_ICKCTL_PCKG11_POS                                      RBA_REG_HSM_UL(11)
#define RBA_REG_HSM_ICKCTL_PCKG11_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ICKCTL_PCKG12 (RW) */
#define RBA_REG_HSM_ICKCTL_PCKG12_POS                                      RBA_REG_HSM_UL(12)
#define RBA_REG_HSM_ICKCTL_PCKG12_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ICKCTL_PCKG13 (RW) */
#define RBA_REG_HSM_ICKCTL_PCKG13_POS                                      RBA_REG_HSM_UL(13)
#define RBA_REG_HSM_ICKCTL_PCKG13_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ICKCTL_PCKG14 (RW) */
#define RBA_REG_HSM_ICKCTL_PCKG14_POS                                      RBA_REG_HSM_UL(14)
#define RBA_REG_HSM_ICKCTL_PCKG14_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ICKCTL_PCKG15 (RW) */
#define RBA_REG_HSM_ICKCTL_PCKG15_POS                                      RBA_REG_HSM_UL(15)
#define RBA_REG_HSM_ICKCTL_PCKG15_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_CKDIVx_DIV1 (RW) */
#define RBA_REG_HSM_CKDIVx_DIV1_POS                                        RBA_REG_HSM_UL(16)
#define RBA_REG_HSM_CKDIVx_DIV1_LEN                                        RBA_REG_HSM_UL(7)

/* RBA_REG_HSM_CKDIVx_DE1 (RW) */
#define RBA_REG_HSM_CKDIVx_DE1_POS                                         RBA_REG_HSM_UL(31)
#define RBA_REG_HSM_CKDIVx_DE1_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_CKDIV0_DIV0 (RW) */
#define RBA_REG_HSM_CKDIV0_DIV0_POS                                        RBA_REG_HSM_UL(16)
#define RBA_REG_HSM_CKDIV0_DIV0_LEN                                        RBA_REG_HSM_UL(7)

/* RBA_REG_HSM_CKDIV0_DE0 (RW) */
#define RBA_REG_HSM_CKDIV0_DE0_POS                                         RBA_REG_HSM_UL(31)
#define RBA_REG_HSM_CKDIV0_DE0_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_CKDIV1_DIV1 (RW) */
#define RBA_REG_HSM_CKDIV1_DIV1_POS                                        RBA_REG_HSM_UL(16)
#define RBA_REG_HSM_CKDIV1_DIV1_LEN                                        RBA_REG_HSM_UL(7)

/* RBA_REG_HSM_CKDIV1_DE1 (RW) */
#define RBA_REG_HSM_CKDIV1_DE1_POS                                         RBA_REG_HSM_UL(31)
#define RBA_REG_HSM_CKDIV1_DE1_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG0 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG0_POS                                      RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_HSM2HTF_FLAG0_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG1 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG1_POS                                      RBA_REG_HSM_UL(1)
#define RBA_REG_HSM_HSM2HTF_FLAG1_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG2 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG2_POS                                      RBA_REG_HSM_UL(2)
#define RBA_REG_HSM_HSM2HTF_FLAG2_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG3 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG3_POS                                      RBA_REG_HSM_UL(3)
#define RBA_REG_HSM_HSM2HTF_FLAG3_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG4 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG4_POS                                      RBA_REG_HSM_UL(4)
#define RBA_REG_HSM_HSM2HTF_FLAG4_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG5 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG5_POS                                      RBA_REG_HSM_UL(5)
#define RBA_REG_HSM_HSM2HTF_FLAG5_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG6 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG6_POS                                      RBA_REG_HSM_UL(6)
#define RBA_REG_HSM_HSM2HTF_FLAG6_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG7 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG7_POS                                      RBA_REG_HSM_UL(7)
#define RBA_REG_HSM_HSM2HTF_FLAG7_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG8 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG8_POS                                      RBA_REG_HSM_UL(8)
#define RBA_REG_HSM_HSM2HTF_FLAG8_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG9 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG9_POS                                      RBA_REG_HSM_UL(9)
#define RBA_REG_HSM_HSM2HTF_FLAG9_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG10 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG10_POS                                     RBA_REG_HSM_UL(10)
#define RBA_REG_HSM_HSM2HTF_FLAG10_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG11 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG11_POS                                     RBA_REG_HSM_UL(11)
#define RBA_REG_HSM_HSM2HTF_FLAG11_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG12 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG12_POS                                     RBA_REG_HSM_UL(12)
#define RBA_REG_HSM_HSM2HTF_FLAG12_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG13 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG13_POS                                     RBA_REG_HSM_UL(13)
#define RBA_REG_HSM_HSM2HTF_FLAG13_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG14 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG14_POS                                     RBA_REG_HSM_UL(14)
#define RBA_REG_HSM_HSM2HTF_FLAG14_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG15 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG15_POS                                     RBA_REG_HSM_UL(15)
#define RBA_REG_HSM_HSM2HTF_FLAG15_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG16 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG16_POS                                     RBA_REG_HSM_UL(16)
#define RBA_REG_HSM_HSM2HTF_FLAG16_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG17 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG17_POS                                     RBA_REG_HSM_UL(17)
#define RBA_REG_HSM_HSM2HTF_FLAG17_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG18 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG18_POS                                     RBA_REG_HSM_UL(18)
#define RBA_REG_HSM_HSM2HTF_FLAG18_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG19 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG19_POS                                     RBA_REG_HSM_UL(19)
#define RBA_REG_HSM_HSM2HTF_FLAG19_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG20 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG20_POS                                     RBA_REG_HSM_UL(20)
#define RBA_REG_HSM_HSM2HTF_FLAG20_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG21 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG21_POS                                     RBA_REG_HSM_UL(21)
#define RBA_REG_HSM_HSM2HTF_FLAG21_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG22 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG22_POS                                     RBA_REG_HSM_UL(22)
#define RBA_REG_HSM_HSM2HTF_FLAG22_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG23 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG23_POS                                     RBA_REG_HSM_UL(23)
#define RBA_REG_HSM_HSM2HTF_FLAG23_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG24 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG24_POS                                     RBA_REG_HSM_UL(24)
#define RBA_REG_HSM_HSM2HTF_FLAG24_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG25 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG25_POS                                     RBA_REG_HSM_UL(25)
#define RBA_REG_HSM_HSM2HTF_FLAG25_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG26 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG26_POS                                     RBA_REG_HSM_UL(26)
#define RBA_REG_HSM_HSM2HTF_FLAG26_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG27 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG27_POS                                     RBA_REG_HSM_UL(27)
#define RBA_REG_HSM_HSM2HTF_FLAG27_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG28 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG28_POS                                     RBA_REG_HSM_UL(28)
#define RBA_REG_HSM_HSM2HTF_FLAG28_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG29 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG29_POS                                     RBA_REG_HSM_UL(29)
#define RBA_REG_HSM_HSM2HTF_FLAG29_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG30 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG30_POS                                     RBA_REG_HSM_UL(30)
#define RBA_REG_HSM_HSM2HTF_FLAG30_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTF_FLAG31 (RW) */
#define RBA_REG_HSM_HSM2HTF_FLAG31_POS                                     RBA_REG_HSM_UL(31)
#define RBA_REG_HSM_HSM2HTF_FLAG31_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE0 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE0_POS                                       RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_HSM2HTIE_IE0_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE1 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE1_POS                                       RBA_REG_HSM_UL(1)
#define RBA_REG_HSM_HSM2HTIE_IE1_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE2 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE2_POS                                       RBA_REG_HSM_UL(2)
#define RBA_REG_HSM_HSM2HTIE_IE2_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE3 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE3_POS                                       RBA_REG_HSM_UL(3)
#define RBA_REG_HSM_HSM2HTIE_IE3_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE4 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE4_POS                                       RBA_REG_HSM_UL(4)
#define RBA_REG_HSM_HSM2HTIE_IE4_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE5 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE5_POS                                       RBA_REG_HSM_UL(5)
#define RBA_REG_HSM_HSM2HTIE_IE5_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE6 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE6_POS                                       RBA_REG_HSM_UL(6)
#define RBA_REG_HSM_HSM2HTIE_IE6_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE7 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE7_POS                                       RBA_REG_HSM_UL(7)
#define RBA_REG_HSM_HSM2HTIE_IE7_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE8 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE8_POS                                       RBA_REG_HSM_UL(8)
#define RBA_REG_HSM_HSM2HTIE_IE8_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE9 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE9_POS                                       RBA_REG_HSM_UL(9)
#define RBA_REG_HSM_HSM2HTIE_IE9_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE10 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE10_POS                                      RBA_REG_HSM_UL(10)
#define RBA_REG_HSM_HSM2HTIE_IE10_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE11 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE11_POS                                      RBA_REG_HSM_UL(11)
#define RBA_REG_HSM_HSM2HTIE_IE11_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE12 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE12_POS                                      RBA_REG_HSM_UL(12)
#define RBA_REG_HSM_HSM2HTIE_IE12_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE13 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE13_POS                                      RBA_REG_HSM_UL(13)
#define RBA_REG_HSM_HSM2HTIE_IE13_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE14 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE14_POS                                      RBA_REG_HSM_UL(14)
#define RBA_REG_HSM_HSM2HTIE_IE14_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE15 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE15_POS                                      RBA_REG_HSM_UL(15)
#define RBA_REG_HSM_HSM2HTIE_IE15_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE16 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE16_POS                                      RBA_REG_HSM_UL(16)
#define RBA_REG_HSM_HSM2HTIE_IE16_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE17 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE17_POS                                      RBA_REG_HSM_UL(17)
#define RBA_REG_HSM_HSM2HTIE_IE17_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE18 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE18_POS                                      RBA_REG_HSM_UL(18)
#define RBA_REG_HSM_HSM2HTIE_IE18_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE19 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE19_POS                                      RBA_REG_HSM_UL(19)
#define RBA_REG_HSM_HSM2HTIE_IE19_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE20 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE20_POS                                      RBA_REG_HSM_UL(20)
#define RBA_REG_HSM_HSM2HTIE_IE20_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE21 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE21_POS                                      RBA_REG_HSM_UL(21)
#define RBA_REG_HSM_HSM2HTIE_IE21_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE22 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE22_POS                                      RBA_REG_HSM_UL(22)
#define RBA_REG_HSM_HSM2HTIE_IE22_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE23 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE23_POS                                      RBA_REG_HSM_UL(23)
#define RBA_REG_HSM_HSM2HTIE_IE23_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE24 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE24_POS                                      RBA_REG_HSM_UL(24)
#define RBA_REG_HSM_HSM2HTIE_IE24_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE25 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE25_POS                                      RBA_REG_HSM_UL(25)
#define RBA_REG_HSM_HSM2HTIE_IE25_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE26 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE26_POS                                      RBA_REG_HSM_UL(26)
#define RBA_REG_HSM_HSM2HTIE_IE26_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE27 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE27_POS                                      RBA_REG_HSM_UL(27)
#define RBA_REG_HSM_HSM2HTIE_IE27_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE28 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE28_POS                                      RBA_REG_HSM_UL(28)
#define RBA_REG_HSM_HSM2HTIE_IE28_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE29 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE29_POS                                      RBA_REG_HSM_UL(29)
#define RBA_REG_HSM_HSM2HTIE_IE29_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE30 (RW) */
#define RBA_REG_HSM_HSM2HTIE_IE30_POS                                      RBA_REG_HSM_UL(30)
#define RBA_REG_HSM_HSM2HTIE_IE30_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTIE_IE31 (RO) */
#define RBA_REG_HSM_HSM2HTIE_IE31_POS                                      RBA_REG_HSM_UL(31)
#define RBA_REG_HSM_HSM2HTIE_IE31_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG0 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG0_POS                                      RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_HT2HSMF_FLAG0_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG1 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG1_POS                                      RBA_REG_HSM_UL(1)
#define RBA_REG_HSM_HT2HSMF_FLAG1_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG2 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG2_POS                                      RBA_REG_HSM_UL(2)
#define RBA_REG_HSM_HT2HSMF_FLAG2_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG3 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG3_POS                                      RBA_REG_HSM_UL(3)
#define RBA_REG_HSM_HT2HSMF_FLAG3_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG4 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG4_POS                                      RBA_REG_HSM_UL(4)
#define RBA_REG_HSM_HT2HSMF_FLAG4_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG5 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG5_POS                                      RBA_REG_HSM_UL(5)
#define RBA_REG_HSM_HT2HSMF_FLAG5_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG6 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG6_POS                                      RBA_REG_HSM_UL(6)
#define RBA_REG_HSM_HT2HSMF_FLAG6_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG7 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG7_POS                                      RBA_REG_HSM_UL(7)
#define RBA_REG_HSM_HT2HSMF_FLAG7_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG8 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG8_POS                                      RBA_REG_HSM_UL(8)
#define RBA_REG_HSM_HT2HSMF_FLAG8_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG9 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG9_POS                                      RBA_REG_HSM_UL(9)
#define RBA_REG_HSM_HT2HSMF_FLAG9_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG10 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG10_POS                                     RBA_REG_HSM_UL(10)
#define RBA_REG_HSM_HT2HSMF_FLAG10_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG11 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG11_POS                                     RBA_REG_HSM_UL(11)
#define RBA_REG_HSM_HT2HSMF_FLAG11_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG12 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG12_POS                                     RBA_REG_HSM_UL(12)
#define RBA_REG_HSM_HT2HSMF_FLAG12_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG13 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG13_POS                                     RBA_REG_HSM_UL(13)
#define RBA_REG_HSM_HT2HSMF_FLAG13_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG14 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG14_POS                                     RBA_REG_HSM_UL(14)
#define RBA_REG_HSM_HT2HSMF_FLAG14_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG15 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG15_POS                                     RBA_REG_HSM_UL(15)
#define RBA_REG_HSM_HT2HSMF_FLAG15_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG16 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG16_POS                                     RBA_REG_HSM_UL(16)
#define RBA_REG_HSM_HT2HSMF_FLAG16_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG17 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG17_POS                                     RBA_REG_HSM_UL(17)
#define RBA_REG_HSM_HT2HSMF_FLAG17_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG18 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG18_POS                                     RBA_REG_HSM_UL(18)
#define RBA_REG_HSM_HT2HSMF_FLAG18_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG19 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG19_POS                                     RBA_REG_HSM_UL(19)
#define RBA_REG_HSM_HT2HSMF_FLAG19_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG20 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG20_POS                                     RBA_REG_HSM_UL(20)
#define RBA_REG_HSM_HT2HSMF_FLAG20_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG21 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG21_POS                                     RBA_REG_HSM_UL(21)
#define RBA_REG_HSM_HT2HSMF_FLAG21_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG22 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG22_POS                                     RBA_REG_HSM_UL(22)
#define RBA_REG_HSM_HT2HSMF_FLAG22_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG23 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG23_POS                                     RBA_REG_HSM_UL(23)
#define RBA_REG_HSM_HT2HSMF_FLAG23_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG24 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG24_POS                                     RBA_REG_HSM_UL(24)
#define RBA_REG_HSM_HT2HSMF_FLAG24_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG25 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG25_POS                                     RBA_REG_HSM_UL(25)
#define RBA_REG_HSM_HT2HSMF_FLAG25_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG26 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG26_POS                                     RBA_REG_HSM_UL(26)
#define RBA_REG_HSM_HT2HSMF_FLAG26_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG27 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG27_POS                                     RBA_REG_HSM_UL(27)
#define RBA_REG_HSM_HT2HSMF_FLAG27_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG28 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG28_POS                                     RBA_REG_HSM_UL(28)
#define RBA_REG_HSM_HT2HSMF_FLAG28_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG29 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG29_POS                                     RBA_REG_HSM_UL(29)
#define RBA_REG_HSM_HT2HSMF_FLAG29_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG30 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG30_POS                                     RBA_REG_HSM_UL(30)
#define RBA_REG_HSM_HT2HSMF_FLAG30_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMF_FLAG31 (RW) */
#define RBA_REG_HSM_HT2HSMF_FLAG31_POS                                     RBA_REG_HSM_UL(31)
#define RBA_REG_HSM_HT2HSMF_FLAG31_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE0 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE0_POS                                       RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_HT2HSMIE_IE0_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE1 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE1_POS                                       RBA_REG_HSM_UL(1)
#define RBA_REG_HSM_HT2HSMIE_IE1_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE2 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE2_POS                                       RBA_REG_HSM_UL(2)
#define RBA_REG_HSM_HT2HSMIE_IE2_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE3 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE3_POS                                       RBA_REG_HSM_UL(3)
#define RBA_REG_HSM_HT2HSMIE_IE3_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE4 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE4_POS                                       RBA_REG_HSM_UL(4)
#define RBA_REG_HSM_HT2HSMIE_IE4_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE5 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE5_POS                                       RBA_REG_HSM_UL(5)
#define RBA_REG_HSM_HT2HSMIE_IE5_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE6 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE6_POS                                       RBA_REG_HSM_UL(6)
#define RBA_REG_HSM_HT2HSMIE_IE6_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE7 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE7_POS                                       RBA_REG_HSM_UL(7)
#define RBA_REG_HSM_HT2HSMIE_IE7_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE8 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE8_POS                                       RBA_REG_HSM_UL(8)
#define RBA_REG_HSM_HT2HSMIE_IE8_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE9 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE9_POS                                       RBA_REG_HSM_UL(9)
#define RBA_REG_HSM_HT2HSMIE_IE9_LEN                                       RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE10 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE10_POS                                      RBA_REG_HSM_UL(10)
#define RBA_REG_HSM_HT2HSMIE_IE10_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE11 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE11_POS                                      RBA_REG_HSM_UL(11)
#define RBA_REG_HSM_HT2HSMIE_IE11_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE12 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE12_POS                                      RBA_REG_HSM_UL(12)
#define RBA_REG_HSM_HT2HSMIE_IE12_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE13 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE13_POS                                      RBA_REG_HSM_UL(13)
#define RBA_REG_HSM_HT2HSMIE_IE13_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE14 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE14_POS                                      RBA_REG_HSM_UL(14)
#define RBA_REG_HSM_HT2HSMIE_IE14_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE15 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE15_POS                                      RBA_REG_HSM_UL(15)
#define RBA_REG_HSM_HT2HSMIE_IE15_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE16 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE16_POS                                      RBA_REG_HSM_UL(16)
#define RBA_REG_HSM_HT2HSMIE_IE16_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE17 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE17_POS                                      RBA_REG_HSM_UL(17)
#define RBA_REG_HSM_HT2HSMIE_IE17_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE18 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE18_POS                                      RBA_REG_HSM_UL(18)
#define RBA_REG_HSM_HT2HSMIE_IE18_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE19 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE19_POS                                      RBA_REG_HSM_UL(19)
#define RBA_REG_HSM_HT2HSMIE_IE19_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE20 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE20_POS                                      RBA_REG_HSM_UL(20)
#define RBA_REG_HSM_HT2HSMIE_IE20_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE21 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE21_POS                                      RBA_REG_HSM_UL(21)
#define RBA_REG_HSM_HT2HSMIE_IE21_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE22 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE22_POS                                      RBA_REG_HSM_UL(22)
#define RBA_REG_HSM_HT2HSMIE_IE22_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE23 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE23_POS                                      RBA_REG_HSM_UL(23)
#define RBA_REG_HSM_HT2HSMIE_IE23_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE24 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE24_POS                                      RBA_REG_HSM_UL(24)
#define RBA_REG_HSM_HT2HSMIE_IE24_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE25 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE25_POS                                      RBA_REG_HSM_UL(25)
#define RBA_REG_HSM_HT2HSMIE_IE25_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE26 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE26_POS                                      RBA_REG_HSM_UL(26)
#define RBA_REG_HSM_HT2HSMIE_IE26_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE27 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE27_POS                                      RBA_REG_HSM_UL(27)
#define RBA_REG_HSM_HT2HSMIE_IE27_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE28 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE28_POS                                      RBA_REG_HSM_UL(28)
#define RBA_REG_HSM_HT2HSMIE_IE28_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE29 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE29_POS                                      RBA_REG_HSM_UL(29)
#define RBA_REG_HSM_HT2HSMIE_IE29_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE30 (RW) */
#define RBA_REG_HSM_HT2HSMIE_IE30_POS                                      RBA_REG_HSM_UL(30)
#define RBA_REG_HSM_HT2HSMIE_IE30_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMIE_IE31 (RO) */
#define RBA_REG_HSM_HT2HSMIE_IE31_POS                                      RBA_REG_HSM_UL(31)
#define RBA_REG_HSM_HT2HSMIE_IE31_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS0 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS0_POS                                    RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_HSM2HTS_STATUS0_LEN                                    RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS1 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS1_POS                                    RBA_REG_HSM_UL(1)
#define RBA_REG_HSM_HSM2HTS_STATUS1_LEN                                    RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS2 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS2_POS                                    RBA_REG_HSM_UL(2)
#define RBA_REG_HSM_HSM2HTS_STATUS2_LEN                                    RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS3 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS3_POS                                    RBA_REG_HSM_UL(3)
#define RBA_REG_HSM_HSM2HTS_STATUS3_LEN                                    RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS4 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS4_POS                                    RBA_REG_HSM_UL(4)
#define RBA_REG_HSM_HSM2HTS_STATUS4_LEN                                    RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS5 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS5_POS                                    RBA_REG_HSM_UL(5)
#define RBA_REG_HSM_HSM2HTS_STATUS5_LEN                                    RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS6 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS6_POS                                    RBA_REG_HSM_UL(6)
#define RBA_REG_HSM_HSM2HTS_STATUS6_LEN                                    RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS7 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS7_POS                                    RBA_REG_HSM_UL(7)
#define RBA_REG_HSM_HSM2HTS_STATUS7_LEN                                    RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS8 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS8_POS                                    RBA_REG_HSM_UL(8)
#define RBA_REG_HSM_HSM2HTS_STATUS8_LEN                                    RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS9 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS9_POS                                    RBA_REG_HSM_UL(9)
#define RBA_REG_HSM_HSM2HTS_STATUS9_LEN                                    RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS10 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS10_POS                                   RBA_REG_HSM_UL(10)
#define RBA_REG_HSM_HSM2HTS_STATUS10_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS11 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS11_POS                                   RBA_REG_HSM_UL(11)
#define RBA_REG_HSM_HSM2HTS_STATUS11_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS12 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS12_POS                                   RBA_REG_HSM_UL(12)
#define RBA_REG_HSM_HSM2HTS_STATUS12_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS13 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS13_POS                                   RBA_REG_HSM_UL(13)
#define RBA_REG_HSM_HSM2HTS_STATUS13_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS14 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS14_POS                                   RBA_REG_HSM_UL(14)
#define RBA_REG_HSM_HSM2HTS_STATUS14_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS15 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS15_POS                                   RBA_REG_HSM_UL(15)
#define RBA_REG_HSM_HSM2HTS_STATUS15_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS16 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS16_POS                                   RBA_REG_HSM_UL(16)
#define RBA_REG_HSM_HSM2HTS_STATUS16_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS17 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS17_POS                                   RBA_REG_HSM_UL(17)
#define RBA_REG_HSM_HSM2HTS_STATUS17_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS18 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS18_POS                                   RBA_REG_HSM_UL(18)
#define RBA_REG_HSM_HSM2HTS_STATUS18_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS19 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS19_POS                                   RBA_REG_HSM_UL(19)
#define RBA_REG_HSM_HSM2HTS_STATUS19_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS20 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS20_POS                                   RBA_REG_HSM_UL(20)
#define RBA_REG_HSM_HSM2HTS_STATUS20_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS21 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS21_POS                                   RBA_REG_HSM_UL(21)
#define RBA_REG_HSM_HSM2HTS_STATUS21_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS22 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS22_POS                                   RBA_REG_HSM_UL(22)
#define RBA_REG_HSM_HSM2HTS_STATUS22_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS23 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS23_POS                                   RBA_REG_HSM_UL(23)
#define RBA_REG_HSM_HSM2HTS_STATUS23_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS24 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS24_POS                                   RBA_REG_HSM_UL(24)
#define RBA_REG_HSM_HSM2HTS_STATUS24_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS25 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS25_POS                                   RBA_REG_HSM_UL(25)
#define RBA_REG_HSM_HSM2HTS_STATUS25_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS26 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS26_POS                                   RBA_REG_HSM_UL(26)
#define RBA_REG_HSM_HSM2HTS_STATUS26_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS27 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS27_POS                                   RBA_REG_HSM_UL(27)
#define RBA_REG_HSM_HSM2HTS_STATUS27_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS28 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS28_POS                                   RBA_REG_HSM_UL(28)
#define RBA_REG_HSM_HSM2HTS_STATUS28_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS29 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS29_POS                                   RBA_REG_HSM_UL(29)
#define RBA_REG_HSM_HSM2HTS_STATUS29_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS30 (RW) */
#define RBA_REG_HSM_HSM2HTS_STATUS30_POS                                   RBA_REG_HSM_UL(30)
#define RBA_REG_HSM_HSM2HTS_STATUS30_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HSM2HTS_STATUS31 (RO) */
#define RBA_REG_HSM_HSM2HTS_STATUS31_POS                                   RBA_REG_HSM_UL(31)
#define RBA_REG_HSM_HSM2HTS_STATUS31_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS0 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS0_POS                                    RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_HT2HSMS_STATUS0_LEN                                    RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS1 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS1_POS                                    RBA_REG_HSM_UL(1)
#define RBA_REG_HSM_HT2HSMS_STATUS1_LEN                                    RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS2 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS2_POS                                    RBA_REG_HSM_UL(2)
#define RBA_REG_HSM_HT2HSMS_STATUS2_LEN                                    RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS3 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS3_POS                                    RBA_REG_HSM_UL(3)
#define RBA_REG_HSM_HT2HSMS_STATUS3_LEN                                    RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS4 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS4_POS                                    RBA_REG_HSM_UL(4)
#define RBA_REG_HSM_HT2HSMS_STATUS4_LEN                                    RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS5 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS5_POS                                    RBA_REG_HSM_UL(5)
#define RBA_REG_HSM_HT2HSMS_STATUS5_LEN                                    RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS6 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS6_POS                                    RBA_REG_HSM_UL(6)
#define RBA_REG_HSM_HT2HSMS_STATUS6_LEN                                    RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS7 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS7_POS                                    RBA_REG_HSM_UL(7)
#define RBA_REG_HSM_HT2HSMS_STATUS7_LEN                                    RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS8 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS8_POS                                    RBA_REG_HSM_UL(8)
#define RBA_REG_HSM_HT2HSMS_STATUS8_LEN                                    RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS9 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS9_POS                                    RBA_REG_HSM_UL(9)
#define RBA_REG_HSM_HT2HSMS_STATUS9_LEN                                    RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS10 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS10_POS                                   RBA_REG_HSM_UL(10)
#define RBA_REG_HSM_HT2HSMS_STATUS10_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS11 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS11_POS                                   RBA_REG_HSM_UL(11)
#define RBA_REG_HSM_HT2HSMS_STATUS11_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS12 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS12_POS                                   RBA_REG_HSM_UL(12)
#define RBA_REG_HSM_HT2HSMS_STATUS12_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS13 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS13_POS                                   RBA_REG_HSM_UL(13)
#define RBA_REG_HSM_HT2HSMS_STATUS13_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS14 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS14_POS                                   RBA_REG_HSM_UL(14)
#define RBA_REG_HSM_HT2HSMS_STATUS14_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS15 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS15_POS                                   RBA_REG_HSM_UL(15)
#define RBA_REG_HSM_HT2HSMS_STATUS15_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS16 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS16_POS                                   RBA_REG_HSM_UL(16)
#define RBA_REG_HSM_HT2HSMS_STATUS16_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS17 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS17_POS                                   RBA_REG_HSM_UL(17)
#define RBA_REG_HSM_HT2HSMS_STATUS17_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS18 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS18_POS                                   RBA_REG_HSM_UL(18)
#define RBA_REG_HSM_HT2HSMS_STATUS18_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS19 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS19_POS                                   RBA_REG_HSM_UL(19)
#define RBA_REG_HSM_HT2HSMS_STATUS19_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS20 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS20_POS                                   RBA_REG_HSM_UL(20)
#define RBA_REG_HSM_HT2HSMS_STATUS20_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS21 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS21_POS                                   RBA_REG_HSM_UL(21)
#define RBA_REG_HSM_HT2HSMS_STATUS21_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS22 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS22_POS                                   RBA_REG_HSM_UL(22)
#define RBA_REG_HSM_HT2HSMS_STATUS22_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS23 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS23_POS                                   RBA_REG_HSM_UL(23)
#define RBA_REG_HSM_HT2HSMS_STATUS23_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS24 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS24_POS                                   RBA_REG_HSM_UL(24)
#define RBA_REG_HSM_HT2HSMS_STATUS24_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS25 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS25_POS                                   RBA_REG_HSM_UL(25)
#define RBA_REG_HSM_HT2HSMS_STATUS25_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS26 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS26_POS                                   RBA_REG_HSM_UL(26)
#define RBA_REG_HSM_HT2HSMS_STATUS26_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS27 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS27_POS                                   RBA_REG_HSM_UL(27)
#define RBA_REG_HSM_HT2HSMS_STATUS27_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS28 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS28_POS                                   RBA_REG_HSM_UL(28)
#define RBA_REG_HSM_HT2HSMS_STATUS28_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS29 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS29_POS                                   RBA_REG_HSM_UL(29)
#define RBA_REG_HSM_HT2HSMS_STATUS29_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS30 (RW) */
#define RBA_REG_HSM_HT2HSMS_STATUS30_POS                                   RBA_REG_HSM_UL(30)
#define RBA_REG_HSM_HT2HSMS_STATUS30_LEN                                   RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_HT2HSMS_STATUS31 (RO) */
#define RBA_REG_HSM_HT2HSMS_STATUS31_POS                                   RBA_REG_HSM_UL(31)
#define RBA_REG_HSM_HT2HSMS_STATUS31_LEN                                   RBA_REG_HSM_UL(1)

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
