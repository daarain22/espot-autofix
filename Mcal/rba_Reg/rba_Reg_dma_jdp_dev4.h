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

#ifndef RBA_DMA_JDP_DEV4_H
#define RBA_DMA_JDP_DEV4_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_DMA_UL(x) x##UL
typedef struct
{
    volatile uint32 SADDR;
    volatile uint16 ATTR;
    volatile uint16 SOFF;
    volatile uint32 NBYTES_MLX;
    volatile uint32 SLAST;
    volatile uint32 DADDR;
    volatile uint16 CITER_ELINKX;
    volatile uint16 DOFF;
    volatile uint32 DLASTSGA;
    volatile uint16 BITER_ELINKX;
    volatile uint16 CSR;
} rba_Reg_DMA_Tcd_Reg_tst;
#define  NBYTES_MLNO        NBYTES_MLX
#define  NBYTES_MLOFFNO     NBYTES_MLX
#define  NBYTES_MLOFFYES    NBYTES_MLX
#define CITER_ELINKYES        CITER_ELINKX
#define CITER_ELINKNO        CITER_ELINKX
#define BITER_ELINKYES        BITER_ELINKX
#define BITER_ELINKNO        BITER_ELINKX
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module DMA on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 CR;                                              //[0xFC0A0000] : Control Register
    volatile uint32 ES;                                              //[0xFC0A0004] : Error Status Register
    volatile uint32 ERQH;                                            //[0xFC0A0008] : Enable Request Register High
    volatile uint32 ERQL;                                            //[0xFC0A000C] : Enable Request Register
    volatile uint32 EEIH;                                            //[0xFC0A0010] : Enable Error Interrupt Register High
    volatile uint32 EEIL;                                            //[0xFC0A0014] : Enable Error Interrupt Register
    volatile uint8 SERQ;                                             //[0xFC0A0018] : Set Enable Request Register
    volatile uint8 CERQ;                                             //[0xFC0A0019] : Clear Enable Request Register
    volatile uint8 SEEI;                                             //[0xFC0A001A] : Set Enable Error Interrupt Register
    volatile uint8 CEEI;                                             //[0xFC0A001B] : Clear Enable Error Interrupt Register
    volatile uint8 CINT;                                             //[0xFC0A001C] : Clear Interrupt Request Register
    volatile uint8 CERR;                                             //[0xFC0A001D] : Clear Error Register
    volatile uint8 SSRT;                                             //[0xFC0A001E] : Set START Bit Register
    volatile uint8 CDNE;                                             //[0xFC0A001F] : Clear DONE Status Bit Register
    volatile uint32 INTH;                                            //[0xFC0A0020] : Interrupt Request Register High
    volatile uint32 INTL;                                            //[0xFC0A0024] : Interrupt Request Register
    volatile uint32 ERRH;                                            //[0xFC0A0028] : Error Register High
    volatile uint32 ERRL;                                            //[0xFC0A002C] : Error Register
    volatile uint32 HRSH;                                            //[0xFC0A0030] : Hardware Request Status Register High
    volatile uint32 HRSL;                                            //[0xFC0A0034] : Hardware Request Status Register
    volatile uint32 RESERVED0[50];                                   //[0xFC0A0038...0xFC0A00FF] : reserved space
    volatile uint8 DCHPRI[64];                                       //[0xFC0A0100...0xFC0A013F] : Channel n Priority Register
    volatile uint8 DCHMID[64];                                       //[0xFC0A0140...0xFC0A017F] : Channel n Master ID Register
    volatile uint8 RESERVED1[3712];                                  //[0xFC0A0180...0xFC0A0FFF] : reserved space
    rba_Reg_DMA_Tcd_Reg_tst        TCD[64];
    volatile uint16 RESERVED2[5120];
} rba_Reg_DMA_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_DMA_tst  DMA             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_DMA_tst eDMA[2]          RBA_REG_ATTR_MEM_BSS_SECTION;
#define eDMA_0         eDMA[0]
#define eDMA_1         eDMA[1]

#define eDMA_PTR(index) (&(eDMA[index]))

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

/* RBA_REG_DMA_CR_EDBG (RW) */
#define RBA_REG_DMA_CR_EDBG_POS                                            RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CR_EDBG_LEN                                            RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CR_ERCA (RW) */
#define RBA_REG_DMA_CR_ERCA_POS                                            RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CR_ERCA_LEN                                            RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CR_ERGA (RW) */
#define RBA_REG_DMA_CR_ERGA_POS                                            RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_CR_ERGA_LEN                                            RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CR_HOE (RW) */
#define RBA_REG_DMA_CR_HOE_POS                                             RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CR_HOE_LEN                                             RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CR_HALT (RW) */
#define RBA_REG_DMA_CR_HALT_POS                                            RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CR_HALT_LEN                                            RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CR_CLM (RW) */
#define RBA_REG_DMA_CR_CLM_POS                                             RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_CR_CLM_LEN                                             RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CR_EMLM (RW) */
#define RBA_REG_DMA_CR_EMLM_POS                                            RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_CR_EMLM_LEN                                            RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CR_GRP0PRI (RW) */
#define RBA_REG_DMA_CR_GRP0PRI_POS                                         RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_CR_GRP0PRI_LEN                                         RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CR_GRP1PRI (RW) */
#define RBA_REG_DMA_CR_GRP1PRI_POS                                         RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_CR_GRP1PRI_LEN                                         RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CR_GRP2PRI (RW) */
#define RBA_REG_DMA_CR_GRP2PRI_POS                                         RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CR_GRP2PRI_LEN                                         RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CR_GRP3PRI (RW) */
#define RBA_REG_DMA_CR_GRP3PRI_POS                                         RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CR_GRP3PRI_LEN                                         RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CR_ECX (RW) */
#define RBA_REG_DMA_CR_ECX_POS                                             RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CR_ECX_LEN                                             RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CR_CX (RW) */
#define RBA_REG_DMA_CR_CX_POS                                              RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CR_CX_LEN                                              RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ES_DBE (RO) */
#define RBA_REG_DMA_ES_DBE_POS                                             RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ES_DBE_LEN                                             RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ES_SBE (RO) */
#define RBA_REG_DMA_ES_SBE_POS                                             RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_ES_SBE_LEN                                             RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ES_SGE (RO) */
#define RBA_REG_DMA_ES_SGE_POS                                             RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_ES_SGE_LEN                                             RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ES_NCE (RO) */
#define RBA_REG_DMA_ES_NCE_POS                                             RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ES_NCE_LEN                                             RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ES_DOE (RO) */
#define RBA_REG_DMA_ES_DOE_POS                                             RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ES_DOE_LEN                                             RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ES_DAE (RO) */
#define RBA_REG_DMA_ES_DAE_POS                                             RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_ES_DAE_LEN                                             RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ES_SOE (RO) */
#define RBA_REG_DMA_ES_SOE_POS                                             RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_ES_SOE_LEN                                             RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ES_SAE (RO) */
#define RBA_REG_DMA_ES_SAE_POS                                             RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ES_SAE_LEN                                             RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ES_ERRCHN (RO) */
#define RBA_REG_DMA_ES_ERRCHN_POS                                          RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ES_ERRCHN_LEN                                          RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_ES_CPE (RO) */
#define RBA_REG_DMA_ES_CPE_POS                                             RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_ES_CPE_LEN                                             RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ES_GPE (RO) */
#define RBA_REG_DMA_ES_GPE_POS                                             RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_ES_GPE_LEN                                             RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ES_ECX (RO) */
#define RBA_REG_DMA_ES_ECX_POS                                             RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ES_ECX_LEN                                             RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ES_UCE (RO) */
#define RBA_REG_DMA_ES_UCE_POS                                             RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_ES_UCE_LEN                                             RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ES_VLD (RO) */
#define RBA_REG_DMA_ES_VLD_POS                                             RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_ES_VLD_LEN                                             RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ32 (RW) */
#define RBA_REG_DMA_ERQH_ERQ32_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ERQH_ERQ32_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ33 (RW) */
#define RBA_REG_DMA_ERQH_ERQ33_POS                                         RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_ERQH_ERQ33_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ34 (RW) */
#define RBA_REG_DMA_ERQH_ERQ34_POS                                         RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_ERQH_ERQ34_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ35 (RW) */
#define RBA_REG_DMA_ERQH_ERQ35_POS                                         RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ERQH_ERQ35_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ36 (RW) */
#define RBA_REG_DMA_ERQH_ERQ36_POS                                         RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ERQH_ERQ36_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ37 (RW) */
#define RBA_REG_DMA_ERQH_ERQ37_POS                                         RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_ERQH_ERQ37_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ38 (RW) */
#define RBA_REG_DMA_ERQH_ERQ38_POS                                         RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_ERQH_ERQ38_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ39 (RW) */
#define RBA_REG_DMA_ERQH_ERQ39_POS                                         RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ERQH_ERQ39_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ40 (RW) */
#define RBA_REG_DMA_ERQH_ERQ40_POS                                         RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ERQH_ERQ40_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ41 (RW) */
#define RBA_REG_DMA_ERQH_ERQ41_POS                                         RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_ERQH_ERQ41_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ42 (RW) */
#define RBA_REG_DMA_ERQH_ERQ42_POS                                         RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_ERQH_ERQ42_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ43 (RW) */
#define RBA_REG_DMA_ERQH_ERQ43_POS                                         RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_ERQH_ERQ43_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ44 (RW) */
#define RBA_REG_DMA_ERQH_ERQ44_POS                                         RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ERQH_ERQ44_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ45 (RW) */
#define RBA_REG_DMA_ERQH_ERQ45_POS                                         RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_ERQH_ERQ45_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ46 (RW) */
#define RBA_REG_DMA_ERQH_ERQ46_POS                                         RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_ERQH_ERQ46_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ47 (RW) */
#define RBA_REG_DMA_ERQH_ERQ47_POS                                         RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_ERQH_ERQ47_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ48 (RW) */
#define RBA_REG_DMA_ERQH_ERQ48_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ERQH_ERQ48_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ49 (RW) */
#define RBA_REG_DMA_ERQH_ERQ49_POS                                         RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_ERQH_ERQ49_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ50 (RW) */
#define RBA_REG_DMA_ERQH_ERQ50_POS                                         RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ERQH_ERQ50_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ51 (RW) */
#define RBA_REG_DMA_ERQH_ERQ51_POS                                         RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ERQH_ERQ51_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ52 (RW) */
#define RBA_REG_DMA_ERQH_ERQ52_POS                                         RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_ERQH_ERQ52_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ53 (RW) */
#define RBA_REG_DMA_ERQH_ERQ53_POS                                         RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_ERQH_ERQ53_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ54 (RW) */
#define RBA_REG_DMA_ERQH_ERQ54_POS                                         RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_ERQH_ERQ54_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ55 (RW) */
#define RBA_REG_DMA_ERQH_ERQ55_POS                                         RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_ERQH_ERQ55_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ56 (RW) */
#define RBA_REG_DMA_ERQH_ERQ56_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ERQH_ERQ56_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ57 (RW) */
#define RBA_REG_DMA_ERQH_ERQ57_POS                                         RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_ERQH_ERQ57_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ58 (RW) */
#define RBA_REG_DMA_ERQH_ERQ58_POS                                         RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_ERQH_ERQ58_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ59 (RW) */
#define RBA_REG_DMA_ERQH_ERQ59_POS                                         RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_ERQH_ERQ59_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ60 (RW) */
#define RBA_REG_DMA_ERQH_ERQ60_POS                                         RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_ERQH_ERQ60_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ61 (RW) */
#define RBA_REG_DMA_ERQH_ERQ61_POS                                         RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_ERQH_ERQ61_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ62 (RW) */
#define RBA_REG_DMA_ERQH_ERQ62_POS                                         RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_ERQH_ERQ62_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQH_ERQ63 (RW) */
#define RBA_REG_DMA_ERQH_ERQ63_POS                                         RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_ERQH_ERQ63_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ0 (RW) */
#define RBA_REG_DMA_ERQL_ERQ0_POS                                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ERQL_ERQ0_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ1 (RW) */
#define RBA_REG_DMA_ERQL_ERQ1_POS                                          RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_ERQL_ERQ1_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ2 (RW) */
#define RBA_REG_DMA_ERQL_ERQ2_POS                                          RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_ERQL_ERQ2_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ3 (RW) */
#define RBA_REG_DMA_ERQL_ERQ3_POS                                          RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ERQL_ERQ3_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ4 (RW) */
#define RBA_REG_DMA_ERQL_ERQ4_POS                                          RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ERQL_ERQ4_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ5 (RW) */
#define RBA_REG_DMA_ERQL_ERQ5_POS                                          RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_ERQL_ERQ5_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ6 (RW) */
#define RBA_REG_DMA_ERQL_ERQ6_POS                                          RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_ERQL_ERQ6_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ7 (RW) */
#define RBA_REG_DMA_ERQL_ERQ7_POS                                          RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ERQL_ERQ7_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ8 (RW) */
#define RBA_REG_DMA_ERQL_ERQ8_POS                                          RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ERQL_ERQ8_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ9 (RW) */
#define RBA_REG_DMA_ERQL_ERQ9_POS                                          RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_ERQL_ERQ9_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ10 (RW) */
#define RBA_REG_DMA_ERQL_ERQ10_POS                                         RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_ERQL_ERQ10_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ11 (RW) */
#define RBA_REG_DMA_ERQL_ERQ11_POS                                         RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_ERQL_ERQ11_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ12 (RW) */
#define RBA_REG_DMA_ERQL_ERQ12_POS                                         RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ERQL_ERQ12_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ13 (RW) */
#define RBA_REG_DMA_ERQL_ERQ13_POS                                         RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_ERQL_ERQ13_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ14 (RW) */
#define RBA_REG_DMA_ERQL_ERQ14_POS                                         RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_ERQL_ERQ14_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ15 (RW) */
#define RBA_REG_DMA_ERQL_ERQ15_POS                                         RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_ERQL_ERQ15_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ16 (RW) */
#define RBA_REG_DMA_ERQL_ERQ16_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ERQL_ERQ16_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ17 (RW) */
#define RBA_REG_DMA_ERQL_ERQ17_POS                                         RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_ERQL_ERQ17_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ18 (RW) */
#define RBA_REG_DMA_ERQL_ERQ18_POS                                         RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ERQL_ERQ18_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ19 (RW) */
#define RBA_REG_DMA_ERQL_ERQ19_POS                                         RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ERQL_ERQ19_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ20 (RW) */
#define RBA_REG_DMA_ERQL_ERQ20_POS                                         RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_ERQL_ERQ20_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ21 (RW) */
#define RBA_REG_DMA_ERQL_ERQ21_POS                                         RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_ERQL_ERQ21_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ22 (RW) */
#define RBA_REG_DMA_ERQL_ERQ22_POS                                         RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_ERQL_ERQ22_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ23 (RW) */
#define RBA_REG_DMA_ERQL_ERQ23_POS                                         RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_ERQL_ERQ23_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ24 (RW) */
#define RBA_REG_DMA_ERQL_ERQ24_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ERQL_ERQ24_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ25 (RW) */
#define RBA_REG_DMA_ERQL_ERQ25_POS                                         RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_ERQL_ERQ25_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ26 (RW) */
#define RBA_REG_DMA_ERQL_ERQ26_POS                                         RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_ERQL_ERQ26_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ27 (RW) */
#define RBA_REG_DMA_ERQL_ERQ27_POS                                         RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_ERQL_ERQ27_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ28 (RW) */
#define RBA_REG_DMA_ERQL_ERQ28_POS                                         RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_ERQL_ERQ28_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ29 (RW) */
#define RBA_REG_DMA_ERQL_ERQ29_POS                                         RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_ERQL_ERQ29_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ30 (RW) */
#define RBA_REG_DMA_ERQL_ERQ30_POS                                         RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_ERQL_ERQ30_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERQL_ERQ31 (RW) */
#define RBA_REG_DMA_ERQL_ERQ31_POS                                         RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_ERQL_ERQ31_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI32 (RW) */
#define RBA_REG_DMA_EEIH_EEI32_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_EEIH_EEI32_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI33 (RW) */
#define RBA_REG_DMA_EEIH_EEI33_POS                                         RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_EEIH_EEI33_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI34 (RW) */
#define RBA_REG_DMA_EEIH_EEI34_POS                                         RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_EEIH_EEI34_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI35 (RW) */
#define RBA_REG_DMA_EEIH_EEI35_POS                                         RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_EEIH_EEI35_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI36 (RW) */
#define RBA_REG_DMA_EEIH_EEI36_POS                                         RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_EEIH_EEI36_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI37 (RW) */
#define RBA_REG_DMA_EEIH_EEI37_POS                                         RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_EEIH_EEI37_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI38 (RW) */
#define RBA_REG_DMA_EEIH_EEI38_POS                                         RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_EEIH_EEI38_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI39 (RW) */
#define RBA_REG_DMA_EEIH_EEI39_POS                                         RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_EEIH_EEI39_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI40 (RW) */
#define RBA_REG_DMA_EEIH_EEI40_POS                                         RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_EEIH_EEI40_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI41 (RW) */
#define RBA_REG_DMA_EEIH_EEI41_POS                                         RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_EEIH_EEI41_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI42 (RW) */
#define RBA_REG_DMA_EEIH_EEI42_POS                                         RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_EEIH_EEI42_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI43 (RW) */
#define RBA_REG_DMA_EEIH_EEI43_POS                                         RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_EEIH_EEI43_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI44 (RW) */
#define RBA_REG_DMA_EEIH_EEI44_POS                                         RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_EEIH_EEI44_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI45 (RW) */
#define RBA_REG_DMA_EEIH_EEI45_POS                                         RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_EEIH_EEI45_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI46 (RW) */
#define RBA_REG_DMA_EEIH_EEI46_POS                                         RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_EEIH_EEI46_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI47 (RW) */
#define RBA_REG_DMA_EEIH_EEI47_POS                                         RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_EEIH_EEI47_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI48 (RW) */
#define RBA_REG_DMA_EEIH_EEI48_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_EEIH_EEI48_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI49 (RW) */
#define RBA_REG_DMA_EEIH_EEI49_POS                                         RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_EEIH_EEI49_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI50 (RW) */
#define RBA_REG_DMA_EEIH_EEI50_POS                                         RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_EEIH_EEI50_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI51 (RW) */
#define RBA_REG_DMA_EEIH_EEI51_POS                                         RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_EEIH_EEI51_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI52 (RW) */
#define RBA_REG_DMA_EEIH_EEI52_POS                                         RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_EEIH_EEI52_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI53 (RW) */
#define RBA_REG_DMA_EEIH_EEI53_POS                                         RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_EEIH_EEI53_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI54 (RW) */
#define RBA_REG_DMA_EEIH_EEI54_POS                                         RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_EEIH_EEI54_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI55 (RW) */
#define RBA_REG_DMA_EEIH_EEI55_POS                                         RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_EEIH_EEI55_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI56 (RW) */
#define RBA_REG_DMA_EEIH_EEI56_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_EEIH_EEI56_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI57 (RW) */
#define RBA_REG_DMA_EEIH_EEI57_POS                                         RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_EEIH_EEI57_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI58 (RW) */
#define RBA_REG_DMA_EEIH_EEI58_POS                                         RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_EEIH_EEI58_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI59 (RW) */
#define RBA_REG_DMA_EEIH_EEI59_POS                                         RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_EEIH_EEI59_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI60 (RW) */
#define RBA_REG_DMA_EEIH_EEI60_POS                                         RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_EEIH_EEI60_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI61 (RW) */
#define RBA_REG_DMA_EEIH_EEI61_POS                                         RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_EEIH_EEI61_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI62 (RW) */
#define RBA_REG_DMA_EEIH_EEI62_POS                                         RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_EEIH_EEI62_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIH_EEI63 (RW) */
#define RBA_REG_DMA_EEIH_EEI63_POS                                         RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_EEIH_EEI63_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI0 (RW) */
#define RBA_REG_DMA_EEIL_EEI0_POS                                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_EEIL_EEI0_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI1 (RW) */
#define RBA_REG_DMA_EEIL_EEI1_POS                                          RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_EEIL_EEI1_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI2 (RW) */
#define RBA_REG_DMA_EEIL_EEI2_POS                                          RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_EEIL_EEI2_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI3 (RW) */
#define RBA_REG_DMA_EEIL_EEI3_POS                                          RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_EEIL_EEI3_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI4 (RW) */
#define RBA_REG_DMA_EEIL_EEI4_POS                                          RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_EEIL_EEI4_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI5 (RW) */
#define RBA_REG_DMA_EEIL_EEI5_POS                                          RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_EEIL_EEI5_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI6 (RW) */
#define RBA_REG_DMA_EEIL_EEI6_POS                                          RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_EEIL_EEI6_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI7 (RW) */
#define RBA_REG_DMA_EEIL_EEI7_POS                                          RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_EEIL_EEI7_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI8 (RW) */
#define RBA_REG_DMA_EEIL_EEI8_POS                                          RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_EEIL_EEI8_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI9 (RW) */
#define RBA_REG_DMA_EEIL_EEI9_POS                                          RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_EEIL_EEI9_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI10 (RW) */
#define RBA_REG_DMA_EEIL_EEI10_POS                                         RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_EEIL_EEI10_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI11 (RW) */
#define RBA_REG_DMA_EEIL_EEI11_POS                                         RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_EEIL_EEI11_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI12 (RW) */
#define RBA_REG_DMA_EEIL_EEI12_POS                                         RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_EEIL_EEI12_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI13 (RW) */
#define RBA_REG_DMA_EEIL_EEI13_POS                                         RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_EEIL_EEI13_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI14 (RW) */
#define RBA_REG_DMA_EEIL_EEI14_POS                                         RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_EEIL_EEI14_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI15 (RW) */
#define RBA_REG_DMA_EEIL_EEI15_POS                                         RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_EEIL_EEI15_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI16 (RW) */
#define RBA_REG_DMA_EEIL_EEI16_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_EEIL_EEI16_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI17 (RW) */
#define RBA_REG_DMA_EEIL_EEI17_POS                                         RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_EEIL_EEI17_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI18 (RW) */
#define RBA_REG_DMA_EEIL_EEI18_POS                                         RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_EEIL_EEI18_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI19 (RW) */
#define RBA_REG_DMA_EEIL_EEI19_POS                                         RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_EEIL_EEI19_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI20 (RW) */
#define RBA_REG_DMA_EEIL_EEI20_POS                                         RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_EEIL_EEI20_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI21 (RW) */
#define RBA_REG_DMA_EEIL_EEI21_POS                                         RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_EEIL_EEI21_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI22 (RW) */
#define RBA_REG_DMA_EEIL_EEI22_POS                                         RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_EEIL_EEI22_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI23 (RW) */
#define RBA_REG_DMA_EEIL_EEI23_POS                                         RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_EEIL_EEI23_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI24 (RW) */
#define RBA_REG_DMA_EEIL_EEI24_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_EEIL_EEI24_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI25 (RW) */
#define RBA_REG_DMA_EEIL_EEI25_POS                                         RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_EEIL_EEI25_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI26 (RW) */
#define RBA_REG_DMA_EEIL_EEI26_POS                                         RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_EEIL_EEI26_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI27 (RW) */
#define RBA_REG_DMA_EEIL_EEI27_POS                                         RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_EEIL_EEI27_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI28 (RW) */
#define RBA_REG_DMA_EEIL_EEI28_POS                                         RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_EEIL_EEI28_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI29 (RW) */
#define RBA_REG_DMA_EEIL_EEI29_POS                                         RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_EEIL_EEI29_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI30 (RW) */
#define RBA_REG_DMA_EEIL_EEI30_POS                                         RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_EEIL_EEI30_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EEIL_EEI31 (RW) */
#define RBA_REG_DMA_EEIL_EEI31_POS                                         RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_EEIL_EEI31_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SERQ_SERQ (WORZ) */
#define RBA_REG_DMA_SERQ_SERQ_POS                                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SERQ_SERQ_LEN                                          RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_SERQ_SAER (WORZ) */
#define RBA_REG_DMA_SERQ_SAER_POS                                          RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_SERQ_SAER_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SERQ_NOP (WORZ) */
#define RBA_REG_DMA_SERQ_NOP_POS                                           RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_SERQ_NOP_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CERQ_CERQ (WORZ) */
#define RBA_REG_DMA_CERQ_CERQ_POS                                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CERQ_CERQ_LEN                                          RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_CERQ_CAER (WORZ) */
#define RBA_REG_DMA_CERQ_CAER_POS                                          RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_CERQ_CAER_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CERQ_NOP (WORZ) */
#define RBA_REG_DMA_CERQ_NOP_POS                                           RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_CERQ_NOP_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SEEI_SEEI (WORZ) */
#define RBA_REG_DMA_SEEI_SEEI_POS                                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SEEI_SEEI_LEN                                          RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_SEEI_SAEE (WORZ) */
#define RBA_REG_DMA_SEEI_SAEE_POS                                          RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_SEEI_SAEE_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SEEI_NOP (WORZ) */
#define RBA_REG_DMA_SEEI_NOP_POS                                           RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_SEEI_NOP_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CEEI_CEEI (WORZ) */
#define RBA_REG_DMA_CEEI_CEEI_POS                                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CEEI_CEEI_LEN                                          RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_CEEI_CAEE (WORZ) */
#define RBA_REG_DMA_CEEI_CAEE_POS                                          RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_CEEI_CAEE_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CEEI_NOP (WORZ) */
#define RBA_REG_DMA_CEEI_NOP_POS                                           RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_CEEI_NOP_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CINT_CINT (WORZ) */
#define RBA_REG_DMA_CINT_CINT_POS                                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CINT_CINT_LEN                                          RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_CINT_CAIR (WORZ) */
#define RBA_REG_DMA_CINT_CAIR_POS                                          RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_CINT_CAIR_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CINT_NOP (WORZ) */
#define RBA_REG_DMA_CINT_NOP_POS                                           RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_CINT_NOP_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CERR_CERR (WORZ) */
#define RBA_REG_DMA_CERR_CERR_POS                                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CERR_CERR_LEN                                          RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_CERR_CAEI (WORZ) */
#define RBA_REG_DMA_CERR_CAEI_POS                                          RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_CERR_CAEI_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CERR_NOP (WORZ) */
#define RBA_REG_DMA_CERR_NOP_POS                                           RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_CERR_NOP_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SSRT_SSRT (WORZ) */
#define RBA_REG_DMA_SSRT_SSRT_POS                                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SSRT_SSRT_LEN                                          RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_SSRT_SAST (WORZ) */
#define RBA_REG_DMA_SSRT_SAST_POS                                          RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_SSRT_SAST_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SSRT_NOP (WORZ) */
#define RBA_REG_DMA_SSRT_NOP_POS                                           RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_SSRT_NOP_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CDNE_CDNE (WORZ) */
#define RBA_REG_DMA_CDNE_CDNE_POS                                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CDNE_CDNE_LEN                                          RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_CDNE_CADN (WORZ) */
#define RBA_REG_DMA_CDNE_CADN_POS                                          RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_CDNE_CADN_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CDNE_NOP (WORZ) */
#define RBA_REG_DMA_CDNE_NOP_POS                                           RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_CDNE_NOP_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT32 (W1C) */
#define RBA_REG_DMA_INTH_INT32_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_INTH_INT32_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT33 (W1C) */
#define RBA_REG_DMA_INTH_INT33_POS                                         RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_INTH_INT33_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT34 (W1C) */
#define RBA_REG_DMA_INTH_INT34_POS                                         RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_INTH_INT34_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT35 (W1C) */
#define RBA_REG_DMA_INTH_INT35_POS                                         RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_INTH_INT35_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT36 (W1C) */
#define RBA_REG_DMA_INTH_INT36_POS                                         RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_INTH_INT36_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT37 (W1C) */
#define RBA_REG_DMA_INTH_INT37_POS                                         RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_INTH_INT37_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT38 (W1C) */
#define RBA_REG_DMA_INTH_INT38_POS                                         RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_INTH_INT38_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT39 (W1C) */
#define RBA_REG_DMA_INTH_INT39_POS                                         RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_INTH_INT39_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT40 (W1C) */
#define RBA_REG_DMA_INTH_INT40_POS                                         RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_INTH_INT40_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT41 (W1C) */
#define RBA_REG_DMA_INTH_INT41_POS                                         RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_INTH_INT41_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT42 (W1C) */
#define RBA_REG_DMA_INTH_INT42_POS                                         RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_INTH_INT42_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT43 (W1C) */
#define RBA_REG_DMA_INTH_INT43_POS                                         RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_INTH_INT43_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT44 (W1C) */
#define RBA_REG_DMA_INTH_INT44_POS                                         RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_INTH_INT44_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT45 (W1C) */
#define RBA_REG_DMA_INTH_INT45_POS                                         RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_INTH_INT45_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT46 (W1C) */
#define RBA_REG_DMA_INTH_INT46_POS                                         RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_INTH_INT46_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT47 (W1C) */
#define RBA_REG_DMA_INTH_INT47_POS                                         RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_INTH_INT47_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT48 (W1C) */
#define RBA_REG_DMA_INTH_INT48_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_INTH_INT48_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT49 (W1C) */
#define RBA_REG_DMA_INTH_INT49_POS                                         RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_INTH_INT49_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT50 (W1C) */
#define RBA_REG_DMA_INTH_INT50_POS                                         RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_INTH_INT50_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT51 (W1C) */
#define RBA_REG_DMA_INTH_INT51_POS                                         RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_INTH_INT51_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT52 (W1C) */
#define RBA_REG_DMA_INTH_INT52_POS                                         RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_INTH_INT52_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT53 (W1C) */
#define RBA_REG_DMA_INTH_INT53_POS                                         RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_INTH_INT53_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT54 (W1C) */
#define RBA_REG_DMA_INTH_INT54_POS                                         RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_INTH_INT54_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT55 (W1C) */
#define RBA_REG_DMA_INTH_INT55_POS                                         RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_INTH_INT55_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT56 (W1C) */
#define RBA_REG_DMA_INTH_INT56_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_INTH_INT56_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT57 (W1C) */
#define RBA_REG_DMA_INTH_INT57_POS                                         RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_INTH_INT57_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT58 (W1C) */
#define RBA_REG_DMA_INTH_INT58_POS                                         RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_INTH_INT58_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT59 (W1C) */
#define RBA_REG_DMA_INTH_INT59_POS                                         RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_INTH_INT59_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT60 (W1C) */
#define RBA_REG_DMA_INTH_INT60_POS                                         RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_INTH_INT60_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT61 (W1C) */
#define RBA_REG_DMA_INTH_INT61_POS                                         RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_INTH_INT61_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT62 (W1C) */
#define RBA_REG_DMA_INTH_INT62_POS                                         RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_INTH_INT62_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTH_INT63 (W1C) */
#define RBA_REG_DMA_INTH_INT63_POS                                         RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_INTH_INT63_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT0 (W1C) */
#define RBA_REG_DMA_INTL_INT0_POS                                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_INTL_INT0_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT1 (W1C) */
#define RBA_REG_DMA_INTL_INT1_POS                                          RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_INTL_INT1_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT2 (W1C) */
#define RBA_REG_DMA_INTL_INT2_POS                                          RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_INTL_INT2_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT3 (W1C) */
#define RBA_REG_DMA_INTL_INT3_POS                                          RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_INTL_INT3_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT4 (W1C) */
#define RBA_REG_DMA_INTL_INT4_POS                                          RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_INTL_INT4_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT5 (W1C) */
#define RBA_REG_DMA_INTL_INT5_POS                                          RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_INTL_INT5_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT6 (W1C) */
#define RBA_REG_DMA_INTL_INT6_POS                                          RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_INTL_INT6_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT7 (W1C) */
#define RBA_REG_DMA_INTL_INT7_POS                                          RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_INTL_INT7_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT8 (W1C) */
#define RBA_REG_DMA_INTL_INT8_POS                                          RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_INTL_INT8_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT9 (W1C) */
#define RBA_REG_DMA_INTL_INT9_POS                                          RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_INTL_INT9_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT10 (W1C) */
#define RBA_REG_DMA_INTL_INT10_POS                                         RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_INTL_INT10_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT11 (W1C) */
#define RBA_REG_DMA_INTL_INT11_POS                                         RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_INTL_INT11_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT12 (W1C) */
#define RBA_REG_DMA_INTL_INT12_POS                                         RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_INTL_INT12_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT13 (W1C) */
#define RBA_REG_DMA_INTL_INT13_POS                                         RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_INTL_INT13_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT14 (W1C) */
#define RBA_REG_DMA_INTL_INT14_POS                                         RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_INTL_INT14_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT15 (W1C) */
#define RBA_REG_DMA_INTL_INT15_POS                                         RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_INTL_INT15_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT16 (W1C) */
#define RBA_REG_DMA_INTL_INT16_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_INTL_INT16_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT17 (W1C) */
#define RBA_REG_DMA_INTL_INT17_POS                                         RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_INTL_INT17_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT18 (W1C) */
#define RBA_REG_DMA_INTL_INT18_POS                                         RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_INTL_INT18_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT19 (W1C) */
#define RBA_REG_DMA_INTL_INT19_POS                                         RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_INTL_INT19_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT20 (W1C) */
#define RBA_REG_DMA_INTL_INT20_POS                                         RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_INTL_INT20_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT21 (W1C) */
#define RBA_REG_DMA_INTL_INT21_POS                                         RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_INTL_INT21_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT22 (W1C) */
#define RBA_REG_DMA_INTL_INT22_POS                                         RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_INTL_INT22_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT23 (W1C) */
#define RBA_REG_DMA_INTL_INT23_POS                                         RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_INTL_INT23_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT24 (W1C) */
#define RBA_REG_DMA_INTL_INT24_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_INTL_INT24_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT25 (W1C) */
#define RBA_REG_DMA_INTL_INT25_POS                                         RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_INTL_INT25_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT26 (W1C) */
#define RBA_REG_DMA_INTL_INT26_POS                                         RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_INTL_INT26_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT27 (W1C) */
#define RBA_REG_DMA_INTL_INT27_POS                                         RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_INTL_INT27_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT28 (W1C) */
#define RBA_REG_DMA_INTL_INT28_POS                                         RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_INTL_INT28_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT29 (W1C) */
#define RBA_REG_DMA_INTL_INT29_POS                                         RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_INTL_INT29_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT30 (W1C) */
#define RBA_REG_DMA_INTL_INT30_POS                                         RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_INTL_INT30_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_INTL_INT31 (W1C) */
#define RBA_REG_DMA_INTL_INT31_POS                                         RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_INTL_INT31_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR32 (W1C) */
#define RBA_REG_DMA_ERRH_ERR32_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ERRH_ERR32_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR33 (W1C) */
#define RBA_REG_DMA_ERRH_ERR33_POS                                         RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_ERRH_ERR33_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR34 (W1C) */
#define RBA_REG_DMA_ERRH_ERR34_POS                                         RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_ERRH_ERR34_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR35 (W1C) */
#define RBA_REG_DMA_ERRH_ERR35_POS                                         RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ERRH_ERR35_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR36 (W1C) */
#define RBA_REG_DMA_ERRH_ERR36_POS                                         RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ERRH_ERR36_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR37 (W1C) */
#define RBA_REG_DMA_ERRH_ERR37_POS                                         RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_ERRH_ERR37_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR38 (W1C) */
#define RBA_REG_DMA_ERRH_ERR38_POS                                         RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_ERRH_ERR38_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR39 (W1C) */
#define RBA_REG_DMA_ERRH_ERR39_POS                                         RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ERRH_ERR39_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR40 (W1C) */
#define RBA_REG_DMA_ERRH_ERR40_POS                                         RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ERRH_ERR40_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR41 (W1C) */
#define RBA_REG_DMA_ERRH_ERR41_POS                                         RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_ERRH_ERR41_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR42 (W1C) */
#define RBA_REG_DMA_ERRH_ERR42_POS                                         RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_ERRH_ERR42_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR43 (W1C) */
#define RBA_REG_DMA_ERRH_ERR43_POS                                         RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_ERRH_ERR43_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR44 (W1C) */
#define RBA_REG_DMA_ERRH_ERR44_POS                                         RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ERRH_ERR44_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR45 (W1C) */
#define RBA_REG_DMA_ERRH_ERR45_POS                                         RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_ERRH_ERR45_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR46 (W1C) */
#define RBA_REG_DMA_ERRH_ERR46_POS                                         RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_ERRH_ERR46_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR47 (W1C) */
#define RBA_REG_DMA_ERRH_ERR47_POS                                         RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_ERRH_ERR47_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR48 (W1C) */
#define RBA_REG_DMA_ERRH_ERR48_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ERRH_ERR48_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR49 (W1C) */
#define RBA_REG_DMA_ERRH_ERR49_POS                                         RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_ERRH_ERR49_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR50 (W1C) */
#define RBA_REG_DMA_ERRH_ERR50_POS                                         RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ERRH_ERR50_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR51 (W1C) */
#define RBA_REG_DMA_ERRH_ERR51_POS                                         RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ERRH_ERR51_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR52 (W1C) */
#define RBA_REG_DMA_ERRH_ERR52_POS                                         RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_ERRH_ERR52_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR53 (W1C) */
#define RBA_REG_DMA_ERRH_ERR53_POS                                         RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_ERRH_ERR53_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR54 (W1C) */
#define RBA_REG_DMA_ERRH_ERR54_POS                                         RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_ERRH_ERR54_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR55 (W1C) */
#define RBA_REG_DMA_ERRH_ERR55_POS                                         RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_ERRH_ERR55_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR56 (W1C) */
#define RBA_REG_DMA_ERRH_ERR56_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ERRH_ERR56_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR57 (W1C) */
#define RBA_REG_DMA_ERRH_ERR57_POS                                         RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_ERRH_ERR57_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR58 (W1C) */
#define RBA_REG_DMA_ERRH_ERR58_POS                                         RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_ERRH_ERR58_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR59 (W1C) */
#define RBA_REG_DMA_ERRH_ERR59_POS                                         RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_ERRH_ERR59_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR60 (W1C) */
#define RBA_REG_DMA_ERRH_ERR60_POS                                         RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_ERRH_ERR60_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR61 (W1C) */
#define RBA_REG_DMA_ERRH_ERR61_POS                                         RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_ERRH_ERR61_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR62 (W1C) */
#define RBA_REG_DMA_ERRH_ERR62_POS                                         RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_ERRH_ERR62_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRH_ERR63 (W1C) */
#define RBA_REG_DMA_ERRH_ERR63_POS                                         RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_ERRH_ERR63_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR0 (W1C) */
#define RBA_REG_DMA_ERRL_ERR0_POS                                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ERRL_ERR0_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR1 (W1C) */
#define RBA_REG_DMA_ERRL_ERR1_POS                                          RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_ERRL_ERR1_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR2 (W1C) */
#define RBA_REG_DMA_ERRL_ERR2_POS                                          RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_ERRL_ERR2_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR3 (W1C) */
#define RBA_REG_DMA_ERRL_ERR3_POS                                          RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ERRL_ERR3_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR4 (W1C) */
#define RBA_REG_DMA_ERRL_ERR4_POS                                          RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ERRL_ERR4_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR5 (W1C) */
#define RBA_REG_DMA_ERRL_ERR5_POS                                          RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_ERRL_ERR5_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR6 (W1C) */
#define RBA_REG_DMA_ERRL_ERR6_POS                                          RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_ERRL_ERR6_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR7 (W1C) */
#define RBA_REG_DMA_ERRL_ERR7_POS                                          RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ERRL_ERR7_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR8 (W1C) */
#define RBA_REG_DMA_ERRL_ERR8_POS                                          RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ERRL_ERR8_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR9 (W1C) */
#define RBA_REG_DMA_ERRL_ERR9_POS                                          RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_ERRL_ERR9_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR10 (W1C) */
#define RBA_REG_DMA_ERRL_ERR10_POS                                         RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_ERRL_ERR10_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR11 (W1C) */
#define RBA_REG_DMA_ERRL_ERR11_POS                                         RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_ERRL_ERR11_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR12 (W1C) */
#define RBA_REG_DMA_ERRL_ERR12_POS                                         RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ERRL_ERR12_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR13 (W1C) */
#define RBA_REG_DMA_ERRL_ERR13_POS                                         RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_ERRL_ERR13_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR14 (W1C) */
#define RBA_REG_DMA_ERRL_ERR14_POS                                         RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_ERRL_ERR14_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR15 (W1C) */
#define RBA_REG_DMA_ERRL_ERR15_POS                                         RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_ERRL_ERR15_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR16 (W1C) */
#define RBA_REG_DMA_ERRL_ERR16_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ERRL_ERR16_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR17 (W1C) */
#define RBA_REG_DMA_ERRL_ERR17_POS                                         RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_ERRL_ERR17_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR18 (W1C) */
#define RBA_REG_DMA_ERRL_ERR18_POS                                         RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ERRL_ERR18_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR19 (W1C) */
#define RBA_REG_DMA_ERRL_ERR19_POS                                         RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ERRL_ERR19_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR20 (W1C) */
#define RBA_REG_DMA_ERRL_ERR20_POS                                         RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_ERRL_ERR20_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR21 (W1C) */
#define RBA_REG_DMA_ERRL_ERR21_POS                                         RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_ERRL_ERR21_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR22 (W1C) */
#define RBA_REG_DMA_ERRL_ERR22_POS                                         RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_ERRL_ERR22_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR23 (W1C) */
#define RBA_REG_DMA_ERRL_ERR23_POS                                         RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_ERRL_ERR23_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR24 (W1C) */
#define RBA_REG_DMA_ERRL_ERR24_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ERRL_ERR24_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR25 (W1C) */
#define RBA_REG_DMA_ERRL_ERR25_POS                                         RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_ERRL_ERR25_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR26 (W1C) */
#define RBA_REG_DMA_ERRL_ERR26_POS                                         RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_ERRL_ERR26_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR27 (W1C) */
#define RBA_REG_DMA_ERRL_ERR27_POS                                         RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_ERRL_ERR27_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR28 (W1C) */
#define RBA_REG_DMA_ERRL_ERR28_POS                                         RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_ERRL_ERR28_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR29 (W1C) */
#define RBA_REG_DMA_ERRL_ERR29_POS                                         RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_ERRL_ERR29_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR30 (W1C) */
#define RBA_REG_DMA_ERRL_ERR30_POS                                         RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_ERRL_ERR30_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRL_ERR31 (W1C) */
#define RBA_REG_DMA_ERRL_ERR31_POS                                         RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_ERRL_ERR31_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS32 (RW) */
#define RBA_REG_DMA_HRSH_HRS32_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_HRSH_HRS32_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS33 (RW) */
#define RBA_REG_DMA_HRSH_HRS33_POS                                         RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_HRSH_HRS33_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS34 (RW) */
#define RBA_REG_DMA_HRSH_HRS34_POS                                         RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_HRSH_HRS34_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS35 (RW) */
#define RBA_REG_DMA_HRSH_HRS35_POS                                         RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_HRSH_HRS35_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS36 (RW) */
#define RBA_REG_DMA_HRSH_HRS36_POS                                         RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_HRSH_HRS36_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS37 (RW) */
#define RBA_REG_DMA_HRSH_HRS37_POS                                         RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_HRSH_HRS37_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS38 (RW) */
#define RBA_REG_DMA_HRSH_HRS38_POS                                         RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_HRSH_HRS38_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS39 (RW) */
#define RBA_REG_DMA_HRSH_HRS39_POS                                         RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_HRSH_HRS39_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS40 (RW) */
#define RBA_REG_DMA_HRSH_HRS40_POS                                         RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_HRSH_HRS40_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS41 (RW) */
#define RBA_REG_DMA_HRSH_HRS41_POS                                         RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_HRSH_HRS41_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS42 (RW) */
#define RBA_REG_DMA_HRSH_HRS42_POS                                         RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_HRSH_HRS42_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS43 (RW) */
#define RBA_REG_DMA_HRSH_HRS43_POS                                         RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_HRSH_HRS43_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS44 (RW) */
#define RBA_REG_DMA_HRSH_HRS44_POS                                         RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_HRSH_HRS44_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS45 (RW) */
#define RBA_REG_DMA_HRSH_HRS45_POS                                         RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_HRSH_HRS45_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS46 (RW) */
#define RBA_REG_DMA_HRSH_HRS46_POS                                         RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_HRSH_HRS46_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS47 (RW) */
#define RBA_REG_DMA_HRSH_HRS47_POS                                         RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_HRSH_HRS47_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS48 (RW) */
#define RBA_REG_DMA_HRSH_HRS48_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_HRSH_HRS48_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS49 (RW) */
#define RBA_REG_DMA_HRSH_HRS49_POS                                         RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_HRSH_HRS49_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS50 (RW) */
#define RBA_REG_DMA_HRSH_HRS50_POS                                         RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_HRSH_HRS50_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS51 (RW) */
#define RBA_REG_DMA_HRSH_HRS51_POS                                         RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_HRSH_HRS51_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS52 (RW) */
#define RBA_REG_DMA_HRSH_HRS52_POS                                         RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_HRSH_HRS52_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS53 (RW) */
#define RBA_REG_DMA_HRSH_HRS53_POS                                         RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_HRSH_HRS53_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS54 (RW) */
#define RBA_REG_DMA_HRSH_HRS54_POS                                         RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_HRSH_HRS54_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS55 (RW) */
#define RBA_REG_DMA_HRSH_HRS55_POS                                         RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_HRSH_HRS55_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS56 (RW) */
#define RBA_REG_DMA_HRSH_HRS56_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_HRSH_HRS56_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS57 (RW) */
#define RBA_REG_DMA_HRSH_HRS57_POS                                         RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_HRSH_HRS57_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS58 (RW) */
#define RBA_REG_DMA_HRSH_HRS58_POS                                         RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_HRSH_HRS58_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS59 (RW) */
#define RBA_REG_DMA_HRSH_HRS59_POS                                         RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_HRSH_HRS59_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS60 (RW) */
#define RBA_REG_DMA_HRSH_HRS60_POS                                         RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_HRSH_HRS60_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS61 (RW) */
#define RBA_REG_DMA_HRSH_HRS61_POS                                         RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_HRSH_HRS61_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS62 (RW) */
#define RBA_REG_DMA_HRSH_HRS62_POS                                         RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_HRSH_HRS62_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSH_HRS63 (RW) */
#define RBA_REG_DMA_HRSH_HRS63_POS                                         RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_HRSH_HRS63_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS0 (RW) */
#define RBA_REG_DMA_HRSL_HRS0_POS                                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_HRSL_HRS0_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS1 (RW) */
#define RBA_REG_DMA_HRSL_HRS1_POS                                          RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_HRSL_HRS1_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS2 (RW) */
#define RBA_REG_DMA_HRSL_HRS2_POS                                          RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_HRSL_HRS2_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS3 (RW) */
#define RBA_REG_DMA_HRSL_HRS3_POS                                          RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_HRSL_HRS3_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS4 (RW) */
#define RBA_REG_DMA_HRSL_HRS4_POS                                          RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_HRSL_HRS4_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS5 (RW) */
#define RBA_REG_DMA_HRSL_HRS5_POS                                          RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_HRSL_HRS5_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS6 (RW) */
#define RBA_REG_DMA_HRSL_HRS6_POS                                          RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_HRSL_HRS6_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS7 (RW) */
#define RBA_REG_DMA_HRSL_HRS7_POS                                          RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_HRSL_HRS7_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS8 (RW) */
#define RBA_REG_DMA_HRSL_HRS8_POS                                          RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_HRSL_HRS8_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS9 (RW) */
#define RBA_REG_DMA_HRSL_HRS9_POS                                          RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_HRSL_HRS9_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS10 (RW) */
#define RBA_REG_DMA_HRSL_HRS10_POS                                         RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_HRSL_HRS10_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS11 (RW) */
#define RBA_REG_DMA_HRSL_HRS11_POS                                         RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_HRSL_HRS11_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS12 (RW) */
#define RBA_REG_DMA_HRSL_HRS12_POS                                         RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_HRSL_HRS12_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS13 (RW) */
#define RBA_REG_DMA_HRSL_HRS13_POS                                         RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_HRSL_HRS13_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS14 (RW) */
#define RBA_REG_DMA_HRSL_HRS14_POS                                         RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_HRSL_HRS14_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS15 (RW) */
#define RBA_REG_DMA_HRSL_HRS15_POS                                         RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_HRSL_HRS15_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS16 (RW) */
#define RBA_REG_DMA_HRSL_HRS16_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_HRSL_HRS16_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS17 (RW) */
#define RBA_REG_DMA_HRSL_HRS17_POS                                         RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_HRSL_HRS17_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS18 (RW) */
#define RBA_REG_DMA_HRSL_HRS18_POS                                         RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_HRSL_HRS18_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS19 (RW) */
#define RBA_REG_DMA_HRSL_HRS19_POS                                         RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_HRSL_HRS19_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS20 (RW) */
#define RBA_REG_DMA_HRSL_HRS20_POS                                         RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_HRSL_HRS20_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS21 (RW) */
#define RBA_REG_DMA_HRSL_HRS21_POS                                         RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_HRSL_HRS21_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS22 (RW) */
#define RBA_REG_DMA_HRSL_HRS22_POS                                         RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_HRSL_HRS22_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS23 (RW) */
#define RBA_REG_DMA_HRSL_HRS23_POS                                         RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_HRSL_HRS23_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS24 (RW) */
#define RBA_REG_DMA_HRSL_HRS24_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_HRSL_HRS24_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS25 (RW) */
#define RBA_REG_DMA_HRSL_HRS25_POS                                         RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_HRSL_HRS25_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS26 (RW) */
#define RBA_REG_DMA_HRSL_HRS26_POS                                         RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_HRSL_HRS26_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS27 (RW) */
#define RBA_REG_DMA_HRSL_HRS27_POS                                         RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_HRSL_HRS27_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS28 (RW) */
#define RBA_REG_DMA_HRSL_HRS28_POS                                         RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_HRSL_HRS28_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS29 (RW) */
#define RBA_REG_DMA_HRSL_HRS29_POS                                         RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_HRSL_HRS29_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS30 (RW) */
#define RBA_REG_DMA_HRSL_HRS30_POS                                         RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_HRSL_HRS30_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_HRSL_HRS31 (RW) */
#define RBA_REG_DMA_HRSL_HRS31_POS                                         RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_HRSL_HRS31_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_GPORH_GPOR (RW) */
#define RBA_REG_DMA_GPORH_GPOR_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_GPORH_GPOR_LEN                                         RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_GPORL_GPOR (RW) */
#define RBA_REG_DMA_GPORL_GPOR_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_GPORL_GPOR_LEN                                         RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DCHPRIx_CHPRI (RW) */
#define RBA_REG_DMA_DCHPRIx_CHPRI_POS                                      RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DCHPRIx_CHPRI_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_DCHPRIx_GRPPRI (RO) */
#define RBA_REG_DMA_DCHPRIx_GRPPRI_POS                                     RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_DCHPRIx_GRPPRI_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_DCHPRIx_DPA (RW) */
#define RBA_REG_DMA_DCHPRIx_DPA_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_DCHPRIx_DPA_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_DCHPRIx_ECP (RW) */
#define RBA_REG_DMA_DCHPRIx_ECP_POS                                        RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_DCHPRIx_ECP_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_DCHMIDx_MID (RO) */
#define RBA_REG_DMA_DCHMIDx_MID_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DCHMIDx_MID_LEN                                        RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_DCHMIDx_PAL (RO) */
#define RBA_REG_DMA_DCHMIDx_PAL_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_DCHMIDx_PAL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_DCHMIDx_EMI (RW) */
#define RBA_REG_DMA_DCHMIDx_EMI_POS                                        RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_DCHMIDx_EMI_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TCDx_SADDR_SADDR (RW) */
#define RBA_REG_DMA_TCDx_SADDR_SADDR_POS                                   RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_TCDx_SADDR_SADDR_LEN                                   RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_TCDx_ATTR_DSIZE (RW) */
#define RBA_REG_DMA_TCDx_ATTR_DSIZE_POS                                    RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_TCDx_ATTR_DSIZE_LEN                                    RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_TCDx_ATTR_DMOD (RW) */
#define RBA_REG_DMA_TCDx_ATTR_DMOD_POS                                     RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_TCDx_ATTR_DMOD_LEN                                     RBA_REG_DMA_UL(5)

/* RBA_REG_DMA_TCDx_ATTR_SSIZE (RW) */
#define RBA_REG_DMA_TCDx_ATTR_SSIZE_POS                                    RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_TCDx_ATTR_SSIZE_LEN                                    RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_TCDx_ATTR_SMOD (RW) */
#define RBA_REG_DMA_TCDx_ATTR_SMOD_POS                                     RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_TCDx_ATTR_SMOD_LEN                                     RBA_REG_DMA_UL(5)

/* RBA_REG_DMA_TCDx_SOFF_SOFF (RW) */
#define RBA_REG_DMA_TCDx_SOFF_SOFF_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_TCDx_SOFF_SOFF_LEN                                     RBA_REG_DMA_UL(16)

/* RBA_REG_DMA_TCDx_NBYTES_MLNO_NBYTES (RW) */
#define RBA_REG_DMA_TCDx_NBYTES_MLNO_NBYTES_POS                            RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_TCDx_NBYTES_MLNO_NBYTES_LEN                            RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_TCDx_NBYTES_MLOFFYES_NBYTES (RW) */
#define RBA_REG_DMA_TCDx_NBYTES_MLOFFYES_NBYTES_POS                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_TCDx_NBYTES_MLOFFYES_NBYTES_LEN                        RBA_REG_DMA_UL(10)

/* RBA_REG_DMA_TCDx_NBYTES_MLOFFYES_MLOFF (RW) */
#define RBA_REG_DMA_TCDx_NBYTES_MLOFFYES_MLOFF_POS                         RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_TCDx_NBYTES_MLOFFYES_MLOFF_LEN                         RBA_REG_DMA_UL(20)

/* RBA_REG_DMA_TCDx_NBYTES_MLOFFYES_DMLOE (RW) */
#define RBA_REG_DMA_TCDx_NBYTES_MLOFFYES_DMLOE_POS                         RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_TCDx_NBYTES_MLOFFYES_DMLOE_LEN                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TCDx_NBYTES_MLOFFYES_DMLOE (RW) */
#define RBA_REG_DMA_TCDx_NBYTES_MLOFFYES_SMLOE_POS                         RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_TCDx_NBYTES_MLOFFYES_SMLOE_LEN                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TCDx_NBYTES_MLOFFNO_NBYTES (RW) */
#define RBA_REG_DMA_TCDx_NBYTES_MLOFFNO_NBYTES_POS                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_TCDx_NBYTES_MLOFFNO_NBYTES_LEN                         RBA_REG_DMA_UL(30)

/* RBA_REG_DMA_TCDx_NBYTES_MLOFFNO_DMLOE (RW) */
#define RBA_REG_DMA_TCDx_NBYTES_MLOFFNO_DMLOE_POS                          RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_TCDx_NBYTES_MLOFFNO_DMLOE_LEN                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TCDx_NBYTES_MLOFFNO_SMLOE (RW) */
#define RBA_REG_DMA_TCDx_NBYTES_MLOFFNO_SMLOE_POS                          RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_TCDx_NBYTES_MLOFFNO_SMLOE_LEN                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TCDx_SLAST_SLAST (RW) */
#define RBA_REG_DMA_TCDx_SLAST_SLAST_POS                                   RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_TCDx_SLAST_SLAST_LEN                                   RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_TCDx_DADDR_DADDR (RW) */
#define RBA_REG_DMA_TCDx_DADDR_DADDR_POS                                   RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_TCDx_DADDR_DADDR_LEN                                   RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_TCDx_CITER_ELINKYES_CITER (RW) */
#define RBA_REG_DMA_TCDx_CITER_ELINKYES_CITER_POS                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_TCDx_CITER_ELINKYES_CITER_LEN                          RBA_REG_DMA_UL(9)

/* RBA_REG_DMA_TCDx_CITER_ELINKYES_LINKCH (RW) */
#define RBA_REG_DMA_TCDx_CITER_ELINKYES_LINKCH_POS                         RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_TCDx_CITER_ELINKYES_LINKCH_LEN                         RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_TCDx_CITER_ELINKYES_ELINK (RW) */
#define RBA_REG_DMA_TCDx_CITER_ELINKYES_ELINK_POS                          RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_TCDx_CITER_ELINKYES_ELINK_LEN                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TCDx_CITER_ELINKNO_CITER (RW) */
#define RBA_REG_DMA_TCDx_CITER_ELINKNO_CITER_POS                           RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_TCDx_CITER_ELINKNO_CITER_LEN                           RBA_REG_DMA_UL(15)

/* RBA_REG_DMA_TCDx_CITER_ELINKNO_ELINK (RW) */
#define RBA_REG_DMA_TCDx_CITER_ELINKNO_ELINK_POS                           RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_TCDx_CITER_ELINKNO_ELINK_LEN                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TCDx_DOFF_DOFF (RW) */
#define RBA_REG_DMA_TCDx_DOFF_DOFF_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_TCDx_DOFF_DOFF_LEN                                     RBA_REG_DMA_UL(16)

/* RBA_REG_DMA_TCDx_DLASTSGA_DLASTSGA (RW) */
#define RBA_REG_DMA_TCDx_DLASTSGA_DLASTSGA_POS                             RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_TCDx_DLASTSGA_DLASTSGA_LEN                             RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_TCDx_BITER_ELINKYES_BITER (RW) */
#define RBA_REG_DMA_TCDx_BITER_ELINKYES_BITER_POS                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_TCDx_BITER_ELINKYES_BITER_LEN                          RBA_REG_DMA_UL(9)

/* RBA_REG_DMA_TCDx_BITER_ELINKYES_LINKCH (RW) */
#define RBA_REG_DMA_TCDx_BITER_ELINKYES_LINKCH_POS                         RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_TCDx_BITER_ELINKYES_LINKCH_LEN                         RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_TCDx_BITER_ELINKYES_ELINK (RW) */
#define RBA_REG_DMA_TCDx_BITER_ELINKYES_ELINK_POS                          RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_TCDx_BITER_ELINKYES_ELINK_LEN                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TCD3_BITER_ELINKNO_BITER (RW) */
#define RBA_REG_DMA_TCDx_BITER_ELINKNO_BITER_POS                           RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_TCDx_BITER_ELINKNO_BITER_LEN                           RBA_REG_DMA_UL(15)

/* RBA_REG_DMA_TCD3_BITER_ELINKNO_ELINK (RW) */
#define RBA_REG_DMA_TCDx_BITER_ELINKNO_ELINK_POS                           RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_TCDx_BITER_ELINKNO_ELINK_LEN                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TCDx_CSR_START (RW) */
#define RBA_REG_DMA_TCDx_CSR_START_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_TCDx_CSR_START_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TCDx_CSR_INTMAJOR (RW) */
#define RBA_REG_DMA_TCDx_CSR_INTMAJOR_POS                                  RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_TCDx_CSR_INTMAJOR_LEN                                  RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TCDx_CSR_INTHALF (RW) */
#define RBA_REG_DMA_TCDx_CSR_INTHALF_POS                                   RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_TCDx_CSR_INTHALF_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TCDx_CSR_DREQ (RW) */
#define RBA_REG_DMA_TCDx_CSR_DREQ_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_TCDx_CSR_DREQ_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TCDx_CSR_ESG (RW) */
#define RBA_REG_DMA_TCDx_CSR_ESG_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_TCDx_CSR_ESG_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TCDx_CSR_MAJORELINK (RW) */
#define RBA_REG_DMA_TCDx_CSR_MAJORELINK_POS                                RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_TCDx_CSR_MAJORELINK_LEN                                RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TCDx_CSR_ACTIVE (RW) */
#define RBA_REG_DMA_TCDx_CSR_ACTIVE_POS                                    RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_TCDx_CSR_ACTIVE_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TCDx_CSR_DONE (RW) */
#define RBA_REG_DMA_TCDx_CSR_DONE_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_TCDx_CSR_DONE_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TCDx_CSR_MAJORLINKCH (RW) */
#define RBA_REG_DMA_TCDx_CSR_MAJORLINKCH_POS                               RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_TCDx_CSR_MAJORLINKCH_LEN                               RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_TCDx_CSR_BWC (RW) */
#define RBA_REG_DMA_TCDx_CSR_BWC_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_TCDx_CSR_BWC_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_1_CR_EDBG (RW) */
#define RBA_REG_DMA_1_CR_EDBG_POS                                          RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_1_CR_EDBG_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_CR_ERCA (RW) */
#define RBA_REG_DMA_1_CR_ERCA_POS                                          RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_1_CR_ERCA_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_CR_ERGA (RW) */
#define RBA_REG_DMA_1_CR_ERGA_POS                                          RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_1_CR_ERGA_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_CR_HOE (RW) */
#define RBA_REG_DMA_1_CR_HOE_POS                                           RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_1_CR_HOE_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_CR_HALT (RW) */
#define RBA_REG_DMA_1_CR_HALT_POS                                          RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_1_CR_HALT_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_CR_CLM (RW) */
#define RBA_REG_DMA_1_CR_CLM_POS                                           RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_1_CR_CLM_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_CR_EMLM (RW) */
#define RBA_REG_DMA_1_CR_EMLM_POS                                          RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_1_CR_EMLM_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_CR_GRP0PRI (RW) */
#define RBA_REG_DMA_1_CR_GRP0PRI_POS                                       RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_1_CR_GRP0PRI_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_1_CR_GRP1PRI (RW) */
#define RBA_REG_DMA_1_CR_GRP1PRI_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_1_CR_GRP1PRI_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_1_CR_GRP2PRI (RW) */
#define RBA_REG_DMA_1_CR_GRP2PRI_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_1_CR_GRP2PRI_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_1_CR_GRP3PRI (RW) */
#define RBA_REG_DMA_1_CR_GRP3PRI_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_1_CR_GRP3PRI_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_1_CR_ECX (RW) */
#define RBA_REG_DMA_1_CR_ECX_POS                                           RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_1_CR_ECX_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_CR_CX (RW) */
#define RBA_REG_DMA_1_CR_CX_POS                                            RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_1_CR_CX_LEN                                            RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ES_DBE (RO) */
#define RBA_REG_DMA_1_ES_DBE_POS                                           RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_ES_DBE_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ES_SBE (RO) */
#define RBA_REG_DMA_1_ES_SBE_POS                                           RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_1_ES_SBE_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ES_SGE (RO) */
#define RBA_REG_DMA_1_ES_SGE_POS                                           RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_1_ES_SGE_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ES_NCE (RO) */
#define RBA_REG_DMA_1_ES_NCE_POS                                           RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_1_ES_NCE_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ES_DOE (RO) */
#define RBA_REG_DMA_1_ES_DOE_POS                                           RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_1_ES_DOE_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ES_DAE (RO) */
#define RBA_REG_DMA_1_ES_DAE_POS                                           RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_1_ES_DAE_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ES_SOE (RO) */
#define RBA_REG_DMA_1_ES_SOE_POS                                           RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_1_ES_SOE_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ES_SAE (RO) */
#define RBA_REG_DMA_1_ES_SAE_POS                                           RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_1_ES_SAE_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ES_ERRCHN (RO) */
#define RBA_REG_DMA_1_ES_ERRCHN_POS                                        RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_1_ES_ERRCHN_LEN                                        RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_1_ES_CPE (RO) */
#define RBA_REG_DMA_1_ES_CPE_POS                                           RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_1_ES_CPE_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ES_GPE (RO) */
#define RBA_REG_DMA_1_ES_GPE_POS                                           RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_1_ES_GPE_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ES_ECX (RO) */
#define RBA_REG_DMA_1_ES_ECX_POS                                           RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_1_ES_ECX_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ES_UCE (RO) */
#define RBA_REG_DMA_1_ES_UCE_POS                                           RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_1_ES_UCE_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ES_VLD (RO) */
#define RBA_REG_DMA_1_ES_VLD_POS                                           RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_1_ES_VLD_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ32 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ32_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_ERQH_ERQ32_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ33 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ33_POS                                       RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_1_ERQH_ERQ33_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ34 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ34_POS                                       RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_1_ERQH_ERQ34_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ35 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ35_POS                                       RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_1_ERQH_ERQ35_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ36 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ36_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_1_ERQH_ERQ36_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ37 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ37_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_1_ERQH_ERQ37_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ38 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ38_POS                                       RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_1_ERQH_ERQ38_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ39 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ39_POS                                       RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_1_ERQH_ERQ39_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ40 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ40_POS                                       RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_1_ERQH_ERQ40_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ41 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ41_POS                                       RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_1_ERQH_ERQ41_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ42 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ42_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_1_ERQH_ERQ42_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ43 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ43_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_1_ERQH_ERQ43_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ44 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ44_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_1_ERQH_ERQ44_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ45 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ45_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_1_ERQH_ERQ45_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ46 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ46_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_1_ERQH_ERQ46_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ47 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ47_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_1_ERQH_ERQ47_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ48 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ48_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_1_ERQH_ERQ48_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ49 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ49_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_1_ERQH_ERQ49_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ50 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ50_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_1_ERQH_ERQ50_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ51 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ51_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_1_ERQH_ERQ51_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ52 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ52_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_1_ERQH_ERQ52_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ53 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ53_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_1_ERQH_ERQ53_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ54 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ54_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_1_ERQH_ERQ54_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ55 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ55_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_1_ERQH_ERQ55_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ56 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ56_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_1_ERQH_ERQ56_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ57 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ57_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_1_ERQH_ERQ57_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ58 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ58_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_1_ERQH_ERQ58_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ59 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ59_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_1_ERQH_ERQ59_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ60 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ60_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_1_ERQH_ERQ60_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ61 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ61_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_1_ERQH_ERQ61_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ62 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ62_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_1_ERQH_ERQ62_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQH_ERQ63 (RW) */
#define RBA_REG_DMA_1_ERQH_ERQ63_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_1_ERQH_ERQ63_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ0 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ0_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_ERQL_ERQ0_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ1 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ1_POS                                        RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_1_ERQL_ERQ1_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ2 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ2_POS                                        RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_1_ERQL_ERQ2_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ3 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ3_POS                                        RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_1_ERQL_ERQ3_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ4 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ4_POS                                        RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_1_ERQL_ERQ4_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ5 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ5_POS                                        RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_1_ERQL_ERQ5_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ6 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ6_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_1_ERQL_ERQ6_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ7 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ7_POS                                        RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_1_ERQL_ERQ7_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ8 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ8_POS                                        RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_1_ERQL_ERQ8_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ9 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ9_POS                                        RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_1_ERQL_ERQ9_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ10 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ10_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_1_ERQL_ERQ10_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ11 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ11_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_1_ERQL_ERQ11_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ12 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ12_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_1_ERQL_ERQ12_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ13 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ13_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_1_ERQL_ERQ13_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ14 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ14_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_1_ERQL_ERQ14_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ15 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ15_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_1_ERQL_ERQ15_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ16 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ16_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_1_ERQL_ERQ16_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ17 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ17_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_1_ERQL_ERQ17_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ18 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ18_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_1_ERQL_ERQ18_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ19 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ19_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_1_ERQL_ERQ19_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ20 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ20_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_1_ERQL_ERQ20_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ21 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ21_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_1_ERQL_ERQ21_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ22 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ22_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_1_ERQL_ERQ22_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ23 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ23_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_1_ERQL_ERQ23_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ24 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ24_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_1_ERQL_ERQ24_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ25 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ25_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_1_ERQL_ERQ25_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ26 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ26_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_1_ERQL_ERQ26_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ27 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ27_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_1_ERQL_ERQ27_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ28 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ28_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_1_ERQL_ERQ28_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ29 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ29_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_1_ERQL_ERQ29_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ30 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ30_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_1_ERQL_ERQ30_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERQL_ERQ31 (RW) */
#define RBA_REG_DMA_1_ERQL_ERQ31_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_1_ERQL_ERQ31_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI32 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI32_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_EEIH_EEI32_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI33 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI33_POS                                       RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_1_EEIH_EEI33_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI34 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI34_POS                                       RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_1_EEIH_EEI34_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI35 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI35_POS                                       RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_1_EEIH_EEI35_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI36 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI36_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_1_EEIH_EEI36_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI37 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI37_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_1_EEIH_EEI37_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI38 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI38_POS                                       RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_1_EEIH_EEI38_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI39 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI39_POS                                       RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_1_EEIH_EEI39_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI40 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI40_POS                                       RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_1_EEIH_EEI40_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI41 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI41_POS                                       RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_1_EEIH_EEI41_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI42 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI42_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_1_EEIH_EEI42_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI43 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI43_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_1_EEIH_EEI43_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI44 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI44_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_1_EEIH_EEI44_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI45 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI45_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_1_EEIH_EEI45_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI46 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI46_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_1_EEIH_EEI46_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI47 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI47_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_1_EEIH_EEI47_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI48 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI48_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_1_EEIH_EEI48_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI49 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI49_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_1_EEIH_EEI49_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI50 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI50_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_1_EEIH_EEI50_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI51 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI51_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_1_EEIH_EEI51_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI52 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI52_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_1_EEIH_EEI52_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI53 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI53_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_1_EEIH_EEI53_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI54 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI54_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_1_EEIH_EEI54_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI55 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI55_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_1_EEIH_EEI55_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI56 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI56_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_1_EEIH_EEI56_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI57 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI57_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_1_EEIH_EEI57_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI58 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI58_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_1_EEIH_EEI58_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI59 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI59_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_1_EEIH_EEI59_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI60 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI60_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_1_EEIH_EEI60_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI61 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI61_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_1_EEIH_EEI61_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI62 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI62_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_1_EEIH_EEI62_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIH_EEI63 (RW) */
#define RBA_REG_DMA_1_EEIH_EEI63_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_1_EEIH_EEI63_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI0 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI0_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_EEIL_EEI0_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI1 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI1_POS                                        RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_1_EEIL_EEI1_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI2 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI2_POS                                        RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_1_EEIL_EEI2_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI3 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI3_POS                                        RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_1_EEIL_EEI3_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI4 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI4_POS                                        RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_1_EEIL_EEI4_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI5 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI5_POS                                        RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_1_EEIL_EEI5_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI6 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI6_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_1_EEIL_EEI6_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI7 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI7_POS                                        RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_1_EEIL_EEI7_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI8 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI8_POS                                        RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_1_EEIL_EEI8_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI9 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI9_POS                                        RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_1_EEIL_EEI9_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI10 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI10_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_1_EEIL_EEI10_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI11 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI11_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_1_EEIL_EEI11_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI12 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI12_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_1_EEIL_EEI12_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI13 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI13_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_1_EEIL_EEI13_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI14 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI14_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_1_EEIL_EEI14_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI15 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI15_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_1_EEIL_EEI15_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI16 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI16_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_1_EEIL_EEI16_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI17 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI17_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_1_EEIL_EEI17_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI18 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI18_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_1_EEIL_EEI18_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI19 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI19_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_1_EEIL_EEI19_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI20 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI20_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_1_EEIL_EEI20_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI21 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI21_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_1_EEIL_EEI21_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI22 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI22_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_1_EEIL_EEI22_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI23 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI23_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_1_EEIL_EEI23_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI24 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI24_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_1_EEIL_EEI24_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI25 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI25_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_1_EEIL_EEI25_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI26 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI26_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_1_EEIL_EEI26_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI27 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI27_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_1_EEIL_EEI27_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI28 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI28_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_1_EEIL_EEI28_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI29 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI29_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_1_EEIL_EEI29_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI30 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI30_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_1_EEIL_EEI30_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_EEIL_EEI31 (RW) */
#define RBA_REG_DMA_1_EEIL_EEI31_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_1_EEIL_EEI31_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_SERQ_SERQ (WORZ) */
#define RBA_REG_DMA_1_SERQ_SERQ_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_SERQ_SERQ_LEN                                        RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_1_SERQ_SAER (WORZ) */
#define RBA_REG_DMA_1_SERQ_SAER_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_1_SERQ_SAER_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_SERQ_NOP (WORZ) */
#define RBA_REG_DMA_1_SERQ_NOP_POS                                         RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_1_SERQ_NOP_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_CERQ_CERQ (WORZ) */
#define RBA_REG_DMA_1_CERQ_CERQ_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_CERQ_CERQ_LEN                                        RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_1_CERQ_CAER (WORZ) */
#define RBA_REG_DMA_1_CERQ_CAER_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_1_CERQ_CAER_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_CERQ_NOP (WORZ) */
#define RBA_REG_DMA_1_CERQ_NOP_POS                                         RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_1_CERQ_NOP_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_SEEI_SEEI (WORZ) */
#define RBA_REG_DMA_1_SEEI_SEEI_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_SEEI_SEEI_LEN                                        RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_1_SEEI_SAEE (WORZ) */
#define RBA_REG_DMA_1_SEEI_SAEE_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_1_SEEI_SAEE_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_SEEI_NOP (WORZ) */
#define RBA_REG_DMA_1_SEEI_NOP_POS                                         RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_1_SEEI_NOP_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_CEEI_CEEI (WORZ) */
#define RBA_REG_DMA_1_CEEI_CEEI_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_CEEI_CEEI_LEN                                        RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_1_CEEI_CAEE (WORZ) */
#define RBA_REG_DMA_1_CEEI_CAEE_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_1_CEEI_CAEE_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_CEEI_NOP (WORZ) */
#define RBA_REG_DMA_1_CEEI_NOP_POS                                         RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_1_CEEI_NOP_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_CINT_CINT (WORZ) */
#define RBA_REG_DMA_1_CINT_CINT_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_CINT_CINT_LEN                                        RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_1_CINT_CAIR (WORZ) */
#define RBA_REG_DMA_1_CINT_CAIR_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_1_CINT_CAIR_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_CINT_NOP (WORZ) */
#define RBA_REG_DMA_1_CINT_NOP_POS                                         RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_1_CINT_NOP_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_CERR_CERR (WORZ) */
#define RBA_REG_DMA_1_CERR_CERR_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_CERR_CERR_LEN                                        RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_1_CERR_CAEI (WORZ) */
#define RBA_REG_DMA_1_CERR_CAEI_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_1_CERR_CAEI_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_CERR_NOP (WORZ) */
#define RBA_REG_DMA_1_CERR_NOP_POS                                         RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_1_CERR_NOP_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_SSRT_SSRT (WORZ) */
#define RBA_REG_DMA_1_SSRT_SSRT_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_SSRT_SSRT_LEN                                        RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_1_SSRT_SAST (WORZ) */
#define RBA_REG_DMA_1_SSRT_SAST_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_1_SSRT_SAST_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_SSRT_NOP (WORZ) */
#define RBA_REG_DMA_1_SSRT_NOP_POS                                         RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_1_SSRT_NOP_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_CDNE_CDNE (WORZ) */
#define RBA_REG_DMA_1_CDNE_CDNE_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_CDNE_CDNE_LEN                                        RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_1_CDNE_CADN (WORZ) */
#define RBA_REG_DMA_1_CDNE_CADN_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_1_CDNE_CADN_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_CDNE_NOP (WORZ) */
#define RBA_REG_DMA_1_CDNE_NOP_POS                                         RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_1_CDNE_NOP_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT32 (W1C) */
#define RBA_REG_DMA_1_INTH_INT32_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_INTH_INT32_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT33 (W1C) */
#define RBA_REG_DMA_1_INTH_INT33_POS                                       RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_1_INTH_INT33_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT34 (W1C) */
#define RBA_REG_DMA_1_INTH_INT34_POS                                       RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_1_INTH_INT34_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT35 (W1C) */
#define RBA_REG_DMA_1_INTH_INT35_POS                                       RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_1_INTH_INT35_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT36 (W1C) */
#define RBA_REG_DMA_1_INTH_INT36_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_1_INTH_INT36_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT37 (W1C) */
#define RBA_REG_DMA_1_INTH_INT37_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_1_INTH_INT37_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT38 (W1C) */
#define RBA_REG_DMA_1_INTH_INT38_POS                                       RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_1_INTH_INT38_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT39 (W1C) */
#define RBA_REG_DMA_1_INTH_INT39_POS                                       RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_1_INTH_INT39_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT40 (W1C) */
#define RBA_REG_DMA_1_INTH_INT40_POS                                       RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_1_INTH_INT40_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT41 (W1C) */
#define RBA_REG_DMA_1_INTH_INT41_POS                                       RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_1_INTH_INT41_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT42 (W1C) */
#define RBA_REG_DMA_1_INTH_INT42_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_1_INTH_INT42_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT43 (W1C) */
#define RBA_REG_DMA_1_INTH_INT43_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_1_INTH_INT43_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT44 (W1C) */
#define RBA_REG_DMA_1_INTH_INT44_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_1_INTH_INT44_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT45 (W1C) */
#define RBA_REG_DMA_1_INTH_INT45_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_1_INTH_INT45_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT46 (W1C) */
#define RBA_REG_DMA_1_INTH_INT46_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_1_INTH_INT46_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT47 (W1C) */
#define RBA_REG_DMA_1_INTH_INT47_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_1_INTH_INT47_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT48 (W1C) */
#define RBA_REG_DMA_1_INTH_INT48_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_1_INTH_INT48_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT49 (W1C) */
#define RBA_REG_DMA_1_INTH_INT49_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_1_INTH_INT49_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT50 (W1C) */
#define RBA_REG_DMA_1_INTH_INT50_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_1_INTH_INT50_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT51 (W1C) */
#define RBA_REG_DMA_1_INTH_INT51_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_1_INTH_INT51_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT52 (W1C) */
#define RBA_REG_DMA_1_INTH_INT52_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_1_INTH_INT52_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT53 (W1C) */
#define RBA_REG_DMA_1_INTH_INT53_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_1_INTH_INT53_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT54 (W1C) */
#define RBA_REG_DMA_1_INTH_INT54_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_1_INTH_INT54_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT55 (W1C) */
#define RBA_REG_DMA_1_INTH_INT55_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_1_INTH_INT55_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT56 (W1C) */
#define RBA_REG_DMA_1_INTH_INT56_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_1_INTH_INT56_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT57 (W1C) */
#define RBA_REG_DMA_1_INTH_INT57_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_1_INTH_INT57_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT58 (W1C) */
#define RBA_REG_DMA_1_INTH_INT58_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_1_INTH_INT58_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT59 (W1C) */
#define RBA_REG_DMA_1_INTH_INT59_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_1_INTH_INT59_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT60 (W1C) */
#define RBA_REG_DMA_1_INTH_INT60_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_1_INTH_INT60_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT61 (W1C) */
#define RBA_REG_DMA_1_INTH_INT61_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_1_INTH_INT61_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT62 (W1C) */
#define RBA_REG_DMA_1_INTH_INT62_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_1_INTH_INT62_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTH_INT63 (W1C) */
#define RBA_REG_DMA_1_INTH_INT63_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_1_INTH_INT63_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT0 (W1C) */
#define RBA_REG_DMA_1_INTL_INT0_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_INTL_INT0_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT1 (W1C) */
#define RBA_REG_DMA_1_INTL_INT1_POS                                        RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_1_INTL_INT1_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT2 (W1C) */
#define RBA_REG_DMA_1_INTL_INT2_POS                                        RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_1_INTL_INT2_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT3 (W1C) */
#define RBA_REG_DMA_1_INTL_INT3_POS                                        RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_1_INTL_INT3_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT4 (W1C) */
#define RBA_REG_DMA_1_INTL_INT4_POS                                        RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_1_INTL_INT4_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT5 (W1C) */
#define RBA_REG_DMA_1_INTL_INT5_POS                                        RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_1_INTL_INT5_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT6 (W1C) */
#define RBA_REG_DMA_1_INTL_INT6_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_1_INTL_INT6_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT7 (W1C) */
#define RBA_REG_DMA_1_INTL_INT7_POS                                        RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_1_INTL_INT7_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT8 (W1C) */
#define RBA_REG_DMA_1_INTL_INT8_POS                                        RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_1_INTL_INT8_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT9 (W1C) */
#define RBA_REG_DMA_1_INTL_INT9_POS                                        RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_1_INTL_INT9_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT10 (W1C) */
#define RBA_REG_DMA_1_INTL_INT10_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_1_INTL_INT10_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT11 (W1C) */
#define RBA_REG_DMA_1_INTL_INT11_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_1_INTL_INT11_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT12 (W1C) */
#define RBA_REG_DMA_1_INTL_INT12_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_1_INTL_INT12_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT13 (W1C) */
#define RBA_REG_DMA_1_INTL_INT13_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_1_INTL_INT13_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT14 (W1C) */
#define RBA_REG_DMA_1_INTL_INT14_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_1_INTL_INT14_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT15 (W1C) */
#define RBA_REG_DMA_1_INTL_INT15_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_1_INTL_INT15_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT16 (W1C) */
#define RBA_REG_DMA_1_INTL_INT16_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_1_INTL_INT16_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT17 (W1C) */
#define RBA_REG_DMA_1_INTL_INT17_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_1_INTL_INT17_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT18 (W1C) */
#define RBA_REG_DMA_1_INTL_INT18_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_1_INTL_INT18_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT19 (W1C) */
#define RBA_REG_DMA_1_INTL_INT19_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_1_INTL_INT19_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT20 (W1C) */
#define RBA_REG_DMA_1_INTL_INT20_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_1_INTL_INT20_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT21 (W1C) */
#define RBA_REG_DMA_1_INTL_INT21_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_1_INTL_INT21_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT22 (W1C) */
#define RBA_REG_DMA_1_INTL_INT22_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_1_INTL_INT22_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT23 (W1C) */
#define RBA_REG_DMA_1_INTL_INT23_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_1_INTL_INT23_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT24 (W1C) */
#define RBA_REG_DMA_1_INTL_INT24_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_1_INTL_INT24_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT25 (W1C) */
#define RBA_REG_DMA_1_INTL_INT25_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_1_INTL_INT25_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT26 (W1C) */
#define RBA_REG_DMA_1_INTL_INT26_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_1_INTL_INT26_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT27 (W1C) */
#define RBA_REG_DMA_1_INTL_INT27_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_1_INTL_INT27_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT28 (W1C) */
#define RBA_REG_DMA_1_INTL_INT28_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_1_INTL_INT28_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT29 (W1C) */
#define RBA_REG_DMA_1_INTL_INT29_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_1_INTL_INT29_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT30 (W1C) */
#define RBA_REG_DMA_1_INTL_INT30_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_1_INTL_INT30_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_INTL_INT31 (W1C) */
#define RBA_REG_DMA_1_INTL_INT31_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_1_INTL_INT31_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR32 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR32_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_ERRH_ERR32_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR33 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR33_POS                                       RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_1_ERRH_ERR33_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR34 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR34_POS                                       RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_1_ERRH_ERR34_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR35 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR35_POS                                       RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_1_ERRH_ERR35_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR36 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR36_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_1_ERRH_ERR36_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR37 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR37_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_1_ERRH_ERR37_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR38 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR38_POS                                       RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_1_ERRH_ERR38_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR39 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR39_POS                                       RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_1_ERRH_ERR39_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR40 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR40_POS                                       RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_1_ERRH_ERR40_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR41 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR41_POS                                       RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_1_ERRH_ERR41_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR42 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR42_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_1_ERRH_ERR42_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR43 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR43_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_1_ERRH_ERR43_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR44 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR44_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_1_ERRH_ERR44_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR45 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR45_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_1_ERRH_ERR45_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR46 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR46_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_1_ERRH_ERR46_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR47 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR47_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_1_ERRH_ERR47_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR48 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR48_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_1_ERRH_ERR48_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR49 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR49_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_1_ERRH_ERR49_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR50 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR50_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_1_ERRH_ERR50_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR51 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR51_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_1_ERRH_ERR51_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR52 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR52_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_1_ERRH_ERR52_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR53 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR53_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_1_ERRH_ERR53_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR54 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR54_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_1_ERRH_ERR54_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR55 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR55_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_1_ERRH_ERR55_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR56 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR56_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_1_ERRH_ERR56_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR57 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR57_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_1_ERRH_ERR57_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR58 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR58_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_1_ERRH_ERR58_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR59 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR59_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_1_ERRH_ERR59_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR60 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR60_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_1_ERRH_ERR60_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR61 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR61_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_1_ERRH_ERR61_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR62 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR62_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_1_ERRH_ERR62_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRH_ERR63 (W1C) */
#define RBA_REG_DMA_1_ERRH_ERR63_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_1_ERRH_ERR63_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR0 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR0_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_ERRL_ERR0_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR1 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR1_POS                                        RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_1_ERRL_ERR1_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR2 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR2_POS                                        RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_1_ERRL_ERR2_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR3 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR3_POS                                        RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_1_ERRL_ERR3_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR4 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR4_POS                                        RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_1_ERRL_ERR4_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR5 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR5_POS                                        RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_1_ERRL_ERR5_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR6 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR6_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_1_ERRL_ERR6_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR7 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR7_POS                                        RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_1_ERRL_ERR7_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR8 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR8_POS                                        RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_1_ERRL_ERR8_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR9 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR9_POS                                        RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_1_ERRL_ERR9_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR10 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR10_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_1_ERRL_ERR10_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR11 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR11_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_1_ERRL_ERR11_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR12 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR12_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_1_ERRL_ERR12_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR13 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR13_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_1_ERRL_ERR13_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR14 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR14_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_1_ERRL_ERR14_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR15 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR15_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_1_ERRL_ERR15_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR16 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR16_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_1_ERRL_ERR16_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR17 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR17_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_1_ERRL_ERR17_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR18 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR18_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_1_ERRL_ERR18_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR19 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR19_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_1_ERRL_ERR19_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR20 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR20_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_1_ERRL_ERR20_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR21 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR21_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_1_ERRL_ERR21_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR22 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR22_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_1_ERRL_ERR22_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR23 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR23_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_1_ERRL_ERR23_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR24 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR24_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_1_ERRL_ERR24_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR25 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR25_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_1_ERRL_ERR25_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR26 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR26_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_1_ERRL_ERR26_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR27 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR27_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_1_ERRL_ERR27_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR28 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR28_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_1_ERRL_ERR28_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR29 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR29_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_1_ERRL_ERR29_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR30 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR30_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_1_ERRL_ERR30_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_ERRL_ERR31 (W1C) */
#define RBA_REG_DMA_1_ERRL_ERR31_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_1_ERRL_ERR31_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS32 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS32_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_HRSH_HRS32_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS33 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS33_POS                                       RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_1_HRSH_HRS33_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS34 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS34_POS                                       RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_1_HRSH_HRS34_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS35 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS35_POS                                       RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_1_HRSH_HRS35_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS36 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS36_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_1_HRSH_HRS36_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS37 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS37_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_1_HRSH_HRS37_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS38 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS38_POS                                       RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_1_HRSH_HRS38_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS39 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS39_POS                                       RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_1_HRSH_HRS39_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS40 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS40_POS                                       RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_1_HRSH_HRS40_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS41 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS41_POS                                       RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_1_HRSH_HRS41_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS42 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS42_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_1_HRSH_HRS42_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS43 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS43_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_1_HRSH_HRS43_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS44 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS44_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_1_HRSH_HRS44_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS45 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS45_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_1_HRSH_HRS45_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS46 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS46_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_1_HRSH_HRS46_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS47 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS47_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_1_HRSH_HRS47_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS48 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS48_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_1_HRSH_HRS48_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS49 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS49_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_1_HRSH_HRS49_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS50 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS50_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_1_HRSH_HRS50_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS51 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS51_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_1_HRSH_HRS51_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS52 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS52_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_1_HRSH_HRS52_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS53 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS53_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_1_HRSH_HRS53_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS54 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS54_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_1_HRSH_HRS54_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS55 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS55_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_1_HRSH_HRS55_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS56 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS56_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_1_HRSH_HRS56_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS57 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS57_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_1_HRSH_HRS57_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS58 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS58_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_1_HRSH_HRS58_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS59 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS59_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_1_HRSH_HRS59_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS60 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS60_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_1_HRSH_HRS60_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS61 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS61_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_1_HRSH_HRS61_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS62 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS62_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_1_HRSH_HRS62_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSH_HRS63 (RW) */
#define RBA_REG_DMA_1_HRSH_HRS63_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_1_HRSH_HRS63_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS0 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS0_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_HRSL_HRS0_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS1 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS1_POS                                        RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_1_HRSL_HRS1_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS2 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS2_POS                                        RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_1_HRSL_HRS2_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS3 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS3_POS                                        RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_1_HRSL_HRS3_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS4 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS4_POS                                        RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_1_HRSL_HRS4_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS5 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS5_POS                                        RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_1_HRSL_HRS5_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS6 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS6_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_1_HRSL_HRS6_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS7 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS7_POS                                        RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_1_HRSL_HRS7_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS8 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS8_POS                                        RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_1_HRSL_HRS8_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS9 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS9_POS                                        RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_1_HRSL_HRS9_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS10 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS10_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_1_HRSL_HRS10_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS11 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS11_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_1_HRSL_HRS11_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS12 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS12_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_1_HRSL_HRS12_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS13 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS13_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_1_HRSL_HRS13_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS14 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS14_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_1_HRSL_HRS14_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS15 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS15_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_1_HRSL_HRS15_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS16 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS16_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_1_HRSL_HRS16_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS17 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS17_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_1_HRSL_HRS17_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS18 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS18_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_1_HRSL_HRS18_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS19 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS19_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_1_HRSL_HRS19_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS20 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS20_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_1_HRSL_HRS20_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS21 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS21_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_1_HRSL_HRS21_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS22 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS22_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_1_HRSL_HRS22_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS23 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS23_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_1_HRSL_HRS23_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS24 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS24_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_1_HRSL_HRS24_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS25 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS25_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_1_HRSL_HRS25_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS26 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS26_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_1_HRSL_HRS26_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS27 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS27_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_1_HRSL_HRS27_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS28 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS28_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_1_HRSL_HRS28_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS29 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS29_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_1_HRSL_HRS29_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS30 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS30_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_1_HRSL_HRS30_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_HRSL_HRS31 (RW) */
#define RBA_REG_DMA_1_HRSL_HRS31_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_1_HRSL_HRS31_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_GPORH_GPOR (RW) */
#define RBA_REG_DMA_1_GPORH_GPOR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_GPORH_GPOR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_1_GPORL_GPOR (RW) */
#define RBA_REG_DMA_1_GPORL_GPOR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_GPORL_GPOR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_1_DCHPRIx_CHPRI (RW) */
#define RBA_REG_DMA_1_DCHPRIx_CHPRI_POS                                    RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_DCHPRIx_CHPRI_LEN                                    RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_1_DCHPRIx_GRPPRI (RO) */
#define RBA_REG_DMA_1_DCHPRIx_GRPPRI_POS                                   RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_1_DCHPRIx_GRPPRI_LEN                                   RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_1_DCHPRIx_DPA (RW) */
#define RBA_REG_DMA_1_DCHPRIx_DPA_POS                                      RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_1_DCHPRIx_DPA_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_DCHPRIx_ECP (RW) */
#define RBA_REG_DMA_1_DCHPRIx_ECP_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_1_DCHPRIx_ECP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_DCHMIDx_MID (RO) */
#define RBA_REG_DMA_1_DCHMIDx_MID_POS                                      RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_DCHMIDx_MID_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_1_DCHMIDx_PAL (RO) */
#define RBA_REG_DMA_1_DCHMIDx_PAL_POS                                      RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_1_DCHMIDx_PAL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_DCHMIDx_EMI (RW) */
#define RBA_REG_DMA_1_DCHMIDx_EMI_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_1_DCHMIDx_EMI_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_TCDx_SADDR_SADDR (RW) */
#define RBA_REG_DMA_1_TCDx_SADDR_SADDR_POS                                 RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_TCDx_SADDR_SADDR_LEN                                 RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_1_TCDx_ATTR_DSIZE (RW) */
#define RBA_REG_DMA_1_TCDx_ATTR_DSIZE_POS                                  RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_TCDx_ATTR_DSIZE_LEN                                  RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_1_TCDx_ATTR_DMOD (RW) */
#define RBA_REG_DMA_1_TCDx_ATTR_DMOD_POS                                   RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_1_TCDx_ATTR_DMOD_LEN                                   RBA_REG_DMA_UL(5)

/* RBA_REG_DMA_1_TCDx_ATTR_SSIZE (RW) */
#define RBA_REG_DMA_1_TCDx_ATTR_SSIZE_POS                                  RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_1_TCDx_ATTR_SSIZE_LEN                                  RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_1_TCDx_ATTR_SMOD (RW) */
#define RBA_REG_DMA_1_TCDx_ATTR_SMOD_POS                                   RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_1_TCDx_ATTR_SMOD_LEN                                   RBA_REG_DMA_UL(5)

/* RBA_REG_DMA_1_TCDx_SOFF_SOFF (RW) */
#define RBA_REG_DMA_1_TCDx_SOFF_SOFF_POS                                   RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_TCDx_SOFF_SOFF_LEN                                   RBA_REG_DMA_UL(16)

/* RBA_REG_DMA_1_TCDx_NBYTES_MLNO_NBYTES (RW) */
#define RBA_REG_DMA_1_TCDx_NBYTES_MLNO_NBYTES_POS                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_TCDx_NBYTES_MLNO_NBYTES_LEN                          RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_1_TCDx_NBYTES_MLOFFYES_NBYTES (RW) */
#define RBA_REG_DMA_1_TCDx_NBYTES_MLOFFYES_NBYTES_POS                      RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_TCDx_NBYTES_MLOFFYES_NBYTES_LEN                      RBA_REG_DMA_UL(10)

/* RBA_REG_DMA_1_TCDx_NBYTES_MLOFFYES_MLOFF (RW) */
#define RBA_REG_DMA_1_TCDx_NBYTES_MLOFFYES_MLOFF_POS                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_1_TCDx_NBYTES_MLOFFYES_MLOFF_LEN                       RBA_REG_DMA_UL(20)

/* RBA_REG_DMA_1_TCDx_NBYTES_MLOFFYES_DMLOE (RW) */
#define RBA_REG_DMA_1_TCDx_NBYTES_MLOFFYES_DMLOE_POS                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_1_TCDx_NBYTES_MLOFFYES_DMLOE_LEN                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_TCDx_NBYTES_MLOFFYES_DMLOE (RW) */
#define RBA_REG_DMA_1_TCDx_NBYTES_MLOFFYES_SMLOE_POS                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_1_TCDx_NBYTES_MLOFFYES_SMLOE_LEN                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_TCDx_NBYTES_MLOFFNO_NBYTES (RW) */
#define RBA_REG_DMA_1_TCDx_NBYTES_MLOFFNO_NBYTES_POS                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_TCDx_NBYTES_MLOFFNO_NBYTES_LEN                       RBA_REG_DMA_UL(30)

/* RBA_REG_DMA_1_TCDx_NBYTES_MLOFFNO_DMLOE (RW) */
#define RBA_REG_DMA_1_TCDx_NBYTES_MLOFFNO_DMLOE_POS                        RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_1_TCDx_NBYTES_MLOFFNO_DMLOE_LEN                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_TCDx_NBYTES_MLOFFNO_SMLOE (RW) */
#define RBA_REG_DMA_1_TCDx_NBYTES_MLOFFNO_SMLOE_POS                        RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_1_TCDx_NBYTES_MLOFFNO_SMLOE_LEN                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_TCDx_SLAST_SLAST (RW) */
#define RBA_REG_DMA_1_TCDx_SLAST_SLAST_POS                                 RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_TCDx_SLAST_SLAST_LEN                                 RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_1_TCDx_DADDR_DADDR (RW) */
#define RBA_REG_DMA_1_TCDx_DADDR_DADDR_POS                                 RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_TCDx_DADDR_DADDR_LEN                                 RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_1_TCDx_CITER_ELINKYES_CITER (RW) */
#define RBA_REG_DMA_1_TCDx_CITER_ELINKYES_CITER_POS                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_TCDx_CITER_ELINKYES_CITER_LEN                        RBA_REG_DMA_UL(9)

/* RBA_REG_DMA_1_TCDx_CITER_ELINKYES_LINKCH (RW) */
#define RBA_REG_DMA_1_TCDx_CITER_ELINKYES_LINKCH_POS                       RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_1_TCDx_CITER_ELINKYES_LINKCH_LEN                       RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_1_TCDx_CITER_ELINKYES_ELINK (RW) */
#define RBA_REG_DMA_1_TCDx_CITER_ELINKYES_ELINK_POS                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_1_TCDx_CITER_ELINKYES_ELINK_LEN                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_TCDx_CITER_ELINKNO_CITER (RW) */
#define RBA_REG_DMA_1_TCDx_CITER_ELINKNO_CITER_POS                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_TCDx_CITER_ELINKNO_CITER_LEN                         RBA_REG_DMA_UL(15)

/* RBA_REG_DMA_1_TCDx_CITER_ELINKNO_ELINK (RW) */
#define RBA_REG_DMA_1_TCDx_CITER_ELINKNO_ELINK_POS                         RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_1_TCDx_CITER_ELINKNO_ELINK_LEN                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_TCDx_DOFF_DOFF (RW) */
#define RBA_REG_DMA_1_TCDx_DOFF_DOFF_POS                                   RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_TCDx_DOFF_DOFF_LEN                                   RBA_REG_DMA_UL(16)

/* RBA_REG_DMA_1_TCDx_DLASTSGA_DLASTSGA (RW) */
#define RBA_REG_DMA_1_TCDx_DLASTSGA_DLASTSGA_POS                           RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_TCDx_DLASTSGA_DLASTSGA_LEN                           RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_1_TCDx_BITER_ELINKYES_BITER (RW) */
#define RBA_REG_DMA_1_TCDx_BITER_ELINKYES_BITER_POS                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_TCDx_BITER_ELINKYES_BITER_LEN                        RBA_REG_DMA_UL(9)

/* RBA_REG_DMA_1_TCDx_BITER_ELINKYES_LINKCH (RW) */
#define RBA_REG_DMA_1_TCDx_BITER_ELINKYES_LINKCH_POS                       RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_1_TCDx_BITER_ELINKYES_LINKCH_LEN                       RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_1_TCDx_BITER_ELINKYES_ELINK (RW) */
#define RBA_REG_DMA_1_TCDx_BITER_ELINKYES_ELINK_POS                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_1_TCDx_BITER_ELINKYES_ELINK_LEN                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_TCD3_BITER_ELINKNO_BITER (RW) */
#define RBA_REG_DMA_1_TCDx_BITER_ELINKNO_BITER_POS                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_TCDx_BITER_ELINKNO_BITER_LEN                         RBA_REG_DMA_UL(15)

/* RBA_REG_DMA_1_TCD3_BITER_ELINKNO_ELINK (RW) */
#define RBA_REG_DMA_1_TCDx_BITER_ELINKNO_ELINK_POS                         RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_1_TCDx_BITER_ELINKNO_ELINK_LEN                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_TCDx_CSR_START (RW) */
#define RBA_REG_DMA_1_TCDx_CSR_START_POS                                   RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_1_TCDx_CSR_START_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_TCDx_CSR_INTMAJOR (RW) */
#define RBA_REG_DMA_1_TCDx_CSR_INTMAJOR_POS                                RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_1_TCDx_CSR_INTMAJOR_LEN                                RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_TCDx_CSR_INTHALF (RW) */
#define RBA_REG_DMA_1_TCDx_CSR_INTHALF_POS                                 RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_1_TCDx_CSR_INTHALF_LEN                                 RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_TCDx_CSR_DREQ (RW) */
#define RBA_REG_DMA_1_TCDx_CSR_DREQ_POS                                    RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_1_TCDx_CSR_DREQ_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_TCDx_CSR_ESG (RW) */
#define RBA_REG_DMA_1_TCDx_CSR_ESG_POS                                     RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_1_TCDx_CSR_ESG_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_TCDx_CSR_MAJORELINK (RW) */
#define RBA_REG_DMA_1_TCDx_CSR_MAJORELINK_POS                              RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_1_TCDx_CSR_MAJORELINK_LEN                              RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_TCDx_CSR_ACTIVE (RW) */
#define RBA_REG_DMA_1_TCDx_CSR_ACTIVE_POS                                  RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_1_TCDx_CSR_ACTIVE_LEN                                  RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_TCDx_CSR_DONE (RW) */
#define RBA_REG_DMA_1_TCDx_CSR_DONE_POS                                    RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_1_TCDx_CSR_DONE_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_1_TCDx_CSR_MAJORLINKCH (RW) */
#define RBA_REG_DMA_1_TCDx_CSR_MAJORLINKCH_POS                             RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_1_TCDx_CSR_MAJORLINKCH_LEN                             RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_1_TCDx_CSR_BWC (RW) */
#define RBA_REG_DMA_1_TCDx_CSR_BWC_POS                                     RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_1_TCDx_CSR_BWC_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_2_CR_EDBG (RW) */
#define RBA_REG_DMA_2_CR_EDBG_POS                                          RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_2_CR_EDBG_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_CR_ERCA (RW) */
#define RBA_REG_DMA_2_CR_ERCA_POS                                          RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_2_CR_ERCA_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_CR_ERGA (RW) */
#define RBA_REG_DMA_2_CR_ERGA_POS                                          RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_2_CR_ERGA_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_CR_HOE (RW) */
#define RBA_REG_DMA_2_CR_HOE_POS                                           RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_2_CR_HOE_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_CR_HALT (RW) */
#define RBA_REG_DMA_2_CR_HALT_POS                                          RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_2_CR_HALT_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_CR_CLM (RW) */
#define RBA_REG_DMA_2_CR_CLM_POS                                           RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_2_CR_CLM_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_CR_EMLM (RW) */
#define RBA_REG_DMA_2_CR_EMLM_POS                                          RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_2_CR_EMLM_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_CR_GRP0PRI (RW) */
#define RBA_REG_DMA_2_CR_GRP0PRI_POS                                       RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_2_CR_GRP0PRI_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_2_CR_GRP1PRI (RW) */
#define RBA_REG_DMA_2_CR_GRP1PRI_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_2_CR_GRP1PRI_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_2_CR_GRP2PRI (RW) */
#define RBA_REG_DMA_2_CR_GRP2PRI_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_2_CR_GRP2PRI_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_2_CR_GRP3PRI (RW) */
#define RBA_REG_DMA_2_CR_GRP3PRI_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_2_CR_GRP3PRI_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_2_CR_ECX (RW) */
#define RBA_REG_DMA_2_CR_ECX_POS                                           RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_2_CR_ECX_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_CR_CX (RW) */
#define RBA_REG_DMA_2_CR_CX_POS                                            RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_2_CR_CX_LEN                                            RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ES_DBE (RO) */
#define RBA_REG_DMA_2_ES_DBE_POS                                           RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_ES_DBE_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ES_SBE (RO) */
#define RBA_REG_DMA_2_ES_SBE_POS                                           RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_2_ES_SBE_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ES_SGE (RO) */
#define RBA_REG_DMA_2_ES_SGE_POS                                           RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_2_ES_SGE_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ES_NCE (RO) */
#define RBA_REG_DMA_2_ES_NCE_POS                                           RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_2_ES_NCE_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ES_DOE (RO) */
#define RBA_REG_DMA_2_ES_DOE_POS                                           RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_2_ES_DOE_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ES_DAE (RO) */
#define RBA_REG_DMA_2_ES_DAE_POS                                           RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_2_ES_DAE_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ES_SOE (RO) */
#define RBA_REG_DMA_2_ES_SOE_POS                                           RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_2_ES_SOE_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ES_SAE (RO) */
#define RBA_REG_DMA_2_ES_SAE_POS                                           RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_2_ES_SAE_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ES_ERRCHN (RO) */
#define RBA_REG_DMA_2_ES_ERRCHN_POS                                        RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_2_ES_ERRCHN_LEN                                        RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_2_ES_CPE (RO) */
#define RBA_REG_DMA_2_ES_CPE_POS                                           RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_2_ES_CPE_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ES_GPE (RO) */
#define RBA_REG_DMA_2_ES_GPE_POS                                           RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_2_ES_GPE_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ES_ECX (RO) */
#define RBA_REG_DMA_2_ES_ECX_POS                                           RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_2_ES_ECX_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ES_UCE (RO) */
#define RBA_REG_DMA_2_ES_UCE_POS                                           RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_2_ES_UCE_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ES_VLD (RO) */
#define RBA_REG_DMA_2_ES_VLD_POS                                           RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_2_ES_VLD_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ32 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ32_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_ERQH_ERQ32_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ33 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ33_POS                                       RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_2_ERQH_ERQ33_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ34 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ34_POS                                       RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_2_ERQH_ERQ34_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ35 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ35_POS                                       RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_2_ERQH_ERQ35_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ36 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ36_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_2_ERQH_ERQ36_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ37 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ37_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_2_ERQH_ERQ37_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ38 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ38_POS                                       RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_2_ERQH_ERQ38_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ39 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ39_POS                                       RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_2_ERQH_ERQ39_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ40 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ40_POS                                       RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_2_ERQH_ERQ40_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ41 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ41_POS                                       RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_2_ERQH_ERQ41_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ42 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ42_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_2_ERQH_ERQ42_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ43 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ43_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_2_ERQH_ERQ43_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ44 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ44_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_2_ERQH_ERQ44_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ45 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ45_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_2_ERQH_ERQ45_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ46 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ46_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_2_ERQH_ERQ46_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ47 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ47_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_2_ERQH_ERQ47_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ48 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ48_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_2_ERQH_ERQ48_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ49 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ49_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_2_ERQH_ERQ49_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ50 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ50_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_2_ERQH_ERQ50_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ51 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ51_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_2_ERQH_ERQ51_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ52 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ52_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_2_ERQH_ERQ52_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ53 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ53_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_2_ERQH_ERQ53_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ54 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ54_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_2_ERQH_ERQ54_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ55 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ55_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_2_ERQH_ERQ55_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ56 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ56_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_2_ERQH_ERQ56_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ57 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ57_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_2_ERQH_ERQ57_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ58 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ58_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_2_ERQH_ERQ58_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ59 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ59_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_2_ERQH_ERQ59_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ60 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ60_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_2_ERQH_ERQ60_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ61 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ61_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_2_ERQH_ERQ61_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ62 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ62_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_2_ERQH_ERQ62_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQH_ERQ63 (RW) */
#define RBA_REG_DMA_2_ERQH_ERQ63_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_2_ERQH_ERQ63_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ0 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ0_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_ERQL_ERQ0_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ1 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ1_POS                                        RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_2_ERQL_ERQ1_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ2 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ2_POS                                        RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_2_ERQL_ERQ2_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ3 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ3_POS                                        RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_2_ERQL_ERQ3_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ4 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ4_POS                                        RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_2_ERQL_ERQ4_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ5 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ5_POS                                        RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_2_ERQL_ERQ5_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ6 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ6_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_2_ERQL_ERQ6_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ7 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ7_POS                                        RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_2_ERQL_ERQ7_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ8 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ8_POS                                        RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_2_ERQL_ERQ8_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ9 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ9_POS                                        RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_2_ERQL_ERQ9_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ10 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ10_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_2_ERQL_ERQ10_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ11 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ11_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_2_ERQL_ERQ11_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ12 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ12_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_2_ERQL_ERQ12_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ13 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ13_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_2_ERQL_ERQ13_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ14 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ14_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_2_ERQL_ERQ14_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ15 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ15_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_2_ERQL_ERQ15_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ16 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ16_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_2_ERQL_ERQ16_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ17 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ17_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_2_ERQL_ERQ17_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ18 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ18_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_2_ERQL_ERQ18_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ19 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ19_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_2_ERQL_ERQ19_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ20 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ20_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_2_ERQL_ERQ20_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ21 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ21_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_2_ERQL_ERQ21_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ22 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ22_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_2_ERQL_ERQ22_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ23 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ23_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_2_ERQL_ERQ23_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ24 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ24_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_2_ERQL_ERQ24_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ25 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ25_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_2_ERQL_ERQ25_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ26 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ26_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_2_ERQL_ERQ26_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ27 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ27_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_2_ERQL_ERQ27_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ28 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ28_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_2_ERQL_ERQ28_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ29 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ29_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_2_ERQL_ERQ29_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ30 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ30_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_2_ERQL_ERQ30_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERQL_ERQ31 (RW) */
#define RBA_REG_DMA_2_ERQL_ERQ31_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_2_ERQL_ERQ31_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI32 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI32_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_EEIH_EEI32_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI33 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI33_POS                                       RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_2_EEIH_EEI33_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI34 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI34_POS                                       RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_2_EEIH_EEI34_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI35 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI35_POS                                       RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_2_EEIH_EEI35_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI36 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI36_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_2_EEIH_EEI36_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI37 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI37_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_2_EEIH_EEI37_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI38 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI38_POS                                       RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_2_EEIH_EEI38_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI39 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI39_POS                                       RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_2_EEIH_EEI39_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI40 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI40_POS                                       RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_2_EEIH_EEI40_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI41 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI41_POS                                       RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_2_EEIH_EEI41_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI42 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI42_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_2_EEIH_EEI42_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI43 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI43_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_2_EEIH_EEI43_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI44 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI44_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_2_EEIH_EEI44_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI45 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI45_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_2_EEIH_EEI45_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI46 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI46_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_2_EEIH_EEI46_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI47 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI47_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_2_EEIH_EEI47_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI48 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI48_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_2_EEIH_EEI48_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI49 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI49_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_2_EEIH_EEI49_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI50 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI50_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_2_EEIH_EEI50_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI51 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI51_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_2_EEIH_EEI51_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI52 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI52_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_2_EEIH_EEI52_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI53 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI53_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_2_EEIH_EEI53_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI54 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI54_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_2_EEIH_EEI54_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI55 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI55_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_2_EEIH_EEI55_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI56 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI56_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_2_EEIH_EEI56_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI57 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI57_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_2_EEIH_EEI57_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI58 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI58_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_2_EEIH_EEI58_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI59 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI59_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_2_EEIH_EEI59_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI60 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI60_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_2_EEIH_EEI60_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI61 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI61_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_2_EEIH_EEI61_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI62 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI62_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_2_EEIH_EEI62_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIH_EEI63 (RW) */
#define RBA_REG_DMA_2_EEIH_EEI63_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_2_EEIH_EEI63_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI0 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI0_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_EEIL_EEI0_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI1 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI1_POS                                        RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_2_EEIL_EEI1_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI2 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI2_POS                                        RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_2_EEIL_EEI2_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI3 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI3_POS                                        RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_2_EEIL_EEI3_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI4 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI4_POS                                        RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_2_EEIL_EEI4_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI5 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI5_POS                                        RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_2_EEIL_EEI5_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI6 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI6_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_2_EEIL_EEI6_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI7 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI7_POS                                        RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_2_EEIL_EEI7_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI8 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI8_POS                                        RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_2_EEIL_EEI8_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI9 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI9_POS                                        RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_2_EEIL_EEI9_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI10 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI10_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_2_EEIL_EEI10_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI11 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI11_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_2_EEIL_EEI11_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI12 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI12_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_2_EEIL_EEI12_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI13 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI13_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_2_EEIL_EEI13_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI14 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI14_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_2_EEIL_EEI14_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI15 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI15_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_2_EEIL_EEI15_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI16 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI16_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_2_EEIL_EEI16_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI17 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI17_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_2_EEIL_EEI17_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI18 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI18_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_2_EEIL_EEI18_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI19 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI19_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_2_EEIL_EEI19_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI20 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI20_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_2_EEIL_EEI20_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI21 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI21_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_2_EEIL_EEI21_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI22 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI22_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_2_EEIL_EEI22_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI23 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI23_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_2_EEIL_EEI23_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI24 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI24_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_2_EEIL_EEI24_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI25 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI25_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_2_EEIL_EEI25_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI26 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI26_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_2_EEIL_EEI26_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI27 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI27_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_2_EEIL_EEI27_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI28 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI28_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_2_EEIL_EEI28_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI29 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI29_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_2_EEIL_EEI29_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI30 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI30_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_2_EEIL_EEI30_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_EEIL_EEI31 (RW) */
#define RBA_REG_DMA_2_EEIL_EEI31_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_2_EEIL_EEI31_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_SERQ_SERQ (WORZ) */
#define RBA_REG_DMA_2_SERQ_SERQ_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_SERQ_SERQ_LEN                                        RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_2_SERQ_SAER (WORZ) */
#define RBA_REG_DMA_2_SERQ_SAER_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_2_SERQ_SAER_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_SERQ_NOP (WORZ) */
#define RBA_REG_DMA_2_SERQ_NOP_POS                                         RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_2_SERQ_NOP_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_CERQ_CERQ (WORZ) */
#define RBA_REG_DMA_2_CERQ_CERQ_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_CERQ_CERQ_LEN                                        RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_2_CERQ_CAER (WORZ) */
#define RBA_REG_DMA_2_CERQ_CAER_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_2_CERQ_CAER_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_CERQ_NOP (WORZ) */
#define RBA_REG_DMA_2_CERQ_NOP_POS                                         RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_2_CERQ_NOP_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_SEEI_SEEI (WORZ) */
#define RBA_REG_DMA_2_SEEI_SEEI_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_SEEI_SEEI_LEN                                        RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_2_SEEI_SAEE (WORZ) */
#define RBA_REG_DMA_2_SEEI_SAEE_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_2_SEEI_SAEE_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_SEEI_NOP (WORZ) */
#define RBA_REG_DMA_2_SEEI_NOP_POS                                         RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_2_SEEI_NOP_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_CEEI_CEEI (WORZ) */
#define RBA_REG_DMA_2_CEEI_CEEI_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_CEEI_CEEI_LEN                                        RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_2_CEEI_CAEE (WORZ) */
#define RBA_REG_DMA_2_CEEI_CAEE_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_2_CEEI_CAEE_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_CEEI_NOP (WORZ) */
#define RBA_REG_DMA_2_CEEI_NOP_POS                                         RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_2_CEEI_NOP_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_CINT_CINT (WORZ) */
#define RBA_REG_DMA_2_CINT_CINT_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_CINT_CINT_LEN                                        RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_2_CINT_CAIR (WORZ) */
#define RBA_REG_DMA_2_CINT_CAIR_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_2_CINT_CAIR_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_CINT_NOP (WORZ) */
#define RBA_REG_DMA_2_CINT_NOP_POS                                         RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_2_CINT_NOP_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_CERR_CERR (WORZ) */
#define RBA_REG_DMA_2_CERR_CERR_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_CERR_CERR_LEN                                        RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_2_CERR_CAEI (WORZ) */
#define RBA_REG_DMA_2_CERR_CAEI_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_2_CERR_CAEI_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_CERR_NOP (WORZ) */
#define RBA_REG_DMA_2_CERR_NOP_POS                                         RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_2_CERR_NOP_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_SSRT_SSRT (WORZ) */
#define RBA_REG_DMA_2_SSRT_SSRT_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_SSRT_SSRT_LEN                                        RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_2_SSRT_SAST (WORZ) */
#define RBA_REG_DMA_2_SSRT_SAST_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_2_SSRT_SAST_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_SSRT_NOP (WORZ) */
#define RBA_REG_DMA_2_SSRT_NOP_POS                                         RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_2_SSRT_NOP_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_CDNE_CDNE (WORZ) */
#define RBA_REG_DMA_2_CDNE_CDNE_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_CDNE_CDNE_LEN                                        RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_2_CDNE_CADN (WORZ) */
#define RBA_REG_DMA_2_CDNE_CADN_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_2_CDNE_CADN_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_CDNE_NOP (WORZ) */
#define RBA_REG_DMA_2_CDNE_NOP_POS                                         RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_2_CDNE_NOP_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT32 (W1C) */
#define RBA_REG_DMA_2_INTH_INT32_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_INTH_INT32_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT33 (W1C) */
#define RBA_REG_DMA_2_INTH_INT33_POS                                       RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_2_INTH_INT33_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT34 (W1C) */
#define RBA_REG_DMA_2_INTH_INT34_POS                                       RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_2_INTH_INT34_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT35 (W1C) */
#define RBA_REG_DMA_2_INTH_INT35_POS                                       RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_2_INTH_INT35_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT36 (W1C) */
#define RBA_REG_DMA_2_INTH_INT36_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_2_INTH_INT36_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT37 (W1C) */
#define RBA_REG_DMA_2_INTH_INT37_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_2_INTH_INT37_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT38 (W1C) */
#define RBA_REG_DMA_2_INTH_INT38_POS                                       RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_2_INTH_INT38_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT39 (W1C) */
#define RBA_REG_DMA_2_INTH_INT39_POS                                       RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_2_INTH_INT39_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT40 (W1C) */
#define RBA_REG_DMA_2_INTH_INT40_POS                                       RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_2_INTH_INT40_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT41 (W1C) */
#define RBA_REG_DMA_2_INTH_INT41_POS                                       RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_2_INTH_INT41_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT42 (W1C) */
#define RBA_REG_DMA_2_INTH_INT42_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_2_INTH_INT42_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT43 (W1C) */
#define RBA_REG_DMA_2_INTH_INT43_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_2_INTH_INT43_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT44 (W1C) */
#define RBA_REG_DMA_2_INTH_INT44_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_2_INTH_INT44_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT45 (W1C) */
#define RBA_REG_DMA_2_INTH_INT45_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_2_INTH_INT45_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT46 (W1C) */
#define RBA_REG_DMA_2_INTH_INT46_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_2_INTH_INT46_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT47 (W1C) */
#define RBA_REG_DMA_2_INTH_INT47_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_2_INTH_INT47_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT48 (W1C) */
#define RBA_REG_DMA_2_INTH_INT48_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_2_INTH_INT48_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT49 (W1C) */
#define RBA_REG_DMA_2_INTH_INT49_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_2_INTH_INT49_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT50 (W1C) */
#define RBA_REG_DMA_2_INTH_INT50_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_2_INTH_INT50_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT51 (W1C) */
#define RBA_REG_DMA_2_INTH_INT51_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_2_INTH_INT51_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT52 (W1C) */
#define RBA_REG_DMA_2_INTH_INT52_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_2_INTH_INT52_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT53 (W1C) */
#define RBA_REG_DMA_2_INTH_INT53_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_2_INTH_INT53_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT54 (W1C) */
#define RBA_REG_DMA_2_INTH_INT54_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_2_INTH_INT54_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT55 (W1C) */
#define RBA_REG_DMA_2_INTH_INT55_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_2_INTH_INT55_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT56 (W1C) */
#define RBA_REG_DMA_2_INTH_INT56_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_2_INTH_INT56_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT57 (W1C) */
#define RBA_REG_DMA_2_INTH_INT57_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_2_INTH_INT57_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT58 (W1C) */
#define RBA_REG_DMA_2_INTH_INT58_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_2_INTH_INT58_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT59 (W1C) */
#define RBA_REG_DMA_2_INTH_INT59_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_2_INTH_INT59_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT60 (W1C) */
#define RBA_REG_DMA_2_INTH_INT60_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_2_INTH_INT60_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT61 (W1C) */
#define RBA_REG_DMA_2_INTH_INT61_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_2_INTH_INT61_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT62 (W1C) */
#define RBA_REG_DMA_2_INTH_INT62_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_2_INTH_INT62_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTH_INT63 (W1C) */
#define RBA_REG_DMA_2_INTH_INT63_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_2_INTH_INT63_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT0 (W1C) */
#define RBA_REG_DMA_2_INTL_INT0_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_INTL_INT0_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT1 (W1C) */
#define RBA_REG_DMA_2_INTL_INT1_POS                                        RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_2_INTL_INT1_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT2 (W1C) */
#define RBA_REG_DMA_2_INTL_INT2_POS                                        RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_2_INTL_INT2_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT3 (W1C) */
#define RBA_REG_DMA_2_INTL_INT3_POS                                        RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_2_INTL_INT3_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT4 (W1C) */
#define RBA_REG_DMA_2_INTL_INT4_POS                                        RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_2_INTL_INT4_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT5 (W1C) */
#define RBA_REG_DMA_2_INTL_INT5_POS                                        RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_2_INTL_INT5_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT6 (W1C) */
#define RBA_REG_DMA_2_INTL_INT6_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_2_INTL_INT6_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT7 (W1C) */
#define RBA_REG_DMA_2_INTL_INT7_POS                                        RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_2_INTL_INT7_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT8 (W1C) */
#define RBA_REG_DMA_2_INTL_INT8_POS                                        RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_2_INTL_INT8_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT9 (W1C) */
#define RBA_REG_DMA_2_INTL_INT9_POS                                        RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_2_INTL_INT9_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT10 (W1C) */
#define RBA_REG_DMA_2_INTL_INT10_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_2_INTL_INT10_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT11 (W1C) */
#define RBA_REG_DMA_2_INTL_INT11_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_2_INTL_INT11_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT12 (W1C) */
#define RBA_REG_DMA_2_INTL_INT12_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_2_INTL_INT12_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT13 (W1C) */
#define RBA_REG_DMA_2_INTL_INT13_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_2_INTL_INT13_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT14 (W1C) */
#define RBA_REG_DMA_2_INTL_INT14_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_2_INTL_INT14_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT15 (W1C) */
#define RBA_REG_DMA_2_INTL_INT15_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_2_INTL_INT15_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT16 (W1C) */
#define RBA_REG_DMA_2_INTL_INT16_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_2_INTL_INT16_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT17 (W1C) */
#define RBA_REG_DMA_2_INTL_INT17_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_2_INTL_INT17_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT18 (W1C) */
#define RBA_REG_DMA_2_INTL_INT18_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_2_INTL_INT18_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT19 (W1C) */
#define RBA_REG_DMA_2_INTL_INT19_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_2_INTL_INT19_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT20 (W1C) */
#define RBA_REG_DMA_2_INTL_INT20_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_2_INTL_INT20_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT21 (W1C) */
#define RBA_REG_DMA_2_INTL_INT21_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_2_INTL_INT21_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT22 (W1C) */
#define RBA_REG_DMA_2_INTL_INT22_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_2_INTL_INT22_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT23 (W1C) */
#define RBA_REG_DMA_2_INTL_INT23_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_2_INTL_INT23_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT24 (W1C) */
#define RBA_REG_DMA_2_INTL_INT24_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_2_INTL_INT24_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT25 (W1C) */
#define RBA_REG_DMA_2_INTL_INT25_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_2_INTL_INT25_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT26 (W1C) */
#define RBA_REG_DMA_2_INTL_INT26_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_2_INTL_INT26_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT27 (W1C) */
#define RBA_REG_DMA_2_INTL_INT27_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_2_INTL_INT27_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT28 (W1C) */
#define RBA_REG_DMA_2_INTL_INT28_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_2_INTL_INT28_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT29 (W1C) */
#define RBA_REG_DMA_2_INTL_INT29_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_2_INTL_INT29_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT30 (W1C) */
#define RBA_REG_DMA_2_INTL_INT30_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_2_INTL_INT30_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_INTL_INT31 (W1C) */
#define RBA_REG_DMA_2_INTL_INT31_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_2_INTL_INT31_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR32 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR32_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_ERRH_ERR32_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR33 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR33_POS                                       RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_2_ERRH_ERR33_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR34 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR34_POS                                       RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_2_ERRH_ERR34_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR35 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR35_POS                                       RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_2_ERRH_ERR35_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR36 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR36_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_2_ERRH_ERR36_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR37 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR37_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_2_ERRH_ERR37_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR38 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR38_POS                                       RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_2_ERRH_ERR38_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR39 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR39_POS                                       RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_2_ERRH_ERR39_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR40 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR40_POS                                       RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_2_ERRH_ERR40_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR41 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR41_POS                                       RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_2_ERRH_ERR41_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR42 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR42_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_2_ERRH_ERR42_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR43 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR43_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_2_ERRH_ERR43_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR44 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR44_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_2_ERRH_ERR44_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR45 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR45_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_2_ERRH_ERR45_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR46 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR46_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_2_ERRH_ERR46_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR47 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR47_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_2_ERRH_ERR47_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR48 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR48_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_2_ERRH_ERR48_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR49 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR49_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_2_ERRH_ERR49_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR50 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR50_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_2_ERRH_ERR50_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR51 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR51_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_2_ERRH_ERR51_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR52 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR52_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_2_ERRH_ERR52_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR53 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR53_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_2_ERRH_ERR53_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR54 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR54_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_2_ERRH_ERR54_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR55 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR55_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_2_ERRH_ERR55_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR56 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR56_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_2_ERRH_ERR56_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR57 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR57_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_2_ERRH_ERR57_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR58 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR58_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_2_ERRH_ERR58_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR59 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR59_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_2_ERRH_ERR59_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR60 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR60_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_2_ERRH_ERR60_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR61 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR61_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_2_ERRH_ERR61_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR62 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR62_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_2_ERRH_ERR62_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRH_ERR63 (W1C) */
#define RBA_REG_DMA_2_ERRH_ERR63_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_2_ERRH_ERR63_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR0 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR0_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_ERRL_ERR0_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR1 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR1_POS                                        RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_2_ERRL_ERR1_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR2 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR2_POS                                        RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_2_ERRL_ERR2_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR3 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR3_POS                                        RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_2_ERRL_ERR3_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR4 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR4_POS                                        RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_2_ERRL_ERR4_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR5 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR5_POS                                        RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_2_ERRL_ERR5_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR6 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR6_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_2_ERRL_ERR6_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR7 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR7_POS                                        RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_2_ERRL_ERR7_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR8 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR8_POS                                        RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_2_ERRL_ERR8_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR9 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR9_POS                                        RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_2_ERRL_ERR9_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR10 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR10_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_2_ERRL_ERR10_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR11 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR11_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_2_ERRL_ERR11_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR12 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR12_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_2_ERRL_ERR12_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR13 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR13_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_2_ERRL_ERR13_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR14 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR14_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_2_ERRL_ERR14_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR15 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR15_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_2_ERRL_ERR15_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR16 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR16_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_2_ERRL_ERR16_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR17 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR17_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_2_ERRL_ERR17_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR18 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR18_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_2_ERRL_ERR18_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR19 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR19_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_2_ERRL_ERR19_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR20 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR20_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_2_ERRL_ERR20_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR21 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR21_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_2_ERRL_ERR21_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR22 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR22_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_2_ERRL_ERR22_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR23 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR23_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_2_ERRL_ERR23_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR24 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR24_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_2_ERRL_ERR24_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR25 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR25_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_2_ERRL_ERR25_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR26 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR26_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_2_ERRL_ERR26_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR27 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR27_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_2_ERRL_ERR27_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR28 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR28_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_2_ERRL_ERR28_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR29 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR29_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_2_ERRL_ERR29_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR30 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR30_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_2_ERRL_ERR30_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_ERRL_ERR31 (W1C) */
#define RBA_REG_DMA_2_ERRL_ERR31_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_2_ERRL_ERR31_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS32 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS32_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_HRSH_HRS32_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS33 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS33_POS                                       RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_2_HRSH_HRS33_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS34 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS34_POS                                       RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_2_HRSH_HRS34_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS35 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS35_POS                                       RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_2_HRSH_HRS35_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS36 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS36_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_2_HRSH_HRS36_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS37 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS37_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_2_HRSH_HRS37_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS38 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS38_POS                                       RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_2_HRSH_HRS38_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS39 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS39_POS                                       RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_2_HRSH_HRS39_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS40 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS40_POS                                       RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_2_HRSH_HRS40_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS41 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS41_POS                                       RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_2_HRSH_HRS41_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS42 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS42_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_2_HRSH_HRS42_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS43 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS43_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_2_HRSH_HRS43_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS44 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS44_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_2_HRSH_HRS44_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS45 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS45_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_2_HRSH_HRS45_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS46 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS46_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_2_HRSH_HRS46_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS47 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS47_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_2_HRSH_HRS47_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS48 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS48_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_2_HRSH_HRS48_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS49 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS49_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_2_HRSH_HRS49_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS50 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS50_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_2_HRSH_HRS50_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS51 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS51_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_2_HRSH_HRS51_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS52 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS52_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_2_HRSH_HRS52_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS53 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS53_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_2_HRSH_HRS53_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS54 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS54_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_2_HRSH_HRS54_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS55 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS55_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_2_HRSH_HRS55_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS56 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS56_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_2_HRSH_HRS56_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS57 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS57_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_2_HRSH_HRS57_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS58 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS58_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_2_HRSH_HRS58_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS59 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS59_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_2_HRSH_HRS59_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS60 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS60_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_2_HRSH_HRS60_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS61 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS61_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_2_HRSH_HRS61_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS62 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS62_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_2_HRSH_HRS62_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSH_HRS63 (RW) */
#define RBA_REG_DMA_2_HRSH_HRS63_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_2_HRSH_HRS63_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS0 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS0_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_HRSL_HRS0_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS1 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS1_POS                                        RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_2_HRSL_HRS1_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS2 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS2_POS                                        RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_2_HRSL_HRS2_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS3 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS3_POS                                        RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_2_HRSL_HRS3_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS4 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS4_POS                                        RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_2_HRSL_HRS4_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS5 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS5_POS                                        RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_2_HRSL_HRS5_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS6 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS6_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_2_HRSL_HRS6_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS7 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS7_POS                                        RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_2_HRSL_HRS7_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS8 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS8_POS                                        RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_2_HRSL_HRS8_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS9 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS9_POS                                        RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_2_HRSL_HRS9_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS10 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS10_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_2_HRSL_HRS10_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS11 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS11_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_2_HRSL_HRS11_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS12 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS12_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_2_HRSL_HRS12_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS13 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS13_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_2_HRSL_HRS13_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS14 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS14_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_2_HRSL_HRS14_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS15 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS15_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_2_HRSL_HRS15_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS16 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS16_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_2_HRSL_HRS16_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS17 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS17_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_2_HRSL_HRS17_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS18 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS18_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_2_HRSL_HRS18_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS19 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS19_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_2_HRSL_HRS19_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS20 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS20_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_2_HRSL_HRS20_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS21 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS21_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_2_HRSL_HRS21_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS22 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS22_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_2_HRSL_HRS22_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS23 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS23_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_2_HRSL_HRS23_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS24 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS24_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_2_HRSL_HRS24_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS25 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS25_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_2_HRSL_HRS25_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS26 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS26_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_2_HRSL_HRS26_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS27 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS27_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_2_HRSL_HRS27_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS28 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS28_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_2_HRSL_HRS28_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS29 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS29_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_2_HRSL_HRS29_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS30 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS30_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_2_HRSL_HRS30_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_HRSL_HRS31 (RW) */
#define RBA_REG_DMA_2_HRSL_HRS31_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_2_HRSL_HRS31_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_GPORH_GPOR (RW) */
#define RBA_REG_DMA_2_GPORH_GPOR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_GPORH_GPOR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_2_GPORL_GPOR (RW) */
#define RBA_REG_DMA_2_GPORL_GPOR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_GPORL_GPOR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_2_DCHPRIx_CHPRI (RW) */
#define RBA_REG_DMA_2_DCHPRIx_CHPRI_POS                                    RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_DCHPRIx_CHPRI_LEN                                    RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_2_DCHPRIx_GRPPRI (RO) */
#define RBA_REG_DMA_2_DCHPRIx_GRPPRI_POS                                   RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_2_DCHPRIx_GRPPRI_LEN                                   RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_2_DCHPRIx_DPA (RW) */
#define RBA_REG_DMA_2_DCHPRIx_DPA_POS                                      RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_2_DCHPRIx_DPA_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_DCHPRIx_ECP (RW) */
#define RBA_REG_DMA_2_DCHPRIx_ECP_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_2_DCHPRIx_ECP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_DCHMIDx_MID (RO) */
#define RBA_REG_DMA_2_DCHMIDx_MID_POS                                      RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_DCHMIDx_MID_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_2_DCHMIDx_PAL (RO) */
#define RBA_REG_DMA_2_DCHMIDx_PAL_POS                                      RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_2_DCHMIDx_PAL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_DCHMIDx_EMI (RW) */
#define RBA_REG_DMA_2_DCHMIDx_EMI_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_2_DCHMIDx_EMI_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_TCDx_SADDR_SADDR (RW) */
#define RBA_REG_DMA_2_TCDx_SADDR_SADDR_POS                                 RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_TCDx_SADDR_SADDR_LEN                                 RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_2_TCDx_ATTR_DSIZE (RW) */
#define RBA_REG_DMA_2_TCDx_ATTR_DSIZE_POS                                  RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_TCDx_ATTR_DSIZE_LEN                                  RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_2_TCDx_ATTR_DMOD (RW) */
#define RBA_REG_DMA_2_TCDx_ATTR_DMOD_POS                                   RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_2_TCDx_ATTR_DMOD_LEN                                   RBA_REG_DMA_UL(5)

/* RBA_REG_DMA_2_TCDx_ATTR_SSIZE (RW) */
#define RBA_REG_DMA_2_TCDx_ATTR_SSIZE_POS                                  RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_2_TCDx_ATTR_SSIZE_LEN                                  RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_2_TCDx_ATTR_SMOD (RW) */
#define RBA_REG_DMA_2_TCDx_ATTR_SMOD_POS                                   RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_2_TCDx_ATTR_SMOD_LEN                                   RBA_REG_DMA_UL(5)

/* RBA_REG_DMA_2_TCDx_SOFF_SOFF (RW) */
#define RBA_REG_DMA_2_TCDx_SOFF_SOFF_POS                                   RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_TCDx_SOFF_SOFF_LEN                                   RBA_REG_DMA_UL(16)

/* RBA_REG_DMA_2_TCDx_NBYTES_MLNO_NBYTES (RW) */
#define RBA_REG_DMA_2_TCDx_NBYTES_MLNO_NBYTES_POS                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_TCDx_NBYTES_MLNO_NBYTES_LEN                          RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_2_TCDx_NBYTES_MLOFFYES_NBYTES (RW) */
#define RBA_REG_DMA_2_TCDx_NBYTES_MLOFFYES_NBYTES_POS                      RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_TCDx_NBYTES_MLOFFYES_NBYTES_LEN                      RBA_REG_DMA_UL(10)

/* RBA_REG_DMA_2_TCDx_NBYTES_MLOFFYES_MLOFF (RW) */
#define RBA_REG_DMA_2_TCDx_NBYTES_MLOFFYES_MLOFF_POS                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_2_TCDx_NBYTES_MLOFFYES_MLOFF_LEN                       RBA_REG_DMA_UL(20)

/* RBA_REG_DMA_2_TCDx_NBYTES_MLOFFYES_DMLOE (RW) */
#define RBA_REG_DMA_2_TCDx_NBYTES_MLOFFYES_DMLOE_POS                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_2_TCDx_NBYTES_MLOFFYES_DMLOE_LEN                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_TCDx_NBYTES_MLOFFYES_DMLOE (RW) */
#define RBA_REG_DMA_2_TCDx_NBYTES_MLOFFYES_SMLOE_POS                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_2_TCDx_NBYTES_MLOFFYES_SMLOE_LEN                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_TCDx_NBYTES_MLOFFNO_NBYTES (RW) */
#define RBA_REG_DMA_2_TCDx_NBYTES_MLOFFNO_NBYTES_POS                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_TCDx_NBYTES_MLOFFNO_NBYTES_LEN                       RBA_REG_DMA_UL(30)

/* RBA_REG_DMA_2_TCDx_NBYTES_MLOFFNO_DMLOE (RW) */
#define RBA_REG_DMA_2_TCDx_NBYTES_MLOFFNO_DMLOE_POS                        RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_2_TCDx_NBYTES_MLOFFNO_DMLOE_LEN                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_TCDx_NBYTES_MLOFFNO_SMLOE (RW) */
#define RBA_REG_DMA_2_TCDx_NBYTES_MLOFFNO_SMLOE_POS                        RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_2_TCDx_NBYTES_MLOFFNO_SMLOE_LEN                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_TCDx_SLAST_SLAST (RW) */
#define RBA_REG_DMA_2_TCDx_SLAST_SLAST_POS                                 RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_TCDx_SLAST_SLAST_LEN                                 RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_2_TCDx_DADDR_DADDR (RW) */
#define RBA_REG_DMA_2_TCDx_DADDR_DADDR_POS                                 RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_TCDx_DADDR_DADDR_LEN                                 RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_2_TCDx_CITER_ELINKYES_CITER (RW) */
#define RBA_REG_DMA_2_TCDx_CITER_ELINKYES_CITER_POS                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_TCDx_CITER_ELINKYES_CITER_LEN                        RBA_REG_DMA_UL(9)

/* RBA_REG_DMA_2_TCDx_CITER_ELINKYES_LINKCH (RW) */
#define RBA_REG_DMA_2_TCDx_CITER_ELINKYES_LINKCH_POS                       RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_2_TCDx_CITER_ELINKYES_LINKCH_LEN                       RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_2_TCDx_CITER_ELINKYES_ELINK (RW) */
#define RBA_REG_DMA_2_TCDx_CITER_ELINKYES_ELINK_POS                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_2_TCDx_CITER_ELINKYES_ELINK_LEN                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_TCDx_CITER_ELINKNO_CITER (RW) */
#define RBA_REG_DMA_2_TCDx_CITER_ELINKNO_CITER_POS                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_TCDx_CITER_ELINKNO_CITER_LEN                         RBA_REG_DMA_UL(15)

/* RBA_REG_DMA_2_TCDx_CITER_ELINKNO_ELINK (RW) */
#define RBA_REG_DMA_2_TCDx_CITER_ELINKNO_ELINK_POS                         RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_2_TCDx_CITER_ELINKNO_ELINK_LEN                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_TCDx_DOFF_DOFF (RW) */
#define RBA_REG_DMA_2_TCDx_DOFF_DOFF_POS                                   RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_TCDx_DOFF_DOFF_LEN                                   RBA_REG_DMA_UL(16)

/* RBA_REG_DMA_2_TCDx_DLASTSGA_DLASTSGA (RW) */
#define RBA_REG_DMA_2_TCDx_DLASTSGA_DLASTSGA_POS                           RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_TCDx_DLASTSGA_DLASTSGA_LEN                           RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_2_TCDx_BITER_ELINKYES_BITER (RW) */
#define RBA_REG_DMA_2_TCDx_BITER_ELINKYES_BITER_POS                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_TCDx_BITER_ELINKYES_BITER_LEN                        RBA_REG_DMA_UL(9)

/* RBA_REG_DMA_2_TCDx_BITER_ELINKYES_LINKCH (RW) */
#define RBA_REG_DMA_2_TCDx_BITER_ELINKYES_LINKCH_POS                       RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_2_TCDx_BITER_ELINKYES_LINKCH_LEN                       RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_2_TCDx_BITER_ELINKYES_ELINK (RW) */
#define RBA_REG_DMA_2_TCDx_BITER_ELINKYES_ELINK_POS                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_2_TCDx_BITER_ELINKYES_ELINK_LEN                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_TCD3_BITER_ELINKNO_BITER (RW) */
#define RBA_REG_DMA_2_TCDx_BITER_ELINKNO_BITER_POS                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_TCDx_BITER_ELINKNO_BITER_LEN                         RBA_REG_DMA_UL(15)

/* RBA_REG_DMA_2_TCD3_BITER_ELINKNO_ELINK (RW) */
#define RBA_REG_DMA_2_TCDx_BITER_ELINKNO_ELINK_POS                         RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_2_TCDx_BITER_ELINKNO_ELINK_LEN                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_TCDx_CSR_START (RW) */
#define RBA_REG_DMA_2_TCDx_CSR_START_POS                                   RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_2_TCDx_CSR_START_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_TCDx_CSR_INTMAJOR (RW) */
#define RBA_REG_DMA_2_TCDx_CSR_INTMAJOR_POS                                RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_2_TCDx_CSR_INTMAJOR_LEN                                RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_TCDx_CSR_INTHALF (RW) */
#define RBA_REG_DMA_2_TCDx_CSR_INTHALF_POS                                 RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_2_TCDx_CSR_INTHALF_LEN                                 RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_TCDx_CSR_DREQ (RW) */
#define RBA_REG_DMA_2_TCDx_CSR_DREQ_POS                                    RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_2_TCDx_CSR_DREQ_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_TCDx_CSR_ESG (RW) */
#define RBA_REG_DMA_2_TCDx_CSR_ESG_POS                                     RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_2_TCDx_CSR_ESG_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_TCDx_CSR_MAJORELINK (RW) */
#define RBA_REG_DMA_2_TCDx_CSR_MAJORELINK_POS                              RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_2_TCDx_CSR_MAJORELINK_LEN                              RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_TCDx_CSR_ACTIVE (RW) */
#define RBA_REG_DMA_2_TCDx_CSR_ACTIVE_POS                                  RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_2_TCDx_CSR_ACTIVE_LEN                                  RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_TCDx_CSR_DONE (RW) */
#define RBA_REG_DMA_2_TCDx_CSR_DONE_POS                                    RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_2_TCDx_CSR_DONE_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_2_TCDx_CSR_MAJORLINKCH (RW) */
#define RBA_REG_DMA_2_TCDx_CSR_MAJORLINKCH_POS                             RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_2_TCDx_CSR_MAJORLINKCH_LEN                             RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_2_TCDx_CSR_BWC (RW) */
#define RBA_REG_DMA_2_TCDx_CSR_BWC_POS                                     RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_2_TCDx_CSR_BWC_LEN                                     RBA_REG_DMA_UL(2)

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
