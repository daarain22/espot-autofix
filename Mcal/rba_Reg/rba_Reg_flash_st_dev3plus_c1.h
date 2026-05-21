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

#ifndef RBA_FLASH_ST_DEV3PLUS_C1_H
#define RBA_FLASH_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_FLASH_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module FLASH on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 MCR;                                             //[0xFFFE0000] : Module Configuration Register
    volatile uint32 MCRA;                                            //[0xFFFE0004] : Alternate Module Configuration Register
    volatile uint32 MCRE;                                            //[0xFFFE0008] : Extended Module Configuration Register
    volatile uint32 RESERVED0[1];                                    //[0xFFFE000C...0xFFFE000F] : reserved space
    volatile uint32 LOCK[4];                                         //[0xFFFE0010...0xFFFE001C] : Lock 0 register
    volatile uint32 RESERVED1[2];                                    //[0xFFFE0020...0xFFFE0027] : reserved space
    volatile uint32 LOCK0A;                                          //[0xFFFE0028] : Alternate Lock 0 register
    volatile uint32 LOCK1A;                                          //[0xFFFE002C] : Alternate Lock 1 register
    volatile uint32 RESERVED2[2];                                    //[0xFFFE0030...0xFFFE0037] : reserved space
    volatile uint32 SEL[4];                                          //[0xFFFE0038...0xFFFE0044] : Select 0 register
    volatile uint32 MCR2;                                            //[0xFFFE0048] : Module Configuration Register 2
    volatile uint32 PADR;                                            //[0xFFFE004C] : Parallel Address Register
    volatile uint32 ADR;                                             //[0xFFFE0050] : Address register
    volatile uint32 UT0;                                             //[0xFFFE0054] : UTest 0 register
    volatile uint32 UM[10];                                          //[0xFFFE0058...0xFFFE007C] : UMISR register
    volatile uint32 OPP[4];                                          //[0xFFFE0080...0xFFFE008C] : Over-Program Protection 0 register
    volatile uint32 TMD;                                             //[0xFFFE0090] : Test Mode Disable Password Check register
} rba_Reg_FLASH_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_FLASH_tst FLASH          RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_FLASH_MCR_EHV (RW) */
#define RBA_REG_FLASH_MCR_EHV_POS                                          RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_MCR_EHV_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR_ESUS (RW) */
#define RBA_REG_FLASH_MCR_ESUS_POS                                         RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_MCR_ESUS_LEN                                         RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR_ERS (RW) */
#define RBA_REG_FLASH_MCR_ERS_POS                                          RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_MCR_ERS_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR_PSUS (RW) */
#define RBA_REG_FLASH_MCR_PSUS_POS                                         RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_MCR_PSUS_LEN                                         RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR_PGM (RW) */
#define RBA_REG_FLASH_MCR_PGM_POS                                          RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_MCR_PGM_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR_FERS (RW) */
#define RBA_REG_FLASH_MCR_FERS_POS                                         RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH_MCR_FERS_LEN                                         RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR_PECIE (RW) */
#define RBA_REG_FLASH_MCR_PECIE_POS                                        RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_MCR_PECIE_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR_PEG (RO) */
#define RBA_REG_FLASH_MCR_PEG_POS                                          RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_MCR_PEG_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR_DONE (RO) */
#define RBA_REG_FLASH_MCR_DONE_POS                                         RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH_MCR_DONE_LEN                                         RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR_PEAS (RO) */
#define RBA_REG_FLASH_MCR_PEAS_POS                                         RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH_MCR_PEAS_LEN                                         RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR_RE (RO) */
#define RBA_REG_FLASH_MCR_RE_POS                                           RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH_MCR_RE_LEN                                           RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR_SBC (W1C) */
#define RBA_REG_FLASH_MCR_SBC_POS                                          RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH_MCR_SBC_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR_RWE (W1C) */
#define RBA_REG_FLASH_MCR_RWE_POS                                          RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH_MCR_RWE_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR_EER (W1C) */
#define RBA_REG_FLASH_MCR_EER_POS                                          RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH_MCR_EER_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR_PES (W1C) */
#define RBA_REG_FLASH_MCR_PES_POS                                          RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_MCR_PES_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR_PEP (W1C) */
#define RBA_REG_FLASH_MCR_PEP_POS                                          RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH_MCR_PEP_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR_LSW (W1C) */
#define RBA_REG_FLASH_MCR_LSW_POS                                          RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH_MCR_LSW_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR_SAK (W1C) */
#define RBA_REG_FLASH_MCR_SAK_POS                                          RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH_MCR_SAK_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR_DWEE (W1C) */
#define RBA_REG_FLASH_MCR_DWEE_POS                                         RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_MCR_DWEE_LEN                                         RBA_REG_FLASH_UL(4)

/* RBA_REG_FLASH_MCR_EEE (W1C) */
#define RBA_REG_FLASH_MCR_EEE_POS                                          RBA_REG_FLASH_UL(28)
#define RBA_REG_FLASH_MCR_EEE_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR_AEE (W1C) */
#define RBA_REG_FLASH_MCR_AEE_POS                                          RBA_REG_FLASH_UL(29)
#define RBA_REG_FLASH_MCR_AEE_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR_RRE (W1C) */
#define RBA_REG_FLASH_MCR_RRE_POS                                          RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH_MCR_RRE_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCRA_EHVA (RW) */
#define RBA_REG_FLASH_MCRA_EHVA_POS                                        RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_MCRA_EHVA_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCRA_ESUSA (RW) */
#define RBA_REG_FLASH_MCRA_ESUSA_POS                                       RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_MCRA_ESUSA_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCRA_ERSA (RW) */
#define RBA_REG_FLASH_MCRA_ERSA_POS                                        RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_MCRA_ERSA_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCRA_PSUSA (RW) */
#define RBA_REG_FLASH_MCRA_PSUSA_POS                                       RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_MCRA_PSUSA_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCRA_PGMA (RW) */
#define RBA_REG_FLASH_MCRA_PGMA_POS                                        RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_MCRA_PGMA_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCRA_PEGA (RO) */
#define RBA_REG_FLASH_MCRA_PEGA_POS                                        RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_MCRA_PEGA_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCRA_DONEA (RO) */
#define RBA_REG_FLASH_MCRA_DONEA_POS                                       RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH_MCRA_DONEA_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCRA_PEASA (RO) */
#define RBA_REG_FLASH_MCRA_PEASA_POS                                       RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH_MCRA_PEASA_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCRA_PESA (W1C) */
#define RBA_REG_FLASH_MCRA_PESA_POS                                        RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_MCRA_PESA_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCRA_PEPA (W1C) */
#define RBA_REG_FLASH_MCRA_PEPA_POS                                        RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH_MCRA_PEPA_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCRA_LSWA (W1C) */
#define RBA_REG_FLASH_MCRA_LSWA_POS                                        RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH_MCRA_LSWA_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCRA_SAKA (RO) */
#define RBA_REG_FLASH_MCRA_SAKA_POS                                        RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH_MCRA_SAKA_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCRE_N16KL (RO) */
#define RBA_REG_FLASH_MCRE_N16KL_POS                                       RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_MCRE_N16KL_LEN                                       RBA_REG_FLASH_UL(3)

/* RBA_REG_FLASH_MCRE_N32KL (RO) */
#define RBA_REG_FLASH_MCRE_N32KL_POS                                       RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_MCRE_N32KL_LEN                                       RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_MCRE_N64KL (RO) */
#define RBA_REG_FLASH_MCRE_N64KL_POS                                       RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_MCRE_N64KL_LEN                                       RBA_REG_FLASH_UL(3)

/* RBA_REG_FLASH_MCRE_N16KM (RO) */
#define RBA_REG_FLASH_MCRE_N16KM_POS                                       RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_MCRE_N16KM_LEN                                       RBA_REG_FLASH_UL(3)

/* RBA_REG_FLASH_MCRE_N32KM (RO) */
#define RBA_REG_FLASH_MCRE_N32KM_POS                                       RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH_MCRE_N32KM_LEN                                       RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_MCRE_N64KM (RO) */
#define RBA_REG_FLASH_MCRE_N64KM_POS                                       RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH_MCRE_N64KM_LEN                                       RBA_REG_FLASH_UL(3)

/* RBA_REG_FLASH_MCRE_N16KH (RO) */
#define RBA_REG_FLASH_MCRE_N16KH_POS                                       RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_MCRE_N16KH_LEN                                       RBA_REG_FLASH_UL(3)

/* RBA_REG_FLASH_MCRE_N32KH (RO) */
#define RBA_REG_FLASH_MCRE_N32KH_POS                                       RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH_MCRE_N32KH_LEN                                       RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_MCRE_N64KH (RO) */
#define RBA_REG_FLASH_MCRE_N64KH_POS                                       RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH_MCRE_N64KH_LEN                                       RBA_REG_FLASH_UL(3)

/* RBA_REG_FLASH_MCRE_N256K (RO) */
#define RBA_REG_FLASH_MCRE_N256K_POS                                       RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_MCRE_N256K_LEN                                       RBA_REG_FLASH_UL(5)

/* RBA_REG_FLASH_MCRE_N8KH (RO) */
#define RBA_REG_FLASH_MCRE_N8KH_POS                                        RBA_REG_FLASH_UL(29)
#define RBA_REG_FLASH_MCRE_N8KH_LEN                                        RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_MCRE_HT (RO) */
#define RBA_REG_FLASH_MCRE_HT_POS                                          RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_MCRE_HT_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_LOCK0_MIDLOCK (RW) */
#define RBA_REG_FLASH_LOCK0_MIDLOCK_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_LOCK0_MIDLOCK_LEN                                    RBA_REG_FLASH_UL(16)

/* RBA_REG_FLASH_LOCK0_LOWLOCK (RW) */
#define RBA_REG_FLASH_LOCK0_LOWLOCK_POS                                    RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_LOCK0_LOWLOCK_LEN                                    RBA_REG_FLASH_UL(14)

/* RBA_REG_FLASH_LOCK0_TSLOCK (RW) */
#define RBA_REG_FLASH_LOCK0_TSLOCK_POS                                     RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_LOCK0_TSLOCK_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_LOCK1_HIGHLOCK (RW) */
#define RBA_REG_FLASH_LOCK1_HIGHLOCK_POS                                   RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_LOCK1_HIGHLOCK_LEN                                   RBA_REG_FLASH_UL(16)

/* RBA_REG_FLASH_LOCK2_A256KLOCK (RW) */
#define RBA_REG_FLASH_LOCK2_A256KLOCK_POS                                  RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_LOCK2_A256KLOCK_LEN                                  RBA_REG_FLASH_UL(32)

/* RBA_REG_FLASH_LOCK3_A256KLOCK (RW) */
#define RBA_REG_FLASH_LOCK3_A256KLOCK_POS                                  RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_LOCK3_A256KLOCK_LEN                                  RBA_REG_FLASH_UL(32)

/* RBA_REG_FLASH_LOCK0A_MIDLOCKA (RW) */
#define RBA_REG_FLASH_LOCK0A_MIDLOCKA_POS                                  RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_LOCK0A_MIDLOCKA_LEN                                  RBA_REG_FLASH_UL(16)

/* RBA_REG_FLASH_LOCK0A_LOWLOCKA (RW) */
#define RBA_REG_FLASH_LOCK0A_LOWLOCKA_POS                                  RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_LOCK0A_LOWLOCKA_LEN                                  RBA_REG_FLASH_UL(14)

/* RBA_REG_FLASH_LOCK0A_TSLOCKA (RW) */
#define RBA_REG_FLASH_LOCK0A_TSLOCKA_POS                                   RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_LOCK0A_TSLOCKA_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_LOCK1A_HIGHLOCKA (RW) */
#define RBA_REG_FLASH_LOCK1A_HIGHLOCKA_POS                                 RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_LOCK1A_HIGHLOCKA_LEN                                 RBA_REG_FLASH_UL(16)

/* RBA_REG_FLASH_SEL0_MIDSEL (RW) */
#define RBA_REG_FLASH_SEL0_MIDSEL_POS                                      RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_SEL0_MIDSEL_LEN                                      RBA_REG_FLASH_UL(16)

/* RBA_REG_FLASH_SEL0_LOWSEL (RW) */
#define RBA_REG_FLASH_SEL0_LOWSEL_POS                                      RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_SEL0_LOWSEL_LEN                                      RBA_REG_FLASH_UL(14)

/* RBA_REG_FLASH_SEL1_HIGHSEL (RW) */
#define RBA_REG_FLASH_SEL1_HIGHSEL_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_SEL1_HIGHSEL_LEN                                     RBA_REG_FLASH_UL(16)

/* RBA_REG_FLASH_SEL2_A256KSEL (RW) */
#define RBA_REG_FLASH_SEL2_A256KSEL_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_SEL2_A256KSEL_LEN                                    RBA_REG_FLASH_UL(32)

/* RBA_REG_FLASH_SEL3_A256KSEL (RW) */
#define RBA_REG_FLASH_SEL3_A256KSEL_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_SEL3_A256KSEL_LEN                                    RBA_REG_FLASH_UL(32)

/* RBA_REG_FLASH_MCR_PSBC (W1C) */
#define RBA_REG_FLASH_MCR_PSBC_POS                                         RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH_MCR_PSBC_LEN                                         RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR2_PRWE (W1C) */
#define RBA_REG_FLASH_MCR2_PRWE_POS                                        RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH_MCR2_PRWE_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR2_PEER (W1C) */
#define RBA_REG_FLASH_MCR2_PEER_POS                                        RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH_MCR2_PEER_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR2_PDWEE (RO) */
#define RBA_REG_FLASH_MCR2_PDWEE_POS                                       RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_MCR2_PDWEE_LEN                                       RBA_REG_FLASH_UL(4)

/* RBA_REG_FLASH_MCR2_PEEE (W1C) */
#define RBA_REG_FLASH_MCR2_PEEE_POS                                        RBA_REG_FLASH_UL(28)
#define RBA_REG_FLASH_MCR2_PEEE_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR2_PAEE (W1C) */
#define RBA_REG_FLASH_MCR2_PAEE_POS                                        RBA_REG_FLASH_UL(29)
#define RBA_REG_FLASH_MCR2_PAEE_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MCR2_PRRE (W1C) */
#define RBA_REG_FLASH_MCR2_PRRE_POS                                        RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH_MCR2_PRRE_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PADR_PADDR (RO) */
#define RBA_REG_FLASH_PADR_PADDR_POS                                       RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_PADR_PADDR_LEN                                       RBA_REG_FLASH_UL(21)

/* RBA_REG_FLASH_ADR_ADDR (RO) */
#define RBA_REG_FLASH_ADR_ADDR_POS                                         RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_ADR_ADDR_LEN                                         RBA_REG_FLASH_UL(21)

/* RBA_REG_FLASH_ADR_SAD (RO) */
#define RBA_REG_FLASH_ADR_SAD_POS                                          RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_ADR_SAD_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UT0_AID (RO) */
#define RBA_REG_FLASH_UT0_AID_POS                                          RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_UT0_AID_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UT0_AIE (RW) */
#define RBA_REG_FLASH_UT0_AIE_POS                                          RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_UT0_AIE_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UT0_AIS (RW) */
#define RBA_REG_FLASH_UT0_AIS_POS                                          RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_UT0_AIS_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UT0_MRV (RW) */
#define RBA_REG_FLASH_UT0_MRV_POS                                          RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_UT0_MRV_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UT0_MRE (RW) */
#define RBA_REG_FLASH_UT0_MRE_POS                                          RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_UT0_MRE_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UT0_AISUS (RW) */
#define RBA_REG_FLASH_UT0_AISUS_POS                                        RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH_UT0_AISUS_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UT0_AIBPE (RW) */
#define RBA_REG_FLASH_UT0_AIBPE_POS                                        RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_UT0_AIBPE_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UT0_NAIBP (RW) */
#define RBA_REG_FLASH_UT0_NAIBP_POS                                        RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_UT0_NAIBP_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UT0_CPE (RW) */
#define RBA_REG_FLASH_UT0_CPE_POS                                          RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_UT0_CPE_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UT0_CPA (RW) */
#define RBA_REG_FLASH_UT0_CPA_POS                                          RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH_UT0_CPA_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UT0_CPR (RW) */
#define RBA_REG_FLASH_UT0_CPR_POS                                          RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH_UT0_CPR_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UT0_SBCE (RW) */
#define RBA_REG_FLASH_UT0_SBCE_POS                                         RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH_UT0_SBCE_LEN                                         RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UT0_UTE (RW) */
#define RBA_REG_FLASH_UT0_UTE_POS                                          RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_UT0_UTE_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UMx_MISR (RW) */
#define RBA_REG_FLASH_UMx_MISR_POS                                         RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_UMx_MISR_LEN                                         RBA_REG_FLASH_UL(32)

/* RBA_REG_FLASH_UM9_MISR (RW) */
#define RBA_REG_FLASH_UM9_MISR_POS                                         RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_UM9_MISR_LEN                                         RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_OPP0_MIDOPP (RO) */
#define RBA_REG_FLASH_OPP0_MIDOPP_POS                                      RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_OPP0_MIDOPP_LEN                                      RBA_REG_FLASH_UL(16)

/* RBA_REG_FLASH_OPP0_LOWOPP (RO) */
#define RBA_REG_FLASH_OPP0_LOWOPP_POS                                      RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_OPP0_LOWOPP_LEN                                      RBA_REG_FLASH_UL(14)

/* RBA_REG_FLASH_OPP1_HIGHOPP (RO) */
#define RBA_REG_FLASH_OPP1_HIGHOPP_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_OPP1_HIGHOPP_LEN                                     RBA_REG_FLASH_UL(16)

/* RBA_REG_FLASH_OPP2_A256KOPP (RO) */
#define RBA_REG_FLASH_OPP2_A256KOPP_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_OPP2_A256KOPP_LEN                                    RBA_REG_FLASH_UL(32)

/* RBA_REG_FLASH_OPP3_A256KOPP (RO) */
#define RBA_REG_FLASH_OPP3_A256KOPP_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_OPP3_A256KOPP_LEN                                    RBA_REG_FLASH_UL(32)

/* RBA_REG_FLASH_TMD_PWD (RW) */
#define RBA_REG_FLASH_TMD_PWD_POS                                          RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_TMD_PWD_LEN                                          RBA_REG_FLASH_UL(32)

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
