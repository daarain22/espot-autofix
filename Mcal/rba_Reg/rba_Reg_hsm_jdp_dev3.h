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

#ifndef RBA_HSM_JDP_DEV3_H
#define RBA_HSM_JDP_DEV3_H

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
    volatile uint32 CR;                                              //[0xA3F84000] : HSM Control Register
    volatile uint32 CONF;                                            //[0xA3F84004] : HSM Configuration Register
    volatile uint32 SR;                                              //[0xA3F84008] : HSM Status Register
    volatile uint32 IF;                                              //[0xA3F8400C] : HSM Internal Flags
    volatile uint32 IE;                                              //[0xA3F84010] : HSM Internal Interrupt Enable
    volatile uint32 NSIF;                                            //[0xA3F84014] : HSM Non Secure Interrupt Enable
    volatile uint32 NSIE;                                            //[0xA3F84018] : HSM Non Secure Interrupt Enable
    volatile uint32 ESTS;                                            //[0xA3F8401C] : HSM External Sensor Triggers Status
    volatile uint32 ESIE;                                            //[0xA3F84020] : HSM External Sensors Interrupt Enable
    volatile uint32 RESERVED0[7];                                    //[0xA3F84024...0xA3F8403F] : reserved space
    volatile uint32 ECCSR;                                           //[0xA3F84040] : HSM ECC Status Register
    volatile uint32 ECCIE;                                           //[0xA3F84044] : HSM ECC Interrupt enable Register
    volatile uint32 PRECCA;                                          //[0xA3F84048] : HSM Platform RAM ECC Address
    volatile uint32 ICECCA;                                          //[0xA3F8404C] : HSM Instruction Cache ECC Address
    volatile uint32 RESERVED1[4];                                    //[0xA3F84050...0xA3F8405F] : reserved space
    volatile uint32 IOCTL;                                           //[0xA3F84060] : HSM IO Control
    volatile uint32 RESERVED2[3];                                    //[0xA3F84064...0xA3F8406F] : reserved space
    volatile uint32 RESCR;                                           //[0xA3F84070] : HSM Reset Control
    volatile uint32 RESERVED3[3];                                    //[0xA3F84074...0xA3F8407F] : reserved space
    volatile uint32 ICKCTL;                                          //[0xA3F84080] : HSM Internal Clock Control
    volatile uint32 RESERVED4[1];                                    //[0xA3F84084...0xA3F84087] : reserved space
    volatile uint32 CKDIV0;                                          //[0xA3F84088] : HSM Clock Divider 0
    volatile uint32 CKDIV1;                                          //[0xA3F8408C] : HSM Clock Divider 1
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

/* RBA_REG_HSM_IE_IE (RW) */
#define RBA_REG_HSM_IE_IE_POS                                              RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_IE_IE_LEN                                              RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_NSIF_NSIF (RW) */
#define RBA_REG_HSM_NSIF_NSIF_POS                                          RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_NSIF_NSIF_LEN                                          RBA_REG_HSM_UL(32)

/* RBA_REG_HSM_NSIE_NSIE (RW) */
#define RBA_REG_HSM_NSIE_NSIE_POS                                          RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_NSIE_NSIE_LEN                                          RBA_REG_HSM_UL(32)

/* RBA_REG_HSM_ESTS_HVD_E (W1C) */
#define RBA_REG_HSM_ESTS_HVD_E_POS                                         RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_ESTS_HVD_E_LEN                                         RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ESTS_TC_H (W1C) */
#define RBA_REG_HSM_ESTS_TC_H_POS                                          RBA_REG_HSM_UL(1)
#define RBA_REG_HSM_ESTS_TC_H_LEN                                          RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ESTS_TC_L (W1C) */
#define RBA_REG_HSM_ESTS_TC_L_POS                                          RBA_REG_HSM_UL(2)
#define RBA_REG_HSM_ESTS_TC_L_LEN                                          RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ESIE_ESIE (RW) */
#define RBA_REG_HSM_ESIE_ESIE_POS                                          RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_ESIE_ESIE_LEN                                          RBA_REG_HSM_UL(3)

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

/* RBA_REG_HSM_IOCTL_DO_EN (RW) */
#define RBA_REG_HSM_IOCTL_DO_EN_POS                                        RBA_REG_HSM_UL(31)
#define RBA_REG_HSM_IOCTL_DO_EN_LEN                                        RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_RESCR_HSM_DRES (RW) */
#define RBA_REG_HSM_RESCR_HSM_DRES_POS                                     RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_RESCR_HSM_DRES_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_RESCR_HSM_FRES (RW) */
#define RBA_REG_HSM_RESCR_HSM_FRES_POS                                     RBA_REG_HSM_UL(1)
#define RBA_REG_HSM_RESCR_HSM_FRES_LEN                                     RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_RESCR_HSM_ASO (RW) */
#define RBA_REG_HSM_RESCR_HSM_ASO_POS                                      RBA_REG_HSM_UL(16)
#define RBA_REG_HSM_RESCR_HSM_ASO_LEN                                      RBA_REG_HSM_UL(1)

/* RBA_REG_HSM_ICKCTL_PCKG (RW) */
#define RBA_REG_HSM_ICKCTL_PCKG_POS                                        RBA_REG_HSM_UL(0)
#define RBA_REG_HSM_ICKCTL_PCKG_LEN                                        RBA_REG_HSM_UL(16)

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
