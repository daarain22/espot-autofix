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

#ifndef RBA_LINFLEXD_ST_DEV3PLUS_C1_H
#define RBA_LINFLEXD_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_LINFLEXD_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module LINFLEXD on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 LINCR1;                                          //[0xF7EA8000] : LIN Control Register 1
    volatile uint32 LINIER;                                          //[0xF7EA8004] : LIN Interrupt enable register
    volatile uint32 LINSR;                                           //[0xF7EA8008] : LIN Status Register
    volatile uint32 LINESR;                                          //[0xF7EA800C] : LIN Error Status Register
    volatile uint32 UARTCR;                                          //[0xF7EA8010] : UART Mode Control Register
    volatile uint32 UARTSR;                                          //[0xF7EA8014] : UART Mode Status Register
    volatile uint32 LINTCSR;                                         //[0xF7EA8018] : LIN Time-Out Control Status Register
    volatile uint32 LINOCR;                                          //[0xF7EA801C] : LIN Output Compare Register
    volatile uint32 LINTOCR;                                         //[0xF7EA8020] : LIN Time-Out Control Register
    volatile uint32 LINFBRR;                                         //[0xF7EA8024] : LIN Fractional Baud Rate Register
    volatile uint32 LINIBRR;                                         //[0xF7EA8028] : LIN Integer Baud Rate Register
    volatile uint32 LINCFR;                                          //[0xF7EA802C] : LIN Checksum Field Register
    volatile uint32 LINCR2;                                          //[0xF7EA8030] : LIN Control Register 2
    volatile uint32 BIDR;                                            //[0xF7EA8034] : Buffer Identifier Register
    volatile uint32 BDRL;                                            //[0xF7EA8038] : Buffer Data Register Least Significant
    volatile uint32 BDRM;                                            //[0xF7EA803C] : Buffer Data Register Most Significant
    volatile uint32 IFER;                                            //[0xF7EA8040] : Identifier Filter Enable Register
    volatile uint32 IFMI;                                            //[0xF7EA8044] : Identifier Filter Match Index
    volatile uint32 IFMR;                                            //[0xF7EA8048] : Identifier Filter Mode Register
    volatile uint32 RESERVED0[16];                                   //[0xF7EA804C...0xF7EA8088] : reserved space
    volatile uint32 GCR;                                             //[0xF7EA808C] : Global Control Register
    volatile uint32 UARTPTO;                                         //[0xF7EA8090] : UART Preset Timeout Register
    volatile uint32 UARTCTO;                                         //[0xF7EA8094] : UART Current Timeout Register
    volatile uint32 DMATXE;                                          //[0xF7EA8098] : DMA Tx Enable Register
    volatile uint32 DMARXE;                                          //[0xF7EA809C] : DMA Rx Enable Register
    volatile uint32 PTD;                                             //[0xF7EA80A0] : PSI5-S Tx Delay register
} rba_Reg_LINFLEXD_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */

extern rba_Reg_LINFLEXD_tst LINFLEXD_5  RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_LINFLEXD_tst LINFLEXD_6  RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_LINFLEXD_tst LINFLEXD_7  RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_LINFLEXD_tst LINFLEXD_15 RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_LINFLEXD_tst LINFLEXD_14 RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_LINFLEXD_tst LINFLEXD_13 RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_LINFLEXD_tst LINFLEXD_8  RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_LINFLEXD_tst LINFLEXD_11 RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_LINFLEXD_tst LINFLEXD_1  RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_LINFLEXD_tst LINFLEXD_12 RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_LINFLEXD_tst LINFLEXD_3  RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_LINFLEXD_tst LINFLEXD_10 RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_LINFLEXD_tst LINFLEXD_2  RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_LINFLEXD_tst LINFLEXD_4  RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_LINFLEXD_tst LINFLEXD_9  RBA_REG_ATTR_MEM_BSS_SECTION;

/*
 ***************************************************************************************************
 * USER DEFINED DECLARATIONS START HERE! (do not remove this comment)
 ***************************************************************************************************
*/

/* for compatibility purposes with COM stack keep the old but incorrect macro */

#define RBA_REG_LINFLEXD_UARTSR_DTF_RFE_POS     RBA_REG_LINFLEXD_UARTSR_DTF_TFF_POS
#define RBA_REG_LINFLEXD_UARTSR_DTF_RFE_LEN     RBA_REG_LINFLEXD_UARTSR_DTF_TFF_LEN
#define RBA_REG_LINFLEXD_UARTSR_DRF_TFF_POS     RBA_REG_LINFLEXD_UARTSR_DRF_RFE_POS
#define RBA_REG_LINFLEXD_UARTSR_DRF_TFF_LEN     RBA_REG_LINFLEXD_UARTSR_DRF_RFE_LEN
#define RBA_REG_LINFLEXD_DMARXE_DTE_POS         RBA_REG_LINFLEXD_DMARXE_DRE_POS
#define RBA_REG_LINFLEXD_DMARXE_DTE_LEN         RBA_REG_LINFLEXD_DMARXE_DRE_LEN
#define RBA_REG_LINFLEXD_UARTCR_DTU_POS         RBA_REG_LINFLEXD_UARTCR_DTU_PCETX_POS
#define RBA_REG_LINFLEXD_UARTCR_DTU_LEN         RBA_REG_LINFLEXD_UARTCR_DTU_PCETX_LEN

#define RBA_REG_LINFLEXD_1_UARTSR_DTF_RFE_POS     RBA_REG_LINFLEXD_1_UARTSR_DTF_TFF_POS
#define RBA_REG_LINFLEXD_1_UARTSR_DTF_RFE_LEN     RBA_REG_LINFLEXD_1_UARTSR_DTF_TFF_LEN
#define RBA_REG_LINFLEXD_1_UARTSR_DRF_TFF_POS     RBA_REG_LINFLEXD_1_UARTSR_DRF_RFE_POS
#define RBA_REG_LINFLEXD_1_UARTSR_DRF_TFF_LEN     RBA_REG_LINFLEXD_1_UARTSR_DRF_RFE_LEN
#define RBA_REG_LINFLEXD_1_DMARXE_DTE_POS         RBA_REG_LINFLEXD_1_DMARXE_DRE_POS
#define RBA_REG_LINFLEXD_1_DMARXE_DTE_LEN         RBA_REG_LINFLEXD_1_DMARXE_DRE_LEN
#define RBA_REG_LINFLEXD_1_UARTCR_DTU_POS         RBA_REG_LINFLEXD_1_UARTCR_DTU_PCETX_POS
#define RBA_REG_LINFLEXD_1_UARTCR_DTU_LEN         RBA_REG_LINFLEXD_1_UARTCR_DTU_PCETX_LEN

#define RBA_REG_LINFLEXD_2_UARTSR_DTF_RFE_POS     RBA_REG_LINFLEXD_2_UARTSR_DTF_TFF_POS
#define RBA_REG_LINFLEXD_2_UARTSR_DTF_RFE_LEN     RBA_REG_LINFLEXD_2_UARTSR_DTF_TFF_LEN
#define RBA_REG_LINFLEXD_2_UARTSR_DRF_TFF_POS     RBA_REG_LINFLEXD_2_UARTSR_DRF_RFE_POS
#define RBA_REG_LINFLEXD_2_UARTSR_DRF_TFF_LEN     RBA_REG_LINFLEXD_2_UARTSR_DRF_RFE_LEN
#define RBA_REG_LINFLEXD_2_DMARXE_DTE_POS         RBA_REG_LINFLEXD_2_DMARXE_DRE_POS
#define RBA_REG_LINFLEXD_2_DMARXE_DTE_LEN         RBA_REG_LINFLEXD_2_DMARXE_DRE_LEN
#define RBA_REG_LINFLEXD_2_UARTCR_DTU_POS         RBA_REG_LINFLEXD_2_UARTCR_DTU_PCETX_POS
#define RBA_REG_LINFLEXD_2_UARTCR_DTU_LEN         RBA_REG_LINFLEXD_2_UARTCR_DTU_PCETX_LEN

#define RBA_REG_LINFLEXD_14_UARTSR_DTF_RFE_POS     RBA_REG_LINFLEXD_14_UARTSR_DTF_TFF_POS
#define RBA_REG_LINFLEXD_14_UARTSR_DTF_RFE_LEN     RBA_REG_LINFLEXD_14_UARTSR_DTF_TFF_LEN
#define RBA_REG_LINFLEXD_14_UARTSR_DRF_TFF_POS     RBA_REG_LINFLEXD_14_UARTSR_DRF_RFE_POS
#define RBA_REG_LINFLEXD_14_UARTSR_DRF_TFF_LEN     RBA_REG_LINFLEXD_14_UARTSR_DRF_RFE_LEN
#define RBA_REG_LINFLEXD_14_DMARXE_DTE_POS         RBA_REG_LINFLEXD_14_DMARXE_DRE_POS
#define RBA_REG_LINFLEXD_14_DMARXE_DTE_LEN         RBA_REG_LINFLEXD_14_DMARXE_DRE_LEN
#define RBA_REG_LINFLEXD_14_UARTCR_DTU_POS         RBA_REG_LINFLEXD_14_UARTCR_DTU_PCETX_POS
#define RBA_REG_LINFLEXD_14_UARTCR_DTU_LEN         RBA_REG_LINFLEXD_14_UARTCR_DTU_PCETX_LEN

#define RBA_REG_LINFLEXD_15_UARTSR_DTF_RFE_POS     RBA_REG_LINFLEXD_15_UARTSR_DTF_TFF_POS
#define RBA_REG_LINFLEXD_15_UARTSR_DTF_RFE_LEN     RBA_REG_LINFLEXD_15_UARTSR_DTF_TFF_LEN
#define RBA_REG_LINFLEXD_15_UARTSR_DRF_TFF_POS     RBA_REG_LINFLEXD_15_UARTSR_DRF_RFE_POS
#define RBA_REG_LINFLEXD_15_UARTSR_DRF_TFF_LEN     RBA_REG_LINFLEXD_15_UARTSR_DRF_RFE_LEN
#define RBA_REG_LINFLEXD_15_DMARXE_DTE_POS         RBA_REG_LINFLEXD_15_DMARXE_DRE_POS
#define RBA_REG_LINFLEXD_15_DMARXE_DTE_LEN         RBA_REG_LINFLEXD_15_DMARXE_DRE_LEN
#define RBA_REG_LINFLEXD_15_UARTCR_DTU_POS         RBA_REG_LINFLEXD_15_UARTCR_DTU_PCETX_POS
#define RBA_REG_LINFLEXD_15_UARTCR_DTU_LEN         RBA_REG_LINFLEXD_15_UARTCR_DTU_PCETX_LEN

#define RBA_REG_LINFLEXD_16_UARTSR_DTF_RFE_POS     RBA_REG_LINFLEXD_16_UARTSR_DTF_TFF_POS
#define RBA_REG_LINFLEXD_16_UARTSR_DTF_RFE_LEN     RBA_REG_LINFLEXD_16_UARTSR_DTF_TFF_LEN
#define RBA_REG_LINFLEXD_16_UARTSR_DRF_TFF_POS     RBA_REG_LINFLEXD_16_UARTSR_DRF_RFE_POS
#define RBA_REG_LINFLEXD_16_UARTSR_DRF_TFF_LEN     RBA_REG_LINFLEXD_16_UARTSR_DRF_RFE_LEN
#define RBA_REG_LINFLEXD_16_DMARXE_DTE_POS         RBA_REG_LINFLEXD_16_DMARXE_DRE_POS
#define RBA_REG_LINFLEXD_16_DMARXE_DTE_LEN         RBA_REG_LINFLEXD_16_DMARXE_DRE_LEN
#define RBA_REG_LINFLEXD_16_UARTCR_DTU_POS         RBA_REG_LINFLEXD_16_UARTCR_DTU_PCETX_POS
#define RBA_REG_LINFLEXD_16_UARTCR_DTU_LEN         RBA_REG_LINFLEXD_16_UARTCR_DTU_PCETX_LEN

/* End of Compatibility macros */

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

/* RBA_REG_LINFLEXD_LINCR1_INIT (RW) */
#define RBA_REG_LINFLEXD_LINCR1_INIT_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_LINCR1_INIT_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINCR1_SLEEP (RW) */
#define RBA_REG_LINFLEXD_LINCR1_SLEEP_POS                                  RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_LINCR1_SLEEP_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINCR1_RBLM (RW) */
#define RBA_REG_LINFLEXD_LINCR1_RBLM_POS                                   RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_LINCR1_RBLM_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINCR1_SSBL (RW) */
#define RBA_REG_LINFLEXD_LINCR1_SSBL_POS                                   RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_LINCR1_SSBL_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINCR1_MME (RW) */
#define RBA_REG_LINFLEXD_LINCR1_MME_POS                                    RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_LINCR1_MME_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINCR1_LBKM (RW) */
#define RBA_REG_LINFLEXD_LINCR1_LBKM_POS                                   RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_LINCR1_LBKM_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINCR1_BF (RW) */
#define RBA_REG_LINFLEXD_LINCR1_BF_POS                                     RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_LINCR1_BF_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINCR1_MBL (RW) */
#define RBA_REG_LINFLEXD_LINCR1_MBL_POS                                    RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_LINCR1_MBL_LEN                                    RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_LINCR1_AUTOWU (RW) */
#define RBA_REG_LINFLEXD_LINCR1_AUTOWU_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_LINCR1_AUTOWU_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINCR1_LASE (RW) */
#define RBA_REG_LINFLEXD_LINCR1_LASE_POS                                   RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_LINCR1_LASE_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINCR1_CFD (RW) */
#define RBA_REG_LINFLEXD_LINCR1_CFD_POS                                    RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_LINCR1_CFD_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINCR1_CCD (RW) */
#define RBA_REG_LINFLEXD_LINCR1_CCD_POS                                    RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_LINCR1_CCD_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINIER_HRIE (RW) */
#define RBA_REG_LINFLEXD_LINIER_HRIE_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_LINIER_HRIE_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINIER_DTIE (RW) */
#define RBA_REG_LINFLEXD_LINIER_DTIE_POS                                   RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_LINIER_DTIE_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINIER_DRIE (RW) */
#define RBA_REG_LINFLEXD_LINIER_DRIE_POS                                   RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_LINIER_DRIE_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINIER_DBEIE_TOIE (RW) */
#define RBA_REG_LINFLEXD_LINIER_DBEIE_TOIE_POS                             RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_LINIER_DBEIE_TOIE_LEN                             RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINIER_DBFIE (RW) */
#define RBA_REG_LINFLEXD_LINIER_DBFIE_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_LINIER_DBFIE_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINIER_WUIE (RW) */
#define RBA_REG_LINFLEXD_LINIER_WUIE_POS                                   RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_LINIER_WUIE_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINIER_LSIE (RW) */
#define RBA_REG_LINFLEXD_LINIER_LSIE_POS                                   RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_LINIER_LSIE_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINIER_BOIE (RW) */
#define RBA_REG_LINFLEXD_LINIER_BOIE_POS                                   RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_LINIER_BOIE_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINIER_FEIE (RW) */
#define RBA_REG_LINFLEXD_LINIER_FEIE_POS                                   RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_LINIER_FEIE_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINIER_HEIE (RW) */
#define RBA_REG_LINFLEXD_LINIER_HEIE_POS                                   RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_LINIER_HEIE_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINIER_CEIE (RW) */
#define RBA_REG_LINFLEXD_LINIER_CEIE_POS                                   RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_LINIER_CEIE_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINIER_BEIE (RW) */
#define RBA_REG_LINFLEXD_LINIER_BEIE_POS                                   RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_LINIER_BEIE_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINIER_OCIE (RW) */
#define RBA_REG_LINFLEXD_LINIER_OCIE_POS                                   RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_LINIER_OCIE_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINIER_SZIE (RW) */
#define RBA_REG_LINFLEXD_LINIER_SZIE_POS                                   RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_LINIER_SZIE_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINSR_HRF (W1C) */
#define RBA_REG_LINFLEXD_LINSR_HRF_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_LINSR_HRF_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINSR_DTF (W1C) */
#define RBA_REG_LINFLEXD_LINSR_DTF_POS                                     RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_LINSR_DTF_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINSR_DRF (W1C) */
#define RBA_REG_LINFLEXD_LINSR_DRF_POS                                     RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_LINSR_DRF_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINSR_DBEF (W1C) */
#define RBA_REG_LINFLEXD_LINSR_DBEF_POS                                    RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_LINSR_DBEF_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINSR_DBFF (W1C) */
#define RBA_REG_LINFLEXD_LINSR_DBFF_POS                                    RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_LINSR_DBFF_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_LINSR_WUF_POS                                     RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_LINSR_WUF_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINSR_RDI (RO) */
#define RBA_REG_LINFLEXD_LINSR_RDI_POS                                     RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_LINSR_RDI_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINSR_RXBUSY (RO) */
#define RBA_REG_LINFLEXD_LINSR_RXBUSY_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_LINSR_RXBUSY_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINSR_DRBNE (W1C) */
#define RBA_REG_LINFLEXD_LINSR_DRBNE_POS                                   RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_LINSR_DRBNE_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_LINSR_RMB_POS                                     RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_LINSR_RMB_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINSR_LINS (RO) */
#define RBA_REG_LINFLEXD_LINSR_LINS_POS                                    RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_LINSR_LINS_LEN                                    RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_LINSR_RDC (RO) */
#define RBA_REG_LINFLEXD_LINSR_RDC_POS                                     RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_LINSR_RDC_LEN                                     RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_LINSR_AUTOSYNC_COMP (W1C) */
#define RBA_REG_LINFLEXD_LINSR_AUTOSYNC_COMP_POS                           RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_LINSR_AUTOSYNC_COMP_LEN                           RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINESR_NF (W1C) */
#define RBA_REG_LINFLEXD_LINESR_NF_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_LINESR_NF_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINESR_BOF (W1C) */
#define RBA_REG_LINFLEXD_LINESR_BOF_POS                                    RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_LINESR_BOF_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINESR_FEF (W1C) */
#define RBA_REG_LINFLEXD_LINESR_FEF_POS                                    RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_LINESR_FEF_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINESR_IDPEF (W1C) */
#define RBA_REG_LINFLEXD_LINESR_IDPEF_POS                                  RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_LINESR_IDPEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINESR_SDEF (W1C) */
#define RBA_REG_LINFLEXD_LINESR_SDEF_POS                                   RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_LINESR_SDEF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINESR_SFEF (W1C) */
#define RBA_REG_LINFLEXD_LINESR_SFEF_POS                                   RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_LINESR_SFEF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINESR_CEF (W1C) */
#define RBA_REG_LINFLEXD_LINESR_CEF_POS                                    RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_LINESR_CEF_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINESR_BEF (W1C) */
#define RBA_REG_LINFLEXD_LINESR_BEF_POS                                    RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_LINESR_BEF_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINESR_OCF (W1C) */
#define RBA_REG_LINFLEXD_LINESR_OCF_POS                                    RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_LINESR_OCF_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINESR_SZF (W1C) */
#define RBA_REG_LINFLEXD_LINESR_SZF_POS                                    RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_LINESR_SZF_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTCR_UART (RW) */
#define RBA_REG_LINFLEXD_UARTCR_UART_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_UARTCR_UART_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTCR_WL0 (RW) */
#define RBA_REG_LINFLEXD_UARTCR_WL0_POS                                    RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_UARTCR_WL0_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTCR_PCE (RW) */
#define RBA_REG_LINFLEXD_UARTCR_PCE_POS                                    RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_UARTCR_PCE_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTCR_PC0 (RW) */
#define RBA_REG_LINFLEXD_UARTCR_PC0_POS                                    RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_UARTCR_PC0_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTCR_TXEN (RW) */
#define RBA_REG_LINFLEXD_UARTCR_TXEN_POS                                   RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_UARTCR_TXEN_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTCR_RXEN (RW) */
#define RBA_REG_LINFLEXD_UARTCR_RXEN_POS                                   RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_UARTCR_RXEN_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTCR_PC1 (RW) */
#define RBA_REG_LINFLEXD_UARTCR_PC1_POS                                    RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_UARTCR_PC1_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTCR_WL1 (RW) */
#define RBA_REG_LINFLEXD_UARTCR_WL1_POS                                    RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_UARTCR_WL1_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTCR_TFBM (RW) */
#define RBA_REG_LINFLEXD_UARTCR_TFBM_POS                                   RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_UARTCR_TFBM_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTCR_RFBM (RW) */
#define RBA_REG_LINFLEXD_UARTCR_RFBM_POS                                   RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_UARTCR_RFBM_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTCR_RDFL_RFC (RW) */
#define RBA_REG_LINFLEXD_UARTCR_RDFL_RFC_POS                               RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_UARTCR_RDFL_RFC_LEN                               RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_UARTCR_TDFL_TFC (RW) */
#define RBA_REG_LINFLEXD_UARTCR_TDFL_TFC_POS                               RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_UARTCR_TDFL_TFC_LEN                               RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_UARTCR_WLS (RW) */
#define RBA_REG_LINFLEXD_UARTCR_WLS_POS                                    RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_UARTCR_WLS_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTCR_SBUR (RW) */
#define RBA_REG_LINFLEXD_UARTCR_SBUR_POS                                   RBA_REG_LINFLEXD_UL(17)
#define RBA_REG_LINFLEXD_UARTCR_SBUR_LEN                                   RBA_REG_LINFLEXD_UL(2)

/* RBA_REG_LINFLEXD_UARTCR_DTU_PCETX (RW) */
#define RBA_REG_LINFLEXD_UARTCR_DTU_PCETX_POS                              RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_UARTCR_DTU_PCETX_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTCR_NEF (RW) */
#define RBA_REG_LINFLEXD_UARTCR_NEF_POS                                    RBA_REG_LINFLEXD_UL(20)
#define RBA_REG_LINFLEXD_UARTCR_NEF_LEN                                    RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_UARTCR_ROSE (RW) */
#define RBA_REG_LINFLEXD_UARTCR_ROSE_POS                                   RBA_REG_LINFLEXD_UL(23)
#define RBA_REG_LINFLEXD_UARTCR_ROSE_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTCR_OSR (RW) */
#define RBA_REG_LINFLEXD_UARTCR_OSR_POS                                    RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_UARTCR_OSR_LEN                                    RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_UARTCR_CSP (RW) */
#define RBA_REG_LINFLEXD_UARTCR_CSP_POS                                    RBA_REG_LINFLEXD_UL(28)
#define RBA_REG_LINFLEXD_UARTCR_CSP_LEN                                    RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_UARTCR_MIS (RW) */
#define RBA_REG_LINFLEXD_UARTCR_MIS_POS                                    RBA_REG_LINFLEXD_UL(31)
#define RBA_REG_LINFLEXD_UARTCR_MIS_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTSR_NF (W1C) */
#define RBA_REG_LINFLEXD_UARTSR_NF_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_UARTSR_NF_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTSR_DTF_TFF (RW) */
#define RBA_REG_LINFLEXD_UARTSR_DTF_TFF_POS                                RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_UARTSR_DTF_TFF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTSR_DRF_RFE (RW) */
#define RBA_REG_LINFLEXD_UARTSR_DRF_RFE_POS                                RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_UARTSR_DRF_RFE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTSR_TO (W1C) */
#define RBA_REG_LINFLEXD_UARTSR_TO_POS                                     RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_UARTSR_TO_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTSR_RFNE (RO) */
#define RBA_REG_LINFLEXD_UARTSR_RFNE_POS                                   RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_UARTSR_RFNE_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_UARTSR_WUF_POS                                    RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_UARTSR_WUF_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTSR_RDI (W1C) */
#define RBA_REG_LINFLEXD_UARTSR_RDI_POS                                    RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_UARTSR_RDI_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTSR_BOF (W1C) */
#define RBA_REG_LINFLEXD_UARTSR_BOF_POS                                    RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_UARTSR_BOF_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTSR_FEF (W1C) */
#define RBA_REG_LINFLEXD_UARTSR_FEF_POS                                    RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_UARTSR_FEF_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_UARTSR_RMB_POS                                    RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_UARTSR_RMB_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTSR_PE (W1C) */
#define RBA_REG_LINFLEXD_UARTSR_PE_POS                                     RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_UARTSR_PE_LEN                                     RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_UARTSR_OCF (W1C) */
#define RBA_REG_LINFLEXD_UARTSR_OCF_POS                                    RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_UARTSR_OCF_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTSR_SZF (W1C) */
#define RBA_REG_LINFLEXD_UARTSR_SZF_POS                                    RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_UARTSR_SZF_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINTCSR_CNT (RO) */
#define RBA_REG_LINFLEXD_LINTCSR_CNT_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_LINTCSR_CNT_LEN                                   RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_LINTCSR_TOCE (RW) */
#define RBA_REG_LINFLEXD_LINTCSR_TOCE_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_LINTCSR_TOCE_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINTCSR_IOT (RW) */
#define RBA_REG_LINFLEXD_LINTCSR_IOT_POS                                   RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_LINTCSR_IOT_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINTCSR_MODE (RW) */
#define RBA_REG_LINFLEXD_LINTCSR_MODE_POS                                  RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_LINTCSR_MODE_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINOCR_OC1 (RW) */
#define RBA_REG_LINFLEXD_LINOCR_OC1_POS                                    RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_LINOCR_OC1_LEN                                    RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_LINOCR_OC2 (RW) */
#define RBA_REG_LINFLEXD_LINOCR_OC2_POS                                    RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_LINOCR_OC2_LEN                                    RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_LINTOCR_HTO (RW) */
#define RBA_REG_LINFLEXD_LINTOCR_HTO_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_LINTOCR_HTO_LEN                                   RBA_REG_LINFLEXD_UL(7)

/* RBA_REG_LINFLEXD_LINTOCR_RTO (RW) */
#define RBA_REG_LINFLEXD_LINTOCR_RTO_POS                                   RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_LINTOCR_RTO_LEN                                   RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_LINFBRR_FBR (RW) */
#define RBA_REG_LINFLEXD_LINFBRR_FBR_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_LINFBRR_FBR_LEN                                   RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_LINIBRR_IBR (RW) */
#define RBA_REG_LINFLEXD_LINIBRR_IBR_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_LINIBRR_IBR_LEN                                   RBA_REG_LINFLEXD_UL(20)

/* RBA_REG_LINFLEXD_LINCFR_CF (RW) */
#define RBA_REG_LINFLEXD_LINCFR_CF_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_LINCFR_CF_LEN                                     RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_LINCR2_HTRQ (RW) */
#define RBA_REG_LINFLEXD_LINCR2_HTRQ_POS                                   RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_LINCR2_HTRQ_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINCR2_ABRQ (RW) */
#define RBA_REG_LINFLEXD_LINCR2_ABRQ_POS                                   RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_LINCR2_ABRQ_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINCR2_DTRQ (RW) */
#define RBA_REG_LINFLEXD_LINCR2_DTRQ_POS                                   RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_LINCR2_DTRQ_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINCR2_DDRQ (RW) */
#define RBA_REG_LINFLEXD_LINCR2_DDRQ_POS                                   RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_LINCR2_DDRQ_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINCR2_WURQ (RW) */
#define RBA_REG_LINFLEXD_LINCR2_WURQ_POS                                   RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_LINCR2_WURQ_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINCR2_IOPE (RW) */
#define RBA_REG_LINFLEXD_LINCR2_IOPE_POS                                   RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_LINCR2_IOPE_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINCR2_IOBE (RW) */
#define RBA_REG_LINFLEXD_LINCR2_IOBE_POS                                   RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_LINCR2_IOBE_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_LINCR2_TBDE (RW) */
#define RBA_REG_LINFLEXD_LINCR2_TBDE_POS                                   RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_LINCR2_TBDE_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_BIDR_ID (RW) */
#define RBA_REG_LINFLEXD_BIDR_ID_POS                                       RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_BIDR_ID_LEN                                       RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_BIDR_CCS (RW) */
#define RBA_REG_LINFLEXD_BIDR_CCS_POS                                      RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_BIDR_CCS_LEN                                      RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_BIDR_DIR (RW) */
#define RBA_REG_LINFLEXD_BIDR_DIR_POS                                      RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_BIDR_DIR_LEN                                      RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_BIDR_DFL (RW) */
#define RBA_REG_LINFLEXD_BIDR_DFL_POS                                      RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_BIDR_DFL_LEN                                      RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_BDRL_DATA0 (RW) */
#define RBA_REG_LINFLEXD_BDRL_DATA0_POS                                    RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_BDRL_DATA0_LEN                                    RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_BDRL_DATA1 (RW) */
#define RBA_REG_LINFLEXD_BDRL_DATA1_POS                                    RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_BDRL_DATA1_LEN                                    RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_BDRL_DATA2 (RW) */
#define RBA_REG_LINFLEXD_BDRL_DATA2_POS                                    RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_BDRL_DATA2_LEN                                    RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_BDRL_DATA3 (RW) */
#define RBA_REG_LINFLEXD_BDRL_DATA3_POS                                    RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_BDRL_DATA3_LEN                                    RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_BDRM_DATA4 (RW) */
#define RBA_REG_LINFLEXD_BDRM_DATA4_POS                                    RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_BDRM_DATA4_LEN                                    RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_BDRM_DATA5 (RW) */
#define RBA_REG_LINFLEXD_BDRM_DATA5_POS                                    RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_BDRM_DATA5_LEN                                    RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_BDRM_DATA6 (RW) */
#define RBA_REG_LINFLEXD_BDRM_DATA6_POS                                    RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_BDRM_DATA6_LEN                                    RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_BDRM_DATA7 (RW) */
#define RBA_REG_LINFLEXD_BDRM_DATA7_POS                                    RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_BDRM_DATA7_LEN                                    RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_IFER_FACT (RW) */
#define RBA_REG_LINFLEXD_IFER_FACT_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_IFER_FACT_LEN                                     RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_IFMI_IFMI (RO) */
#define RBA_REG_LINFLEXD_IFMI_IFMI_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_IFMI_IFMI_LEN                                     RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_IFMR_IFM (RW) */
#define RBA_REG_LINFLEXD_IFMR_IFM_POS                                      RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_IFMR_IFM_LEN                                      RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_GCR_SR (RW) */
#define RBA_REG_LINFLEXD_GCR_SR_POS                                        RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_GCR_SR_LEN                                        RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_GCR_STOP (RW) */
#define RBA_REG_LINFLEXD_GCR_STOP_POS                                      RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_GCR_STOP_LEN                                      RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_GCR_RDLIS (RW) */
#define RBA_REG_LINFLEXD_GCR_RDLIS_POS                                     RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_GCR_RDLIS_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_GCR_TDLIS (RW) */
#define RBA_REG_LINFLEXD_GCR_TDLIS_POS                                     RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_GCR_TDLIS_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_GCR_RDFBM (RW) */
#define RBA_REG_LINFLEXD_GCR_RDFBM_POS                                     RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_GCR_RDFBM_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_GCR_TDFBM (RW) */
#define RBA_REG_LINFLEXD_GCR_TDFBM_POS                                     RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_GCR_TDFBM_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_UARTPTO_PTO (RW) */
#define RBA_REG_LINFLEXD_UARTPTO_PTO_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_UARTPTO_PTO_LEN                                   RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_UARTCTO_CTO (RO) */
#define RBA_REG_LINFLEXD_UARTCTO_CTO_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_UARTCTO_CTO_LEN                                   RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_DMATXE_DTE (RW) */
#define RBA_REG_LINFLEXD_DMATXE_DTE_POS                                    RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_DMATXE_DTE_LEN                                    RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_DMARXE_DRE (RW) */
#define RBA_REG_LINFLEXD_DMARXE_DRE_POS                                    RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_DMARXE_DRE_LEN                                    RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_PTD_EN (RW) */
#define RBA_REG_LINFLEXD_PTD_EN_POS                                        RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_PTD_EN_LEN                                        RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_PTD_IFD (RW) */
#define RBA_REG_LINFLEXD_PTD_IFD_POS                                       RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_PTD_IFD_LEN                                       RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_5_LINCR1_INIT (RW) */
#define RBA_REG_LINFLEXD_5_LINCR1_INIT_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_5_LINCR1_INIT_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINCR1_SLEEP (RW) */
#define RBA_REG_LINFLEXD_5_LINCR1_SLEEP_POS                                RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_5_LINCR1_SLEEP_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINCR1_RBLM (RW) */
#define RBA_REG_LINFLEXD_5_LINCR1_RBLM_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_5_LINCR1_RBLM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINCR1_SSBL (RW) */
#define RBA_REG_LINFLEXD_5_LINCR1_SSBL_POS                                 RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_5_LINCR1_SSBL_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINCR1_MME (RW) */
#define RBA_REG_LINFLEXD_5_LINCR1_MME_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_5_LINCR1_MME_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINCR1_LBKM (RW) */
#define RBA_REG_LINFLEXD_5_LINCR1_LBKM_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_5_LINCR1_LBKM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINCR1_BF (RW) */
#define RBA_REG_LINFLEXD_5_LINCR1_BF_POS                                   RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_5_LINCR1_BF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINCR1_MBL (RW) */
#define RBA_REG_LINFLEXD_5_LINCR1_MBL_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_5_LINCR1_MBL_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_5_LINCR1_AUTOWU (RW) */
#define RBA_REG_LINFLEXD_5_LINCR1_AUTOWU_POS                               RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_5_LINCR1_AUTOWU_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINCR1_LASE (RW) */
#define RBA_REG_LINFLEXD_5_LINCR1_LASE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_5_LINCR1_LASE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINCR1_CFD (RW) */
#define RBA_REG_LINFLEXD_5_LINCR1_CFD_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_5_LINCR1_CFD_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINCR1_CCD (RW) */
#define RBA_REG_LINFLEXD_5_LINCR1_CCD_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_5_LINCR1_CCD_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINIER_HRIE (RW) */
#define RBA_REG_LINFLEXD_5_LINIER_HRIE_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_5_LINIER_HRIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINIER_DTIE (RW) */
#define RBA_REG_LINFLEXD_5_LINIER_DTIE_POS                                 RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_5_LINIER_DTIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINIER_DRIE (RW) */
#define RBA_REG_LINFLEXD_5_LINIER_DRIE_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_5_LINIER_DRIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINIER_DBEIE_TOIE (RW) */
#define RBA_REG_LINFLEXD_5_LINIER_DBEIE_TOIE_POS                           RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_5_LINIER_DBEIE_TOIE_LEN                           RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINIER_DBFIE (RW) */
#define RBA_REG_LINFLEXD_5_LINIER_DBFIE_POS                                RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_5_LINIER_DBFIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINIER_WUIE (RW) */
#define RBA_REG_LINFLEXD_5_LINIER_WUIE_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_5_LINIER_WUIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINIER_LSIE (RW) */
#define RBA_REG_LINFLEXD_5_LINIER_LSIE_POS                                 RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_5_LINIER_LSIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINIER_BOIE (RW) */
#define RBA_REG_LINFLEXD_5_LINIER_BOIE_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_5_LINIER_BOIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINIER_FEIE (RW) */
#define RBA_REG_LINFLEXD_5_LINIER_FEIE_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_5_LINIER_FEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINIER_HEIE (RW) */
#define RBA_REG_LINFLEXD_5_LINIER_HEIE_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_5_LINIER_HEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINIER_CEIE (RW) */
#define RBA_REG_LINFLEXD_5_LINIER_CEIE_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_5_LINIER_CEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINIER_BEIE (RW) */
#define RBA_REG_LINFLEXD_5_LINIER_BEIE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_5_LINIER_BEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINIER_OCIE (RW) */
#define RBA_REG_LINFLEXD_5_LINIER_OCIE_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_5_LINIER_OCIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINIER_SZIE (RW) */
#define RBA_REG_LINFLEXD_5_LINIER_SZIE_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_5_LINIER_SZIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINSR_HRF (W1C) */
#define RBA_REG_LINFLEXD_5_LINSR_HRF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_5_LINSR_HRF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINSR_DTF (W1C) */
#define RBA_REG_LINFLEXD_5_LINSR_DTF_POS                                   RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_5_LINSR_DTF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINSR_DRF (W1C) */
#define RBA_REG_LINFLEXD_5_LINSR_DRF_POS                                   RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_5_LINSR_DRF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINSR_DBEF (W1C) */
#define RBA_REG_LINFLEXD_5_LINSR_DBEF_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_5_LINSR_DBEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINSR_DBFF (W1C) */
#define RBA_REG_LINFLEXD_5_LINSR_DBFF_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_5_LINSR_DBFF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_5_LINSR_WUF_POS                                   RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_5_LINSR_WUF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINSR_RDI (RO) */
#define RBA_REG_LINFLEXD_5_LINSR_RDI_POS                                   RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_5_LINSR_RDI_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINSR_RXBUSY (RO) */
#define RBA_REG_LINFLEXD_5_LINSR_RXBUSY_POS                                RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_5_LINSR_RXBUSY_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINSR_DRBNE (W1C) */
#define RBA_REG_LINFLEXD_5_LINSR_DRBNE_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_5_LINSR_DRBNE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_5_LINSR_RMB_POS                                   RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_5_LINSR_RMB_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINSR_LINS (RO) */
#define RBA_REG_LINFLEXD_5_LINSR_LINS_POS                                  RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_5_LINSR_LINS_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_5_LINSR_RDC (RO) */
#define RBA_REG_LINFLEXD_5_LINSR_RDC_POS                                   RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_5_LINSR_RDC_LEN                                   RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_5_LINSR_AUTOSYNC_COMP (W1C) */
#define RBA_REG_LINFLEXD_5_LINSR_AUTOSYNC_COMP_POS                         RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_5_LINSR_AUTOSYNC_COMP_LEN                         RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINESR_NF (W1C) */
#define RBA_REG_LINFLEXD_5_LINESR_NF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_5_LINESR_NF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINESR_BOF (W1C) */
#define RBA_REG_LINFLEXD_5_LINESR_BOF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_5_LINESR_BOF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINESR_FEF (W1C) */
#define RBA_REG_LINFLEXD_5_LINESR_FEF_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_5_LINESR_FEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINESR_IDPEF (W1C) */
#define RBA_REG_LINFLEXD_5_LINESR_IDPEF_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_5_LINESR_IDPEF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINESR_SDEF (W1C) */
#define RBA_REG_LINFLEXD_5_LINESR_SDEF_POS                                 RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_5_LINESR_SDEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINESR_SFEF (W1C) */
#define RBA_REG_LINFLEXD_5_LINESR_SFEF_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_5_LINESR_SFEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINESR_CEF (W1C) */
#define RBA_REG_LINFLEXD_5_LINESR_CEF_POS                                  RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_5_LINESR_CEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINESR_BEF (W1C) */
#define RBA_REG_LINFLEXD_5_LINESR_BEF_POS                                  RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_5_LINESR_BEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINESR_OCF (W1C) */
#define RBA_REG_LINFLEXD_5_LINESR_OCF_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_5_LINESR_OCF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINESR_SZF (W1C) */
#define RBA_REG_LINFLEXD_5_LINESR_SZF_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_5_LINESR_SZF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTCR_UART (RW) */
#define RBA_REG_LINFLEXD_5_UARTCR_UART_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_5_UARTCR_UART_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTCR_WL0 (RW) */
#define RBA_REG_LINFLEXD_5_UARTCR_WL0_POS                                  RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_5_UARTCR_WL0_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTCR_PCE (RW) */
#define RBA_REG_LINFLEXD_5_UARTCR_PCE_POS                                  RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_5_UARTCR_PCE_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTCR_PC0 (RW) */
#define RBA_REG_LINFLEXD_5_UARTCR_PC0_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_5_UARTCR_PC0_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTCR_TXEN (RW) */
#define RBA_REG_LINFLEXD_5_UARTCR_TXEN_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_5_UARTCR_TXEN_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTCR_RXEN (RW) */
#define RBA_REG_LINFLEXD_5_UARTCR_RXEN_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_5_UARTCR_RXEN_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTCR_PC1 (RW) */
#define RBA_REG_LINFLEXD_5_UARTCR_PC1_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_5_UARTCR_PC1_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTCR_WL1 (RW) */
#define RBA_REG_LINFLEXD_5_UARTCR_WL1_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_5_UARTCR_WL1_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTCR_TFBM (RW) */
#define RBA_REG_LINFLEXD_5_UARTCR_TFBM_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_5_UARTCR_TFBM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTCR_RFBM (RW) */
#define RBA_REG_LINFLEXD_5_UARTCR_RFBM_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_5_UARTCR_RFBM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTCR_RDFL_RFC (RW) */
#define RBA_REG_LINFLEXD_5_UARTCR_RDFL_RFC_POS                             RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_5_UARTCR_RDFL_RFC_LEN                             RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_5_UARTCR_TDFL_TFC (RW) */
#define RBA_REG_LINFLEXD_5_UARTCR_TDFL_TFC_POS                             RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_5_UARTCR_TDFL_TFC_LEN                             RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_5_UARTCR_WLS (RW) */
#define RBA_REG_LINFLEXD_5_UARTCR_WLS_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_5_UARTCR_WLS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTCR_SBUR (RW) */
#define RBA_REG_LINFLEXD_5_UARTCR_SBUR_POS                                 RBA_REG_LINFLEXD_UL(17)
#define RBA_REG_LINFLEXD_5_UARTCR_SBUR_LEN                                 RBA_REG_LINFLEXD_UL(2)

/* RBA_REG_LINFLEXD_5_UARTCR_DTU_PCETX (RW) */
#define RBA_REG_LINFLEXD_5_UARTCR_DTU_PCETX_POS                            RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_5_UARTCR_DTU_PCETX_LEN                            RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTCR_NEF (RW) */
#define RBA_REG_LINFLEXD_5_UARTCR_NEF_POS                                  RBA_REG_LINFLEXD_UL(20)
#define RBA_REG_LINFLEXD_5_UARTCR_NEF_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_5_UARTCR_ROSE (RW) */
#define RBA_REG_LINFLEXD_5_UARTCR_ROSE_POS                                 RBA_REG_LINFLEXD_UL(23)
#define RBA_REG_LINFLEXD_5_UARTCR_ROSE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTCR_OSR (RW) */
#define RBA_REG_LINFLEXD_5_UARTCR_OSR_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_5_UARTCR_OSR_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_5_UARTCR_CSP (RW) */
#define RBA_REG_LINFLEXD_5_UARTCR_CSP_POS                                  RBA_REG_LINFLEXD_UL(28)
#define RBA_REG_LINFLEXD_5_UARTCR_CSP_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_5_UARTCR_MIS (RW) */
#define RBA_REG_LINFLEXD_5_UARTCR_MIS_POS                                  RBA_REG_LINFLEXD_UL(31)
#define RBA_REG_LINFLEXD_5_UARTCR_MIS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTSR_NF (W1C) */
#define RBA_REG_LINFLEXD_5_UARTSR_NF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_5_UARTSR_NF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTSR_DTF_TFF (RW) */
#define RBA_REG_LINFLEXD_5_UARTSR_DTF_TFF_POS                              RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_5_UARTSR_DTF_TFF_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTSR_DRF_RFE (RW) */
#define RBA_REG_LINFLEXD_5_UARTSR_DRF_RFE_POS                              RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_5_UARTSR_DRF_RFE_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTSR_TO (W1C) */
#define RBA_REG_LINFLEXD_5_UARTSR_TO_POS                                   RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_5_UARTSR_TO_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTSR_RFNE (RO) */
#define RBA_REG_LINFLEXD_5_UARTSR_RFNE_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_5_UARTSR_RFNE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_5_UARTSR_WUF_POS                                  RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_5_UARTSR_WUF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTSR_RDI (W1C) */
#define RBA_REG_LINFLEXD_5_UARTSR_RDI_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_5_UARTSR_RDI_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTSR_BOF (W1C) */
#define RBA_REG_LINFLEXD_5_UARTSR_BOF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_5_UARTSR_BOF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTSR_FEF (W1C) */
#define RBA_REG_LINFLEXD_5_UARTSR_FEF_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_5_UARTSR_FEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_5_UARTSR_RMB_POS                                  RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_5_UARTSR_RMB_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTSR_PE (W1C) */
#define RBA_REG_LINFLEXD_5_UARTSR_PE_POS                                   RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_5_UARTSR_PE_LEN                                   RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_5_UARTSR_OCF (W1C) */
#define RBA_REG_LINFLEXD_5_UARTSR_OCF_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_5_UARTSR_OCF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTSR_SZF (W1C) */
#define RBA_REG_LINFLEXD_5_UARTSR_SZF_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_5_UARTSR_SZF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINTCSR_CNT (RO) */
#define RBA_REG_LINFLEXD_5_LINTCSR_CNT_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_5_LINTCSR_CNT_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_5_LINTCSR_TOCE (RW) */
#define RBA_REG_LINFLEXD_5_LINTCSR_TOCE_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_5_LINTCSR_TOCE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINTCSR_IOT (RW) */
#define RBA_REG_LINFLEXD_5_LINTCSR_IOT_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_5_LINTCSR_IOT_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINTCSR_MODE (RW) */
#define RBA_REG_LINFLEXD_5_LINTCSR_MODE_POS                                RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_5_LINTCSR_MODE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINOCR_OC1 (RW) */
#define RBA_REG_LINFLEXD_5_LINOCR_OC1_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_5_LINOCR_OC1_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_5_LINOCR_OC2 (RW) */
#define RBA_REG_LINFLEXD_5_LINOCR_OC2_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_5_LINOCR_OC2_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_5_LINTOCR_HTO (RW) */
#define RBA_REG_LINFLEXD_5_LINTOCR_HTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_5_LINTOCR_HTO_LEN                                 RBA_REG_LINFLEXD_UL(7)

/* RBA_REG_LINFLEXD_5_LINTOCR_RTO (RW) */
#define RBA_REG_LINFLEXD_5_LINTOCR_RTO_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_5_LINTOCR_RTO_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_5_LINFBRR_FBR (RW) */
#define RBA_REG_LINFLEXD_5_LINFBRR_FBR_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_5_LINFBRR_FBR_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_5_LINIBRR_IBR (RW) */
#define RBA_REG_LINFLEXD_5_LINIBRR_IBR_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_5_LINIBRR_IBR_LEN                                 RBA_REG_LINFLEXD_UL(20)

/* RBA_REG_LINFLEXD_5_LINCFR_CF (RW) */
#define RBA_REG_LINFLEXD_5_LINCFR_CF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_5_LINCFR_CF_LEN                                   RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_5_LINCR2_HTRQ (RW) */
#define RBA_REG_LINFLEXD_5_LINCR2_HTRQ_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_5_LINCR2_HTRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINCR2_ABRQ (RW) */
#define RBA_REG_LINFLEXD_5_LINCR2_ABRQ_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_5_LINCR2_ABRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINCR2_DTRQ (RW) */
#define RBA_REG_LINFLEXD_5_LINCR2_DTRQ_POS                                 RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_5_LINCR2_DTRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINCR2_DDRQ (RW) */
#define RBA_REG_LINFLEXD_5_LINCR2_DDRQ_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_5_LINCR2_DDRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINCR2_WURQ (RW) */
#define RBA_REG_LINFLEXD_5_LINCR2_WURQ_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_5_LINCR2_WURQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINCR2_IOPE (RW) */
#define RBA_REG_LINFLEXD_5_LINCR2_IOPE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_5_LINCR2_IOPE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINCR2_IOBE (RW) */
#define RBA_REG_LINFLEXD_5_LINCR2_IOBE_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_5_LINCR2_IOBE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_LINCR2_TBDE (RW) */
#define RBA_REG_LINFLEXD_5_LINCR2_TBDE_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_5_LINCR2_TBDE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_BIDR_ID (RW) */
#define RBA_REG_LINFLEXD_5_BIDR_ID_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_5_BIDR_ID_LEN                                     RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_5_BIDR_CCS (RW) */
#define RBA_REG_LINFLEXD_5_BIDR_CCS_POS                                    RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_5_BIDR_CCS_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_BIDR_DIR (RW) */
#define RBA_REG_LINFLEXD_5_BIDR_DIR_POS                                    RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_5_BIDR_DIR_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_BIDR_DFL (RW) */
#define RBA_REG_LINFLEXD_5_BIDR_DFL_POS                                    RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_5_BIDR_DFL_LEN                                    RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_5_BDRL_DATA0 (RW) */
#define RBA_REG_LINFLEXD_5_BDRL_DATA0_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_5_BDRL_DATA0_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_5_BDRL_DATA1 (RW) */
#define RBA_REG_LINFLEXD_5_BDRL_DATA1_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_5_BDRL_DATA1_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_5_BDRL_DATA2 (RW) */
#define RBA_REG_LINFLEXD_5_BDRL_DATA2_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_5_BDRL_DATA2_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_5_BDRL_DATA3 (RW) */
#define RBA_REG_LINFLEXD_5_BDRL_DATA3_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_5_BDRL_DATA3_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_5_BDRM_DATA4 (RW) */
#define RBA_REG_LINFLEXD_5_BDRM_DATA4_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_5_BDRM_DATA4_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_5_BDRM_DATA5 (RW) */
#define RBA_REG_LINFLEXD_5_BDRM_DATA5_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_5_BDRM_DATA5_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_5_BDRM_DATA6 (RW) */
#define RBA_REG_LINFLEXD_5_BDRM_DATA6_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_5_BDRM_DATA6_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_5_BDRM_DATA7 (RW) */
#define RBA_REG_LINFLEXD_5_BDRM_DATA7_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_5_BDRM_DATA7_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_5_IFER_FACT (RW) */
#define RBA_REG_LINFLEXD_5_IFER_FACT_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_5_IFER_FACT_LEN                                   RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_5_IFMI_IFMI (RO) */
#define RBA_REG_LINFLEXD_5_IFMI_IFMI_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_5_IFMI_IFMI_LEN                                   RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_5_IFMR_IFM (RW) */
#define RBA_REG_LINFLEXD_5_IFMR_IFM_POS                                    RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_5_IFMR_IFM_LEN                                    RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_5_GCR_SR (RW) */
#define RBA_REG_LINFLEXD_5_GCR_SR_POS                                      RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_5_GCR_SR_LEN                                      RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_GCR_STOP (RW) */
#define RBA_REG_LINFLEXD_5_GCR_STOP_POS                                    RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_5_GCR_STOP_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_GCR_RDLIS (RW) */
#define RBA_REG_LINFLEXD_5_GCR_RDLIS_POS                                   RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_5_GCR_RDLIS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_GCR_TDLIS (RW) */
#define RBA_REG_LINFLEXD_5_GCR_TDLIS_POS                                   RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_5_GCR_TDLIS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_GCR_RDFBM (RW) */
#define RBA_REG_LINFLEXD_5_GCR_RDFBM_POS                                   RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_5_GCR_RDFBM_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_GCR_TDFBM (RW) */
#define RBA_REG_LINFLEXD_5_GCR_TDFBM_POS                                   RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_5_GCR_TDFBM_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_UARTPTO_PTO (RW) */
#define RBA_REG_LINFLEXD_5_UARTPTO_PTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_5_UARTPTO_PTO_LEN                                 RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_5_UARTCTO_CTO (RO) */
#define RBA_REG_LINFLEXD_5_UARTCTO_CTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_5_UARTCTO_CTO_LEN                                 RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_5_DMATXE_DTE (RW) */
#define RBA_REG_LINFLEXD_5_DMATXE_DTE_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_5_DMATXE_DTE_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_5_DMARXE_DRE (RW) */
#define RBA_REG_LINFLEXD_5_DMARXE_DRE_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_5_DMARXE_DRE_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_5_PTD_EN (RW) */
#define RBA_REG_LINFLEXD_5_PTD_EN_POS                                      RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_5_PTD_EN_LEN                                      RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_5_PTD_IFD (RW) */
#define RBA_REG_LINFLEXD_5_PTD_IFD_POS                                     RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_5_PTD_IFD_LEN                                     RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_6_LINCR1_INIT (RW) */
#define RBA_REG_LINFLEXD_6_LINCR1_INIT_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_6_LINCR1_INIT_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINCR1_SLEEP (RW) */
#define RBA_REG_LINFLEXD_6_LINCR1_SLEEP_POS                                RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_6_LINCR1_SLEEP_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINCR1_RBLM (RW) */
#define RBA_REG_LINFLEXD_6_LINCR1_RBLM_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_6_LINCR1_RBLM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINCR1_SSBL (RW) */
#define RBA_REG_LINFLEXD_6_LINCR1_SSBL_POS                                 RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_6_LINCR1_SSBL_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINCR1_MME (RW) */
#define RBA_REG_LINFLEXD_6_LINCR1_MME_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_6_LINCR1_MME_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINCR1_LBKM (RW) */
#define RBA_REG_LINFLEXD_6_LINCR1_LBKM_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_6_LINCR1_LBKM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINCR1_BF (RW) */
#define RBA_REG_LINFLEXD_6_LINCR1_BF_POS                                   RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_6_LINCR1_BF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINCR1_MBL (RW) */
#define RBA_REG_LINFLEXD_6_LINCR1_MBL_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_6_LINCR1_MBL_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_6_LINCR1_AUTOWU (RW) */
#define RBA_REG_LINFLEXD_6_LINCR1_AUTOWU_POS                               RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_6_LINCR1_AUTOWU_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINCR1_LASE (RW) */
#define RBA_REG_LINFLEXD_6_LINCR1_LASE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_6_LINCR1_LASE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINCR1_CFD (RW) */
#define RBA_REG_LINFLEXD_6_LINCR1_CFD_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_6_LINCR1_CFD_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINCR1_CCD (RW) */
#define RBA_REG_LINFLEXD_6_LINCR1_CCD_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_6_LINCR1_CCD_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINIER_HRIE (RW) */
#define RBA_REG_LINFLEXD_6_LINIER_HRIE_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_6_LINIER_HRIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINIER_DTIE (RW) */
#define RBA_REG_LINFLEXD_6_LINIER_DTIE_POS                                 RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_6_LINIER_DTIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINIER_DRIE (RW) */
#define RBA_REG_LINFLEXD_6_LINIER_DRIE_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_6_LINIER_DRIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINIER_DBEIE_TOIE (RW) */
#define RBA_REG_LINFLEXD_6_LINIER_DBEIE_TOIE_POS                           RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_6_LINIER_DBEIE_TOIE_LEN                           RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINIER_DBFIE (RW) */
#define RBA_REG_LINFLEXD_6_LINIER_DBFIE_POS                                RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_6_LINIER_DBFIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINIER_WUIE (RW) */
#define RBA_REG_LINFLEXD_6_LINIER_WUIE_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_6_LINIER_WUIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINIER_LSIE (RW) */
#define RBA_REG_LINFLEXD_6_LINIER_LSIE_POS                                 RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_6_LINIER_LSIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINIER_BOIE (RW) */
#define RBA_REG_LINFLEXD_6_LINIER_BOIE_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_6_LINIER_BOIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINIER_FEIE (RW) */
#define RBA_REG_LINFLEXD_6_LINIER_FEIE_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_6_LINIER_FEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINIER_HEIE (RW) */
#define RBA_REG_LINFLEXD_6_LINIER_HEIE_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_6_LINIER_HEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINIER_CEIE (RW) */
#define RBA_REG_LINFLEXD_6_LINIER_CEIE_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_6_LINIER_CEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINIER_BEIE (RW) */
#define RBA_REG_LINFLEXD_6_LINIER_BEIE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_6_LINIER_BEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINIER_OCIE (RW) */
#define RBA_REG_LINFLEXD_6_LINIER_OCIE_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_6_LINIER_OCIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINIER_SZIE (RW) */
#define RBA_REG_LINFLEXD_6_LINIER_SZIE_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_6_LINIER_SZIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINSR_HRF (W1C) */
#define RBA_REG_LINFLEXD_6_LINSR_HRF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_6_LINSR_HRF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINSR_DTF (W1C) */
#define RBA_REG_LINFLEXD_6_LINSR_DTF_POS                                   RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_6_LINSR_DTF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINSR_DRF (W1C) */
#define RBA_REG_LINFLEXD_6_LINSR_DRF_POS                                   RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_6_LINSR_DRF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINSR_DBEF (W1C) */
#define RBA_REG_LINFLEXD_6_LINSR_DBEF_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_6_LINSR_DBEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINSR_DBFF (W1C) */
#define RBA_REG_LINFLEXD_6_LINSR_DBFF_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_6_LINSR_DBFF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_6_LINSR_WUF_POS                                   RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_6_LINSR_WUF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINSR_RDI (RO) */
#define RBA_REG_LINFLEXD_6_LINSR_RDI_POS                                   RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_6_LINSR_RDI_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINSR_RXBUSY (RO) */
#define RBA_REG_LINFLEXD_6_LINSR_RXBUSY_POS                                RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_6_LINSR_RXBUSY_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINSR_DRBNE (W1C) */
#define RBA_REG_LINFLEXD_6_LINSR_DRBNE_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_6_LINSR_DRBNE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_6_LINSR_RMB_POS                                   RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_6_LINSR_RMB_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINSR_LINS (RO) */
#define RBA_REG_LINFLEXD_6_LINSR_LINS_POS                                  RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_6_LINSR_LINS_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_6_LINSR_RDC (RO) */
#define RBA_REG_LINFLEXD_6_LINSR_RDC_POS                                   RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_6_LINSR_RDC_LEN                                   RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_6_LINSR_AUTOSYNC_COMP (W1C) */
#define RBA_REG_LINFLEXD_6_LINSR_AUTOSYNC_COMP_POS                         RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_6_LINSR_AUTOSYNC_COMP_LEN                         RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINESR_NF (W1C) */
#define RBA_REG_LINFLEXD_6_LINESR_NF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_6_LINESR_NF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINESR_BOF (W1C) */
#define RBA_REG_LINFLEXD_6_LINESR_BOF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_6_LINESR_BOF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINESR_FEF (W1C) */
#define RBA_REG_LINFLEXD_6_LINESR_FEF_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_6_LINESR_FEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINESR_IDPEF (W1C) */
#define RBA_REG_LINFLEXD_6_LINESR_IDPEF_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_6_LINESR_IDPEF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINESR_SDEF (W1C) */
#define RBA_REG_LINFLEXD_6_LINESR_SDEF_POS                                 RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_6_LINESR_SDEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINESR_SFEF (W1C) */
#define RBA_REG_LINFLEXD_6_LINESR_SFEF_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_6_LINESR_SFEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINESR_CEF (W1C) */
#define RBA_REG_LINFLEXD_6_LINESR_CEF_POS                                  RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_6_LINESR_CEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINESR_BEF (W1C) */
#define RBA_REG_LINFLEXD_6_LINESR_BEF_POS                                  RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_6_LINESR_BEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINESR_OCF (W1C) */
#define RBA_REG_LINFLEXD_6_LINESR_OCF_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_6_LINESR_OCF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINESR_SZF (W1C) */
#define RBA_REG_LINFLEXD_6_LINESR_SZF_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_6_LINESR_SZF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTCR_UART (RW) */
#define RBA_REG_LINFLEXD_6_UARTCR_UART_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_6_UARTCR_UART_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTCR_WL0 (RW) */
#define RBA_REG_LINFLEXD_6_UARTCR_WL0_POS                                  RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_6_UARTCR_WL0_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTCR_PCE (RW) */
#define RBA_REG_LINFLEXD_6_UARTCR_PCE_POS                                  RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_6_UARTCR_PCE_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTCR_PC0 (RW) */
#define RBA_REG_LINFLEXD_6_UARTCR_PC0_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_6_UARTCR_PC0_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTCR_TXEN (RW) */
#define RBA_REG_LINFLEXD_6_UARTCR_TXEN_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_6_UARTCR_TXEN_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTCR_RXEN (RW) */
#define RBA_REG_LINFLEXD_6_UARTCR_RXEN_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_6_UARTCR_RXEN_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTCR_PC1 (RW) */
#define RBA_REG_LINFLEXD_6_UARTCR_PC1_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_6_UARTCR_PC1_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTCR_WL1 (RW) */
#define RBA_REG_LINFLEXD_6_UARTCR_WL1_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_6_UARTCR_WL1_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTCR_TFBM (RW) */
#define RBA_REG_LINFLEXD_6_UARTCR_TFBM_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_6_UARTCR_TFBM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTCR_RFBM (RW) */
#define RBA_REG_LINFLEXD_6_UARTCR_RFBM_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_6_UARTCR_RFBM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTCR_RDFL_RFC (RW) */
#define RBA_REG_LINFLEXD_6_UARTCR_RDFL_RFC_POS                             RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_6_UARTCR_RDFL_RFC_LEN                             RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_6_UARTCR_TDFL_TFC (RW) */
#define RBA_REG_LINFLEXD_6_UARTCR_TDFL_TFC_POS                             RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_6_UARTCR_TDFL_TFC_LEN                             RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_6_UARTCR_WLS (RW) */
#define RBA_REG_LINFLEXD_6_UARTCR_WLS_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_6_UARTCR_WLS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTCR_SBUR (RW) */
#define RBA_REG_LINFLEXD_6_UARTCR_SBUR_POS                                 RBA_REG_LINFLEXD_UL(17)
#define RBA_REG_LINFLEXD_6_UARTCR_SBUR_LEN                                 RBA_REG_LINFLEXD_UL(2)

/* RBA_REG_LINFLEXD_6_UARTCR_DTU_PCETX (RW) */
#define RBA_REG_LINFLEXD_6_UARTCR_DTU_PCETX_POS                            RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_6_UARTCR_DTU_PCETX_LEN                            RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTCR_NEF (RW) */
#define RBA_REG_LINFLEXD_6_UARTCR_NEF_POS                                  RBA_REG_LINFLEXD_UL(20)
#define RBA_REG_LINFLEXD_6_UARTCR_NEF_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_6_UARTCR_ROSE (RW) */
#define RBA_REG_LINFLEXD_6_UARTCR_ROSE_POS                                 RBA_REG_LINFLEXD_UL(23)
#define RBA_REG_LINFLEXD_6_UARTCR_ROSE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTCR_OSR (RW) */
#define RBA_REG_LINFLEXD_6_UARTCR_OSR_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_6_UARTCR_OSR_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_6_UARTCR_CSP (RW) */
#define RBA_REG_LINFLEXD_6_UARTCR_CSP_POS                                  RBA_REG_LINFLEXD_UL(28)
#define RBA_REG_LINFLEXD_6_UARTCR_CSP_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_6_UARTCR_MIS (RW) */
#define RBA_REG_LINFLEXD_6_UARTCR_MIS_POS                                  RBA_REG_LINFLEXD_UL(31)
#define RBA_REG_LINFLEXD_6_UARTCR_MIS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTSR_NF (W1C) */
#define RBA_REG_LINFLEXD_6_UARTSR_NF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_6_UARTSR_NF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTSR_DTF_TFF (RW) */
#define RBA_REG_LINFLEXD_6_UARTSR_DTF_TFF_POS                              RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_6_UARTSR_DTF_TFF_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTSR_DRF_RFE (RW) */
#define RBA_REG_LINFLEXD_6_UARTSR_DRF_RFE_POS                              RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_6_UARTSR_DRF_RFE_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTSR_TO (W1C) */
#define RBA_REG_LINFLEXD_6_UARTSR_TO_POS                                   RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_6_UARTSR_TO_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTSR_RFNE (RO) */
#define RBA_REG_LINFLEXD_6_UARTSR_RFNE_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_6_UARTSR_RFNE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_6_UARTSR_WUF_POS                                  RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_6_UARTSR_WUF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTSR_RDI (W1C) */
#define RBA_REG_LINFLEXD_6_UARTSR_RDI_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_6_UARTSR_RDI_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTSR_BOF (W1C) */
#define RBA_REG_LINFLEXD_6_UARTSR_BOF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_6_UARTSR_BOF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTSR_FEF (W1C) */
#define RBA_REG_LINFLEXD_6_UARTSR_FEF_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_6_UARTSR_FEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_6_UARTSR_RMB_POS                                  RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_6_UARTSR_RMB_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTSR_PE (W1C) */
#define RBA_REG_LINFLEXD_6_UARTSR_PE_POS                                   RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_6_UARTSR_PE_LEN                                   RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_6_UARTSR_OCF (W1C) */
#define RBA_REG_LINFLEXD_6_UARTSR_OCF_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_6_UARTSR_OCF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTSR_SZF (W1C) */
#define RBA_REG_LINFLEXD_6_UARTSR_SZF_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_6_UARTSR_SZF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINTCSR_CNT (RO) */
#define RBA_REG_LINFLEXD_6_LINTCSR_CNT_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_6_LINTCSR_CNT_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_6_LINTCSR_TOCE (RW) */
#define RBA_REG_LINFLEXD_6_LINTCSR_TOCE_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_6_LINTCSR_TOCE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINTCSR_IOT (RW) */
#define RBA_REG_LINFLEXD_6_LINTCSR_IOT_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_6_LINTCSR_IOT_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINTCSR_MODE (RW) */
#define RBA_REG_LINFLEXD_6_LINTCSR_MODE_POS                                RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_6_LINTCSR_MODE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINOCR_OC1 (RW) */
#define RBA_REG_LINFLEXD_6_LINOCR_OC1_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_6_LINOCR_OC1_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_6_LINOCR_OC2 (RW) */
#define RBA_REG_LINFLEXD_6_LINOCR_OC2_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_6_LINOCR_OC2_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_6_LINTOCR_HTO (RW) */
#define RBA_REG_LINFLEXD_6_LINTOCR_HTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_6_LINTOCR_HTO_LEN                                 RBA_REG_LINFLEXD_UL(7)

/* RBA_REG_LINFLEXD_6_LINTOCR_RTO (RW) */
#define RBA_REG_LINFLEXD_6_LINTOCR_RTO_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_6_LINTOCR_RTO_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_6_LINFBRR_FBR (RW) */
#define RBA_REG_LINFLEXD_6_LINFBRR_FBR_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_6_LINFBRR_FBR_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_6_LINIBRR_IBR (RW) */
#define RBA_REG_LINFLEXD_6_LINIBRR_IBR_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_6_LINIBRR_IBR_LEN                                 RBA_REG_LINFLEXD_UL(20)

/* RBA_REG_LINFLEXD_6_LINCFR_CF (RW) */
#define RBA_REG_LINFLEXD_6_LINCFR_CF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_6_LINCFR_CF_LEN                                   RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_6_LINCR2_HTRQ (RW) */
#define RBA_REG_LINFLEXD_6_LINCR2_HTRQ_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_6_LINCR2_HTRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINCR2_ABRQ (RW) */
#define RBA_REG_LINFLEXD_6_LINCR2_ABRQ_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_6_LINCR2_ABRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINCR2_DTRQ (RW) */
#define RBA_REG_LINFLEXD_6_LINCR2_DTRQ_POS                                 RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_6_LINCR2_DTRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINCR2_DDRQ (RW) */
#define RBA_REG_LINFLEXD_6_LINCR2_DDRQ_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_6_LINCR2_DDRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINCR2_WURQ (RW) */
#define RBA_REG_LINFLEXD_6_LINCR2_WURQ_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_6_LINCR2_WURQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINCR2_IOPE (RW) */
#define RBA_REG_LINFLEXD_6_LINCR2_IOPE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_6_LINCR2_IOPE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINCR2_IOBE (RW) */
#define RBA_REG_LINFLEXD_6_LINCR2_IOBE_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_6_LINCR2_IOBE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_LINCR2_TBDE (RW) */
#define RBA_REG_LINFLEXD_6_LINCR2_TBDE_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_6_LINCR2_TBDE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_BIDR_ID (RW) */
#define RBA_REG_LINFLEXD_6_BIDR_ID_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_6_BIDR_ID_LEN                                     RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_6_BIDR_CCS (RW) */
#define RBA_REG_LINFLEXD_6_BIDR_CCS_POS                                    RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_6_BIDR_CCS_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_BIDR_DIR (RW) */
#define RBA_REG_LINFLEXD_6_BIDR_DIR_POS                                    RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_6_BIDR_DIR_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_BIDR_DFL (RW) */
#define RBA_REG_LINFLEXD_6_BIDR_DFL_POS                                    RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_6_BIDR_DFL_LEN                                    RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_6_BDRL_DATA0 (RW) */
#define RBA_REG_LINFLEXD_6_BDRL_DATA0_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_6_BDRL_DATA0_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_6_BDRL_DATA1 (RW) */
#define RBA_REG_LINFLEXD_6_BDRL_DATA1_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_6_BDRL_DATA1_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_6_BDRL_DATA2 (RW) */
#define RBA_REG_LINFLEXD_6_BDRL_DATA2_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_6_BDRL_DATA2_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_6_BDRL_DATA3 (RW) */
#define RBA_REG_LINFLEXD_6_BDRL_DATA3_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_6_BDRL_DATA3_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_6_BDRM_DATA4 (RW) */
#define RBA_REG_LINFLEXD_6_BDRM_DATA4_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_6_BDRM_DATA4_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_6_BDRM_DATA5 (RW) */
#define RBA_REG_LINFLEXD_6_BDRM_DATA5_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_6_BDRM_DATA5_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_6_BDRM_DATA6 (RW) */
#define RBA_REG_LINFLEXD_6_BDRM_DATA6_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_6_BDRM_DATA6_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_6_BDRM_DATA7 (RW) */
#define RBA_REG_LINFLEXD_6_BDRM_DATA7_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_6_BDRM_DATA7_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_6_IFER_FACT (RW) */
#define RBA_REG_LINFLEXD_6_IFER_FACT_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_6_IFER_FACT_LEN                                   RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_6_IFMI_IFMI (RO) */
#define RBA_REG_LINFLEXD_6_IFMI_IFMI_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_6_IFMI_IFMI_LEN                                   RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_6_IFMR_IFM (RW) */
#define RBA_REG_LINFLEXD_6_IFMR_IFM_POS                                    RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_6_IFMR_IFM_LEN                                    RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_6_GCR_SR (RW) */
#define RBA_REG_LINFLEXD_6_GCR_SR_POS                                      RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_6_GCR_SR_LEN                                      RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_GCR_STOP (RW) */
#define RBA_REG_LINFLEXD_6_GCR_STOP_POS                                    RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_6_GCR_STOP_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_GCR_RDLIS (RW) */
#define RBA_REG_LINFLEXD_6_GCR_RDLIS_POS                                   RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_6_GCR_RDLIS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_GCR_TDLIS (RW) */
#define RBA_REG_LINFLEXD_6_GCR_TDLIS_POS                                   RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_6_GCR_TDLIS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_GCR_RDFBM (RW) */
#define RBA_REG_LINFLEXD_6_GCR_RDFBM_POS                                   RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_6_GCR_RDFBM_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_GCR_TDFBM (RW) */
#define RBA_REG_LINFLEXD_6_GCR_TDFBM_POS                                   RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_6_GCR_TDFBM_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_UARTPTO_PTO (RW) */
#define RBA_REG_LINFLEXD_6_UARTPTO_PTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_6_UARTPTO_PTO_LEN                                 RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_6_UARTCTO_CTO (RO) */
#define RBA_REG_LINFLEXD_6_UARTCTO_CTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_6_UARTCTO_CTO_LEN                                 RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_6_DMATXE_DTE (RW) */
#define RBA_REG_LINFLEXD_6_DMATXE_DTE_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_6_DMATXE_DTE_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_6_DMARXE_DRE (RW) */
#define RBA_REG_LINFLEXD_6_DMARXE_DRE_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_6_DMARXE_DRE_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_6_PTD_EN (RW) */
#define RBA_REG_LINFLEXD_6_PTD_EN_POS                                      RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_6_PTD_EN_LEN                                      RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_6_PTD_IFD (RW) */
#define RBA_REG_LINFLEXD_6_PTD_IFD_POS                                     RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_6_PTD_IFD_LEN                                     RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_7_LINCR1_INIT (RW) */
#define RBA_REG_LINFLEXD_7_LINCR1_INIT_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_7_LINCR1_INIT_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINCR1_SLEEP (RW) */
#define RBA_REG_LINFLEXD_7_LINCR1_SLEEP_POS                                RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_7_LINCR1_SLEEP_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINCR1_RBLM (RW) */
#define RBA_REG_LINFLEXD_7_LINCR1_RBLM_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_7_LINCR1_RBLM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINCR1_SSBL (RW) */
#define RBA_REG_LINFLEXD_7_LINCR1_SSBL_POS                                 RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_7_LINCR1_SSBL_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINCR1_MME (RW) */
#define RBA_REG_LINFLEXD_7_LINCR1_MME_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_7_LINCR1_MME_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINCR1_LBKM (RW) */
#define RBA_REG_LINFLEXD_7_LINCR1_LBKM_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_7_LINCR1_LBKM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINCR1_BF (RW) */
#define RBA_REG_LINFLEXD_7_LINCR1_BF_POS                                   RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_7_LINCR1_BF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINCR1_MBL (RW) */
#define RBA_REG_LINFLEXD_7_LINCR1_MBL_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_7_LINCR1_MBL_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_7_LINCR1_AUTOWU (RW) */
#define RBA_REG_LINFLEXD_7_LINCR1_AUTOWU_POS                               RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_7_LINCR1_AUTOWU_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINCR1_LASE (RW) */
#define RBA_REG_LINFLEXD_7_LINCR1_LASE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_7_LINCR1_LASE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINCR1_CFD (RW) */
#define RBA_REG_LINFLEXD_7_LINCR1_CFD_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_7_LINCR1_CFD_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINCR1_CCD (RW) */
#define RBA_REG_LINFLEXD_7_LINCR1_CCD_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_7_LINCR1_CCD_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINIER_HRIE (RW) */
#define RBA_REG_LINFLEXD_7_LINIER_HRIE_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_7_LINIER_HRIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINIER_DTIE (RW) */
#define RBA_REG_LINFLEXD_7_LINIER_DTIE_POS                                 RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_7_LINIER_DTIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINIER_DRIE (RW) */
#define RBA_REG_LINFLEXD_7_LINIER_DRIE_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_7_LINIER_DRIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINIER_DBEIE_TOIE (RW) */
#define RBA_REG_LINFLEXD_7_LINIER_DBEIE_TOIE_POS                           RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_7_LINIER_DBEIE_TOIE_LEN                           RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINIER_DBFIE (RW) */
#define RBA_REG_LINFLEXD_7_LINIER_DBFIE_POS                                RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_7_LINIER_DBFIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINIER_WUIE (RW) */
#define RBA_REG_LINFLEXD_7_LINIER_WUIE_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_7_LINIER_WUIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINIER_LSIE (RW) */
#define RBA_REG_LINFLEXD_7_LINIER_LSIE_POS                                 RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_7_LINIER_LSIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINIER_BOIE (RW) */
#define RBA_REG_LINFLEXD_7_LINIER_BOIE_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_7_LINIER_BOIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINIER_FEIE (RW) */
#define RBA_REG_LINFLEXD_7_LINIER_FEIE_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_7_LINIER_FEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINIER_HEIE (RW) */
#define RBA_REG_LINFLEXD_7_LINIER_HEIE_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_7_LINIER_HEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINIER_CEIE (RW) */
#define RBA_REG_LINFLEXD_7_LINIER_CEIE_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_7_LINIER_CEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINIER_BEIE (RW) */
#define RBA_REG_LINFLEXD_7_LINIER_BEIE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_7_LINIER_BEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINIER_OCIE (RW) */
#define RBA_REG_LINFLEXD_7_LINIER_OCIE_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_7_LINIER_OCIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINIER_SZIE (RW) */
#define RBA_REG_LINFLEXD_7_LINIER_SZIE_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_7_LINIER_SZIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINSR_HRF (W1C) */
#define RBA_REG_LINFLEXD_7_LINSR_HRF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_7_LINSR_HRF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINSR_DTF (W1C) */
#define RBA_REG_LINFLEXD_7_LINSR_DTF_POS                                   RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_7_LINSR_DTF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINSR_DRF (W1C) */
#define RBA_REG_LINFLEXD_7_LINSR_DRF_POS                                   RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_7_LINSR_DRF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINSR_DBEF (W1C) */
#define RBA_REG_LINFLEXD_7_LINSR_DBEF_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_7_LINSR_DBEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINSR_DBFF (W1C) */
#define RBA_REG_LINFLEXD_7_LINSR_DBFF_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_7_LINSR_DBFF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_7_LINSR_WUF_POS                                   RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_7_LINSR_WUF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINSR_RDI (RO) */
#define RBA_REG_LINFLEXD_7_LINSR_RDI_POS                                   RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_7_LINSR_RDI_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINSR_RXBUSY (RO) */
#define RBA_REG_LINFLEXD_7_LINSR_RXBUSY_POS                                RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_7_LINSR_RXBUSY_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINSR_DRBNE (W1C) */
#define RBA_REG_LINFLEXD_7_LINSR_DRBNE_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_7_LINSR_DRBNE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_7_LINSR_RMB_POS                                   RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_7_LINSR_RMB_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINSR_LINS (RO) */
#define RBA_REG_LINFLEXD_7_LINSR_LINS_POS                                  RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_7_LINSR_LINS_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_7_LINSR_RDC (RO) */
#define RBA_REG_LINFLEXD_7_LINSR_RDC_POS                                   RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_7_LINSR_RDC_LEN                                   RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_7_LINSR_AUTOSYNC_COMP (W1C) */
#define RBA_REG_LINFLEXD_7_LINSR_AUTOSYNC_COMP_POS                         RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_7_LINSR_AUTOSYNC_COMP_LEN                         RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINESR_NF (W1C) */
#define RBA_REG_LINFLEXD_7_LINESR_NF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_7_LINESR_NF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINESR_BOF (W1C) */
#define RBA_REG_LINFLEXD_7_LINESR_BOF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_7_LINESR_BOF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINESR_FEF (W1C) */
#define RBA_REG_LINFLEXD_7_LINESR_FEF_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_7_LINESR_FEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINESR_IDPEF (W1C) */
#define RBA_REG_LINFLEXD_7_LINESR_IDPEF_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_7_LINESR_IDPEF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINESR_SDEF (W1C) */
#define RBA_REG_LINFLEXD_7_LINESR_SDEF_POS                                 RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_7_LINESR_SDEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINESR_SFEF (W1C) */
#define RBA_REG_LINFLEXD_7_LINESR_SFEF_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_7_LINESR_SFEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINESR_CEF (W1C) */
#define RBA_REG_LINFLEXD_7_LINESR_CEF_POS                                  RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_7_LINESR_CEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINESR_BEF (W1C) */
#define RBA_REG_LINFLEXD_7_LINESR_BEF_POS                                  RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_7_LINESR_BEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINESR_OCF (W1C) */
#define RBA_REG_LINFLEXD_7_LINESR_OCF_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_7_LINESR_OCF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINESR_SZF (W1C) */
#define RBA_REG_LINFLEXD_7_LINESR_SZF_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_7_LINESR_SZF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTCR_UART (RW) */
#define RBA_REG_LINFLEXD_7_UARTCR_UART_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_7_UARTCR_UART_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTCR_WL0 (RW) */
#define RBA_REG_LINFLEXD_7_UARTCR_WL0_POS                                  RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_7_UARTCR_WL0_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTCR_PCE (RW) */
#define RBA_REG_LINFLEXD_7_UARTCR_PCE_POS                                  RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_7_UARTCR_PCE_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTCR_PC0 (RW) */
#define RBA_REG_LINFLEXD_7_UARTCR_PC0_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_7_UARTCR_PC0_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTCR_TXEN (RW) */
#define RBA_REG_LINFLEXD_7_UARTCR_TXEN_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_7_UARTCR_TXEN_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTCR_RXEN (RW) */
#define RBA_REG_LINFLEXD_7_UARTCR_RXEN_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_7_UARTCR_RXEN_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTCR_PC1 (RW) */
#define RBA_REG_LINFLEXD_7_UARTCR_PC1_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_7_UARTCR_PC1_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTCR_WL1 (RW) */
#define RBA_REG_LINFLEXD_7_UARTCR_WL1_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_7_UARTCR_WL1_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTCR_TFBM (RW) */
#define RBA_REG_LINFLEXD_7_UARTCR_TFBM_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_7_UARTCR_TFBM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTCR_RFBM (RW) */
#define RBA_REG_LINFLEXD_7_UARTCR_RFBM_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_7_UARTCR_RFBM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTCR_RDFL_RFC (RW) */
#define RBA_REG_LINFLEXD_7_UARTCR_RDFL_RFC_POS                             RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_7_UARTCR_RDFL_RFC_LEN                             RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_7_UARTCR_TDFL_TFC (RW) */
#define RBA_REG_LINFLEXD_7_UARTCR_TDFL_TFC_POS                             RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_7_UARTCR_TDFL_TFC_LEN                             RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_7_UARTCR_WLS (RW) */
#define RBA_REG_LINFLEXD_7_UARTCR_WLS_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_7_UARTCR_WLS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTCR_SBUR (RW) */
#define RBA_REG_LINFLEXD_7_UARTCR_SBUR_POS                                 RBA_REG_LINFLEXD_UL(17)
#define RBA_REG_LINFLEXD_7_UARTCR_SBUR_LEN                                 RBA_REG_LINFLEXD_UL(2)

/* RBA_REG_LINFLEXD_7_UARTCR_DTU_PCETX (RW) */
#define RBA_REG_LINFLEXD_7_UARTCR_DTU_PCETX_POS                            RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_7_UARTCR_DTU_PCETX_LEN                            RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTCR_NEF (RW) */
#define RBA_REG_LINFLEXD_7_UARTCR_NEF_POS                                  RBA_REG_LINFLEXD_UL(20)
#define RBA_REG_LINFLEXD_7_UARTCR_NEF_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_7_UARTCR_ROSE (RW) */
#define RBA_REG_LINFLEXD_7_UARTCR_ROSE_POS                                 RBA_REG_LINFLEXD_UL(23)
#define RBA_REG_LINFLEXD_7_UARTCR_ROSE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTCR_OSR (RW) */
#define RBA_REG_LINFLEXD_7_UARTCR_OSR_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_7_UARTCR_OSR_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_7_UARTCR_CSP (RW) */
#define RBA_REG_LINFLEXD_7_UARTCR_CSP_POS                                  RBA_REG_LINFLEXD_UL(28)
#define RBA_REG_LINFLEXD_7_UARTCR_CSP_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_7_UARTCR_MIS (RW) */
#define RBA_REG_LINFLEXD_7_UARTCR_MIS_POS                                  RBA_REG_LINFLEXD_UL(31)
#define RBA_REG_LINFLEXD_7_UARTCR_MIS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTSR_NF (W1C) */
#define RBA_REG_LINFLEXD_7_UARTSR_NF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_7_UARTSR_NF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTSR_DTF_TFF (RW) */
#define RBA_REG_LINFLEXD_7_UARTSR_DTF_TFF_POS                              RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_7_UARTSR_DTF_TFF_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTSR_DRF_RFE (RW) */
#define RBA_REG_LINFLEXD_7_UARTSR_DRF_RFE_POS                              RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_7_UARTSR_DRF_RFE_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTSR_TO (W1C) */
#define RBA_REG_LINFLEXD_7_UARTSR_TO_POS                                   RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_7_UARTSR_TO_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTSR_RFNE (RO) */
#define RBA_REG_LINFLEXD_7_UARTSR_RFNE_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_7_UARTSR_RFNE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_7_UARTSR_WUF_POS                                  RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_7_UARTSR_WUF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTSR_RDI (W1C) */
#define RBA_REG_LINFLEXD_7_UARTSR_RDI_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_7_UARTSR_RDI_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTSR_BOF (W1C) */
#define RBA_REG_LINFLEXD_7_UARTSR_BOF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_7_UARTSR_BOF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTSR_FEF (W1C) */
#define RBA_REG_LINFLEXD_7_UARTSR_FEF_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_7_UARTSR_FEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_7_UARTSR_RMB_POS                                  RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_7_UARTSR_RMB_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTSR_PE (W1C) */
#define RBA_REG_LINFLEXD_7_UARTSR_PE_POS                                   RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_7_UARTSR_PE_LEN                                   RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_7_UARTSR_OCF (W1C) */
#define RBA_REG_LINFLEXD_7_UARTSR_OCF_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_7_UARTSR_OCF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTSR_SZF (W1C) */
#define RBA_REG_LINFLEXD_7_UARTSR_SZF_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_7_UARTSR_SZF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINTCSR_CNT (RO) */
#define RBA_REG_LINFLEXD_7_LINTCSR_CNT_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_7_LINTCSR_CNT_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_7_LINTCSR_TOCE (RW) */
#define RBA_REG_LINFLEXD_7_LINTCSR_TOCE_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_7_LINTCSR_TOCE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINTCSR_IOT (RW) */
#define RBA_REG_LINFLEXD_7_LINTCSR_IOT_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_7_LINTCSR_IOT_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINTCSR_MODE (RW) */
#define RBA_REG_LINFLEXD_7_LINTCSR_MODE_POS                                RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_7_LINTCSR_MODE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINOCR_OC1 (RW) */
#define RBA_REG_LINFLEXD_7_LINOCR_OC1_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_7_LINOCR_OC1_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_7_LINOCR_OC2 (RW) */
#define RBA_REG_LINFLEXD_7_LINOCR_OC2_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_7_LINOCR_OC2_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_7_LINTOCR_HTO (RW) */
#define RBA_REG_LINFLEXD_7_LINTOCR_HTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_7_LINTOCR_HTO_LEN                                 RBA_REG_LINFLEXD_UL(7)

/* RBA_REG_LINFLEXD_7_LINTOCR_RTO (RW) */
#define RBA_REG_LINFLEXD_7_LINTOCR_RTO_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_7_LINTOCR_RTO_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_7_LINFBRR_FBR (RW) */
#define RBA_REG_LINFLEXD_7_LINFBRR_FBR_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_7_LINFBRR_FBR_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_7_LINIBRR_IBR (RW) */
#define RBA_REG_LINFLEXD_7_LINIBRR_IBR_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_7_LINIBRR_IBR_LEN                                 RBA_REG_LINFLEXD_UL(20)

/* RBA_REG_LINFLEXD_7_LINCFR_CF (RW) */
#define RBA_REG_LINFLEXD_7_LINCFR_CF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_7_LINCFR_CF_LEN                                   RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_7_LINCR2_HTRQ (RW) */
#define RBA_REG_LINFLEXD_7_LINCR2_HTRQ_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_7_LINCR2_HTRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINCR2_ABRQ (RW) */
#define RBA_REG_LINFLEXD_7_LINCR2_ABRQ_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_7_LINCR2_ABRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINCR2_DTRQ (RW) */
#define RBA_REG_LINFLEXD_7_LINCR2_DTRQ_POS                                 RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_7_LINCR2_DTRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINCR2_DDRQ (RW) */
#define RBA_REG_LINFLEXD_7_LINCR2_DDRQ_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_7_LINCR2_DDRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINCR2_WURQ (RW) */
#define RBA_REG_LINFLEXD_7_LINCR2_WURQ_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_7_LINCR2_WURQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINCR2_IOPE (RW) */
#define RBA_REG_LINFLEXD_7_LINCR2_IOPE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_7_LINCR2_IOPE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINCR2_IOBE (RW) */
#define RBA_REG_LINFLEXD_7_LINCR2_IOBE_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_7_LINCR2_IOBE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_LINCR2_TBDE (RW) */
#define RBA_REG_LINFLEXD_7_LINCR2_TBDE_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_7_LINCR2_TBDE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_BIDR_ID (RW) */
#define RBA_REG_LINFLEXD_7_BIDR_ID_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_7_BIDR_ID_LEN                                     RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_7_BIDR_CCS (RW) */
#define RBA_REG_LINFLEXD_7_BIDR_CCS_POS                                    RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_7_BIDR_CCS_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_BIDR_DIR (RW) */
#define RBA_REG_LINFLEXD_7_BIDR_DIR_POS                                    RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_7_BIDR_DIR_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_BIDR_DFL (RW) */
#define RBA_REG_LINFLEXD_7_BIDR_DFL_POS                                    RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_7_BIDR_DFL_LEN                                    RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_7_BDRL_DATA0 (RW) */
#define RBA_REG_LINFLEXD_7_BDRL_DATA0_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_7_BDRL_DATA0_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_7_BDRL_DATA1 (RW) */
#define RBA_REG_LINFLEXD_7_BDRL_DATA1_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_7_BDRL_DATA1_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_7_BDRL_DATA2 (RW) */
#define RBA_REG_LINFLEXD_7_BDRL_DATA2_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_7_BDRL_DATA2_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_7_BDRL_DATA3 (RW) */
#define RBA_REG_LINFLEXD_7_BDRL_DATA3_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_7_BDRL_DATA3_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_7_BDRM_DATA4 (RW) */
#define RBA_REG_LINFLEXD_7_BDRM_DATA4_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_7_BDRM_DATA4_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_7_BDRM_DATA5 (RW) */
#define RBA_REG_LINFLEXD_7_BDRM_DATA5_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_7_BDRM_DATA5_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_7_BDRM_DATA6 (RW) */
#define RBA_REG_LINFLEXD_7_BDRM_DATA6_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_7_BDRM_DATA6_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_7_BDRM_DATA7 (RW) */
#define RBA_REG_LINFLEXD_7_BDRM_DATA7_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_7_BDRM_DATA7_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_7_IFER_FACT (RW) */
#define RBA_REG_LINFLEXD_7_IFER_FACT_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_7_IFER_FACT_LEN                                   RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_7_IFMI_IFMI (RO) */
#define RBA_REG_LINFLEXD_7_IFMI_IFMI_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_7_IFMI_IFMI_LEN                                   RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_7_IFMR_IFM (RW) */
#define RBA_REG_LINFLEXD_7_IFMR_IFM_POS                                    RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_7_IFMR_IFM_LEN                                    RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_7_GCR_SR (RW) */
#define RBA_REG_LINFLEXD_7_GCR_SR_POS                                      RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_7_GCR_SR_LEN                                      RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_GCR_STOP (RW) */
#define RBA_REG_LINFLEXD_7_GCR_STOP_POS                                    RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_7_GCR_STOP_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_GCR_RDLIS (RW) */
#define RBA_REG_LINFLEXD_7_GCR_RDLIS_POS                                   RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_7_GCR_RDLIS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_GCR_TDLIS (RW) */
#define RBA_REG_LINFLEXD_7_GCR_TDLIS_POS                                   RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_7_GCR_TDLIS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_GCR_RDFBM (RW) */
#define RBA_REG_LINFLEXD_7_GCR_RDFBM_POS                                   RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_7_GCR_RDFBM_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_GCR_TDFBM (RW) */
#define RBA_REG_LINFLEXD_7_GCR_TDFBM_POS                                   RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_7_GCR_TDFBM_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_UARTPTO_PTO (RW) */
#define RBA_REG_LINFLEXD_7_UARTPTO_PTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_7_UARTPTO_PTO_LEN                                 RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_7_UARTCTO_CTO (RO) */
#define RBA_REG_LINFLEXD_7_UARTCTO_CTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_7_UARTCTO_CTO_LEN                                 RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_7_DMATXE_DTE (RW) */
#define RBA_REG_LINFLEXD_7_DMATXE_DTE_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_7_DMATXE_DTE_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_7_DMARXE_DRE (RW) */
#define RBA_REG_LINFLEXD_7_DMARXE_DRE_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_7_DMARXE_DRE_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_7_PTD_EN (RW) */
#define RBA_REG_LINFLEXD_7_PTD_EN_POS                                      RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_7_PTD_EN_LEN                                      RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_7_PTD_IFD (RW) */
#define RBA_REG_LINFLEXD_7_PTD_IFD_POS                                     RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_7_PTD_IFD_LEN                                     RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_15_LINCR1_INIT (RW) */
#define RBA_REG_LINFLEXD_15_LINCR1_INIT_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_15_LINCR1_INIT_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINCR1_SLEEP (RW) */
#define RBA_REG_LINFLEXD_15_LINCR1_SLEEP_POS                               RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_15_LINCR1_SLEEP_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINCR1_RBLM (RW) */
#define RBA_REG_LINFLEXD_15_LINCR1_RBLM_POS                                RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_15_LINCR1_RBLM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINCR1_SSBL (RW) */
#define RBA_REG_LINFLEXD_15_LINCR1_SSBL_POS                                RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_15_LINCR1_SSBL_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINCR1_MME (RW) */
#define RBA_REG_LINFLEXD_15_LINCR1_MME_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_15_LINCR1_MME_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINCR1_LBKM (RW) */
#define RBA_REG_LINFLEXD_15_LINCR1_LBKM_POS                                RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_15_LINCR1_LBKM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINCR1_BF (RW) */
#define RBA_REG_LINFLEXD_15_LINCR1_BF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_15_LINCR1_BF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINCR1_MBL (RW) */
#define RBA_REG_LINFLEXD_15_LINCR1_MBL_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_15_LINCR1_MBL_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_15_LINCR1_AUTOWU (RW) */
#define RBA_REG_LINFLEXD_15_LINCR1_AUTOWU_POS                              RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_15_LINCR1_AUTOWU_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINCR1_LASE (RW) */
#define RBA_REG_LINFLEXD_15_LINCR1_LASE_POS                                RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_15_LINCR1_LASE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINCR1_CFD (RW) */
#define RBA_REG_LINFLEXD_15_LINCR1_CFD_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_15_LINCR1_CFD_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINCR1_CCD (RW) */
#define RBA_REG_LINFLEXD_15_LINCR1_CCD_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_15_LINCR1_CCD_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINIER_HRIE (RW) */
#define RBA_REG_LINFLEXD_15_LINIER_HRIE_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_15_LINIER_HRIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINIER_DTIE (RW) */
#define RBA_REG_LINFLEXD_15_LINIER_DTIE_POS                                RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_15_LINIER_DTIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINIER_DRIE (RW) */
#define RBA_REG_LINFLEXD_15_LINIER_DRIE_POS                                RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_15_LINIER_DRIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINIER_DBEIE_TOIE (RW) */
#define RBA_REG_LINFLEXD_15_LINIER_DBEIE_TOIE_POS                          RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_15_LINIER_DBEIE_TOIE_LEN                          RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINIER_DBFIE (RW) */
#define RBA_REG_LINFLEXD_15_LINIER_DBFIE_POS                               RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_15_LINIER_DBFIE_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINIER_WUIE (RW) */
#define RBA_REG_LINFLEXD_15_LINIER_WUIE_POS                                RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_15_LINIER_WUIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINIER_LSIE (RW) */
#define RBA_REG_LINFLEXD_15_LINIER_LSIE_POS                                RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_15_LINIER_LSIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINIER_BOIE (RW) */
#define RBA_REG_LINFLEXD_15_LINIER_BOIE_POS                                RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_15_LINIER_BOIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINIER_FEIE (RW) */
#define RBA_REG_LINFLEXD_15_LINIER_FEIE_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_15_LINIER_FEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINIER_HEIE (RW) */
#define RBA_REG_LINFLEXD_15_LINIER_HEIE_POS                                RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_15_LINIER_HEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINIER_CEIE (RW) */
#define RBA_REG_LINFLEXD_15_LINIER_CEIE_POS                                RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_15_LINIER_CEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINIER_BEIE (RW) */
#define RBA_REG_LINFLEXD_15_LINIER_BEIE_POS                                RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_15_LINIER_BEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINIER_OCIE (RW) */
#define RBA_REG_LINFLEXD_15_LINIER_OCIE_POS                                RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_15_LINIER_OCIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINIER_SZIE (RW) */
#define RBA_REG_LINFLEXD_15_LINIER_SZIE_POS                                RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_15_LINIER_SZIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINSR_HRF (W1C) */
#define RBA_REG_LINFLEXD_15_LINSR_HRF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_15_LINSR_HRF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINSR_DTF (W1C) */
#define RBA_REG_LINFLEXD_15_LINSR_DTF_POS                                  RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_15_LINSR_DTF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINSR_DRF (W1C) */
#define RBA_REG_LINFLEXD_15_LINSR_DRF_POS                                  RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_15_LINSR_DRF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINSR_DBEF (W1C) */
#define RBA_REG_LINFLEXD_15_LINSR_DBEF_POS                                 RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_15_LINSR_DBEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINSR_DBFF (W1C) */
#define RBA_REG_LINFLEXD_15_LINSR_DBFF_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_15_LINSR_DBFF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_15_LINSR_WUF_POS                                  RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_15_LINSR_WUF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINSR_RDI (RO) */
#define RBA_REG_LINFLEXD_15_LINSR_RDI_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_15_LINSR_RDI_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINSR_RXBUSY (RO) */
#define RBA_REG_LINFLEXD_15_LINSR_RXBUSY_POS                               RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_15_LINSR_RXBUSY_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINSR_DRBNE (W1C) */
#define RBA_REG_LINFLEXD_15_LINSR_DRBNE_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_15_LINSR_DRBNE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_15_LINSR_RMB_POS                                  RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_15_LINSR_RMB_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINSR_LINS (RO) */
#define RBA_REG_LINFLEXD_15_LINSR_LINS_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_15_LINSR_LINS_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_15_LINSR_RDC (RO) */
#define RBA_REG_LINFLEXD_15_LINSR_RDC_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_15_LINSR_RDC_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_15_LINSR_AUTOSYNC_COMP (W1C) */
#define RBA_REG_LINFLEXD_15_LINSR_AUTOSYNC_COMP_POS                        RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_15_LINSR_AUTOSYNC_COMP_LEN                        RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINESR_NF (W1C) */
#define RBA_REG_LINFLEXD_15_LINESR_NF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_15_LINESR_NF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINESR_BOF (W1C) */
#define RBA_REG_LINFLEXD_15_LINESR_BOF_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_15_LINESR_BOF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINESR_FEF (W1C) */
#define RBA_REG_LINFLEXD_15_LINESR_FEF_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_15_LINESR_FEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINESR_IDPEF (W1C) */
#define RBA_REG_LINFLEXD_15_LINESR_IDPEF_POS                               RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_15_LINESR_IDPEF_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINESR_SDEF (W1C) */
#define RBA_REG_LINFLEXD_15_LINESR_SDEF_POS                                RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_15_LINESR_SDEF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINESR_SFEF (W1C) */
#define RBA_REG_LINFLEXD_15_LINESR_SFEF_POS                                RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_15_LINESR_SFEF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINESR_CEF (W1C) */
#define RBA_REG_LINFLEXD_15_LINESR_CEF_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_15_LINESR_CEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINESR_BEF (W1C) */
#define RBA_REG_LINFLEXD_15_LINESR_BEF_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_15_LINESR_BEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINESR_OCF (W1C) */
#define RBA_REG_LINFLEXD_15_LINESR_OCF_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_15_LINESR_OCF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINESR_SZF (W1C) */
#define RBA_REG_LINFLEXD_15_LINESR_SZF_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_15_LINESR_SZF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTCR_UART (RW) */
#define RBA_REG_LINFLEXD_15_UARTCR_UART_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_15_UARTCR_UART_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTCR_WL0 (RW) */
#define RBA_REG_LINFLEXD_15_UARTCR_WL0_POS                                 RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_15_UARTCR_WL0_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTCR_PCE (RW) */
#define RBA_REG_LINFLEXD_15_UARTCR_PCE_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_15_UARTCR_PCE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTCR_PC0 (RW) */
#define RBA_REG_LINFLEXD_15_UARTCR_PC0_POS                                 RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_15_UARTCR_PC0_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTCR_TXEN (RW) */
#define RBA_REG_LINFLEXD_15_UARTCR_TXEN_POS                                RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_15_UARTCR_TXEN_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTCR_RXEN (RW) */
#define RBA_REG_LINFLEXD_15_UARTCR_RXEN_POS                                RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_15_UARTCR_RXEN_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTCR_PC1 (RW) */
#define RBA_REG_LINFLEXD_15_UARTCR_PC1_POS                                 RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_15_UARTCR_PC1_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTCR_WL1 (RW) */
#define RBA_REG_LINFLEXD_15_UARTCR_WL1_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_15_UARTCR_WL1_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTCR_TFBM (RW) */
#define RBA_REG_LINFLEXD_15_UARTCR_TFBM_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_15_UARTCR_TFBM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTCR_RFBM (RW) */
#define RBA_REG_LINFLEXD_15_UARTCR_RFBM_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_15_UARTCR_RFBM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTCR_RDFL_RFC (RW) */
#define RBA_REG_LINFLEXD_15_UARTCR_RDFL_RFC_POS                            RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_15_UARTCR_RDFL_RFC_LEN                            RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_15_UARTCR_TDFL_TFC (RW) */
#define RBA_REG_LINFLEXD_15_UARTCR_TDFL_TFC_POS                            RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_15_UARTCR_TDFL_TFC_LEN                            RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_15_UARTCR_WLS (RW) */
#define RBA_REG_LINFLEXD_15_UARTCR_WLS_POS                                 RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_15_UARTCR_WLS_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTCR_SBUR (RW) */
#define RBA_REG_LINFLEXD_15_UARTCR_SBUR_POS                                RBA_REG_LINFLEXD_UL(17)
#define RBA_REG_LINFLEXD_15_UARTCR_SBUR_LEN                                RBA_REG_LINFLEXD_UL(2)

/* RBA_REG_LINFLEXD_15_UARTCR_DTU_PCETX (RW) */
#define RBA_REG_LINFLEXD_15_UARTCR_DTU_PCETX_POS                           RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_15_UARTCR_DTU_PCETX_LEN                           RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTCR_NEF (RW) */
#define RBA_REG_LINFLEXD_15_UARTCR_NEF_POS                                 RBA_REG_LINFLEXD_UL(20)
#define RBA_REG_LINFLEXD_15_UARTCR_NEF_LEN                                 RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_15_UARTCR_ROSE (RW) */
#define RBA_REG_LINFLEXD_15_UARTCR_ROSE_POS                                RBA_REG_LINFLEXD_UL(23)
#define RBA_REG_LINFLEXD_15_UARTCR_ROSE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTCR_OSR (RW) */
#define RBA_REG_LINFLEXD_15_UARTCR_OSR_POS                                 RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_15_UARTCR_OSR_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_15_UARTCR_CSP (RW) */
#define RBA_REG_LINFLEXD_15_UARTCR_CSP_POS                                 RBA_REG_LINFLEXD_UL(28)
#define RBA_REG_LINFLEXD_15_UARTCR_CSP_LEN                                 RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_15_UARTCR_MIS (RW) */
#define RBA_REG_LINFLEXD_15_UARTCR_MIS_POS                                 RBA_REG_LINFLEXD_UL(31)
#define RBA_REG_LINFLEXD_15_UARTCR_MIS_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTSR_NF (W1C) */
#define RBA_REG_LINFLEXD_15_UARTSR_NF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_15_UARTSR_NF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTSR_DTF_TFF (RW) */
#define RBA_REG_LINFLEXD_15_UARTSR_DTF_TFF_POS                             RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_15_UARTSR_DTF_TFF_LEN                             RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTSR_DRF_RFE (RW) */
#define RBA_REG_LINFLEXD_15_UARTSR_DRF_RFE_POS                             RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_15_UARTSR_DRF_RFE_LEN                             RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTSR_TO (W1C) */
#define RBA_REG_LINFLEXD_15_UARTSR_TO_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_15_UARTSR_TO_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTSR_RFNE (RO) */
#define RBA_REG_LINFLEXD_15_UARTSR_RFNE_POS                                RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_15_UARTSR_RFNE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_15_UARTSR_WUF_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_15_UARTSR_WUF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTSR_RDI (W1C) */
#define RBA_REG_LINFLEXD_15_UARTSR_RDI_POS                                 RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_15_UARTSR_RDI_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTSR_BOF (W1C) */
#define RBA_REG_LINFLEXD_15_UARTSR_BOF_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_15_UARTSR_BOF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTSR_FEF (W1C) */
#define RBA_REG_LINFLEXD_15_UARTSR_FEF_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_15_UARTSR_FEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_15_UARTSR_RMB_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_15_UARTSR_RMB_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTSR_PE (W1C) */
#define RBA_REG_LINFLEXD_15_UARTSR_PE_POS                                  RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_15_UARTSR_PE_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_15_UARTSR_OCF (W1C) */
#define RBA_REG_LINFLEXD_15_UARTSR_OCF_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_15_UARTSR_OCF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTSR_SZF (W1C) */
#define RBA_REG_LINFLEXD_15_UARTSR_SZF_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_15_UARTSR_SZF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINTCSR_CNT (RO) */
#define RBA_REG_LINFLEXD_15_LINTCSR_CNT_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_15_LINTCSR_CNT_LEN                                RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_15_LINTCSR_TOCE (RW) */
#define RBA_REG_LINFLEXD_15_LINTCSR_TOCE_POS                               RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_15_LINTCSR_TOCE_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINTCSR_IOT (RW) */
#define RBA_REG_LINFLEXD_15_LINTCSR_IOT_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_15_LINTCSR_IOT_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINTCSR_MODE (RW) */
#define RBA_REG_LINFLEXD_15_LINTCSR_MODE_POS                               RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_15_LINTCSR_MODE_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINOCR_OC1 (RW) */
#define RBA_REG_LINFLEXD_15_LINOCR_OC1_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_15_LINOCR_OC1_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_15_LINOCR_OC2 (RW) */
#define RBA_REG_LINFLEXD_15_LINOCR_OC2_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_15_LINOCR_OC2_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_15_LINTOCR_HTO (RW) */
#define RBA_REG_LINFLEXD_15_LINTOCR_HTO_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_15_LINTOCR_HTO_LEN                                RBA_REG_LINFLEXD_UL(7)

/* RBA_REG_LINFLEXD_15_LINTOCR_RTO (RW) */
#define RBA_REG_LINFLEXD_15_LINTOCR_RTO_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_15_LINTOCR_RTO_LEN                                RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_15_LINFBRR_FBR (RW) */
#define RBA_REG_LINFLEXD_15_LINFBRR_FBR_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_15_LINFBRR_FBR_LEN                                RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_15_LINIBRR_IBR (RW) */
#define RBA_REG_LINFLEXD_15_LINIBRR_IBR_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_15_LINIBRR_IBR_LEN                                RBA_REG_LINFLEXD_UL(20)

/* RBA_REG_LINFLEXD_15_LINCFR_CF (RW) */
#define RBA_REG_LINFLEXD_15_LINCFR_CF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_15_LINCFR_CF_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_15_LINCR2_HTRQ (RW) */
#define RBA_REG_LINFLEXD_15_LINCR2_HTRQ_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_15_LINCR2_HTRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINCR2_ABRQ (RW) */
#define RBA_REG_LINFLEXD_15_LINCR2_ABRQ_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_15_LINCR2_ABRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINCR2_DTRQ (RW) */
#define RBA_REG_LINFLEXD_15_LINCR2_DTRQ_POS                                RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_15_LINCR2_DTRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINCR2_DDRQ (RW) */
#define RBA_REG_LINFLEXD_15_LINCR2_DDRQ_POS                                RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_15_LINCR2_DDRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINCR2_WURQ (RW) */
#define RBA_REG_LINFLEXD_15_LINCR2_WURQ_POS                                RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_15_LINCR2_WURQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINCR2_IOPE (RW) */
#define RBA_REG_LINFLEXD_15_LINCR2_IOPE_POS                                RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_15_LINCR2_IOPE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINCR2_IOBE (RW) */
#define RBA_REG_LINFLEXD_15_LINCR2_IOBE_POS                                RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_15_LINCR2_IOBE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_LINCR2_TBDE (RW) */
#define RBA_REG_LINFLEXD_15_LINCR2_TBDE_POS                                RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_15_LINCR2_TBDE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_BIDR_ID (RW) */
#define RBA_REG_LINFLEXD_15_BIDR_ID_POS                                    RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_15_BIDR_ID_LEN                                    RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_15_BIDR_CCS (RW) */
#define RBA_REG_LINFLEXD_15_BIDR_CCS_POS                                   RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_15_BIDR_CCS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_BIDR_DIR (RW) */
#define RBA_REG_LINFLEXD_15_BIDR_DIR_POS                                   RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_15_BIDR_DIR_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_BIDR_DFL (RW) */
#define RBA_REG_LINFLEXD_15_BIDR_DFL_POS                                   RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_15_BIDR_DFL_LEN                                   RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_15_BDRL_DATA0 (RW) */
#define RBA_REG_LINFLEXD_15_BDRL_DATA0_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_15_BDRL_DATA0_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_15_BDRL_DATA1 (RW) */
#define RBA_REG_LINFLEXD_15_BDRL_DATA1_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_15_BDRL_DATA1_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_15_BDRL_DATA2 (RW) */
#define RBA_REG_LINFLEXD_15_BDRL_DATA2_POS                                 RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_15_BDRL_DATA2_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_15_BDRL_DATA3 (RW) */
#define RBA_REG_LINFLEXD_15_BDRL_DATA3_POS                                 RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_15_BDRL_DATA3_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_15_BDRM_DATA4 (RW) */
#define RBA_REG_LINFLEXD_15_BDRM_DATA4_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_15_BDRM_DATA4_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_15_BDRM_DATA5 (RW) */
#define RBA_REG_LINFLEXD_15_BDRM_DATA5_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_15_BDRM_DATA5_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_15_BDRM_DATA6 (RW) */
#define RBA_REG_LINFLEXD_15_BDRM_DATA6_POS                                 RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_15_BDRM_DATA6_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_15_BDRM_DATA7 (RW) */
#define RBA_REG_LINFLEXD_15_BDRM_DATA7_POS                                 RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_15_BDRM_DATA7_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_15_IFER_FACT (RW) */
#define RBA_REG_LINFLEXD_15_IFER_FACT_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_15_IFER_FACT_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_15_IFMI_IFMI (RO) */
#define RBA_REG_LINFLEXD_15_IFMI_IFMI_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_15_IFMI_IFMI_LEN                                  RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_15_IFMR_IFM (RW) */
#define RBA_REG_LINFLEXD_15_IFMR_IFM_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_15_IFMR_IFM_LEN                                   RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_15_GCR_SR (RW) */
#define RBA_REG_LINFLEXD_15_GCR_SR_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_15_GCR_SR_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_GCR_STOP (RW) */
#define RBA_REG_LINFLEXD_15_GCR_STOP_POS                                   RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_15_GCR_STOP_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_GCR_RDLIS (RW) */
#define RBA_REG_LINFLEXD_15_GCR_RDLIS_POS                                  RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_15_GCR_RDLIS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_GCR_TDLIS (RW) */
#define RBA_REG_LINFLEXD_15_GCR_TDLIS_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_15_GCR_TDLIS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_GCR_RDFBM (RW) */
#define RBA_REG_LINFLEXD_15_GCR_RDFBM_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_15_GCR_RDFBM_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_GCR_TDFBM (RW) */
#define RBA_REG_LINFLEXD_15_GCR_TDFBM_POS                                  RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_15_GCR_TDFBM_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_UARTPTO_PTO (RW) */
#define RBA_REG_LINFLEXD_15_UARTPTO_PTO_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_15_UARTPTO_PTO_LEN                                RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_15_UARTCTO_CTO (RO) */
#define RBA_REG_LINFLEXD_15_UARTCTO_CTO_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_15_UARTCTO_CTO_LEN                                RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_15_DMATXE_DTE (RW) */
#define RBA_REG_LINFLEXD_15_DMATXE_DTE_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_15_DMATXE_DTE_LEN                                 RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_15_DMARXE_DRE (RW) */
#define RBA_REG_LINFLEXD_15_DMARXE_DRE_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_15_DMARXE_DRE_LEN                                 RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_15_PTD_EN (RW) */
#define RBA_REG_LINFLEXD_15_PTD_EN_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_15_PTD_EN_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_15_PTD_IFD (RW) */
#define RBA_REG_LINFLEXD_15_PTD_IFD_POS                                    RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_15_PTD_IFD_LEN                                    RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_14_LINCR1_INIT (RW) */
#define RBA_REG_LINFLEXD_14_LINCR1_INIT_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_14_LINCR1_INIT_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINCR1_SLEEP (RW) */
#define RBA_REG_LINFLEXD_14_LINCR1_SLEEP_POS                               RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_14_LINCR1_SLEEP_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINCR1_RBLM (RW) */
#define RBA_REG_LINFLEXD_14_LINCR1_RBLM_POS                                RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_14_LINCR1_RBLM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINCR1_SSBL (RW) */
#define RBA_REG_LINFLEXD_14_LINCR1_SSBL_POS                                RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_14_LINCR1_SSBL_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINCR1_MME (RW) */
#define RBA_REG_LINFLEXD_14_LINCR1_MME_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_14_LINCR1_MME_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINCR1_LBKM (RW) */
#define RBA_REG_LINFLEXD_14_LINCR1_LBKM_POS                                RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_14_LINCR1_LBKM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINCR1_BF (RW) */
#define RBA_REG_LINFLEXD_14_LINCR1_BF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_14_LINCR1_BF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINCR1_MBL (RW) */
#define RBA_REG_LINFLEXD_14_LINCR1_MBL_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_14_LINCR1_MBL_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_14_LINCR1_AUTOWU (RW) */
#define RBA_REG_LINFLEXD_14_LINCR1_AUTOWU_POS                              RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_14_LINCR1_AUTOWU_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINCR1_LASE (RW) */
#define RBA_REG_LINFLEXD_14_LINCR1_LASE_POS                                RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_14_LINCR1_LASE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINCR1_CFD (RW) */
#define RBA_REG_LINFLEXD_14_LINCR1_CFD_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_14_LINCR1_CFD_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINCR1_CCD (RW) */
#define RBA_REG_LINFLEXD_14_LINCR1_CCD_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_14_LINCR1_CCD_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINIER_HRIE (RW) */
#define RBA_REG_LINFLEXD_14_LINIER_HRIE_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_14_LINIER_HRIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINIER_DTIE (RW) */
#define RBA_REG_LINFLEXD_14_LINIER_DTIE_POS                                RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_14_LINIER_DTIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINIER_DRIE (RW) */
#define RBA_REG_LINFLEXD_14_LINIER_DRIE_POS                                RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_14_LINIER_DRIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINIER_DBEIE_TOIE (RW) */
#define RBA_REG_LINFLEXD_14_LINIER_DBEIE_TOIE_POS                          RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_14_LINIER_DBEIE_TOIE_LEN                          RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINIER_DBFIE (RW) */
#define RBA_REG_LINFLEXD_14_LINIER_DBFIE_POS                               RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_14_LINIER_DBFIE_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINIER_WUIE (RW) */
#define RBA_REG_LINFLEXD_14_LINIER_WUIE_POS                                RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_14_LINIER_WUIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINIER_LSIE (RW) */
#define RBA_REG_LINFLEXD_14_LINIER_LSIE_POS                                RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_14_LINIER_LSIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINIER_BOIE (RW) */
#define RBA_REG_LINFLEXD_14_LINIER_BOIE_POS                                RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_14_LINIER_BOIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINIER_FEIE (RW) */
#define RBA_REG_LINFLEXD_14_LINIER_FEIE_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_14_LINIER_FEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINIER_HEIE (RW) */
#define RBA_REG_LINFLEXD_14_LINIER_HEIE_POS                                RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_14_LINIER_HEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINIER_CEIE (RW) */
#define RBA_REG_LINFLEXD_14_LINIER_CEIE_POS                                RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_14_LINIER_CEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINIER_BEIE (RW) */
#define RBA_REG_LINFLEXD_14_LINIER_BEIE_POS                                RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_14_LINIER_BEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINIER_OCIE (RW) */
#define RBA_REG_LINFLEXD_14_LINIER_OCIE_POS                                RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_14_LINIER_OCIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINIER_SZIE (RW) */
#define RBA_REG_LINFLEXD_14_LINIER_SZIE_POS                                RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_14_LINIER_SZIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINSR_HRF (W1C) */
#define RBA_REG_LINFLEXD_14_LINSR_HRF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_14_LINSR_HRF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINSR_DTF (W1C) */
#define RBA_REG_LINFLEXD_14_LINSR_DTF_POS                                  RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_14_LINSR_DTF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINSR_DRF (W1C) */
#define RBA_REG_LINFLEXD_14_LINSR_DRF_POS                                  RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_14_LINSR_DRF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINSR_DBEF (W1C) */
#define RBA_REG_LINFLEXD_14_LINSR_DBEF_POS                                 RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_14_LINSR_DBEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINSR_DBFF (W1C) */
#define RBA_REG_LINFLEXD_14_LINSR_DBFF_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_14_LINSR_DBFF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_14_LINSR_WUF_POS                                  RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_14_LINSR_WUF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINSR_RDI (RO) */
#define RBA_REG_LINFLEXD_14_LINSR_RDI_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_14_LINSR_RDI_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINSR_RXBUSY (RO) */
#define RBA_REG_LINFLEXD_14_LINSR_RXBUSY_POS                               RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_14_LINSR_RXBUSY_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINSR_DRBNE (W1C) */
#define RBA_REG_LINFLEXD_14_LINSR_DRBNE_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_14_LINSR_DRBNE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_14_LINSR_RMB_POS                                  RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_14_LINSR_RMB_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINSR_LINS (RO) */
#define RBA_REG_LINFLEXD_14_LINSR_LINS_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_14_LINSR_LINS_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_14_LINSR_RDC (RO) */
#define RBA_REG_LINFLEXD_14_LINSR_RDC_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_14_LINSR_RDC_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_14_LINSR_AUTOSYNC_COMP (W1C) */
#define RBA_REG_LINFLEXD_14_LINSR_AUTOSYNC_COMP_POS                        RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_14_LINSR_AUTOSYNC_COMP_LEN                        RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINESR_NF (W1C) */
#define RBA_REG_LINFLEXD_14_LINESR_NF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_14_LINESR_NF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINESR_BOF (W1C) */
#define RBA_REG_LINFLEXD_14_LINESR_BOF_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_14_LINESR_BOF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINESR_FEF (W1C) */
#define RBA_REG_LINFLEXD_14_LINESR_FEF_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_14_LINESR_FEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINESR_IDPEF (W1C) */
#define RBA_REG_LINFLEXD_14_LINESR_IDPEF_POS                               RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_14_LINESR_IDPEF_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINESR_SDEF (W1C) */
#define RBA_REG_LINFLEXD_14_LINESR_SDEF_POS                                RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_14_LINESR_SDEF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINESR_SFEF (W1C) */
#define RBA_REG_LINFLEXD_14_LINESR_SFEF_POS                                RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_14_LINESR_SFEF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINESR_CEF (W1C) */
#define RBA_REG_LINFLEXD_14_LINESR_CEF_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_14_LINESR_CEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINESR_BEF (W1C) */
#define RBA_REG_LINFLEXD_14_LINESR_BEF_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_14_LINESR_BEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINESR_OCF (W1C) */
#define RBA_REG_LINFLEXD_14_LINESR_OCF_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_14_LINESR_OCF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINESR_SZF (W1C) */
#define RBA_REG_LINFLEXD_14_LINESR_SZF_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_14_LINESR_SZF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTCR_UART (RW) */
#define RBA_REG_LINFLEXD_14_UARTCR_UART_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_14_UARTCR_UART_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTCR_WL0 (RW) */
#define RBA_REG_LINFLEXD_14_UARTCR_WL0_POS                                 RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_14_UARTCR_WL0_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTCR_PCE (RW) */
#define RBA_REG_LINFLEXD_14_UARTCR_PCE_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_14_UARTCR_PCE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTCR_PC0 (RW) */
#define RBA_REG_LINFLEXD_14_UARTCR_PC0_POS                                 RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_14_UARTCR_PC0_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTCR_TXEN (RW) */
#define RBA_REG_LINFLEXD_14_UARTCR_TXEN_POS                                RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_14_UARTCR_TXEN_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTCR_RXEN (RW) */
#define RBA_REG_LINFLEXD_14_UARTCR_RXEN_POS                                RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_14_UARTCR_RXEN_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTCR_PC1 (RW) */
#define RBA_REG_LINFLEXD_14_UARTCR_PC1_POS                                 RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_14_UARTCR_PC1_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTCR_WL1 (RW) */
#define RBA_REG_LINFLEXD_14_UARTCR_WL1_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_14_UARTCR_WL1_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTCR_TFBM (RW) */
#define RBA_REG_LINFLEXD_14_UARTCR_TFBM_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_14_UARTCR_TFBM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTCR_RFBM (RW) */
#define RBA_REG_LINFLEXD_14_UARTCR_RFBM_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_14_UARTCR_RFBM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTCR_RDFL_RFC (RW) */
#define RBA_REG_LINFLEXD_14_UARTCR_RDFL_RFC_POS                            RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_14_UARTCR_RDFL_RFC_LEN                            RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_14_UARTCR_TDFL_TFC (RW) */
#define RBA_REG_LINFLEXD_14_UARTCR_TDFL_TFC_POS                            RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_14_UARTCR_TDFL_TFC_LEN                            RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_14_UARTCR_WLS (RW) */
#define RBA_REG_LINFLEXD_14_UARTCR_WLS_POS                                 RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_14_UARTCR_WLS_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTCR_SBUR (RW) */
#define RBA_REG_LINFLEXD_14_UARTCR_SBUR_POS                                RBA_REG_LINFLEXD_UL(17)
#define RBA_REG_LINFLEXD_14_UARTCR_SBUR_LEN                                RBA_REG_LINFLEXD_UL(2)

/* RBA_REG_LINFLEXD_14_UARTCR_DTU_PCETX (RW) */
#define RBA_REG_LINFLEXD_14_UARTCR_DTU_PCETX_POS                           RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_14_UARTCR_DTU_PCETX_LEN                           RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTCR_NEF (RW) */
#define RBA_REG_LINFLEXD_14_UARTCR_NEF_POS                                 RBA_REG_LINFLEXD_UL(20)
#define RBA_REG_LINFLEXD_14_UARTCR_NEF_LEN                                 RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_14_UARTCR_ROSE (RW) */
#define RBA_REG_LINFLEXD_14_UARTCR_ROSE_POS                                RBA_REG_LINFLEXD_UL(23)
#define RBA_REG_LINFLEXD_14_UARTCR_ROSE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTCR_OSR (RW) */
#define RBA_REG_LINFLEXD_14_UARTCR_OSR_POS                                 RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_14_UARTCR_OSR_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_14_UARTCR_CSP (RW) */
#define RBA_REG_LINFLEXD_14_UARTCR_CSP_POS                                 RBA_REG_LINFLEXD_UL(28)
#define RBA_REG_LINFLEXD_14_UARTCR_CSP_LEN                                 RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_14_UARTCR_MIS (RW) */
#define RBA_REG_LINFLEXD_14_UARTCR_MIS_POS                                 RBA_REG_LINFLEXD_UL(31)
#define RBA_REG_LINFLEXD_14_UARTCR_MIS_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTSR_NF (W1C) */
#define RBA_REG_LINFLEXD_14_UARTSR_NF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_14_UARTSR_NF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTSR_DTF_TFF (RW) */
#define RBA_REG_LINFLEXD_14_UARTSR_DTF_TFF_POS                             RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_14_UARTSR_DTF_TFF_LEN                             RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTSR_DRF_RFE (RW) */
#define RBA_REG_LINFLEXD_14_UARTSR_DRF_RFE_POS                             RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_14_UARTSR_DRF_RFE_LEN                             RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTSR_TO (W1C) */
#define RBA_REG_LINFLEXD_14_UARTSR_TO_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_14_UARTSR_TO_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTSR_RFNE (RO) */
#define RBA_REG_LINFLEXD_14_UARTSR_RFNE_POS                                RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_14_UARTSR_RFNE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_14_UARTSR_WUF_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_14_UARTSR_WUF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTSR_RDI (W1C) */
#define RBA_REG_LINFLEXD_14_UARTSR_RDI_POS                                 RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_14_UARTSR_RDI_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTSR_BOF (W1C) */
#define RBA_REG_LINFLEXD_14_UARTSR_BOF_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_14_UARTSR_BOF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTSR_FEF (W1C) */
#define RBA_REG_LINFLEXD_14_UARTSR_FEF_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_14_UARTSR_FEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_14_UARTSR_RMB_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_14_UARTSR_RMB_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTSR_PE (W1C) */
#define RBA_REG_LINFLEXD_14_UARTSR_PE_POS                                  RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_14_UARTSR_PE_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_14_UARTSR_OCF (W1C) */
#define RBA_REG_LINFLEXD_14_UARTSR_OCF_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_14_UARTSR_OCF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTSR_SZF (W1C) */
#define RBA_REG_LINFLEXD_14_UARTSR_SZF_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_14_UARTSR_SZF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINTCSR_CNT (RO) */
#define RBA_REG_LINFLEXD_14_LINTCSR_CNT_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_14_LINTCSR_CNT_LEN                                RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_14_LINTCSR_TOCE (RW) */
#define RBA_REG_LINFLEXD_14_LINTCSR_TOCE_POS                               RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_14_LINTCSR_TOCE_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINTCSR_IOT (RW) */
#define RBA_REG_LINFLEXD_14_LINTCSR_IOT_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_14_LINTCSR_IOT_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINTCSR_MODE (RW) */
#define RBA_REG_LINFLEXD_14_LINTCSR_MODE_POS                               RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_14_LINTCSR_MODE_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINOCR_OC1 (RW) */
#define RBA_REG_LINFLEXD_14_LINOCR_OC1_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_14_LINOCR_OC1_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_14_LINOCR_OC2 (RW) */
#define RBA_REG_LINFLEXD_14_LINOCR_OC2_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_14_LINOCR_OC2_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_14_LINTOCR_HTO (RW) */
#define RBA_REG_LINFLEXD_14_LINTOCR_HTO_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_14_LINTOCR_HTO_LEN                                RBA_REG_LINFLEXD_UL(7)

/* RBA_REG_LINFLEXD_14_LINTOCR_RTO (RW) */
#define RBA_REG_LINFLEXD_14_LINTOCR_RTO_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_14_LINTOCR_RTO_LEN                                RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_14_LINFBRR_FBR (RW) */
#define RBA_REG_LINFLEXD_14_LINFBRR_FBR_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_14_LINFBRR_FBR_LEN                                RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_14_LINIBRR_IBR (RW) */
#define RBA_REG_LINFLEXD_14_LINIBRR_IBR_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_14_LINIBRR_IBR_LEN                                RBA_REG_LINFLEXD_UL(20)

/* RBA_REG_LINFLEXD_14_LINCFR_CF (RW) */
#define RBA_REG_LINFLEXD_14_LINCFR_CF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_14_LINCFR_CF_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_14_LINCR2_HTRQ (RW) */
#define RBA_REG_LINFLEXD_14_LINCR2_HTRQ_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_14_LINCR2_HTRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINCR2_ABRQ (RW) */
#define RBA_REG_LINFLEXD_14_LINCR2_ABRQ_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_14_LINCR2_ABRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINCR2_DTRQ (RW) */
#define RBA_REG_LINFLEXD_14_LINCR2_DTRQ_POS                                RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_14_LINCR2_DTRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINCR2_DDRQ (RW) */
#define RBA_REG_LINFLEXD_14_LINCR2_DDRQ_POS                                RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_14_LINCR2_DDRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINCR2_WURQ (RW) */
#define RBA_REG_LINFLEXD_14_LINCR2_WURQ_POS                                RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_14_LINCR2_WURQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINCR2_IOPE (RW) */
#define RBA_REG_LINFLEXD_14_LINCR2_IOPE_POS                                RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_14_LINCR2_IOPE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINCR2_IOBE (RW) */
#define RBA_REG_LINFLEXD_14_LINCR2_IOBE_POS                                RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_14_LINCR2_IOBE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_LINCR2_TBDE (RW) */
#define RBA_REG_LINFLEXD_14_LINCR2_TBDE_POS                                RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_14_LINCR2_TBDE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_BIDR_ID (RW) */
#define RBA_REG_LINFLEXD_14_BIDR_ID_POS                                    RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_14_BIDR_ID_LEN                                    RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_14_BIDR_CCS (RW) */
#define RBA_REG_LINFLEXD_14_BIDR_CCS_POS                                   RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_14_BIDR_CCS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_BIDR_DIR (RW) */
#define RBA_REG_LINFLEXD_14_BIDR_DIR_POS                                   RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_14_BIDR_DIR_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_BIDR_DFL (RW) */
#define RBA_REG_LINFLEXD_14_BIDR_DFL_POS                                   RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_14_BIDR_DFL_LEN                                   RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_14_BDRL_DATA0 (RW) */
#define RBA_REG_LINFLEXD_14_BDRL_DATA0_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_14_BDRL_DATA0_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_14_BDRL_DATA1 (RW) */
#define RBA_REG_LINFLEXD_14_BDRL_DATA1_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_14_BDRL_DATA1_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_14_BDRL_DATA2 (RW) */
#define RBA_REG_LINFLEXD_14_BDRL_DATA2_POS                                 RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_14_BDRL_DATA2_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_14_BDRL_DATA3 (RW) */
#define RBA_REG_LINFLEXD_14_BDRL_DATA3_POS                                 RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_14_BDRL_DATA3_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_14_BDRM_DATA4 (RW) */
#define RBA_REG_LINFLEXD_14_BDRM_DATA4_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_14_BDRM_DATA4_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_14_BDRM_DATA5 (RW) */
#define RBA_REG_LINFLEXD_14_BDRM_DATA5_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_14_BDRM_DATA5_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_14_BDRM_DATA6 (RW) */
#define RBA_REG_LINFLEXD_14_BDRM_DATA6_POS                                 RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_14_BDRM_DATA6_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_14_BDRM_DATA7 (RW) */
#define RBA_REG_LINFLEXD_14_BDRM_DATA7_POS                                 RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_14_BDRM_DATA7_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_14_IFER_FACT (RW) */
#define RBA_REG_LINFLEXD_14_IFER_FACT_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_14_IFER_FACT_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_14_IFMI_IFMI (RO) */
#define RBA_REG_LINFLEXD_14_IFMI_IFMI_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_14_IFMI_IFMI_LEN                                  RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_14_IFMR_IFM (RW) */
#define RBA_REG_LINFLEXD_14_IFMR_IFM_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_14_IFMR_IFM_LEN                                   RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_14_GCR_SR (RW) */
#define RBA_REG_LINFLEXD_14_GCR_SR_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_14_GCR_SR_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_GCR_STOP (RW) */
#define RBA_REG_LINFLEXD_14_GCR_STOP_POS                                   RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_14_GCR_STOP_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_GCR_RDLIS (RW) */
#define RBA_REG_LINFLEXD_14_GCR_RDLIS_POS                                  RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_14_GCR_RDLIS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_GCR_TDLIS (RW) */
#define RBA_REG_LINFLEXD_14_GCR_TDLIS_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_14_GCR_TDLIS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_GCR_RDFBM (RW) */
#define RBA_REG_LINFLEXD_14_GCR_RDFBM_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_14_GCR_RDFBM_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_GCR_TDFBM (RW) */
#define RBA_REG_LINFLEXD_14_GCR_TDFBM_POS                                  RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_14_GCR_TDFBM_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_UARTPTO_PTO (RW) */
#define RBA_REG_LINFLEXD_14_UARTPTO_PTO_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_14_UARTPTO_PTO_LEN                                RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_14_UARTCTO_CTO (RO) */
#define RBA_REG_LINFLEXD_14_UARTCTO_CTO_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_14_UARTCTO_CTO_LEN                                RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_14_DMATXE_DTE (RW) */
#define RBA_REG_LINFLEXD_14_DMATXE_DTE_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_14_DMATXE_DTE_LEN                                 RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_14_DMARXE_DRE (RW) */
#define RBA_REG_LINFLEXD_14_DMARXE_DRE_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_14_DMARXE_DRE_LEN                                 RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_14_PTD_EN (RW) */
#define RBA_REG_LINFLEXD_14_PTD_EN_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_14_PTD_EN_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_14_PTD_IFD (RW) */
#define RBA_REG_LINFLEXD_14_PTD_IFD_POS                                    RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_14_PTD_IFD_LEN                                    RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_13_LINCR1_INIT (RW) */
#define RBA_REG_LINFLEXD_13_LINCR1_INIT_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_13_LINCR1_INIT_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINCR1_SLEEP (RW) */
#define RBA_REG_LINFLEXD_13_LINCR1_SLEEP_POS                               RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_13_LINCR1_SLEEP_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINCR1_RBLM (RW) */
#define RBA_REG_LINFLEXD_13_LINCR1_RBLM_POS                                RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_13_LINCR1_RBLM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINCR1_SSBL (RW) */
#define RBA_REG_LINFLEXD_13_LINCR1_SSBL_POS                                RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_13_LINCR1_SSBL_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINCR1_MME (RW) */
#define RBA_REG_LINFLEXD_13_LINCR1_MME_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_13_LINCR1_MME_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINCR1_LBKM (RW) */
#define RBA_REG_LINFLEXD_13_LINCR1_LBKM_POS                                RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_13_LINCR1_LBKM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINCR1_BF (RW) */
#define RBA_REG_LINFLEXD_13_LINCR1_BF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_13_LINCR1_BF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINCR1_MBL (RW) */
#define RBA_REG_LINFLEXD_13_LINCR1_MBL_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_13_LINCR1_MBL_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_13_LINCR1_AUTOWU (RW) */
#define RBA_REG_LINFLEXD_13_LINCR1_AUTOWU_POS                              RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_13_LINCR1_AUTOWU_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINCR1_LASE (RW) */
#define RBA_REG_LINFLEXD_13_LINCR1_LASE_POS                                RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_13_LINCR1_LASE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINCR1_CFD (RW) */
#define RBA_REG_LINFLEXD_13_LINCR1_CFD_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_13_LINCR1_CFD_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINCR1_CCD (RW) */
#define RBA_REG_LINFLEXD_13_LINCR1_CCD_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_13_LINCR1_CCD_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINIER_HRIE (RW) */
#define RBA_REG_LINFLEXD_13_LINIER_HRIE_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_13_LINIER_HRIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINIER_DTIE (RW) */
#define RBA_REG_LINFLEXD_13_LINIER_DTIE_POS                                RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_13_LINIER_DTIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINIER_DRIE (RW) */
#define RBA_REG_LINFLEXD_13_LINIER_DRIE_POS                                RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_13_LINIER_DRIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINIER_DBEIE_TOIE (RW) */
#define RBA_REG_LINFLEXD_13_LINIER_DBEIE_TOIE_POS                          RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_13_LINIER_DBEIE_TOIE_LEN                          RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINIER_DBFIE (RW) */
#define RBA_REG_LINFLEXD_13_LINIER_DBFIE_POS                               RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_13_LINIER_DBFIE_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINIER_WUIE (RW) */
#define RBA_REG_LINFLEXD_13_LINIER_WUIE_POS                                RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_13_LINIER_WUIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINIER_LSIE (RW) */
#define RBA_REG_LINFLEXD_13_LINIER_LSIE_POS                                RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_13_LINIER_LSIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINIER_BOIE (RW) */
#define RBA_REG_LINFLEXD_13_LINIER_BOIE_POS                                RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_13_LINIER_BOIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINIER_FEIE (RW) */
#define RBA_REG_LINFLEXD_13_LINIER_FEIE_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_13_LINIER_FEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINIER_HEIE (RW) */
#define RBA_REG_LINFLEXD_13_LINIER_HEIE_POS                                RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_13_LINIER_HEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINIER_CEIE (RW) */
#define RBA_REG_LINFLEXD_13_LINIER_CEIE_POS                                RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_13_LINIER_CEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINIER_BEIE (RW) */
#define RBA_REG_LINFLEXD_13_LINIER_BEIE_POS                                RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_13_LINIER_BEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINIER_OCIE (RW) */
#define RBA_REG_LINFLEXD_13_LINIER_OCIE_POS                                RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_13_LINIER_OCIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINIER_SZIE (RW) */
#define RBA_REG_LINFLEXD_13_LINIER_SZIE_POS                                RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_13_LINIER_SZIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINSR_HRF (W1C) */
#define RBA_REG_LINFLEXD_13_LINSR_HRF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_13_LINSR_HRF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINSR_DTF (W1C) */
#define RBA_REG_LINFLEXD_13_LINSR_DTF_POS                                  RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_13_LINSR_DTF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINSR_DRF (W1C) */
#define RBA_REG_LINFLEXD_13_LINSR_DRF_POS                                  RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_13_LINSR_DRF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINSR_DBEF (W1C) */
#define RBA_REG_LINFLEXD_13_LINSR_DBEF_POS                                 RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_13_LINSR_DBEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINSR_DBFF (W1C) */
#define RBA_REG_LINFLEXD_13_LINSR_DBFF_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_13_LINSR_DBFF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_13_LINSR_WUF_POS                                  RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_13_LINSR_WUF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINSR_RDI (RO) */
#define RBA_REG_LINFLEXD_13_LINSR_RDI_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_13_LINSR_RDI_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINSR_RXBUSY (RO) */
#define RBA_REG_LINFLEXD_13_LINSR_RXBUSY_POS                               RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_13_LINSR_RXBUSY_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINSR_DRBNE (W1C) */
#define RBA_REG_LINFLEXD_13_LINSR_DRBNE_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_13_LINSR_DRBNE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_13_LINSR_RMB_POS                                  RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_13_LINSR_RMB_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINSR_LINS (RO) */
#define RBA_REG_LINFLEXD_13_LINSR_LINS_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_13_LINSR_LINS_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_13_LINSR_RDC (RO) */
#define RBA_REG_LINFLEXD_13_LINSR_RDC_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_13_LINSR_RDC_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_13_LINSR_AUTOSYNC_COMP (W1C) */
#define RBA_REG_LINFLEXD_13_LINSR_AUTOSYNC_COMP_POS                        RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_13_LINSR_AUTOSYNC_COMP_LEN                        RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINESR_NF (W1C) */
#define RBA_REG_LINFLEXD_13_LINESR_NF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_13_LINESR_NF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINESR_BOF (W1C) */
#define RBA_REG_LINFLEXD_13_LINESR_BOF_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_13_LINESR_BOF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINESR_FEF (W1C) */
#define RBA_REG_LINFLEXD_13_LINESR_FEF_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_13_LINESR_FEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINESR_IDPEF (W1C) */
#define RBA_REG_LINFLEXD_13_LINESR_IDPEF_POS                               RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_13_LINESR_IDPEF_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINESR_SDEF (W1C) */
#define RBA_REG_LINFLEXD_13_LINESR_SDEF_POS                                RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_13_LINESR_SDEF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINESR_SFEF (W1C) */
#define RBA_REG_LINFLEXD_13_LINESR_SFEF_POS                                RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_13_LINESR_SFEF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINESR_CEF (W1C) */
#define RBA_REG_LINFLEXD_13_LINESR_CEF_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_13_LINESR_CEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINESR_BEF (W1C) */
#define RBA_REG_LINFLEXD_13_LINESR_BEF_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_13_LINESR_BEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINESR_OCF (W1C) */
#define RBA_REG_LINFLEXD_13_LINESR_OCF_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_13_LINESR_OCF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINESR_SZF (W1C) */
#define RBA_REG_LINFLEXD_13_LINESR_SZF_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_13_LINESR_SZF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTCR_UART (RW) */
#define RBA_REG_LINFLEXD_13_UARTCR_UART_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_13_UARTCR_UART_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTCR_WL0 (RW) */
#define RBA_REG_LINFLEXD_13_UARTCR_WL0_POS                                 RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_13_UARTCR_WL0_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTCR_PCE (RW) */
#define RBA_REG_LINFLEXD_13_UARTCR_PCE_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_13_UARTCR_PCE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTCR_PC0 (RW) */
#define RBA_REG_LINFLEXD_13_UARTCR_PC0_POS                                 RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_13_UARTCR_PC0_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTCR_TXEN (RW) */
#define RBA_REG_LINFLEXD_13_UARTCR_TXEN_POS                                RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_13_UARTCR_TXEN_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTCR_RXEN (RW) */
#define RBA_REG_LINFLEXD_13_UARTCR_RXEN_POS                                RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_13_UARTCR_RXEN_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTCR_PC1 (RW) */
#define RBA_REG_LINFLEXD_13_UARTCR_PC1_POS                                 RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_13_UARTCR_PC1_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTCR_WL1 (RW) */
#define RBA_REG_LINFLEXD_13_UARTCR_WL1_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_13_UARTCR_WL1_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTCR_TFBM (RW) */
#define RBA_REG_LINFLEXD_13_UARTCR_TFBM_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_13_UARTCR_TFBM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTCR_RFBM (RW) */
#define RBA_REG_LINFLEXD_13_UARTCR_RFBM_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_13_UARTCR_RFBM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTCR_RDFL_RFC (RW) */
#define RBA_REG_LINFLEXD_13_UARTCR_RDFL_RFC_POS                            RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_13_UARTCR_RDFL_RFC_LEN                            RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_13_UARTCR_TDFL_TFC (RW) */
#define RBA_REG_LINFLEXD_13_UARTCR_TDFL_TFC_POS                            RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_13_UARTCR_TDFL_TFC_LEN                            RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_13_UARTCR_WLS (RW) */
#define RBA_REG_LINFLEXD_13_UARTCR_WLS_POS                                 RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_13_UARTCR_WLS_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTCR_SBUR (RW) */
#define RBA_REG_LINFLEXD_13_UARTCR_SBUR_POS                                RBA_REG_LINFLEXD_UL(17)
#define RBA_REG_LINFLEXD_13_UARTCR_SBUR_LEN                                RBA_REG_LINFLEXD_UL(2)

/* RBA_REG_LINFLEXD_13_UARTCR_DTU_PCETX (RW) */
#define RBA_REG_LINFLEXD_13_UARTCR_DTU_PCETX_POS                           RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_13_UARTCR_DTU_PCETX_LEN                           RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTCR_NEF (RW) */
#define RBA_REG_LINFLEXD_13_UARTCR_NEF_POS                                 RBA_REG_LINFLEXD_UL(20)
#define RBA_REG_LINFLEXD_13_UARTCR_NEF_LEN                                 RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_13_UARTCR_ROSE (RW) */
#define RBA_REG_LINFLEXD_13_UARTCR_ROSE_POS                                RBA_REG_LINFLEXD_UL(23)
#define RBA_REG_LINFLEXD_13_UARTCR_ROSE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTCR_OSR (RW) */
#define RBA_REG_LINFLEXD_13_UARTCR_OSR_POS                                 RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_13_UARTCR_OSR_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_13_UARTCR_CSP (RW) */
#define RBA_REG_LINFLEXD_13_UARTCR_CSP_POS                                 RBA_REG_LINFLEXD_UL(28)
#define RBA_REG_LINFLEXD_13_UARTCR_CSP_LEN                                 RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_13_UARTCR_MIS (RW) */
#define RBA_REG_LINFLEXD_13_UARTCR_MIS_POS                                 RBA_REG_LINFLEXD_UL(31)
#define RBA_REG_LINFLEXD_13_UARTCR_MIS_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTSR_NF (W1C) */
#define RBA_REG_LINFLEXD_13_UARTSR_NF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_13_UARTSR_NF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTSR_DTF_TFF (RW) */
#define RBA_REG_LINFLEXD_13_UARTSR_DTF_TFF_POS                             RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_13_UARTSR_DTF_TFF_LEN                             RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTSR_DRF_RFE (RW) */
#define RBA_REG_LINFLEXD_13_UARTSR_DRF_RFE_POS                             RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_13_UARTSR_DRF_RFE_LEN                             RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTSR_TO (W1C) */
#define RBA_REG_LINFLEXD_13_UARTSR_TO_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_13_UARTSR_TO_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTSR_RFNE (RO) */
#define RBA_REG_LINFLEXD_13_UARTSR_RFNE_POS                                RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_13_UARTSR_RFNE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_13_UARTSR_WUF_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_13_UARTSR_WUF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTSR_RDI (W1C) */
#define RBA_REG_LINFLEXD_13_UARTSR_RDI_POS                                 RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_13_UARTSR_RDI_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTSR_BOF (W1C) */
#define RBA_REG_LINFLEXD_13_UARTSR_BOF_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_13_UARTSR_BOF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTSR_FEF (W1C) */
#define RBA_REG_LINFLEXD_13_UARTSR_FEF_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_13_UARTSR_FEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_13_UARTSR_RMB_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_13_UARTSR_RMB_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTSR_PE (W1C) */
#define RBA_REG_LINFLEXD_13_UARTSR_PE_POS                                  RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_13_UARTSR_PE_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_13_UARTSR_OCF (W1C) */
#define RBA_REG_LINFLEXD_13_UARTSR_OCF_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_13_UARTSR_OCF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTSR_SZF (W1C) */
#define RBA_REG_LINFLEXD_13_UARTSR_SZF_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_13_UARTSR_SZF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINTCSR_CNT (RO) */
#define RBA_REG_LINFLEXD_13_LINTCSR_CNT_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_13_LINTCSR_CNT_LEN                                RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_13_LINTCSR_TOCE (RW) */
#define RBA_REG_LINFLEXD_13_LINTCSR_TOCE_POS                               RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_13_LINTCSR_TOCE_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINTCSR_IOT (RW) */
#define RBA_REG_LINFLEXD_13_LINTCSR_IOT_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_13_LINTCSR_IOT_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINTCSR_MODE (RW) */
#define RBA_REG_LINFLEXD_13_LINTCSR_MODE_POS                               RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_13_LINTCSR_MODE_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINOCR_OC1 (RW) */
#define RBA_REG_LINFLEXD_13_LINOCR_OC1_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_13_LINOCR_OC1_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_13_LINOCR_OC2 (RW) */
#define RBA_REG_LINFLEXD_13_LINOCR_OC2_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_13_LINOCR_OC2_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_13_LINTOCR_HTO (RW) */
#define RBA_REG_LINFLEXD_13_LINTOCR_HTO_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_13_LINTOCR_HTO_LEN                                RBA_REG_LINFLEXD_UL(7)

/* RBA_REG_LINFLEXD_13_LINTOCR_RTO (RW) */
#define RBA_REG_LINFLEXD_13_LINTOCR_RTO_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_13_LINTOCR_RTO_LEN                                RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_13_LINFBRR_FBR (RW) */
#define RBA_REG_LINFLEXD_13_LINFBRR_FBR_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_13_LINFBRR_FBR_LEN                                RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_13_LINIBRR_IBR (RW) */
#define RBA_REG_LINFLEXD_13_LINIBRR_IBR_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_13_LINIBRR_IBR_LEN                                RBA_REG_LINFLEXD_UL(20)

/* RBA_REG_LINFLEXD_13_LINCFR_CF (RW) */
#define RBA_REG_LINFLEXD_13_LINCFR_CF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_13_LINCFR_CF_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_13_LINCR2_HTRQ (RW) */
#define RBA_REG_LINFLEXD_13_LINCR2_HTRQ_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_13_LINCR2_HTRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINCR2_ABRQ (RW) */
#define RBA_REG_LINFLEXD_13_LINCR2_ABRQ_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_13_LINCR2_ABRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINCR2_DTRQ (RW) */
#define RBA_REG_LINFLEXD_13_LINCR2_DTRQ_POS                                RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_13_LINCR2_DTRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINCR2_DDRQ (RW) */
#define RBA_REG_LINFLEXD_13_LINCR2_DDRQ_POS                                RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_13_LINCR2_DDRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINCR2_WURQ (RW) */
#define RBA_REG_LINFLEXD_13_LINCR2_WURQ_POS                                RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_13_LINCR2_WURQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINCR2_IOPE (RW) */
#define RBA_REG_LINFLEXD_13_LINCR2_IOPE_POS                                RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_13_LINCR2_IOPE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINCR2_IOBE (RW) */
#define RBA_REG_LINFLEXD_13_LINCR2_IOBE_POS                                RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_13_LINCR2_IOBE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_LINCR2_TBDE (RW) */
#define RBA_REG_LINFLEXD_13_LINCR2_TBDE_POS                                RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_13_LINCR2_TBDE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_BIDR_ID (RW) */
#define RBA_REG_LINFLEXD_13_BIDR_ID_POS                                    RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_13_BIDR_ID_LEN                                    RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_13_BIDR_CCS (RW) */
#define RBA_REG_LINFLEXD_13_BIDR_CCS_POS                                   RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_13_BIDR_CCS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_BIDR_DIR (RW) */
#define RBA_REG_LINFLEXD_13_BIDR_DIR_POS                                   RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_13_BIDR_DIR_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_BIDR_DFL (RW) */
#define RBA_REG_LINFLEXD_13_BIDR_DFL_POS                                   RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_13_BIDR_DFL_LEN                                   RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_13_BDRL_DATA0 (RW) */
#define RBA_REG_LINFLEXD_13_BDRL_DATA0_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_13_BDRL_DATA0_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_13_BDRL_DATA1 (RW) */
#define RBA_REG_LINFLEXD_13_BDRL_DATA1_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_13_BDRL_DATA1_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_13_BDRL_DATA2 (RW) */
#define RBA_REG_LINFLEXD_13_BDRL_DATA2_POS                                 RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_13_BDRL_DATA2_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_13_BDRL_DATA3 (RW) */
#define RBA_REG_LINFLEXD_13_BDRL_DATA3_POS                                 RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_13_BDRL_DATA3_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_13_BDRM_DATA4 (RW) */
#define RBA_REG_LINFLEXD_13_BDRM_DATA4_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_13_BDRM_DATA4_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_13_BDRM_DATA5 (RW) */
#define RBA_REG_LINFLEXD_13_BDRM_DATA5_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_13_BDRM_DATA5_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_13_BDRM_DATA6 (RW) */
#define RBA_REG_LINFLEXD_13_BDRM_DATA6_POS                                 RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_13_BDRM_DATA6_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_13_BDRM_DATA7 (RW) */
#define RBA_REG_LINFLEXD_13_BDRM_DATA7_POS                                 RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_13_BDRM_DATA7_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_13_IFER_FACT (RW) */
#define RBA_REG_LINFLEXD_13_IFER_FACT_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_13_IFER_FACT_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_13_IFMI_IFMI (RO) */
#define RBA_REG_LINFLEXD_13_IFMI_IFMI_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_13_IFMI_IFMI_LEN                                  RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_13_IFMR_IFM (RW) */
#define RBA_REG_LINFLEXD_13_IFMR_IFM_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_13_IFMR_IFM_LEN                                   RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_13_GCR_SR (RW) */
#define RBA_REG_LINFLEXD_13_GCR_SR_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_13_GCR_SR_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_GCR_STOP (RW) */
#define RBA_REG_LINFLEXD_13_GCR_STOP_POS                                   RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_13_GCR_STOP_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_GCR_RDLIS (RW) */
#define RBA_REG_LINFLEXD_13_GCR_RDLIS_POS                                  RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_13_GCR_RDLIS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_GCR_TDLIS (RW) */
#define RBA_REG_LINFLEXD_13_GCR_TDLIS_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_13_GCR_TDLIS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_GCR_RDFBM (RW) */
#define RBA_REG_LINFLEXD_13_GCR_RDFBM_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_13_GCR_RDFBM_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_GCR_TDFBM (RW) */
#define RBA_REG_LINFLEXD_13_GCR_TDFBM_POS                                  RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_13_GCR_TDFBM_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_UARTPTO_PTO (RW) */
#define RBA_REG_LINFLEXD_13_UARTPTO_PTO_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_13_UARTPTO_PTO_LEN                                RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_13_UARTCTO_CTO (RO) */
#define RBA_REG_LINFLEXD_13_UARTCTO_CTO_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_13_UARTCTO_CTO_LEN                                RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_13_DMATXE_DTE (RW) */
#define RBA_REG_LINFLEXD_13_DMATXE_DTE_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_13_DMATXE_DTE_LEN                                 RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_13_DMARXE_DRE (RW) */
#define RBA_REG_LINFLEXD_13_DMARXE_DRE_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_13_DMARXE_DRE_LEN                                 RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_13_PTD_EN (RW) */
#define RBA_REG_LINFLEXD_13_PTD_EN_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_13_PTD_EN_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_13_PTD_IFD (RW) */
#define RBA_REG_LINFLEXD_13_PTD_IFD_POS                                    RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_13_PTD_IFD_LEN                                    RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_8_LINCR1_INIT (RW) */
#define RBA_REG_LINFLEXD_8_LINCR1_INIT_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_8_LINCR1_INIT_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINCR1_SLEEP (RW) */
#define RBA_REG_LINFLEXD_8_LINCR1_SLEEP_POS                                RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_8_LINCR1_SLEEP_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINCR1_RBLM (RW) */
#define RBA_REG_LINFLEXD_8_LINCR1_RBLM_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_8_LINCR1_RBLM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINCR1_SSBL (RW) */
#define RBA_REG_LINFLEXD_8_LINCR1_SSBL_POS                                 RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_8_LINCR1_SSBL_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINCR1_MME (RW) */
#define RBA_REG_LINFLEXD_8_LINCR1_MME_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_8_LINCR1_MME_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINCR1_LBKM (RW) */
#define RBA_REG_LINFLEXD_8_LINCR1_LBKM_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_8_LINCR1_LBKM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINCR1_BF (RW) */
#define RBA_REG_LINFLEXD_8_LINCR1_BF_POS                                   RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_8_LINCR1_BF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINCR1_MBL (RW) */
#define RBA_REG_LINFLEXD_8_LINCR1_MBL_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_8_LINCR1_MBL_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_8_LINCR1_AUTOWU (RW) */
#define RBA_REG_LINFLEXD_8_LINCR1_AUTOWU_POS                               RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_8_LINCR1_AUTOWU_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINCR1_LASE (RW) */
#define RBA_REG_LINFLEXD_8_LINCR1_LASE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_8_LINCR1_LASE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINCR1_CFD (RW) */
#define RBA_REG_LINFLEXD_8_LINCR1_CFD_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_8_LINCR1_CFD_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINCR1_CCD (RW) */
#define RBA_REG_LINFLEXD_8_LINCR1_CCD_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_8_LINCR1_CCD_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINIER_HRIE (RW) */
#define RBA_REG_LINFLEXD_8_LINIER_HRIE_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_8_LINIER_HRIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINIER_DTIE (RW) */
#define RBA_REG_LINFLEXD_8_LINIER_DTIE_POS                                 RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_8_LINIER_DTIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINIER_DRIE (RW) */
#define RBA_REG_LINFLEXD_8_LINIER_DRIE_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_8_LINIER_DRIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINIER_DBEIE_TOIE (RW) */
#define RBA_REG_LINFLEXD_8_LINIER_DBEIE_TOIE_POS                           RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_8_LINIER_DBEIE_TOIE_LEN                           RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINIER_DBFIE (RW) */
#define RBA_REG_LINFLEXD_8_LINIER_DBFIE_POS                                RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_8_LINIER_DBFIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINIER_WUIE (RW) */
#define RBA_REG_LINFLEXD_8_LINIER_WUIE_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_8_LINIER_WUIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINIER_LSIE (RW) */
#define RBA_REG_LINFLEXD_8_LINIER_LSIE_POS                                 RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_8_LINIER_LSIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINIER_BOIE (RW) */
#define RBA_REG_LINFLEXD_8_LINIER_BOIE_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_8_LINIER_BOIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINIER_FEIE (RW) */
#define RBA_REG_LINFLEXD_8_LINIER_FEIE_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_8_LINIER_FEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINIER_HEIE (RW) */
#define RBA_REG_LINFLEXD_8_LINIER_HEIE_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_8_LINIER_HEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINIER_CEIE (RW) */
#define RBA_REG_LINFLEXD_8_LINIER_CEIE_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_8_LINIER_CEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINIER_BEIE (RW) */
#define RBA_REG_LINFLEXD_8_LINIER_BEIE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_8_LINIER_BEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINIER_OCIE (RW) */
#define RBA_REG_LINFLEXD_8_LINIER_OCIE_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_8_LINIER_OCIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINIER_SZIE (RW) */
#define RBA_REG_LINFLEXD_8_LINIER_SZIE_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_8_LINIER_SZIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINSR_HRF (W1C) */
#define RBA_REG_LINFLEXD_8_LINSR_HRF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_8_LINSR_HRF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINSR_DTF (W1C) */
#define RBA_REG_LINFLEXD_8_LINSR_DTF_POS                                   RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_8_LINSR_DTF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINSR_DRF (W1C) */
#define RBA_REG_LINFLEXD_8_LINSR_DRF_POS                                   RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_8_LINSR_DRF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINSR_DBEF (W1C) */
#define RBA_REG_LINFLEXD_8_LINSR_DBEF_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_8_LINSR_DBEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINSR_DBFF (W1C) */
#define RBA_REG_LINFLEXD_8_LINSR_DBFF_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_8_LINSR_DBFF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_8_LINSR_WUF_POS                                   RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_8_LINSR_WUF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINSR_RDI (RO) */
#define RBA_REG_LINFLEXD_8_LINSR_RDI_POS                                   RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_8_LINSR_RDI_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINSR_RXBUSY (RO) */
#define RBA_REG_LINFLEXD_8_LINSR_RXBUSY_POS                                RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_8_LINSR_RXBUSY_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINSR_DRBNE (W1C) */
#define RBA_REG_LINFLEXD_8_LINSR_DRBNE_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_8_LINSR_DRBNE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_8_LINSR_RMB_POS                                   RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_8_LINSR_RMB_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINSR_LINS (RO) */
#define RBA_REG_LINFLEXD_8_LINSR_LINS_POS                                  RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_8_LINSR_LINS_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_8_LINSR_RDC (RO) */
#define RBA_REG_LINFLEXD_8_LINSR_RDC_POS                                   RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_8_LINSR_RDC_LEN                                   RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_8_LINSR_AUTOSYNC_COMP (W1C) */
#define RBA_REG_LINFLEXD_8_LINSR_AUTOSYNC_COMP_POS                         RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_8_LINSR_AUTOSYNC_COMP_LEN                         RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINESR_NF (W1C) */
#define RBA_REG_LINFLEXD_8_LINESR_NF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_8_LINESR_NF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINESR_BOF (W1C) */
#define RBA_REG_LINFLEXD_8_LINESR_BOF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_8_LINESR_BOF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINESR_FEF (W1C) */
#define RBA_REG_LINFLEXD_8_LINESR_FEF_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_8_LINESR_FEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINESR_IDPEF (W1C) */
#define RBA_REG_LINFLEXD_8_LINESR_IDPEF_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_8_LINESR_IDPEF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINESR_SDEF (W1C) */
#define RBA_REG_LINFLEXD_8_LINESR_SDEF_POS                                 RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_8_LINESR_SDEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINESR_SFEF (W1C) */
#define RBA_REG_LINFLEXD_8_LINESR_SFEF_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_8_LINESR_SFEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINESR_CEF (W1C) */
#define RBA_REG_LINFLEXD_8_LINESR_CEF_POS                                  RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_8_LINESR_CEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINESR_BEF (W1C) */
#define RBA_REG_LINFLEXD_8_LINESR_BEF_POS                                  RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_8_LINESR_BEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINESR_OCF (W1C) */
#define RBA_REG_LINFLEXD_8_LINESR_OCF_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_8_LINESR_OCF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINESR_SZF (W1C) */
#define RBA_REG_LINFLEXD_8_LINESR_SZF_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_8_LINESR_SZF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTCR_UART (RW) */
#define RBA_REG_LINFLEXD_8_UARTCR_UART_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_8_UARTCR_UART_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTCR_WL0 (RW) */
#define RBA_REG_LINFLEXD_8_UARTCR_WL0_POS                                  RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_8_UARTCR_WL0_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTCR_PCE (RW) */
#define RBA_REG_LINFLEXD_8_UARTCR_PCE_POS                                  RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_8_UARTCR_PCE_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTCR_PC0 (RW) */
#define RBA_REG_LINFLEXD_8_UARTCR_PC0_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_8_UARTCR_PC0_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTCR_TXEN (RW) */
#define RBA_REG_LINFLEXD_8_UARTCR_TXEN_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_8_UARTCR_TXEN_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTCR_RXEN (RW) */
#define RBA_REG_LINFLEXD_8_UARTCR_RXEN_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_8_UARTCR_RXEN_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTCR_PC1 (RW) */
#define RBA_REG_LINFLEXD_8_UARTCR_PC1_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_8_UARTCR_PC1_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTCR_WL1 (RW) */
#define RBA_REG_LINFLEXD_8_UARTCR_WL1_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_8_UARTCR_WL1_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTCR_TFBM (RW) */
#define RBA_REG_LINFLEXD_8_UARTCR_TFBM_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_8_UARTCR_TFBM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTCR_RFBM (RW) */
#define RBA_REG_LINFLEXD_8_UARTCR_RFBM_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_8_UARTCR_RFBM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTCR_RDFL_RFC (RW) */
#define RBA_REG_LINFLEXD_8_UARTCR_RDFL_RFC_POS                             RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_8_UARTCR_RDFL_RFC_LEN                             RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_8_UARTCR_TDFL_TFC (RW) */
#define RBA_REG_LINFLEXD_8_UARTCR_TDFL_TFC_POS                             RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_8_UARTCR_TDFL_TFC_LEN                             RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_8_UARTCR_WLS (RW) */
#define RBA_REG_LINFLEXD_8_UARTCR_WLS_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_8_UARTCR_WLS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTCR_SBUR (RW) */
#define RBA_REG_LINFLEXD_8_UARTCR_SBUR_POS                                 RBA_REG_LINFLEXD_UL(17)
#define RBA_REG_LINFLEXD_8_UARTCR_SBUR_LEN                                 RBA_REG_LINFLEXD_UL(2)

/* RBA_REG_LINFLEXD_8_UARTCR_DTU_PCETX (RW) */
#define RBA_REG_LINFLEXD_8_UARTCR_DTU_PCETX_POS                            RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_8_UARTCR_DTU_PCETX_LEN                            RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTCR_NEF (RW) */
#define RBA_REG_LINFLEXD_8_UARTCR_NEF_POS                                  RBA_REG_LINFLEXD_UL(20)
#define RBA_REG_LINFLEXD_8_UARTCR_NEF_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_8_UARTCR_ROSE (RW) */
#define RBA_REG_LINFLEXD_8_UARTCR_ROSE_POS                                 RBA_REG_LINFLEXD_UL(23)
#define RBA_REG_LINFLEXD_8_UARTCR_ROSE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTCR_OSR (RW) */
#define RBA_REG_LINFLEXD_8_UARTCR_OSR_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_8_UARTCR_OSR_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_8_UARTCR_CSP (RW) */
#define RBA_REG_LINFLEXD_8_UARTCR_CSP_POS                                  RBA_REG_LINFLEXD_UL(28)
#define RBA_REG_LINFLEXD_8_UARTCR_CSP_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_8_UARTCR_MIS (RW) */
#define RBA_REG_LINFLEXD_8_UARTCR_MIS_POS                                  RBA_REG_LINFLEXD_UL(31)
#define RBA_REG_LINFLEXD_8_UARTCR_MIS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTSR_NF (W1C) */
#define RBA_REG_LINFLEXD_8_UARTSR_NF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_8_UARTSR_NF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTSR_DTF_TFF (RW) */
#define RBA_REG_LINFLEXD_8_UARTSR_DTF_TFF_POS                              RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_8_UARTSR_DTF_TFF_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTSR_DRF_RFE (RW) */
#define RBA_REG_LINFLEXD_8_UARTSR_DRF_RFE_POS                              RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_8_UARTSR_DRF_RFE_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTSR_TO (W1C) */
#define RBA_REG_LINFLEXD_8_UARTSR_TO_POS                                   RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_8_UARTSR_TO_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTSR_RFNE (RO) */
#define RBA_REG_LINFLEXD_8_UARTSR_RFNE_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_8_UARTSR_RFNE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_8_UARTSR_WUF_POS                                  RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_8_UARTSR_WUF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTSR_RDI (W1C) */
#define RBA_REG_LINFLEXD_8_UARTSR_RDI_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_8_UARTSR_RDI_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTSR_BOF (W1C) */
#define RBA_REG_LINFLEXD_8_UARTSR_BOF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_8_UARTSR_BOF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTSR_FEF (W1C) */
#define RBA_REG_LINFLEXD_8_UARTSR_FEF_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_8_UARTSR_FEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_8_UARTSR_RMB_POS                                  RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_8_UARTSR_RMB_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTSR_PE (W1C) */
#define RBA_REG_LINFLEXD_8_UARTSR_PE_POS                                   RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_8_UARTSR_PE_LEN                                   RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_8_UARTSR_OCF (W1C) */
#define RBA_REG_LINFLEXD_8_UARTSR_OCF_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_8_UARTSR_OCF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTSR_SZF (W1C) */
#define RBA_REG_LINFLEXD_8_UARTSR_SZF_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_8_UARTSR_SZF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINTCSR_CNT (RO) */
#define RBA_REG_LINFLEXD_8_LINTCSR_CNT_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_8_LINTCSR_CNT_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_8_LINTCSR_TOCE (RW) */
#define RBA_REG_LINFLEXD_8_LINTCSR_TOCE_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_8_LINTCSR_TOCE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINTCSR_IOT (RW) */
#define RBA_REG_LINFLEXD_8_LINTCSR_IOT_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_8_LINTCSR_IOT_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINTCSR_MODE (RW) */
#define RBA_REG_LINFLEXD_8_LINTCSR_MODE_POS                                RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_8_LINTCSR_MODE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINOCR_OC1 (RW) */
#define RBA_REG_LINFLEXD_8_LINOCR_OC1_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_8_LINOCR_OC1_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_8_LINOCR_OC2 (RW) */
#define RBA_REG_LINFLEXD_8_LINOCR_OC2_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_8_LINOCR_OC2_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_8_LINTOCR_HTO (RW) */
#define RBA_REG_LINFLEXD_8_LINTOCR_HTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_8_LINTOCR_HTO_LEN                                 RBA_REG_LINFLEXD_UL(7)

/* RBA_REG_LINFLEXD_8_LINTOCR_RTO (RW) */
#define RBA_REG_LINFLEXD_8_LINTOCR_RTO_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_8_LINTOCR_RTO_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_8_LINFBRR_FBR (RW) */
#define RBA_REG_LINFLEXD_8_LINFBRR_FBR_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_8_LINFBRR_FBR_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_8_LINIBRR_IBR (RW) */
#define RBA_REG_LINFLEXD_8_LINIBRR_IBR_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_8_LINIBRR_IBR_LEN                                 RBA_REG_LINFLEXD_UL(20)

/* RBA_REG_LINFLEXD_8_LINCFR_CF (RW) */
#define RBA_REG_LINFLEXD_8_LINCFR_CF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_8_LINCFR_CF_LEN                                   RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_8_LINCR2_HTRQ (RW) */
#define RBA_REG_LINFLEXD_8_LINCR2_HTRQ_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_8_LINCR2_HTRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINCR2_ABRQ (RW) */
#define RBA_REG_LINFLEXD_8_LINCR2_ABRQ_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_8_LINCR2_ABRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINCR2_DTRQ (RW) */
#define RBA_REG_LINFLEXD_8_LINCR2_DTRQ_POS                                 RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_8_LINCR2_DTRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINCR2_DDRQ (RW) */
#define RBA_REG_LINFLEXD_8_LINCR2_DDRQ_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_8_LINCR2_DDRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINCR2_WURQ (RW) */
#define RBA_REG_LINFLEXD_8_LINCR2_WURQ_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_8_LINCR2_WURQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINCR2_IOPE (RW) */
#define RBA_REG_LINFLEXD_8_LINCR2_IOPE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_8_LINCR2_IOPE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINCR2_IOBE (RW) */
#define RBA_REG_LINFLEXD_8_LINCR2_IOBE_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_8_LINCR2_IOBE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_LINCR2_TBDE (RW) */
#define RBA_REG_LINFLEXD_8_LINCR2_TBDE_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_8_LINCR2_TBDE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_BIDR_ID (RW) */
#define RBA_REG_LINFLEXD_8_BIDR_ID_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_8_BIDR_ID_LEN                                     RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_8_BIDR_CCS (RW) */
#define RBA_REG_LINFLEXD_8_BIDR_CCS_POS                                    RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_8_BIDR_CCS_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_BIDR_DIR (RW) */
#define RBA_REG_LINFLEXD_8_BIDR_DIR_POS                                    RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_8_BIDR_DIR_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_BIDR_DFL (RW) */
#define RBA_REG_LINFLEXD_8_BIDR_DFL_POS                                    RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_8_BIDR_DFL_LEN                                    RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_8_BDRL_DATA0 (RW) */
#define RBA_REG_LINFLEXD_8_BDRL_DATA0_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_8_BDRL_DATA0_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_8_BDRL_DATA1 (RW) */
#define RBA_REG_LINFLEXD_8_BDRL_DATA1_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_8_BDRL_DATA1_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_8_BDRL_DATA2 (RW) */
#define RBA_REG_LINFLEXD_8_BDRL_DATA2_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_8_BDRL_DATA2_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_8_BDRL_DATA3 (RW) */
#define RBA_REG_LINFLEXD_8_BDRL_DATA3_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_8_BDRL_DATA3_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_8_BDRM_DATA4 (RW) */
#define RBA_REG_LINFLEXD_8_BDRM_DATA4_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_8_BDRM_DATA4_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_8_BDRM_DATA5 (RW) */
#define RBA_REG_LINFLEXD_8_BDRM_DATA5_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_8_BDRM_DATA5_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_8_BDRM_DATA6 (RW) */
#define RBA_REG_LINFLEXD_8_BDRM_DATA6_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_8_BDRM_DATA6_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_8_BDRM_DATA7 (RW) */
#define RBA_REG_LINFLEXD_8_BDRM_DATA7_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_8_BDRM_DATA7_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_8_IFER_FACT (RW) */
#define RBA_REG_LINFLEXD_8_IFER_FACT_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_8_IFER_FACT_LEN                                   RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_8_IFMI_IFMI (RO) */
#define RBA_REG_LINFLEXD_8_IFMI_IFMI_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_8_IFMI_IFMI_LEN                                   RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_8_IFMR_IFM (RW) */
#define RBA_REG_LINFLEXD_8_IFMR_IFM_POS                                    RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_8_IFMR_IFM_LEN                                    RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_8_GCR_SR (RW) */
#define RBA_REG_LINFLEXD_8_GCR_SR_POS                                      RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_8_GCR_SR_LEN                                      RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_GCR_STOP (RW) */
#define RBA_REG_LINFLEXD_8_GCR_STOP_POS                                    RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_8_GCR_STOP_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_GCR_RDLIS (RW) */
#define RBA_REG_LINFLEXD_8_GCR_RDLIS_POS                                   RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_8_GCR_RDLIS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_GCR_TDLIS (RW) */
#define RBA_REG_LINFLEXD_8_GCR_TDLIS_POS                                   RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_8_GCR_TDLIS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_GCR_RDFBM (RW) */
#define RBA_REG_LINFLEXD_8_GCR_RDFBM_POS                                   RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_8_GCR_RDFBM_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_GCR_TDFBM (RW) */
#define RBA_REG_LINFLEXD_8_GCR_TDFBM_POS                                   RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_8_GCR_TDFBM_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_UARTPTO_PTO (RW) */
#define RBA_REG_LINFLEXD_8_UARTPTO_PTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_8_UARTPTO_PTO_LEN                                 RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_8_UARTCTO_CTO (RO) */
#define RBA_REG_LINFLEXD_8_UARTCTO_CTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_8_UARTCTO_CTO_LEN                                 RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_8_DMATXE_DTE (RW) */
#define RBA_REG_LINFLEXD_8_DMATXE_DTE_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_8_DMATXE_DTE_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_8_DMARXE_DRE (RW) */
#define RBA_REG_LINFLEXD_8_DMARXE_DRE_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_8_DMARXE_DRE_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_8_PTD_EN (RW) */
#define RBA_REG_LINFLEXD_8_PTD_EN_POS                                      RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_8_PTD_EN_LEN                                      RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_8_PTD_IFD (RW) */
#define RBA_REG_LINFLEXD_8_PTD_IFD_POS                                     RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_8_PTD_IFD_LEN                                     RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_11_LINCR1_INIT (RW) */
#define RBA_REG_LINFLEXD_11_LINCR1_INIT_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_11_LINCR1_INIT_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINCR1_SLEEP (RW) */
#define RBA_REG_LINFLEXD_11_LINCR1_SLEEP_POS                               RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_11_LINCR1_SLEEP_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINCR1_RBLM (RW) */
#define RBA_REG_LINFLEXD_11_LINCR1_RBLM_POS                                RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_11_LINCR1_RBLM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINCR1_SSBL (RW) */
#define RBA_REG_LINFLEXD_11_LINCR1_SSBL_POS                                RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_11_LINCR1_SSBL_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINCR1_MME (RW) */
#define RBA_REG_LINFLEXD_11_LINCR1_MME_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_11_LINCR1_MME_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINCR1_LBKM (RW) */
#define RBA_REG_LINFLEXD_11_LINCR1_LBKM_POS                                RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_11_LINCR1_LBKM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINCR1_BF (RW) */
#define RBA_REG_LINFLEXD_11_LINCR1_BF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_11_LINCR1_BF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINCR1_MBL (RW) */
#define RBA_REG_LINFLEXD_11_LINCR1_MBL_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_11_LINCR1_MBL_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_11_LINCR1_AUTOWU (RW) */
#define RBA_REG_LINFLEXD_11_LINCR1_AUTOWU_POS                              RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_11_LINCR1_AUTOWU_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINCR1_LASE (RW) */
#define RBA_REG_LINFLEXD_11_LINCR1_LASE_POS                                RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_11_LINCR1_LASE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINCR1_CFD (RW) */
#define RBA_REG_LINFLEXD_11_LINCR1_CFD_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_11_LINCR1_CFD_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINCR1_CCD (RW) */
#define RBA_REG_LINFLEXD_11_LINCR1_CCD_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_11_LINCR1_CCD_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINIER_HRIE (RW) */
#define RBA_REG_LINFLEXD_11_LINIER_HRIE_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_11_LINIER_HRIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINIER_DTIE (RW) */
#define RBA_REG_LINFLEXD_11_LINIER_DTIE_POS                                RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_11_LINIER_DTIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINIER_DRIE (RW) */
#define RBA_REG_LINFLEXD_11_LINIER_DRIE_POS                                RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_11_LINIER_DRIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINIER_DBEIE_TOIE (RW) */
#define RBA_REG_LINFLEXD_11_LINIER_DBEIE_TOIE_POS                          RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_11_LINIER_DBEIE_TOIE_LEN                          RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINIER_DBFIE (RW) */
#define RBA_REG_LINFLEXD_11_LINIER_DBFIE_POS                               RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_11_LINIER_DBFIE_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINIER_WUIE (RW) */
#define RBA_REG_LINFLEXD_11_LINIER_WUIE_POS                                RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_11_LINIER_WUIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINIER_LSIE (RW) */
#define RBA_REG_LINFLEXD_11_LINIER_LSIE_POS                                RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_11_LINIER_LSIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINIER_BOIE (RW) */
#define RBA_REG_LINFLEXD_11_LINIER_BOIE_POS                                RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_11_LINIER_BOIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINIER_FEIE (RW) */
#define RBA_REG_LINFLEXD_11_LINIER_FEIE_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_11_LINIER_FEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINIER_HEIE (RW) */
#define RBA_REG_LINFLEXD_11_LINIER_HEIE_POS                                RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_11_LINIER_HEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINIER_CEIE (RW) */
#define RBA_REG_LINFLEXD_11_LINIER_CEIE_POS                                RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_11_LINIER_CEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINIER_BEIE (RW) */
#define RBA_REG_LINFLEXD_11_LINIER_BEIE_POS                                RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_11_LINIER_BEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINIER_OCIE (RW) */
#define RBA_REG_LINFLEXD_11_LINIER_OCIE_POS                                RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_11_LINIER_OCIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINIER_SZIE (RW) */
#define RBA_REG_LINFLEXD_11_LINIER_SZIE_POS                                RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_11_LINIER_SZIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINSR_HRF (W1C) */
#define RBA_REG_LINFLEXD_11_LINSR_HRF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_11_LINSR_HRF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINSR_DTF (W1C) */
#define RBA_REG_LINFLEXD_11_LINSR_DTF_POS                                  RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_11_LINSR_DTF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINSR_DRF (W1C) */
#define RBA_REG_LINFLEXD_11_LINSR_DRF_POS                                  RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_11_LINSR_DRF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINSR_DBEF (W1C) */
#define RBA_REG_LINFLEXD_11_LINSR_DBEF_POS                                 RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_11_LINSR_DBEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINSR_DBFF (W1C) */
#define RBA_REG_LINFLEXD_11_LINSR_DBFF_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_11_LINSR_DBFF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_11_LINSR_WUF_POS                                  RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_11_LINSR_WUF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINSR_RDI (RO) */
#define RBA_REG_LINFLEXD_11_LINSR_RDI_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_11_LINSR_RDI_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINSR_RXBUSY (RO) */
#define RBA_REG_LINFLEXD_11_LINSR_RXBUSY_POS                               RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_11_LINSR_RXBUSY_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINSR_DRBNE (W1C) */
#define RBA_REG_LINFLEXD_11_LINSR_DRBNE_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_11_LINSR_DRBNE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_11_LINSR_RMB_POS                                  RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_11_LINSR_RMB_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINSR_LINS (RO) */
#define RBA_REG_LINFLEXD_11_LINSR_LINS_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_11_LINSR_LINS_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_11_LINSR_RDC (RO) */
#define RBA_REG_LINFLEXD_11_LINSR_RDC_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_11_LINSR_RDC_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_11_LINSR_AUTOSYNC_COMP (W1C) */
#define RBA_REG_LINFLEXD_11_LINSR_AUTOSYNC_COMP_POS                        RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_11_LINSR_AUTOSYNC_COMP_LEN                        RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINESR_NF (W1C) */
#define RBA_REG_LINFLEXD_11_LINESR_NF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_11_LINESR_NF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINESR_BOF (W1C) */
#define RBA_REG_LINFLEXD_11_LINESR_BOF_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_11_LINESR_BOF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINESR_FEF (W1C) */
#define RBA_REG_LINFLEXD_11_LINESR_FEF_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_11_LINESR_FEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINESR_IDPEF (W1C) */
#define RBA_REG_LINFLEXD_11_LINESR_IDPEF_POS                               RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_11_LINESR_IDPEF_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINESR_SDEF (W1C) */
#define RBA_REG_LINFLEXD_11_LINESR_SDEF_POS                                RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_11_LINESR_SDEF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINESR_SFEF (W1C) */
#define RBA_REG_LINFLEXD_11_LINESR_SFEF_POS                                RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_11_LINESR_SFEF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINESR_CEF (W1C) */
#define RBA_REG_LINFLEXD_11_LINESR_CEF_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_11_LINESR_CEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINESR_BEF (W1C) */
#define RBA_REG_LINFLEXD_11_LINESR_BEF_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_11_LINESR_BEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINESR_OCF (W1C) */
#define RBA_REG_LINFLEXD_11_LINESR_OCF_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_11_LINESR_OCF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINESR_SZF (W1C) */
#define RBA_REG_LINFLEXD_11_LINESR_SZF_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_11_LINESR_SZF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTCR_UART (RW) */
#define RBA_REG_LINFLEXD_11_UARTCR_UART_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_11_UARTCR_UART_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTCR_WL0 (RW) */
#define RBA_REG_LINFLEXD_11_UARTCR_WL0_POS                                 RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_11_UARTCR_WL0_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTCR_PCE (RW) */
#define RBA_REG_LINFLEXD_11_UARTCR_PCE_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_11_UARTCR_PCE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTCR_PC0 (RW) */
#define RBA_REG_LINFLEXD_11_UARTCR_PC0_POS                                 RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_11_UARTCR_PC0_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTCR_TXEN (RW) */
#define RBA_REG_LINFLEXD_11_UARTCR_TXEN_POS                                RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_11_UARTCR_TXEN_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTCR_RXEN (RW) */
#define RBA_REG_LINFLEXD_11_UARTCR_RXEN_POS                                RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_11_UARTCR_RXEN_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTCR_PC1 (RW) */
#define RBA_REG_LINFLEXD_11_UARTCR_PC1_POS                                 RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_11_UARTCR_PC1_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTCR_WL1 (RW) */
#define RBA_REG_LINFLEXD_11_UARTCR_WL1_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_11_UARTCR_WL1_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTCR_TFBM (RW) */
#define RBA_REG_LINFLEXD_11_UARTCR_TFBM_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_11_UARTCR_TFBM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTCR_RFBM (RW) */
#define RBA_REG_LINFLEXD_11_UARTCR_RFBM_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_11_UARTCR_RFBM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTCR_RDFL_RFC (RW) */
#define RBA_REG_LINFLEXD_11_UARTCR_RDFL_RFC_POS                            RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_11_UARTCR_RDFL_RFC_LEN                            RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_11_UARTCR_TDFL_TFC (RW) */
#define RBA_REG_LINFLEXD_11_UARTCR_TDFL_TFC_POS                            RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_11_UARTCR_TDFL_TFC_LEN                            RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_11_UARTCR_WLS (RW) */
#define RBA_REG_LINFLEXD_11_UARTCR_WLS_POS                                 RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_11_UARTCR_WLS_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTCR_SBUR (RW) */
#define RBA_REG_LINFLEXD_11_UARTCR_SBUR_POS                                RBA_REG_LINFLEXD_UL(17)
#define RBA_REG_LINFLEXD_11_UARTCR_SBUR_LEN                                RBA_REG_LINFLEXD_UL(2)

/* RBA_REG_LINFLEXD_11_UARTCR_DTU_PCETX (RW) */
#define RBA_REG_LINFLEXD_11_UARTCR_DTU_PCETX_POS                           RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_11_UARTCR_DTU_PCETX_LEN                           RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTCR_NEF (RW) */
#define RBA_REG_LINFLEXD_11_UARTCR_NEF_POS                                 RBA_REG_LINFLEXD_UL(20)
#define RBA_REG_LINFLEXD_11_UARTCR_NEF_LEN                                 RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_11_UARTCR_ROSE (RW) */
#define RBA_REG_LINFLEXD_11_UARTCR_ROSE_POS                                RBA_REG_LINFLEXD_UL(23)
#define RBA_REG_LINFLEXD_11_UARTCR_ROSE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTCR_OSR (RW) */
#define RBA_REG_LINFLEXD_11_UARTCR_OSR_POS                                 RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_11_UARTCR_OSR_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_11_UARTCR_CSP (RW) */
#define RBA_REG_LINFLEXD_11_UARTCR_CSP_POS                                 RBA_REG_LINFLEXD_UL(28)
#define RBA_REG_LINFLEXD_11_UARTCR_CSP_LEN                                 RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_11_UARTCR_MIS (RW) */
#define RBA_REG_LINFLEXD_11_UARTCR_MIS_POS                                 RBA_REG_LINFLEXD_UL(31)
#define RBA_REG_LINFLEXD_11_UARTCR_MIS_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTSR_NF (W1C) */
#define RBA_REG_LINFLEXD_11_UARTSR_NF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_11_UARTSR_NF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTSR_DTF_TFF (RW) */
#define RBA_REG_LINFLEXD_11_UARTSR_DTF_TFF_POS                             RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_11_UARTSR_DTF_TFF_LEN                             RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTSR_DRF_RFE (RW) */
#define RBA_REG_LINFLEXD_11_UARTSR_DRF_RFE_POS                             RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_11_UARTSR_DRF_RFE_LEN                             RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTSR_TO (W1C) */
#define RBA_REG_LINFLEXD_11_UARTSR_TO_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_11_UARTSR_TO_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTSR_RFNE (RO) */
#define RBA_REG_LINFLEXD_11_UARTSR_RFNE_POS                                RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_11_UARTSR_RFNE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_11_UARTSR_WUF_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_11_UARTSR_WUF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTSR_RDI (W1C) */
#define RBA_REG_LINFLEXD_11_UARTSR_RDI_POS                                 RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_11_UARTSR_RDI_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTSR_BOF (W1C) */
#define RBA_REG_LINFLEXD_11_UARTSR_BOF_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_11_UARTSR_BOF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTSR_FEF (W1C) */
#define RBA_REG_LINFLEXD_11_UARTSR_FEF_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_11_UARTSR_FEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_11_UARTSR_RMB_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_11_UARTSR_RMB_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTSR_PE (W1C) */
#define RBA_REG_LINFLEXD_11_UARTSR_PE_POS                                  RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_11_UARTSR_PE_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_11_UARTSR_OCF (W1C) */
#define RBA_REG_LINFLEXD_11_UARTSR_OCF_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_11_UARTSR_OCF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTSR_SZF (W1C) */
#define RBA_REG_LINFLEXD_11_UARTSR_SZF_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_11_UARTSR_SZF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINTCSR_CNT (RO) */
#define RBA_REG_LINFLEXD_11_LINTCSR_CNT_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_11_LINTCSR_CNT_LEN                                RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_11_LINTCSR_TOCE (RW) */
#define RBA_REG_LINFLEXD_11_LINTCSR_TOCE_POS                               RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_11_LINTCSR_TOCE_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINTCSR_IOT (RW) */
#define RBA_REG_LINFLEXD_11_LINTCSR_IOT_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_11_LINTCSR_IOT_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINTCSR_MODE (RW) */
#define RBA_REG_LINFLEXD_11_LINTCSR_MODE_POS                               RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_11_LINTCSR_MODE_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINOCR_OC1 (RW) */
#define RBA_REG_LINFLEXD_11_LINOCR_OC1_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_11_LINOCR_OC1_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_11_LINOCR_OC2 (RW) */
#define RBA_REG_LINFLEXD_11_LINOCR_OC2_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_11_LINOCR_OC2_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_11_LINTOCR_HTO (RW) */
#define RBA_REG_LINFLEXD_11_LINTOCR_HTO_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_11_LINTOCR_HTO_LEN                                RBA_REG_LINFLEXD_UL(7)

/* RBA_REG_LINFLEXD_11_LINTOCR_RTO (RW) */
#define RBA_REG_LINFLEXD_11_LINTOCR_RTO_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_11_LINTOCR_RTO_LEN                                RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_11_LINFBRR_FBR (RW) */
#define RBA_REG_LINFLEXD_11_LINFBRR_FBR_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_11_LINFBRR_FBR_LEN                                RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_11_LINIBRR_IBR (RW) */
#define RBA_REG_LINFLEXD_11_LINIBRR_IBR_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_11_LINIBRR_IBR_LEN                                RBA_REG_LINFLEXD_UL(20)

/* RBA_REG_LINFLEXD_11_LINCFR_CF (RW) */
#define RBA_REG_LINFLEXD_11_LINCFR_CF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_11_LINCFR_CF_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_11_LINCR2_HTRQ (RW) */
#define RBA_REG_LINFLEXD_11_LINCR2_HTRQ_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_11_LINCR2_HTRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINCR2_ABRQ (RW) */
#define RBA_REG_LINFLEXD_11_LINCR2_ABRQ_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_11_LINCR2_ABRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINCR2_DTRQ (RW) */
#define RBA_REG_LINFLEXD_11_LINCR2_DTRQ_POS                                RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_11_LINCR2_DTRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINCR2_DDRQ (RW) */
#define RBA_REG_LINFLEXD_11_LINCR2_DDRQ_POS                                RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_11_LINCR2_DDRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINCR2_WURQ (RW) */
#define RBA_REG_LINFLEXD_11_LINCR2_WURQ_POS                                RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_11_LINCR2_WURQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINCR2_IOPE (RW) */
#define RBA_REG_LINFLEXD_11_LINCR2_IOPE_POS                                RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_11_LINCR2_IOPE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINCR2_IOBE (RW) */
#define RBA_REG_LINFLEXD_11_LINCR2_IOBE_POS                                RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_11_LINCR2_IOBE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_LINCR2_TBDE (RW) */
#define RBA_REG_LINFLEXD_11_LINCR2_TBDE_POS                                RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_11_LINCR2_TBDE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_BIDR_ID (RW) */
#define RBA_REG_LINFLEXD_11_BIDR_ID_POS                                    RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_11_BIDR_ID_LEN                                    RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_11_BIDR_CCS (RW) */
#define RBA_REG_LINFLEXD_11_BIDR_CCS_POS                                   RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_11_BIDR_CCS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_BIDR_DIR (RW) */
#define RBA_REG_LINFLEXD_11_BIDR_DIR_POS                                   RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_11_BIDR_DIR_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_BIDR_DFL (RW) */
#define RBA_REG_LINFLEXD_11_BIDR_DFL_POS                                   RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_11_BIDR_DFL_LEN                                   RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_11_BDRL_DATA0 (RW) */
#define RBA_REG_LINFLEXD_11_BDRL_DATA0_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_11_BDRL_DATA0_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_11_BDRL_DATA1 (RW) */
#define RBA_REG_LINFLEXD_11_BDRL_DATA1_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_11_BDRL_DATA1_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_11_BDRL_DATA2 (RW) */
#define RBA_REG_LINFLEXD_11_BDRL_DATA2_POS                                 RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_11_BDRL_DATA2_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_11_BDRL_DATA3 (RW) */
#define RBA_REG_LINFLEXD_11_BDRL_DATA3_POS                                 RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_11_BDRL_DATA3_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_11_BDRM_DATA4 (RW) */
#define RBA_REG_LINFLEXD_11_BDRM_DATA4_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_11_BDRM_DATA4_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_11_BDRM_DATA5 (RW) */
#define RBA_REG_LINFLEXD_11_BDRM_DATA5_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_11_BDRM_DATA5_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_11_BDRM_DATA6 (RW) */
#define RBA_REG_LINFLEXD_11_BDRM_DATA6_POS                                 RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_11_BDRM_DATA6_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_11_BDRM_DATA7 (RW) */
#define RBA_REG_LINFLEXD_11_BDRM_DATA7_POS                                 RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_11_BDRM_DATA7_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_11_IFER_FACT (RW) */
#define RBA_REG_LINFLEXD_11_IFER_FACT_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_11_IFER_FACT_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_11_IFMI_IFMI (RO) */
#define RBA_REG_LINFLEXD_11_IFMI_IFMI_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_11_IFMI_IFMI_LEN                                  RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_11_IFMR_IFM (RW) */
#define RBA_REG_LINFLEXD_11_IFMR_IFM_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_11_IFMR_IFM_LEN                                   RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_11_GCR_SR (RW) */
#define RBA_REG_LINFLEXD_11_GCR_SR_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_11_GCR_SR_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_GCR_STOP (RW) */
#define RBA_REG_LINFLEXD_11_GCR_STOP_POS                                   RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_11_GCR_STOP_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_GCR_RDLIS (RW) */
#define RBA_REG_LINFLEXD_11_GCR_RDLIS_POS                                  RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_11_GCR_RDLIS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_GCR_TDLIS (RW) */
#define RBA_REG_LINFLEXD_11_GCR_TDLIS_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_11_GCR_TDLIS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_GCR_RDFBM (RW) */
#define RBA_REG_LINFLEXD_11_GCR_RDFBM_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_11_GCR_RDFBM_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_GCR_TDFBM (RW) */
#define RBA_REG_LINFLEXD_11_GCR_TDFBM_POS                                  RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_11_GCR_TDFBM_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_UARTPTO_PTO (RW) */
#define RBA_REG_LINFLEXD_11_UARTPTO_PTO_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_11_UARTPTO_PTO_LEN                                RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_11_UARTCTO_CTO (RO) */
#define RBA_REG_LINFLEXD_11_UARTCTO_CTO_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_11_UARTCTO_CTO_LEN                                RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_11_DMATXE_DTE (RW) */
#define RBA_REG_LINFLEXD_11_DMATXE_DTE_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_11_DMATXE_DTE_LEN                                 RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_11_DMARXE_DRE (RW) */
#define RBA_REG_LINFLEXD_11_DMARXE_DRE_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_11_DMARXE_DRE_LEN                                 RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_11_PTD_EN (RW) */
#define RBA_REG_LINFLEXD_11_PTD_EN_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_11_PTD_EN_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_11_PTD_IFD (RW) */
#define RBA_REG_LINFLEXD_11_PTD_IFD_POS                                    RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_11_PTD_IFD_LEN                                    RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_1_LINCR1_INIT (RW) */
#define RBA_REG_LINFLEXD_1_LINCR1_INIT_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_1_LINCR1_INIT_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINCR1_SLEEP (RW) */
#define RBA_REG_LINFLEXD_1_LINCR1_SLEEP_POS                                RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_1_LINCR1_SLEEP_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINCR1_RBLM (RW) */
#define RBA_REG_LINFLEXD_1_LINCR1_RBLM_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_1_LINCR1_RBLM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINCR1_SSBL (RW) */
#define RBA_REG_LINFLEXD_1_LINCR1_SSBL_POS                                 RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_1_LINCR1_SSBL_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINCR1_MME (RW) */
#define RBA_REG_LINFLEXD_1_LINCR1_MME_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_1_LINCR1_MME_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINCR1_LBKM (RW) */
#define RBA_REG_LINFLEXD_1_LINCR1_LBKM_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_1_LINCR1_LBKM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINCR1_BF (RW) */
#define RBA_REG_LINFLEXD_1_LINCR1_BF_POS                                   RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_1_LINCR1_BF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINCR1_MBL (RW) */
#define RBA_REG_LINFLEXD_1_LINCR1_MBL_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_1_LINCR1_MBL_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_1_LINCR1_AUTOWU (RW) */
#define RBA_REG_LINFLEXD_1_LINCR1_AUTOWU_POS                               RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_1_LINCR1_AUTOWU_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINCR1_LASE (RW) */
#define RBA_REG_LINFLEXD_1_LINCR1_LASE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_1_LINCR1_LASE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINCR1_CFD (RW) */
#define RBA_REG_LINFLEXD_1_LINCR1_CFD_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_1_LINCR1_CFD_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINCR1_CCD (RW) */
#define RBA_REG_LINFLEXD_1_LINCR1_CCD_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_1_LINCR1_CCD_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINIER_HRIE (RW) */
#define RBA_REG_LINFLEXD_1_LINIER_HRIE_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_1_LINIER_HRIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINIER_DTIE (RW) */
#define RBA_REG_LINFLEXD_1_LINIER_DTIE_POS                                 RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_1_LINIER_DTIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINIER_DRIE (RW) */
#define RBA_REG_LINFLEXD_1_LINIER_DRIE_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_1_LINIER_DRIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINIER_DBEIE_TOIE (RW) */
#define RBA_REG_LINFLEXD_1_LINIER_DBEIE_TOIE_POS                           RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_1_LINIER_DBEIE_TOIE_LEN                           RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINIER_DBFIE (RW) */
#define RBA_REG_LINFLEXD_1_LINIER_DBFIE_POS                                RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_1_LINIER_DBFIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINIER_WUIE (RW) */
#define RBA_REG_LINFLEXD_1_LINIER_WUIE_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_1_LINIER_WUIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINIER_LSIE (RW) */
#define RBA_REG_LINFLEXD_1_LINIER_LSIE_POS                                 RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_1_LINIER_LSIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINIER_BOIE (RW) */
#define RBA_REG_LINFLEXD_1_LINIER_BOIE_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_1_LINIER_BOIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINIER_FEIE (RW) */
#define RBA_REG_LINFLEXD_1_LINIER_FEIE_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_1_LINIER_FEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINIER_HEIE (RW) */
#define RBA_REG_LINFLEXD_1_LINIER_HEIE_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_1_LINIER_HEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINIER_CEIE (RW) */
#define RBA_REG_LINFLEXD_1_LINIER_CEIE_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_1_LINIER_CEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINIER_BEIE (RW) */
#define RBA_REG_LINFLEXD_1_LINIER_BEIE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_1_LINIER_BEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINIER_OCIE (RW) */
#define RBA_REG_LINFLEXD_1_LINIER_OCIE_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_1_LINIER_OCIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINIER_SZIE (RW) */
#define RBA_REG_LINFLEXD_1_LINIER_SZIE_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_1_LINIER_SZIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINSR_HRF (W1C) */
#define RBA_REG_LINFLEXD_1_LINSR_HRF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_1_LINSR_HRF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINSR_DTF (W1C) */
#define RBA_REG_LINFLEXD_1_LINSR_DTF_POS                                   RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_1_LINSR_DTF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINSR_DRF (W1C) */
#define RBA_REG_LINFLEXD_1_LINSR_DRF_POS                                   RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_1_LINSR_DRF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINSR_DBEF (W1C) */
#define RBA_REG_LINFLEXD_1_LINSR_DBEF_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_1_LINSR_DBEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINSR_DBFF (W1C) */
#define RBA_REG_LINFLEXD_1_LINSR_DBFF_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_1_LINSR_DBFF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_1_LINSR_WUF_POS                                   RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_1_LINSR_WUF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINSR_RDI (RO) */
#define RBA_REG_LINFLEXD_1_LINSR_RDI_POS                                   RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_1_LINSR_RDI_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINSR_RXBUSY (RO) */
#define RBA_REG_LINFLEXD_1_LINSR_RXBUSY_POS                                RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_1_LINSR_RXBUSY_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINSR_DRBNE (W1C) */
#define RBA_REG_LINFLEXD_1_LINSR_DRBNE_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_1_LINSR_DRBNE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_1_LINSR_RMB_POS                                   RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_1_LINSR_RMB_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINSR_LINS (RO) */
#define RBA_REG_LINFLEXD_1_LINSR_LINS_POS                                  RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_1_LINSR_LINS_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_1_LINSR_RDC (RO) */
#define RBA_REG_LINFLEXD_1_LINSR_RDC_POS                                   RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_1_LINSR_RDC_LEN                                   RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_1_LINSR_AUTOSYNC_COMP (W1C) */
#define RBA_REG_LINFLEXD_1_LINSR_AUTOSYNC_COMP_POS                         RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_1_LINSR_AUTOSYNC_COMP_LEN                         RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINESR_NF (W1C) */
#define RBA_REG_LINFLEXD_1_LINESR_NF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_1_LINESR_NF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINESR_BOF (W1C) */
#define RBA_REG_LINFLEXD_1_LINESR_BOF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_1_LINESR_BOF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINESR_FEF (W1C) */
#define RBA_REG_LINFLEXD_1_LINESR_FEF_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_1_LINESR_FEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINESR_IDPEF (W1C) */
#define RBA_REG_LINFLEXD_1_LINESR_IDPEF_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_1_LINESR_IDPEF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINESR_SDEF (W1C) */
#define RBA_REG_LINFLEXD_1_LINESR_SDEF_POS                                 RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_1_LINESR_SDEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINESR_SFEF (W1C) */
#define RBA_REG_LINFLEXD_1_LINESR_SFEF_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_1_LINESR_SFEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINESR_CEF (W1C) */
#define RBA_REG_LINFLEXD_1_LINESR_CEF_POS                                  RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_1_LINESR_CEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINESR_BEF (W1C) */
#define RBA_REG_LINFLEXD_1_LINESR_BEF_POS                                  RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_1_LINESR_BEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINESR_OCF (W1C) */
#define RBA_REG_LINFLEXD_1_LINESR_OCF_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_1_LINESR_OCF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINESR_SZF (W1C) */
#define RBA_REG_LINFLEXD_1_LINESR_SZF_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_1_LINESR_SZF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTCR_UART (RW) */
#define RBA_REG_LINFLEXD_1_UARTCR_UART_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_1_UARTCR_UART_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTCR_WL0 (RW) */
#define RBA_REG_LINFLEXD_1_UARTCR_WL0_POS                                  RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_1_UARTCR_WL0_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTCR_PCE (RW) */
#define RBA_REG_LINFLEXD_1_UARTCR_PCE_POS                                  RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_1_UARTCR_PCE_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTCR_PC0 (RW) */
#define RBA_REG_LINFLEXD_1_UARTCR_PC0_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_1_UARTCR_PC0_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTCR_TXEN (RW) */
#define RBA_REG_LINFLEXD_1_UARTCR_TXEN_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_1_UARTCR_TXEN_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTCR_RXEN (RW) */
#define RBA_REG_LINFLEXD_1_UARTCR_RXEN_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_1_UARTCR_RXEN_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTCR_PC1 (RW) */
#define RBA_REG_LINFLEXD_1_UARTCR_PC1_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_1_UARTCR_PC1_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTCR_WL1 (RW) */
#define RBA_REG_LINFLEXD_1_UARTCR_WL1_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_1_UARTCR_WL1_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTCR_TFBM (RW) */
#define RBA_REG_LINFLEXD_1_UARTCR_TFBM_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_1_UARTCR_TFBM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTCR_RFBM (RW) */
#define RBA_REG_LINFLEXD_1_UARTCR_RFBM_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_1_UARTCR_RFBM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTCR_RDFL_RFC (RW) */
#define RBA_REG_LINFLEXD_1_UARTCR_RDFL_RFC_POS                             RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_1_UARTCR_RDFL_RFC_LEN                             RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_1_UARTCR_TDFL_TFC (RW) */
#define RBA_REG_LINFLEXD_1_UARTCR_TDFL_TFC_POS                             RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_1_UARTCR_TDFL_TFC_LEN                             RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_1_UARTCR_WLS (RW) */
#define RBA_REG_LINFLEXD_1_UARTCR_WLS_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_1_UARTCR_WLS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTCR_SBUR (RW) */
#define RBA_REG_LINFLEXD_1_UARTCR_SBUR_POS                                 RBA_REG_LINFLEXD_UL(17)
#define RBA_REG_LINFLEXD_1_UARTCR_SBUR_LEN                                 RBA_REG_LINFLEXD_UL(2)

/* RBA_REG_LINFLEXD_1_UARTCR_DTU_PCETX (RW) */
#define RBA_REG_LINFLEXD_1_UARTCR_DTU_PCETX_POS                            RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_1_UARTCR_DTU_PCETX_LEN                            RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTCR_NEF (RW) */
#define RBA_REG_LINFLEXD_1_UARTCR_NEF_POS                                  RBA_REG_LINFLEXD_UL(20)
#define RBA_REG_LINFLEXD_1_UARTCR_NEF_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_1_UARTCR_ROSE (RW) */
#define RBA_REG_LINFLEXD_1_UARTCR_ROSE_POS                                 RBA_REG_LINFLEXD_UL(23)
#define RBA_REG_LINFLEXD_1_UARTCR_ROSE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTCR_OSR (RW) */
#define RBA_REG_LINFLEXD_1_UARTCR_OSR_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_1_UARTCR_OSR_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_1_UARTCR_CSP (RW) */
#define RBA_REG_LINFLEXD_1_UARTCR_CSP_POS                                  RBA_REG_LINFLEXD_UL(28)
#define RBA_REG_LINFLEXD_1_UARTCR_CSP_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_1_UARTCR_MIS (RW) */
#define RBA_REG_LINFLEXD_1_UARTCR_MIS_POS                                  RBA_REG_LINFLEXD_UL(31)
#define RBA_REG_LINFLEXD_1_UARTCR_MIS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTSR_NF (W1C) */
#define RBA_REG_LINFLEXD_1_UARTSR_NF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_1_UARTSR_NF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTSR_DTF_TFF (RW) */
#define RBA_REG_LINFLEXD_1_UARTSR_DTF_TFF_POS                              RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_1_UARTSR_DTF_TFF_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTSR_DRF_RFE (RW) */
#define RBA_REG_LINFLEXD_1_UARTSR_DRF_RFE_POS                              RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_1_UARTSR_DRF_RFE_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTSR_TO (W1C) */
#define RBA_REG_LINFLEXD_1_UARTSR_TO_POS                                   RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_1_UARTSR_TO_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTSR_RFNE (RO) */
#define RBA_REG_LINFLEXD_1_UARTSR_RFNE_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_1_UARTSR_RFNE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_1_UARTSR_WUF_POS                                  RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_1_UARTSR_WUF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTSR_RDI (W1C) */
#define RBA_REG_LINFLEXD_1_UARTSR_RDI_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_1_UARTSR_RDI_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTSR_BOF (W1C) */
#define RBA_REG_LINFLEXD_1_UARTSR_BOF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_1_UARTSR_BOF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTSR_FEF (W1C) */
#define RBA_REG_LINFLEXD_1_UARTSR_FEF_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_1_UARTSR_FEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_1_UARTSR_RMB_POS                                  RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_1_UARTSR_RMB_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTSR_PE (W1C) */
#define RBA_REG_LINFLEXD_1_UARTSR_PE_POS                                   RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_1_UARTSR_PE_LEN                                   RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_1_UARTSR_OCF (W1C) */
#define RBA_REG_LINFLEXD_1_UARTSR_OCF_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_1_UARTSR_OCF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTSR_SZF (W1C) */
#define RBA_REG_LINFLEXD_1_UARTSR_SZF_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_1_UARTSR_SZF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINTCSR_CNT (RO) */
#define RBA_REG_LINFLEXD_1_LINTCSR_CNT_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_1_LINTCSR_CNT_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_1_LINTCSR_TOCE (RW) */
#define RBA_REG_LINFLEXD_1_LINTCSR_TOCE_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_1_LINTCSR_TOCE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINTCSR_IOT (RW) */
#define RBA_REG_LINFLEXD_1_LINTCSR_IOT_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_1_LINTCSR_IOT_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINTCSR_MODE (RW) */
#define RBA_REG_LINFLEXD_1_LINTCSR_MODE_POS                                RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_1_LINTCSR_MODE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINOCR_OC1 (RW) */
#define RBA_REG_LINFLEXD_1_LINOCR_OC1_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_1_LINOCR_OC1_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_1_LINOCR_OC2 (RW) */
#define RBA_REG_LINFLEXD_1_LINOCR_OC2_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_1_LINOCR_OC2_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_1_LINTOCR_HTO (RW) */
#define RBA_REG_LINFLEXD_1_LINTOCR_HTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_1_LINTOCR_HTO_LEN                                 RBA_REG_LINFLEXD_UL(7)

/* RBA_REG_LINFLEXD_1_LINTOCR_RTO (RW) */
#define RBA_REG_LINFLEXD_1_LINTOCR_RTO_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_1_LINTOCR_RTO_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_1_LINFBRR_FBR (RW) */
#define RBA_REG_LINFLEXD_1_LINFBRR_FBR_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_1_LINFBRR_FBR_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_1_LINIBRR_IBR (RW) */
#define RBA_REG_LINFLEXD_1_LINIBRR_IBR_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_1_LINIBRR_IBR_LEN                                 RBA_REG_LINFLEXD_UL(20)

/* RBA_REG_LINFLEXD_1_LINCFR_CF (RW) */
#define RBA_REG_LINFLEXD_1_LINCFR_CF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_1_LINCFR_CF_LEN                                   RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_1_LINCR2_HTRQ (RW) */
#define RBA_REG_LINFLEXD_1_LINCR2_HTRQ_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_1_LINCR2_HTRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINCR2_ABRQ (RW) */
#define RBA_REG_LINFLEXD_1_LINCR2_ABRQ_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_1_LINCR2_ABRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINCR2_DTRQ (RW) */
#define RBA_REG_LINFLEXD_1_LINCR2_DTRQ_POS                                 RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_1_LINCR2_DTRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINCR2_DDRQ (RW) */
#define RBA_REG_LINFLEXD_1_LINCR2_DDRQ_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_1_LINCR2_DDRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINCR2_WURQ (RW) */
#define RBA_REG_LINFLEXD_1_LINCR2_WURQ_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_1_LINCR2_WURQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINCR2_IOPE (RW) */
#define RBA_REG_LINFLEXD_1_LINCR2_IOPE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_1_LINCR2_IOPE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINCR2_IOBE (RW) */
#define RBA_REG_LINFLEXD_1_LINCR2_IOBE_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_1_LINCR2_IOBE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_LINCR2_TBDE (RW) */
#define RBA_REG_LINFLEXD_1_LINCR2_TBDE_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_1_LINCR2_TBDE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_BIDR_ID (RW) */
#define RBA_REG_LINFLEXD_1_BIDR_ID_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_1_BIDR_ID_LEN                                     RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_1_BIDR_CCS (RW) */
#define RBA_REG_LINFLEXD_1_BIDR_CCS_POS                                    RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_1_BIDR_CCS_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_BIDR_DIR (RW) */
#define RBA_REG_LINFLEXD_1_BIDR_DIR_POS                                    RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_1_BIDR_DIR_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_BIDR_DFL (RW) */
#define RBA_REG_LINFLEXD_1_BIDR_DFL_POS                                    RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_1_BIDR_DFL_LEN                                    RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_1_BDRL_DATA0 (RW) */
#define RBA_REG_LINFLEXD_1_BDRL_DATA0_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_1_BDRL_DATA0_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_1_BDRL_DATA1 (RW) */
#define RBA_REG_LINFLEXD_1_BDRL_DATA1_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_1_BDRL_DATA1_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_1_BDRL_DATA2 (RW) */
#define RBA_REG_LINFLEXD_1_BDRL_DATA2_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_1_BDRL_DATA2_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_1_BDRL_DATA3 (RW) */
#define RBA_REG_LINFLEXD_1_BDRL_DATA3_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_1_BDRL_DATA3_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_1_BDRM_DATA4 (RW) */
#define RBA_REG_LINFLEXD_1_BDRM_DATA4_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_1_BDRM_DATA4_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_1_BDRM_DATA5 (RW) */
#define RBA_REG_LINFLEXD_1_BDRM_DATA5_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_1_BDRM_DATA5_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_1_BDRM_DATA6 (RW) */
#define RBA_REG_LINFLEXD_1_BDRM_DATA6_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_1_BDRM_DATA6_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_1_BDRM_DATA7 (RW) */
#define RBA_REG_LINFLEXD_1_BDRM_DATA7_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_1_BDRM_DATA7_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_1_IFER_FACT (RW) */
#define RBA_REG_LINFLEXD_1_IFER_FACT_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_1_IFER_FACT_LEN                                   RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_1_IFMI_IFMI (RO) */
#define RBA_REG_LINFLEXD_1_IFMI_IFMI_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_1_IFMI_IFMI_LEN                                   RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_1_IFMR_IFM (RW) */
#define RBA_REG_LINFLEXD_1_IFMR_IFM_POS                                    RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_1_IFMR_IFM_LEN                                    RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_1_GCR_SR (RW) */
#define RBA_REG_LINFLEXD_1_GCR_SR_POS                                      RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_1_GCR_SR_LEN                                      RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_GCR_STOP (RW) */
#define RBA_REG_LINFLEXD_1_GCR_STOP_POS                                    RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_1_GCR_STOP_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_GCR_RDLIS (RW) */
#define RBA_REG_LINFLEXD_1_GCR_RDLIS_POS                                   RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_1_GCR_RDLIS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_GCR_TDLIS (RW) */
#define RBA_REG_LINFLEXD_1_GCR_TDLIS_POS                                   RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_1_GCR_TDLIS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_GCR_RDFBM (RW) */
#define RBA_REG_LINFLEXD_1_GCR_RDFBM_POS                                   RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_1_GCR_RDFBM_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_GCR_TDFBM (RW) */
#define RBA_REG_LINFLEXD_1_GCR_TDFBM_POS                                   RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_1_GCR_TDFBM_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_UARTPTO_PTO (RW) */
#define RBA_REG_LINFLEXD_1_UARTPTO_PTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_1_UARTPTO_PTO_LEN                                 RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_1_UARTCTO_CTO (RO) */
#define RBA_REG_LINFLEXD_1_UARTCTO_CTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_1_UARTCTO_CTO_LEN                                 RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_1_DMATXE_DTE (RW) */
#define RBA_REG_LINFLEXD_1_DMATXE_DTE_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_1_DMATXE_DTE_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_1_DMARXE_DRE (RW) */
#define RBA_REG_LINFLEXD_1_DMARXE_DRE_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_1_DMARXE_DRE_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_1_PTD_EN (RW) */
#define RBA_REG_LINFLEXD_1_PTD_EN_POS                                      RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_1_PTD_EN_LEN                                      RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_1_PTD_IFD (RW) */
#define RBA_REG_LINFLEXD_1_PTD_IFD_POS                                     RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_1_PTD_IFD_LEN                                     RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_12_LINCR1_INIT (RW) */
#define RBA_REG_LINFLEXD_12_LINCR1_INIT_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_12_LINCR1_INIT_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINCR1_SLEEP (RW) */
#define RBA_REG_LINFLEXD_12_LINCR1_SLEEP_POS                               RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_12_LINCR1_SLEEP_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINCR1_RBLM (RW) */
#define RBA_REG_LINFLEXD_12_LINCR1_RBLM_POS                                RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_12_LINCR1_RBLM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINCR1_SSBL (RW) */
#define RBA_REG_LINFLEXD_12_LINCR1_SSBL_POS                                RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_12_LINCR1_SSBL_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINCR1_MME (RW) */
#define RBA_REG_LINFLEXD_12_LINCR1_MME_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_12_LINCR1_MME_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINCR1_LBKM (RW) */
#define RBA_REG_LINFLEXD_12_LINCR1_LBKM_POS                                RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_12_LINCR1_LBKM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINCR1_BF (RW) */
#define RBA_REG_LINFLEXD_12_LINCR1_BF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_12_LINCR1_BF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINCR1_MBL (RW) */
#define RBA_REG_LINFLEXD_12_LINCR1_MBL_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_12_LINCR1_MBL_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_12_LINCR1_AUTOWU (RW) */
#define RBA_REG_LINFLEXD_12_LINCR1_AUTOWU_POS                              RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_12_LINCR1_AUTOWU_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINCR1_LASE (RW) */
#define RBA_REG_LINFLEXD_12_LINCR1_LASE_POS                                RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_12_LINCR1_LASE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINCR1_CFD (RW) */
#define RBA_REG_LINFLEXD_12_LINCR1_CFD_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_12_LINCR1_CFD_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINCR1_CCD (RW) */
#define RBA_REG_LINFLEXD_12_LINCR1_CCD_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_12_LINCR1_CCD_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINIER_HRIE (RW) */
#define RBA_REG_LINFLEXD_12_LINIER_HRIE_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_12_LINIER_HRIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINIER_DTIE (RW) */
#define RBA_REG_LINFLEXD_12_LINIER_DTIE_POS                                RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_12_LINIER_DTIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINIER_DRIE (RW) */
#define RBA_REG_LINFLEXD_12_LINIER_DRIE_POS                                RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_12_LINIER_DRIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINIER_DBEIE_TOIE (RW) */
#define RBA_REG_LINFLEXD_12_LINIER_DBEIE_TOIE_POS                          RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_12_LINIER_DBEIE_TOIE_LEN                          RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINIER_DBFIE (RW) */
#define RBA_REG_LINFLEXD_12_LINIER_DBFIE_POS                               RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_12_LINIER_DBFIE_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINIER_WUIE (RW) */
#define RBA_REG_LINFLEXD_12_LINIER_WUIE_POS                                RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_12_LINIER_WUIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINIER_LSIE (RW) */
#define RBA_REG_LINFLEXD_12_LINIER_LSIE_POS                                RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_12_LINIER_LSIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINIER_BOIE (RW) */
#define RBA_REG_LINFLEXD_12_LINIER_BOIE_POS                                RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_12_LINIER_BOIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINIER_FEIE (RW) */
#define RBA_REG_LINFLEXD_12_LINIER_FEIE_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_12_LINIER_FEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINIER_HEIE (RW) */
#define RBA_REG_LINFLEXD_12_LINIER_HEIE_POS                                RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_12_LINIER_HEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINIER_CEIE (RW) */
#define RBA_REG_LINFLEXD_12_LINIER_CEIE_POS                                RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_12_LINIER_CEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINIER_BEIE (RW) */
#define RBA_REG_LINFLEXD_12_LINIER_BEIE_POS                                RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_12_LINIER_BEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINIER_OCIE (RW) */
#define RBA_REG_LINFLEXD_12_LINIER_OCIE_POS                                RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_12_LINIER_OCIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINIER_SZIE (RW) */
#define RBA_REG_LINFLEXD_12_LINIER_SZIE_POS                                RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_12_LINIER_SZIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINSR_HRF (W1C) */
#define RBA_REG_LINFLEXD_12_LINSR_HRF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_12_LINSR_HRF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINSR_DTF (W1C) */
#define RBA_REG_LINFLEXD_12_LINSR_DTF_POS                                  RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_12_LINSR_DTF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINSR_DRF (W1C) */
#define RBA_REG_LINFLEXD_12_LINSR_DRF_POS                                  RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_12_LINSR_DRF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINSR_DBEF (W1C) */
#define RBA_REG_LINFLEXD_12_LINSR_DBEF_POS                                 RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_12_LINSR_DBEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINSR_DBFF (W1C) */
#define RBA_REG_LINFLEXD_12_LINSR_DBFF_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_12_LINSR_DBFF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_12_LINSR_WUF_POS                                  RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_12_LINSR_WUF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINSR_RDI (RO) */
#define RBA_REG_LINFLEXD_12_LINSR_RDI_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_12_LINSR_RDI_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINSR_RXBUSY (RO) */
#define RBA_REG_LINFLEXD_12_LINSR_RXBUSY_POS                               RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_12_LINSR_RXBUSY_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINSR_DRBNE (W1C) */
#define RBA_REG_LINFLEXD_12_LINSR_DRBNE_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_12_LINSR_DRBNE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_12_LINSR_RMB_POS                                  RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_12_LINSR_RMB_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINSR_LINS (RO) */
#define RBA_REG_LINFLEXD_12_LINSR_LINS_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_12_LINSR_LINS_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_12_LINSR_RDC (RO) */
#define RBA_REG_LINFLEXD_12_LINSR_RDC_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_12_LINSR_RDC_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_12_LINSR_AUTOSYNC_COMP (W1C) */
#define RBA_REG_LINFLEXD_12_LINSR_AUTOSYNC_COMP_POS                        RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_12_LINSR_AUTOSYNC_COMP_LEN                        RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINESR_NF (W1C) */
#define RBA_REG_LINFLEXD_12_LINESR_NF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_12_LINESR_NF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINESR_BOF (W1C) */
#define RBA_REG_LINFLEXD_12_LINESR_BOF_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_12_LINESR_BOF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINESR_FEF (W1C) */
#define RBA_REG_LINFLEXD_12_LINESR_FEF_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_12_LINESR_FEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINESR_IDPEF (W1C) */
#define RBA_REG_LINFLEXD_12_LINESR_IDPEF_POS                               RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_12_LINESR_IDPEF_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINESR_SDEF (W1C) */
#define RBA_REG_LINFLEXD_12_LINESR_SDEF_POS                                RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_12_LINESR_SDEF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINESR_SFEF (W1C) */
#define RBA_REG_LINFLEXD_12_LINESR_SFEF_POS                                RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_12_LINESR_SFEF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINESR_CEF (W1C) */
#define RBA_REG_LINFLEXD_12_LINESR_CEF_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_12_LINESR_CEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINESR_BEF (W1C) */
#define RBA_REG_LINFLEXD_12_LINESR_BEF_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_12_LINESR_BEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINESR_OCF (W1C) */
#define RBA_REG_LINFLEXD_12_LINESR_OCF_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_12_LINESR_OCF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINESR_SZF (W1C) */
#define RBA_REG_LINFLEXD_12_LINESR_SZF_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_12_LINESR_SZF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTCR_UART (RW) */
#define RBA_REG_LINFLEXD_12_UARTCR_UART_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_12_UARTCR_UART_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTCR_WL0 (RW) */
#define RBA_REG_LINFLEXD_12_UARTCR_WL0_POS                                 RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_12_UARTCR_WL0_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTCR_PCE (RW) */
#define RBA_REG_LINFLEXD_12_UARTCR_PCE_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_12_UARTCR_PCE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTCR_PC0 (RW) */
#define RBA_REG_LINFLEXD_12_UARTCR_PC0_POS                                 RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_12_UARTCR_PC0_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTCR_TXEN (RW) */
#define RBA_REG_LINFLEXD_12_UARTCR_TXEN_POS                                RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_12_UARTCR_TXEN_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTCR_RXEN (RW) */
#define RBA_REG_LINFLEXD_12_UARTCR_RXEN_POS                                RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_12_UARTCR_RXEN_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTCR_PC1 (RW) */
#define RBA_REG_LINFLEXD_12_UARTCR_PC1_POS                                 RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_12_UARTCR_PC1_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTCR_WL1 (RW) */
#define RBA_REG_LINFLEXD_12_UARTCR_WL1_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_12_UARTCR_WL1_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTCR_TFBM (RW) */
#define RBA_REG_LINFLEXD_12_UARTCR_TFBM_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_12_UARTCR_TFBM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTCR_RFBM (RW) */
#define RBA_REG_LINFLEXD_12_UARTCR_RFBM_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_12_UARTCR_RFBM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTCR_RDFL_RFC (RW) */
#define RBA_REG_LINFLEXD_12_UARTCR_RDFL_RFC_POS                            RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_12_UARTCR_RDFL_RFC_LEN                            RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_12_UARTCR_TDFL_TFC (RW) */
#define RBA_REG_LINFLEXD_12_UARTCR_TDFL_TFC_POS                            RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_12_UARTCR_TDFL_TFC_LEN                            RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_12_UARTCR_WLS (RW) */
#define RBA_REG_LINFLEXD_12_UARTCR_WLS_POS                                 RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_12_UARTCR_WLS_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTCR_SBUR (RW) */
#define RBA_REG_LINFLEXD_12_UARTCR_SBUR_POS                                RBA_REG_LINFLEXD_UL(17)
#define RBA_REG_LINFLEXD_12_UARTCR_SBUR_LEN                                RBA_REG_LINFLEXD_UL(2)

/* RBA_REG_LINFLEXD_12_UARTCR_DTU_PCETX (RW) */
#define RBA_REG_LINFLEXD_12_UARTCR_DTU_PCETX_POS                           RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_12_UARTCR_DTU_PCETX_LEN                           RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTCR_NEF (RW) */
#define RBA_REG_LINFLEXD_12_UARTCR_NEF_POS                                 RBA_REG_LINFLEXD_UL(20)
#define RBA_REG_LINFLEXD_12_UARTCR_NEF_LEN                                 RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_12_UARTCR_ROSE (RW) */
#define RBA_REG_LINFLEXD_12_UARTCR_ROSE_POS                                RBA_REG_LINFLEXD_UL(23)
#define RBA_REG_LINFLEXD_12_UARTCR_ROSE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTCR_OSR (RW) */
#define RBA_REG_LINFLEXD_12_UARTCR_OSR_POS                                 RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_12_UARTCR_OSR_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_12_UARTCR_CSP (RW) */
#define RBA_REG_LINFLEXD_12_UARTCR_CSP_POS                                 RBA_REG_LINFLEXD_UL(28)
#define RBA_REG_LINFLEXD_12_UARTCR_CSP_LEN                                 RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_12_UARTCR_MIS (RW) */
#define RBA_REG_LINFLEXD_12_UARTCR_MIS_POS                                 RBA_REG_LINFLEXD_UL(31)
#define RBA_REG_LINFLEXD_12_UARTCR_MIS_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTSR_NF (W1C) */
#define RBA_REG_LINFLEXD_12_UARTSR_NF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_12_UARTSR_NF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTSR_DTF_TFF (RW) */
#define RBA_REG_LINFLEXD_12_UARTSR_DTF_TFF_POS                             RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_12_UARTSR_DTF_TFF_LEN                             RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTSR_DRF_RFE (RW) */
#define RBA_REG_LINFLEXD_12_UARTSR_DRF_RFE_POS                             RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_12_UARTSR_DRF_RFE_LEN                             RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTSR_TO (W1C) */
#define RBA_REG_LINFLEXD_12_UARTSR_TO_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_12_UARTSR_TO_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTSR_RFNE (RO) */
#define RBA_REG_LINFLEXD_12_UARTSR_RFNE_POS                                RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_12_UARTSR_RFNE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_12_UARTSR_WUF_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_12_UARTSR_WUF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTSR_RDI (W1C) */
#define RBA_REG_LINFLEXD_12_UARTSR_RDI_POS                                 RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_12_UARTSR_RDI_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTSR_BOF (W1C) */
#define RBA_REG_LINFLEXD_12_UARTSR_BOF_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_12_UARTSR_BOF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTSR_FEF (W1C) */
#define RBA_REG_LINFLEXD_12_UARTSR_FEF_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_12_UARTSR_FEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_12_UARTSR_RMB_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_12_UARTSR_RMB_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTSR_PE (W1C) */
#define RBA_REG_LINFLEXD_12_UARTSR_PE_POS                                  RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_12_UARTSR_PE_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_12_UARTSR_OCF (W1C) */
#define RBA_REG_LINFLEXD_12_UARTSR_OCF_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_12_UARTSR_OCF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTSR_SZF (W1C) */
#define RBA_REG_LINFLEXD_12_UARTSR_SZF_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_12_UARTSR_SZF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINTCSR_CNT (RO) */
#define RBA_REG_LINFLEXD_12_LINTCSR_CNT_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_12_LINTCSR_CNT_LEN                                RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_12_LINTCSR_TOCE (RW) */
#define RBA_REG_LINFLEXD_12_LINTCSR_TOCE_POS                               RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_12_LINTCSR_TOCE_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINTCSR_IOT (RW) */
#define RBA_REG_LINFLEXD_12_LINTCSR_IOT_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_12_LINTCSR_IOT_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINTCSR_MODE (RW) */
#define RBA_REG_LINFLEXD_12_LINTCSR_MODE_POS                               RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_12_LINTCSR_MODE_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINOCR_OC1 (RW) */
#define RBA_REG_LINFLEXD_12_LINOCR_OC1_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_12_LINOCR_OC1_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_12_LINOCR_OC2 (RW) */
#define RBA_REG_LINFLEXD_12_LINOCR_OC2_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_12_LINOCR_OC2_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_12_LINTOCR_HTO (RW) */
#define RBA_REG_LINFLEXD_12_LINTOCR_HTO_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_12_LINTOCR_HTO_LEN                                RBA_REG_LINFLEXD_UL(7)

/* RBA_REG_LINFLEXD_12_LINTOCR_RTO (RW) */
#define RBA_REG_LINFLEXD_12_LINTOCR_RTO_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_12_LINTOCR_RTO_LEN                                RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_12_LINFBRR_FBR (RW) */
#define RBA_REG_LINFLEXD_12_LINFBRR_FBR_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_12_LINFBRR_FBR_LEN                                RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_12_LINIBRR_IBR (RW) */
#define RBA_REG_LINFLEXD_12_LINIBRR_IBR_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_12_LINIBRR_IBR_LEN                                RBA_REG_LINFLEXD_UL(20)

/* RBA_REG_LINFLEXD_12_LINCFR_CF (RW) */
#define RBA_REG_LINFLEXD_12_LINCFR_CF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_12_LINCFR_CF_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_12_LINCR2_HTRQ (RW) */
#define RBA_REG_LINFLEXD_12_LINCR2_HTRQ_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_12_LINCR2_HTRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINCR2_ABRQ (RW) */
#define RBA_REG_LINFLEXD_12_LINCR2_ABRQ_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_12_LINCR2_ABRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINCR2_DTRQ (RW) */
#define RBA_REG_LINFLEXD_12_LINCR2_DTRQ_POS                                RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_12_LINCR2_DTRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINCR2_DDRQ (RW) */
#define RBA_REG_LINFLEXD_12_LINCR2_DDRQ_POS                                RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_12_LINCR2_DDRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINCR2_WURQ (RW) */
#define RBA_REG_LINFLEXD_12_LINCR2_WURQ_POS                                RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_12_LINCR2_WURQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINCR2_IOPE (RW) */
#define RBA_REG_LINFLEXD_12_LINCR2_IOPE_POS                                RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_12_LINCR2_IOPE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINCR2_IOBE (RW) */
#define RBA_REG_LINFLEXD_12_LINCR2_IOBE_POS                                RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_12_LINCR2_IOBE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_LINCR2_TBDE (RW) */
#define RBA_REG_LINFLEXD_12_LINCR2_TBDE_POS                                RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_12_LINCR2_TBDE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_BIDR_ID (RW) */
#define RBA_REG_LINFLEXD_12_BIDR_ID_POS                                    RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_12_BIDR_ID_LEN                                    RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_12_BIDR_CCS (RW) */
#define RBA_REG_LINFLEXD_12_BIDR_CCS_POS                                   RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_12_BIDR_CCS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_BIDR_DIR (RW) */
#define RBA_REG_LINFLEXD_12_BIDR_DIR_POS                                   RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_12_BIDR_DIR_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_BIDR_DFL (RW) */
#define RBA_REG_LINFLEXD_12_BIDR_DFL_POS                                   RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_12_BIDR_DFL_LEN                                   RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_12_BDRL_DATA0 (RW) */
#define RBA_REG_LINFLEXD_12_BDRL_DATA0_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_12_BDRL_DATA0_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_12_BDRL_DATA1 (RW) */
#define RBA_REG_LINFLEXD_12_BDRL_DATA1_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_12_BDRL_DATA1_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_12_BDRL_DATA2 (RW) */
#define RBA_REG_LINFLEXD_12_BDRL_DATA2_POS                                 RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_12_BDRL_DATA2_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_12_BDRL_DATA3 (RW) */
#define RBA_REG_LINFLEXD_12_BDRL_DATA3_POS                                 RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_12_BDRL_DATA3_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_12_BDRM_DATA4 (RW) */
#define RBA_REG_LINFLEXD_12_BDRM_DATA4_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_12_BDRM_DATA4_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_12_BDRM_DATA5 (RW) */
#define RBA_REG_LINFLEXD_12_BDRM_DATA5_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_12_BDRM_DATA5_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_12_BDRM_DATA6 (RW) */
#define RBA_REG_LINFLEXD_12_BDRM_DATA6_POS                                 RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_12_BDRM_DATA6_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_12_BDRM_DATA7 (RW) */
#define RBA_REG_LINFLEXD_12_BDRM_DATA7_POS                                 RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_12_BDRM_DATA7_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_12_IFER_FACT (RW) */
#define RBA_REG_LINFLEXD_12_IFER_FACT_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_12_IFER_FACT_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_12_IFMI_IFMI (RO) */
#define RBA_REG_LINFLEXD_12_IFMI_IFMI_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_12_IFMI_IFMI_LEN                                  RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_12_IFMR_IFM (RW) */
#define RBA_REG_LINFLEXD_12_IFMR_IFM_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_12_IFMR_IFM_LEN                                   RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_12_GCR_SR (RW) */
#define RBA_REG_LINFLEXD_12_GCR_SR_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_12_GCR_SR_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_GCR_STOP (RW) */
#define RBA_REG_LINFLEXD_12_GCR_STOP_POS                                   RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_12_GCR_STOP_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_GCR_RDLIS (RW) */
#define RBA_REG_LINFLEXD_12_GCR_RDLIS_POS                                  RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_12_GCR_RDLIS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_GCR_TDLIS (RW) */
#define RBA_REG_LINFLEXD_12_GCR_TDLIS_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_12_GCR_TDLIS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_GCR_RDFBM (RW) */
#define RBA_REG_LINFLEXD_12_GCR_RDFBM_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_12_GCR_RDFBM_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_GCR_TDFBM (RW) */
#define RBA_REG_LINFLEXD_12_GCR_TDFBM_POS                                  RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_12_GCR_TDFBM_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_UARTPTO_PTO (RW) */
#define RBA_REG_LINFLEXD_12_UARTPTO_PTO_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_12_UARTPTO_PTO_LEN                                RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_12_UARTCTO_CTO (RO) */
#define RBA_REG_LINFLEXD_12_UARTCTO_CTO_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_12_UARTCTO_CTO_LEN                                RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_12_DMATXE_DTE (RW) */
#define RBA_REG_LINFLEXD_12_DMATXE_DTE_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_12_DMATXE_DTE_LEN                                 RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_12_DMARXE_DRE (RW) */
#define RBA_REG_LINFLEXD_12_DMARXE_DRE_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_12_DMARXE_DRE_LEN                                 RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_12_PTD_EN (RW) */
#define RBA_REG_LINFLEXD_12_PTD_EN_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_12_PTD_EN_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_12_PTD_IFD (RW) */
#define RBA_REG_LINFLEXD_12_PTD_IFD_POS                                    RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_12_PTD_IFD_LEN                                    RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_0_LINCR1_INIT (RW) */
#define RBA_REG_LINFLEXD_0_LINCR1_INIT_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_LINCR1_INIT_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINCR1_SLEEP (RW) */
#define RBA_REG_LINFLEXD_0_LINCR1_SLEEP_POS                                RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_0_LINCR1_SLEEP_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINCR1_RBLM (RW) */
#define RBA_REG_LINFLEXD_0_LINCR1_RBLM_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_0_LINCR1_RBLM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINCR1_SSBL (RW) */
#define RBA_REG_LINFLEXD_0_LINCR1_SSBL_POS                                 RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_0_LINCR1_SSBL_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINCR1_MME (RW) */
#define RBA_REG_LINFLEXD_0_LINCR1_MME_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_0_LINCR1_MME_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINCR1_LBKM (RW) */
#define RBA_REG_LINFLEXD_0_LINCR1_LBKM_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_0_LINCR1_LBKM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINCR1_BF (RW) */
#define RBA_REG_LINFLEXD_0_LINCR1_BF_POS                                   RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_0_LINCR1_BF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINCR1_MBL (RW) */
#define RBA_REG_LINFLEXD_0_LINCR1_MBL_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_0_LINCR1_MBL_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_0_LINCR1_AUTOWU (RW) */
#define RBA_REG_LINFLEXD_0_LINCR1_AUTOWU_POS                               RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_0_LINCR1_AUTOWU_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINCR1_LASE (RW) */
#define RBA_REG_LINFLEXD_0_LINCR1_LASE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_0_LINCR1_LASE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINCR1_CFD (RW) */
#define RBA_REG_LINFLEXD_0_LINCR1_CFD_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_0_LINCR1_CFD_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINCR1_CCD (RW) */
#define RBA_REG_LINFLEXD_0_LINCR1_CCD_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_0_LINCR1_CCD_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINIER_HRIE (RW) */
#define RBA_REG_LINFLEXD_0_LINIER_HRIE_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_LINIER_HRIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINIER_DTIE (RW) */
#define RBA_REG_LINFLEXD_0_LINIER_DTIE_POS                                 RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_0_LINIER_DTIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINIER_DRIE (RW) */
#define RBA_REG_LINFLEXD_0_LINIER_DRIE_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_0_LINIER_DRIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINIER_DBEIE_TOIE (RW) */
#define RBA_REG_LINFLEXD_0_LINIER_DBEIE_TOIE_POS                           RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_0_LINIER_DBEIE_TOIE_LEN                           RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINIER_DBFIE (RW) */
#define RBA_REG_LINFLEXD_0_LINIER_DBFIE_POS                                RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_0_LINIER_DBFIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINIER_WUIE (RW) */
#define RBA_REG_LINFLEXD_0_LINIER_WUIE_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_0_LINIER_WUIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINIER_LSIE (RW) */
#define RBA_REG_LINFLEXD_0_LINIER_LSIE_POS                                 RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_0_LINIER_LSIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINIER_BOIE (RW) */
#define RBA_REG_LINFLEXD_0_LINIER_BOIE_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_0_LINIER_BOIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINIER_FEIE (RW) */
#define RBA_REG_LINFLEXD_0_LINIER_FEIE_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_0_LINIER_FEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINIER_HEIE (RW) */
#define RBA_REG_LINFLEXD_0_LINIER_HEIE_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_0_LINIER_HEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINIER_CEIE (RW) */
#define RBA_REG_LINFLEXD_0_LINIER_CEIE_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_0_LINIER_CEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINIER_BEIE (RW) */
#define RBA_REG_LINFLEXD_0_LINIER_BEIE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_0_LINIER_BEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINIER_OCIE (RW) */
#define RBA_REG_LINFLEXD_0_LINIER_OCIE_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_0_LINIER_OCIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINIER_SZIE (RW) */
#define RBA_REG_LINFLEXD_0_LINIER_SZIE_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_0_LINIER_SZIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINSR_HRF (W1C) */
#define RBA_REG_LINFLEXD_0_LINSR_HRF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_LINSR_HRF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINSR_DTF (W1C) */
#define RBA_REG_LINFLEXD_0_LINSR_DTF_POS                                   RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_0_LINSR_DTF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINSR_DRF (W1C) */
#define RBA_REG_LINFLEXD_0_LINSR_DRF_POS                                   RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_0_LINSR_DRF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINSR_DBEF (W1C) */
#define RBA_REG_LINFLEXD_0_LINSR_DBEF_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_0_LINSR_DBEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINSR_DBFF (W1C) */
#define RBA_REG_LINFLEXD_0_LINSR_DBFF_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_0_LINSR_DBFF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_0_LINSR_WUF_POS                                   RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_0_LINSR_WUF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINSR_RDI (RO) */
#define RBA_REG_LINFLEXD_0_LINSR_RDI_POS                                   RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_0_LINSR_RDI_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINSR_RXBUSY (RO) */
#define RBA_REG_LINFLEXD_0_LINSR_RXBUSY_POS                                RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_0_LINSR_RXBUSY_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINSR_DRBNE (W1C) */
#define RBA_REG_LINFLEXD_0_LINSR_DRBNE_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_0_LINSR_DRBNE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_0_LINSR_RMB_POS                                   RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_0_LINSR_RMB_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINSR_LINS (RO) */
#define RBA_REG_LINFLEXD_0_LINSR_LINS_POS                                  RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_0_LINSR_LINS_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_0_LINSR_RDC (RO) */
#define RBA_REG_LINFLEXD_0_LINSR_RDC_POS                                   RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_0_LINSR_RDC_LEN                                   RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_0_LINSR_AUTOSYNC_COMP (W1C) */
#define RBA_REG_LINFLEXD_0_LINSR_AUTOSYNC_COMP_POS                         RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_0_LINSR_AUTOSYNC_COMP_LEN                         RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINESR_NF (W1C) */
#define RBA_REG_LINFLEXD_0_LINESR_NF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_LINESR_NF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINESR_BOF (W1C) */
#define RBA_REG_LINFLEXD_0_LINESR_BOF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_0_LINESR_BOF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINESR_FEF (W1C) */
#define RBA_REG_LINFLEXD_0_LINESR_FEF_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_0_LINESR_FEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINESR_IDPEF (W1C) */
#define RBA_REG_LINFLEXD_0_LINESR_IDPEF_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_0_LINESR_IDPEF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINESR_SDEF (W1C) */
#define RBA_REG_LINFLEXD_0_LINESR_SDEF_POS                                 RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_0_LINESR_SDEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINESR_SFEF (W1C) */
#define RBA_REG_LINFLEXD_0_LINESR_SFEF_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_0_LINESR_SFEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINESR_CEF (W1C) */
#define RBA_REG_LINFLEXD_0_LINESR_CEF_POS                                  RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_0_LINESR_CEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINESR_BEF (W1C) */
#define RBA_REG_LINFLEXD_0_LINESR_BEF_POS                                  RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_0_LINESR_BEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINESR_OCF (W1C) */
#define RBA_REG_LINFLEXD_0_LINESR_OCF_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_0_LINESR_OCF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINESR_SZF (W1C) */
#define RBA_REG_LINFLEXD_0_LINESR_SZF_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_0_LINESR_SZF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTCR_UART (RW) */
#define RBA_REG_LINFLEXD_0_UARTCR_UART_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_UARTCR_UART_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTCR_WL0 (RW) */
#define RBA_REG_LINFLEXD_0_UARTCR_WL0_POS                                  RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_0_UARTCR_WL0_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTCR_PCE (RW) */
#define RBA_REG_LINFLEXD_0_UARTCR_PCE_POS                                  RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_0_UARTCR_PCE_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTCR_PC0 (RW) */
#define RBA_REG_LINFLEXD_0_UARTCR_PC0_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_0_UARTCR_PC0_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTCR_TXEN (RW) */
#define RBA_REG_LINFLEXD_0_UARTCR_TXEN_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_0_UARTCR_TXEN_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTCR_RXEN (RW) */
#define RBA_REG_LINFLEXD_0_UARTCR_RXEN_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_0_UARTCR_RXEN_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTCR_PC1 (RW) */
#define RBA_REG_LINFLEXD_0_UARTCR_PC1_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_0_UARTCR_PC1_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTCR_WL1 (RW) */
#define RBA_REG_LINFLEXD_0_UARTCR_WL1_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_0_UARTCR_WL1_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTCR_TFBM (RW) */
#define RBA_REG_LINFLEXD_0_UARTCR_TFBM_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_0_UARTCR_TFBM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTCR_RFBM (RW) */
#define RBA_REG_LINFLEXD_0_UARTCR_RFBM_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_0_UARTCR_RFBM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTCR_RDFL_RFC (RW) */
#define RBA_REG_LINFLEXD_0_UARTCR_RDFL_RFC_POS                             RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_0_UARTCR_RDFL_RFC_LEN                             RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_0_UARTCR_TDFL_TFC (RW) */
#define RBA_REG_LINFLEXD_0_UARTCR_TDFL_TFC_POS                             RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_0_UARTCR_TDFL_TFC_LEN                             RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_0_UARTCR_WLS (RW) */
#define RBA_REG_LINFLEXD_0_UARTCR_WLS_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_0_UARTCR_WLS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTCR_SBUR (RW) */
#define RBA_REG_LINFLEXD_0_UARTCR_SBUR_POS                                 RBA_REG_LINFLEXD_UL(17)
#define RBA_REG_LINFLEXD_0_UARTCR_SBUR_LEN                                 RBA_REG_LINFLEXD_UL(2)

/* RBA_REG_LINFLEXD_0_UARTCR_DTU_PCETX (RW) */
#define RBA_REG_LINFLEXD_0_UARTCR_DTU_PCETX_POS                            RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_0_UARTCR_DTU_PCETX_LEN                            RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTCR_NEF (RW) */
#define RBA_REG_LINFLEXD_0_UARTCR_NEF_POS                                  RBA_REG_LINFLEXD_UL(20)
#define RBA_REG_LINFLEXD_0_UARTCR_NEF_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_0_UARTCR_ROSE (RW) */
#define RBA_REG_LINFLEXD_0_UARTCR_ROSE_POS                                 RBA_REG_LINFLEXD_UL(23)
#define RBA_REG_LINFLEXD_0_UARTCR_ROSE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTCR_OSR (RW) */
#define RBA_REG_LINFLEXD_0_UARTCR_OSR_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_0_UARTCR_OSR_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_0_UARTCR_CSP (RW) */
#define RBA_REG_LINFLEXD_0_UARTCR_CSP_POS                                  RBA_REG_LINFLEXD_UL(28)
#define RBA_REG_LINFLEXD_0_UARTCR_CSP_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_0_UARTCR_MIS (RW) */
#define RBA_REG_LINFLEXD_0_UARTCR_MIS_POS                                  RBA_REG_LINFLEXD_UL(31)
#define RBA_REG_LINFLEXD_0_UARTCR_MIS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTSR_NF (W1C) */
#define RBA_REG_LINFLEXD_0_UARTSR_NF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_UARTSR_NF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTSR_DTF_TFF (RW) */
#define RBA_REG_LINFLEXD_0_UARTSR_DTF_TFF_POS                              RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_0_UARTSR_DTF_TFF_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTSR_DRF_RFE (RW) */
#define RBA_REG_LINFLEXD_0_UARTSR_DRF_RFE_POS                              RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_0_UARTSR_DRF_RFE_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTSR_TO (W1C) */
#define RBA_REG_LINFLEXD_0_UARTSR_TO_POS                                   RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_0_UARTSR_TO_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTSR_RFNE (RO) */
#define RBA_REG_LINFLEXD_0_UARTSR_RFNE_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_0_UARTSR_RFNE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_0_UARTSR_WUF_POS                                  RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_0_UARTSR_WUF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTSR_RDI (W1C) */
#define RBA_REG_LINFLEXD_0_UARTSR_RDI_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_0_UARTSR_RDI_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTSR_BOF (W1C) */
#define RBA_REG_LINFLEXD_0_UARTSR_BOF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_0_UARTSR_BOF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTSR_FEF (W1C) */
#define RBA_REG_LINFLEXD_0_UARTSR_FEF_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_0_UARTSR_FEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_0_UARTSR_RMB_POS                                  RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_0_UARTSR_RMB_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTSR_PE (W1C) */
#define RBA_REG_LINFLEXD_0_UARTSR_PE_POS                                   RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_0_UARTSR_PE_LEN                                   RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_0_UARTSR_OCF (W1C) */
#define RBA_REG_LINFLEXD_0_UARTSR_OCF_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_0_UARTSR_OCF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTSR_SZF (W1C) */
#define RBA_REG_LINFLEXD_0_UARTSR_SZF_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_0_UARTSR_SZF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINTCSR_CNT (RO) */
#define RBA_REG_LINFLEXD_0_LINTCSR_CNT_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_LINTCSR_CNT_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_0_LINTCSR_TOCE (RW) */
#define RBA_REG_LINFLEXD_0_LINTCSR_TOCE_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_0_LINTCSR_TOCE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINTCSR_IOT (RW) */
#define RBA_REG_LINFLEXD_0_LINTCSR_IOT_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_0_LINTCSR_IOT_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINTCSR_MODE (RW) */
#define RBA_REG_LINFLEXD_0_LINTCSR_MODE_POS                                RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_0_LINTCSR_MODE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINOCR_OC1 (RW) */
#define RBA_REG_LINFLEXD_0_LINOCR_OC1_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_LINOCR_OC1_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_0_LINOCR_OC2 (RW) */
#define RBA_REG_LINFLEXD_0_LINOCR_OC2_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_0_LINOCR_OC2_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_0_LINTOCR_HTO (RW) */
#define RBA_REG_LINFLEXD_0_LINTOCR_HTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_LINTOCR_HTO_LEN                                 RBA_REG_LINFLEXD_UL(7)

/* RBA_REG_LINFLEXD_0_LINTOCR_RTO (RW) */
#define RBA_REG_LINFLEXD_0_LINTOCR_RTO_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_0_LINTOCR_RTO_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_0_LINFBRR_FBR (RW) */
#define RBA_REG_LINFLEXD_0_LINFBRR_FBR_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_LINFBRR_FBR_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_0_LINIBRR_IBR (RW) */
#define RBA_REG_LINFLEXD_0_LINIBRR_IBR_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_LINIBRR_IBR_LEN                                 RBA_REG_LINFLEXD_UL(20)

/* RBA_REG_LINFLEXD_0_LINCFR_CF (RW) */
#define RBA_REG_LINFLEXD_0_LINCFR_CF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_LINCFR_CF_LEN                                   RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_0_LINCR2_HTRQ (RW) */
#define RBA_REG_LINFLEXD_0_LINCR2_HTRQ_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_0_LINCR2_HTRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINCR2_ABRQ (RW) */
#define RBA_REG_LINFLEXD_0_LINCR2_ABRQ_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_0_LINCR2_ABRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINCR2_DTRQ (RW) */
#define RBA_REG_LINFLEXD_0_LINCR2_DTRQ_POS                                 RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_0_LINCR2_DTRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINCR2_DDRQ (RW) */
#define RBA_REG_LINFLEXD_0_LINCR2_DDRQ_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_0_LINCR2_DDRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINCR2_WURQ (RW) */
#define RBA_REG_LINFLEXD_0_LINCR2_WURQ_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_0_LINCR2_WURQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINCR2_IOPE (RW) */
#define RBA_REG_LINFLEXD_0_LINCR2_IOPE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_0_LINCR2_IOPE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINCR2_IOBE (RW) */
#define RBA_REG_LINFLEXD_0_LINCR2_IOBE_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_0_LINCR2_IOBE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_LINCR2_TBDE (RW) */
#define RBA_REG_LINFLEXD_0_LINCR2_TBDE_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_0_LINCR2_TBDE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_BIDR_ID (RW) */
#define RBA_REG_LINFLEXD_0_BIDR_ID_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_BIDR_ID_LEN                                     RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_0_BIDR_CCS (RW) */
#define RBA_REG_LINFLEXD_0_BIDR_CCS_POS                                    RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_0_BIDR_CCS_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_BIDR_DIR (RW) */
#define RBA_REG_LINFLEXD_0_BIDR_DIR_POS                                    RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_0_BIDR_DIR_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_BIDR_DFL (RW) */
#define RBA_REG_LINFLEXD_0_BIDR_DFL_POS                                    RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_0_BIDR_DFL_LEN                                    RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_0_BDRL_DATA0 (RW) */
#define RBA_REG_LINFLEXD_0_BDRL_DATA0_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_BDRL_DATA0_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_0_BDRL_DATA1 (RW) */
#define RBA_REG_LINFLEXD_0_BDRL_DATA1_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_0_BDRL_DATA1_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_0_BDRL_DATA2 (RW) */
#define RBA_REG_LINFLEXD_0_BDRL_DATA2_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_0_BDRL_DATA2_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_0_BDRL_DATA3 (RW) */
#define RBA_REG_LINFLEXD_0_BDRL_DATA3_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_0_BDRL_DATA3_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_0_BDRM_DATA4 (RW) */
#define RBA_REG_LINFLEXD_0_BDRM_DATA4_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_BDRM_DATA4_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_0_BDRM_DATA5 (RW) */
#define RBA_REG_LINFLEXD_0_BDRM_DATA5_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_0_BDRM_DATA5_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_0_BDRM_DATA6 (RW) */
#define RBA_REG_LINFLEXD_0_BDRM_DATA6_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_0_BDRM_DATA6_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_0_BDRM_DATA7 (RW) */
#define RBA_REG_LINFLEXD_0_BDRM_DATA7_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_0_BDRM_DATA7_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_0_IFER_FACT (RW) */
#define RBA_REG_LINFLEXD_0_IFER_FACT_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_IFER_FACT_LEN                                   RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_0_IFMI_IFMI (RO) */
#define RBA_REG_LINFLEXD_0_IFMI_IFMI_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_IFMI_IFMI_LEN                                   RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_0_IFMR_IFM (RW) */
#define RBA_REG_LINFLEXD_0_IFMR_IFM_POS                                    RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_IFMR_IFM_LEN                                    RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_0_GCR_SR (RW) */
#define RBA_REG_LINFLEXD_0_GCR_SR_POS                                      RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_GCR_SR_LEN                                      RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_GCR_STOP (RW) */
#define RBA_REG_LINFLEXD_0_GCR_STOP_POS                                    RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_0_GCR_STOP_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_GCR_RDLIS (RW) */
#define RBA_REG_LINFLEXD_0_GCR_RDLIS_POS                                   RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_0_GCR_RDLIS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_GCR_TDLIS (RW) */
#define RBA_REG_LINFLEXD_0_GCR_TDLIS_POS                                   RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_0_GCR_TDLIS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_GCR_RDFBM (RW) */
#define RBA_REG_LINFLEXD_0_GCR_RDFBM_POS                                   RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_0_GCR_RDFBM_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_GCR_TDFBM (RW) */
#define RBA_REG_LINFLEXD_0_GCR_TDFBM_POS                                   RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_0_GCR_TDFBM_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_UARTPTO_PTO (RW) */
#define RBA_REG_LINFLEXD_0_UARTPTO_PTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_UARTPTO_PTO_LEN                                 RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_0_UARTCTO_CTO (RO) */
#define RBA_REG_LINFLEXD_0_UARTCTO_CTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_UARTCTO_CTO_LEN                                 RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_0_DMATXE_DTE (RW) */
#define RBA_REG_LINFLEXD_0_DMATXE_DTE_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_DMATXE_DTE_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_0_DMARXE_DRE (RW) */
#define RBA_REG_LINFLEXD_0_DMARXE_DRE_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_DMARXE_DRE_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_0_PTD_EN (RW) */
#define RBA_REG_LINFLEXD_0_PTD_EN_POS                                      RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_PTD_EN_LEN                                      RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_PTD_IFD (RW) */
#define RBA_REG_LINFLEXD_0_PTD_IFD_POS                                     RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_0_PTD_IFD_LEN                                     RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_3_LINCR1_INIT (RW) */
#define RBA_REG_LINFLEXD_3_LINCR1_INIT_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_3_LINCR1_INIT_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINCR1_SLEEP (RW) */
#define RBA_REG_LINFLEXD_3_LINCR1_SLEEP_POS                                RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_3_LINCR1_SLEEP_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINCR1_RBLM (RW) */
#define RBA_REG_LINFLEXD_3_LINCR1_RBLM_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_3_LINCR1_RBLM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINCR1_SSBL (RW) */
#define RBA_REG_LINFLEXD_3_LINCR1_SSBL_POS                                 RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_3_LINCR1_SSBL_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINCR1_MME (RW) */
#define RBA_REG_LINFLEXD_3_LINCR1_MME_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_3_LINCR1_MME_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINCR1_LBKM (RW) */
#define RBA_REG_LINFLEXD_3_LINCR1_LBKM_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_3_LINCR1_LBKM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINCR1_BF (RW) */
#define RBA_REG_LINFLEXD_3_LINCR1_BF_POS                                   RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_3_LINCR1_BF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINCR1_MBL (RW) */
#define RBA_REG_LINFLEXD_3_LINCR1_MBL_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_3_LINCR1_MBL_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_3_LINCR1_AUTOWU (RW) */
#define RBA_REG_LINFLEXD_3_LINCR1_AUTOWU_POS                               RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_3_LINCR1_AUTOWU_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINCR1_LASE (RW) */
#define RBA_REG_LINFLEXD_3_LINCR1_LASE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_3_LINCR1_LASE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINCR1_CFD (RW) */
#define RBA_REG_LINFLEXD_3_LINCR1_CFD_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_3_LINCR1_CFD_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINCR1_CCD (RW) */
#define RBA_REG_LINFLEXD_3_LINCR1_CCD_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_3_LINCR1_CCD_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINIER_HRIE (RW) */
#define RBA_REG_LINFLEXD_3_LINIER_HRIE_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_3_LINIER_HRIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINIER_DTIE (RW) */
#define RBA_REG_LINFLEXD_3_LINIER_DTIE_POS                                 RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_3_LINIER_DTIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINIER_DRIE (RW) */
#define RBA_REG_LINFLEXD_3_LINIER_DRIE_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_3_LINIER_DRIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINIER_DBEIE_TOIE (RW) */
#define RBA_REG_LINFLEXD_3_LINIER_DBEIE_TOIE_POS                           RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_3_LINIER_DBEIE_TOIE_LEN                           RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINIER_DBFIE (RW) */
#define RBA_REG_LINFLEXD_3_LINIER_DBFIE_POS                                RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_3_LINIER_DBFIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINIER_WUIE (RW) */
#define RBA_REG_LINFLEXD_3_LINIER_WUIE_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_3_LINIER_WUIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINIER_LSIE (RW) */
#define RBA_REG_LINFLEXD_3_LINIER_LSIE_POS                                 RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_3_LINIER_LSIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINIER_BOIE (RW) */
#define RBA_REG_LINFLEXD_3_LINIER_BOIE_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_3_LINIER_BOIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINIER_FEIE (RW) */
#define RBA_REG_LINFLEXD_3_LINIER_FEIE_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_3_LINIER_FEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINIER_HEIE (RW) */
#define RBA_REG_LINFLEXD_3_LINIER_HEIE_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_3_LINIER_HEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINIER_CEIE (RW) */
#define RBA_REG_LINFLEXD_3_LINIER_CEIE_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_3_LINIER_CEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINIER_BEIE (RW) */
#define RBA_REG_LINFLEXD_3_LINIER_BEIE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_3_LINIER_BEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINIER_OCIE (RW) */
#define RBA_REG_LINFLEXD_3_LINIER_OCIE_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_3_LINIER_OCIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINIER_SZIE (RW) */
#define RBA_REG_LINFLEXD_3_LINIER_SZIE_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_3_LINIER_SZIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINSR_HRF (W1C) */
#define RBA_REG_LINFLEXD_3_LINSR_HRF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_3_LINSR_HRF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINSR_DTF (W1C) */
#define RBA_REG_LINFLEXD_3_LINSR_DTF_POS                                   RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_3_LINSR_DTF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINSR_DRF (W1C) */
#define RBA_REG_LINFLEXD_3_LINSR_DRF_POS                                   RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_3_LINSR_DRF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINSR_DBEF (W1C) */
#define RBA_REG_LINFLEXD_3_LINSR_DBEF_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_3_LINSR_DBEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINSR_DBFF (W1C) */
#define RBA_REG_LINFLEXD_3_LINSR_DBFF_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_3_LINSR_DBFF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_3_LINSR_WUF_POS                                   RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_3_LINSR_WUF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINSR_RDI (RO) */
#define RBA_REG_LINFLEXD_3_LINSR_RDI_POS                                   RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_3_LINSR_RDI_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINSR_RXBUSY (RO) */
#define RBA_REG_LINFLEXD_3_LINSR_RXBUSY_POS                                RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_3_LINSR_RXBUSY_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINSR_DRBNE (W1C) */
#define RBA_REG_LINFLEXD_3_LINSR_DRBNE_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_3_LINSR_DRBNE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_3_LINSR_RMB_POS                                   RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_3_LINSR_RMB_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINSR_LINS (RO) */
#define RBA_REG_LINFLEXD_3_LINSR_LINS_POS                                  RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_3_LINSR_LINS_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_3_LINSR_RDC (RO) */
#define RBA_REG_LINFLEXD_3_LINSR_RDC_POS                                   RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_3_LINSR_RDC_LEN                                   RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_3_LINSR_AUTOSYNC_COMP (W1C) */
#define RBA_REG_LINFLEXD_3_LINSR_AUTOSYNC_COMP_POS                         RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_3_LINSR_AUTOSYNC_COMP_LEN                         RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINESR_NF (W1C) */
#define RBA_REG_LINFLEXD_3_LINESR_NF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_3_LINESR_NF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINESR_BOF (W1C) */
#define RBA_REG_LINFLEXD_3_LINESR_BOF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_3_LINESR_BOF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINESR_FEF (W1C) */
#define RBA_REG_LINFLEXD_3_LINESR_FEF_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_3_LINESR_FEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINESR_IDPEF (W1C) */
#define RBA_REG_LINFLEXD_3_LINESR_IDPEF_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_3_LINESR_IDPEF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINESR_SDEF (W1C) */
#define RBA_REG_LINFLEXD_3_LINESR_SDEF_POS                                 RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_3_LINESR_SDEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINESR_SFEF (W1C) */
#define RBA_REG_LINFLEXD_3_LINESR_SFEF_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_3_LINESR_SFEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINESR_CEF (W1C) */
#define RBA_REG_LINFLEXD_3_LINESR_CEF_POS                                  RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_3_LINESR_CEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINESR_BEF (W1C) */
#define RBA_REG_LINFLEXD_3_LINESR_BEF_POS                                  RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_3_LINESR_BEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINESR_OCF (W1C) */
#define RBA_REG_LINFLEXD_3_LINESR_OCF_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_3_LINESR_OCF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINESR_SZF (W1C) */
#define RBA_REG_LINFLEXD_3_LINESR_SZF_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_3_LINESR_SZF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTCR_UART (RW) */
#define RBA_REG_LINFLEXD_3_UARTCR_UART_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_3_UARTCR_UART_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTCR_WL0 (RW) */
#define RBA_REG_LINFLEXD_3_UARTCR_WL0_POS                                  RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_3_UARTCR_WL0_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTCR_PCE (RW) */
#define RBA_REG_LINFLEXD_3_UARTCR_PCE_POS                                  RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_3_UARTCR_PCE_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTCR_PC0 (RW) */
#define RBA_REG_LINFLEXD_3_UARTCR_PC0_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_3_UARTCR_PC0_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTCR_TXEN (RW) */
#define RBA_REG_LINFLEXD_3_UARTCR_TXEN_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_3_UARTCR_TXEN_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTCR_RXEN (RW) */
#define RBA_REG_LINFLEXD_3_UARTCR_RXEN_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_3_UARTCR_RXEN_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTCR_PC1 (RW) */
#define RBA_REG_LINFLEXD_3_UARTCR_PC1_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_3_UARTCR_PC1_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTCR_WL1 (RW) */
#define RBA_REG_LINFLEXD_3_UARTCR_WL1_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_3_UARTCR_WL1_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTCR_TFBM (RW) */
#define RBA_REG_LINFLEXD_3_UARTCR_TFBM_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_3_UARTCR_TFBM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTCR_RFBM (RW) */
#define RBA_REG_LINFLEXD_3_UARTCR_RFBM_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_3_UARTCR_RFBM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTCR_RDFL_RFC (RW) */
#define RBA_REG_LINFLEXD_3_UARTCR_RDFL_RFC_POS                             RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_3_UARTCR_RDFL_RFC_LEN                             RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_3_UARTCR_TDFL_TFC (RW) */
#define RBA_REG_LINFLEXD_3_UARTCR_TDFL_TFC_POS                             RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_3_UARTCR_TDFL_TFC_LEN                             RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_3_UARTCR_WLS (RW) */
#define RBA_REG_LINFLEXD_3_UARTCR_WLS_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_3_UARTCR_WLS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTCR_SBUR (RW) */
#define RBA_REG_LINFLEXD_3_UARTCR_SBUR_POS                                 RBA_REG_LINFLEXD_UL(17)
#define RBA_REG_LINFLEXD_3_UARTCR_SBUR_LEN                                 RBA_REG_LINFLEXD_UL(2)

/* RBA_REG_LINFLEXD_3_UARTCR_DTU_PCETX (RW) */
#define RBA_REG_LINFLEXD_3_UARTCR_DTU_PCETX_POS                            RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_3_UARTCR_DTU_PCETX_LEN                            RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTCR_NEF (RW) */
#define RBA_REG_LINFLEXD_3_UARTCR_NEF_POS                                  RBA_REG_LINFLEXD_UL(20)
#define RBA_REG_LINFLEXD_3_UARTCR_NEF_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_3_UARTCR_ROSE (RW) */
#define RBA_REG_LINFLEXD_3_UARTCR_ROSE_POS                                 RBA_REG_LINFLEXD_UL(23)
#define RBA_REG_LINFLEXD_3_UARTCR_ROSE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTCR_OSR (RW) */
#define RBA_REG_LINFLEXD_3_UARTCR_OSR_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_3_UARTCR_OSR_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_3_UARTCR_CSP (RW) */
#define RBA_REG_LINFLEXD_3_UARTCR_CSP_POS                                  RBA_REG_LINFLEXD_UL(28)
#define RBA_REG_LINFLEXD_3_UARTCR_CSP_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_3_UARTCR_MIS (RW) */
#define RBA_REG_LINFLEXD_3_UARTCR_MIS_POS                                  RBA_REG_LINFLEXD_UL(31)
#define RBA_REG_LINFLEXD_3_UARTCR_MIS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTSR_NF (W1C) */
#define RBA_REG_LINFLEXD_3_UARTSR_NF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_3_UARTSR_NF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTSR_DTF_TFF (RW) */
#define RBA_REG_LINFLEXD_3_UARTSR_DTF_TFF_POS                              RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_3_UARTSR_DTF_TFF_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTSR_DRF_RFE (RW) */
#define RBA_REG_LINFLEXD_3_UARTSR_DRF_RFE_POS                              RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_3_UARTSR_DRF_RFE_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTSR_TO (W1C) */
#define RBA_REG_LINFLEXD_3_UARTSR_TO_POS                                   RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_3_UARTSR_TO_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTSR_RFNE (RO) */
#define RBA_REG_LINFLEXD_3_UARTSR_RFNE_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_3_UARTSR_RFNE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_3_UARTSR_WUF_POS                                  RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_3_UARTSR_WUF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTSR_RDI (W1C) */
#define RBA_REG_LINFLEXD_3_UARTSR_RDI_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_3_UARTSR_RDI_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTSR_BOF (W1C) */
#define RBA_REG_LINFLEXD_3_UARTSR_BOF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_3_UARTSR_BOF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTSR_FEF (W1C) */
#define RBA_REG_LINFLEXD_3_UARTSR_FEF_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_3_UARTSR_FEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_3_UARTSR_RMB_POS                                  RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_3_UARTSR_RMB_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTSR_PE (W1C) */
#define RBA_REG_LINFLEXD_3_UARTSR_PE_POS                                   RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_3_UARTSR_PE_LEN                                   RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_3_UARTSR_OCF (W1C) */
#define RBA_REG_LINFLEXD_3_UARTSR_OCF_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_3_UARTSR_OCF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTSR_SZF (W1C) */
#define RBA_REG_LINFLEXD_3_UARTSR_SZF_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_3_UARTSR_SZF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINTCSR_CNT (RO) */
#define RBA_REG_LINFLEXD_3_LINTCSR_CNT_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_3_LINTCSR_CNT_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_3_LINTCSR_TOCE (RW) */
#define RBA_REG_LINFLEXD_3_LINTCSR_TOCE_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_3_LINTCSR_TOCE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINTCSR_IOT (RW) */
#define RBA_REG_LINFLEXD_3_LINTCSR_IOT_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_3_LINTCSR_IOT_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINTCSR_MODE (RW) */
#define RBA_REG_LINFLEXD_3_LINTCSR_MODE_POS                                RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_3_LINTCSR_MODE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINOCR_OC1 (RW) */
#define RBA_REG_LINFLEXD_3_LINOCR_OC1_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_3_LINOCR_OC1_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_3_LINOCR_OC2 (RW) */
#define RBA_REG_LINFLEXD_3_LINOCR_OC2_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_3_LINOCR_OC2_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_3_LINTOCR_HTO (RW) */
#define RBA_REG_LINFLEXD_3_LINTOCR_HTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_3_LINTOCR_HTO_LEN                                 RBA_REG_LINFLEXD_UL(7)

/* RBA_REG_LINFLEXD_3_LINTOCR_RTO (RW) */
#define RBA_REG_LINFLEXD_3_LINTOCR_RTO_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_3_LINTOCR_RTO_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_3_LINFBRR_FBR (RW) */
#define RBA_REG_LINFLEXD_3_LINFBRR_FBR_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_3_LINFBRR_FBR_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_3_LINIBRR_IBR (RW) */
#define RBA_REG_LINFLEXD_3_LINIBRR_IBR_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_3_LINIBRR_IBR_LEN                                 RBA_REG_LINFLEXD_UL(20)

/* RBA_REG_LINFLEXD_3_LINCFR_CF (RW) */
#define RBA_REG_LINFLEXD_3_LINCFR_CF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_3_LINCFR_CF_LEN                                   RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_3_LINCR2_HTRQ (RW) */
#define RBA_REG_LINFLEXD_3_LINCR2_HTRQ_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_3_LINCR2_HTRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINCR2_ABRQ (RW) */
#define RBA_REG_LINFLEXD_3_LINCR2_ABRQ_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_3_LINCR2_ABRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINCR2_DTRQ (RW) */
#define RBA_REG_LINFLEXD_3_LINCR2_DTRQ_POS                                 RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_3_LINCR2_DTRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINCR2_DDRQ (RW) */
#define RBA_REG_LINFLEXD_3_LINCR2_DDRQ_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_3_LINCR2_DDRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINCR2_WURQ (RW) */
#define RBA_REG_LINFLEXD_3_LINCR2_WURQ_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_3_LINCR2_WURQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINCR2_IOPE (RW) */
#define RBA_REG_LINFLEXD_3_LINCR2_IOPE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_3_LINCR2_IOPE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINCR2_IOBE (RW) */
#define RBA_REG_LINFLEXD_3_LINCR2_IOBE_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_3_LINCR2_IOBE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_LINCR2_TBDE (RW) */
#define RBA_REG_LINFLEXD_3_LINCR2_TBDE_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_3_LINCR2_TBDE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_BIDR_ID (RW) */
#define RBA_REG_LINFLEXD_3_BIDR_ID_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_3_BIDR_ID_LEN                                     RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_3_BIDR_CCS (RW) */
#define RBA_REG_LINFLEXD_3_BIDR_CCS_POS                                    RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_3_BIDR_CCS_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_BIDR_DIR (RW) */
#define RBA_REG_LINFLEXD_3_BIDR_DIR_POS                                    RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_3_BIDR_DIR_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_BIDR_DFL (RW) */
#define RBA_REG_LINFLEXD_3_BIDR_DFL_POS                                    RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_3_BIDR_DFL_LEN                                    RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_3_BDRL_DATA0 (RW) */
#define RBA_REG_LINFLEXD_3_BDRL_DATA0_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_3_BDRL_DATA0_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_3_BDRL_DATA1 (RW) */
#define RBA_REG_LINFLEXD_3_BDRL_DATA1_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_3_BDRL_DATA1_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_3_BDRL_DATA2 (RW) */
#define RBA_REG_LINFLEXD_3_BDRL_DATA2_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_3_BDRL_DATA2_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_3_BDRL_DATA3 (RW) */
#define RBA_REG_LINFLEXD_3_BDRL_DATA3_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_3_BDRL_DATA3_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_3_BDRM_DATA4 (RW) */
#define RBA_REG_LINFLEXD_3_BDRM_DATA4_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_3_BDRM_DATA4_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_3_BDRM_DATA5 (RW) */
#define RBA_REG_LINFLEXD_3_BDRM_DATA5_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_3_BDRM_DATA5_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_3_BDRM_DATA6 (RW) */
#define RBA_REG_LINFLEXD_3_BDRM_DATA6_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_3_BDRM_DATA6_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_3_BDRM_DATA7 (RW) */
#define RBA_REG_LINFLEXD_3_BDRM_DATA7_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_3_BDRM_DATA7_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_3_IFER_FACT (RW) */
#define RBA_REG_LINFLEXD_3_IFER_FACT_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_3_IFER_FACT_LEN                                   RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_3_IFMI_IFMI (RO) */
#define RBA_REG_LINFLEXD_3_IFMI_IFMI_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_3_IFMI_IFMI_LEN                                   RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_3_IFMR_IFM (RW) */
#define RBA_REG_LINFLEXD_3_IFMR_IFM_POS                                    RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_3_IFMR_IFM_LEN                                    RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_3_GCR_SR (RW) */
#define RBA_REG_LINFLEXD_3_GCR_SR_POS                                      RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_3_GCR_SR_LEN                                      RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_GCR_STOP (RW) */
#define RBA_REG_LINFLEXD_3_GCR_STOP_POS                                    RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_3_GCR_STOP_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_GCR_RDLIS (RW) */
#define RBA_REG_LINFLEXD_3_GCR_RDLIS_POS                                   RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_3_GCR_RDLIS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_GCR_TDLIS (RW) */
#define RBA_REG_LINFLEXD_3_GCR_TDLIS_POS                                   RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_3_GCR_TDLIS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_GCR_RDFBM (RW) */
#define RBA_REG_LINFLEXD_3_GCR_RDFBM_POS                                   RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_3_GCR_RDFBM_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_GCR_TDFBM (RW) */
#define RBA_REG_LINFLEXD_3_GCR_TDFBM_POS                                   RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_3_GCR_TDFBM_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_UARTPTO_PTO (RW) */
#define RBA_REG_LINFLEXD_3_UARTPTO_PTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_3_UARTPTO_PTO_LEN                                 RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_3_UARTCTO_CTO (RO) */
#define RBA_REG_LINFLEXD_3_UARTCTO_CTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_3_UARTCTO_CTO_LEN                                 RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_3_DMATXE_DTE (RW) */
#define RBA_REG_LINFLEXD_3_DMATXE_DTE_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_3_DMATXE_DTE_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_3_DMARXE_DRE (RW) */
#define RBA_REG_LINFLEXD_3_DMARXE_DRE_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_3_DMARXE_DRE_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_3_PTD_EN (RW) */
#define RBA_REG_LINFLEXD_3_PTD_EN_POS                                      RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_3_PTD_EN_LEN                                      RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_3_PTD_IFD (RW) */
#define RBA_REG_LINFLEXD_3_PTD_IFD_POS                                     RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_3_PTD_IFD_LEN                                     RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_10_LINCR1_INIT (RW) */
#define RBA_REG_LINFLEXD_10_LINCR1_INIT_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_10_LINCR1_INIT_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINCR1_SLEEP (RW) */
#define RBA_REG_LINFLEXD_10_LINCR1_SLEEP_POS                               RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_10_LINCR1_SLEEP_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINCR1_RBLM (RW) */
#define RBA_REG_LINFLEXD_10_LINCR1_RBLM_POS                                RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_10_LINCR1_RBLM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINCR1_SSBL (RW) */
#define RBA_REG_LINFLEXD_10_LINCR1_SSBL_POS                                RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_10_LINCR1_SSBL_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINCR1_MME (RW) */
#define RBA_REG_LINFLEXD_10_LINCR1_MME_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_10_LINCR1_MME_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINCR1_LBKM (RW) */
#define RBA_REG_LINFLEXD_10_LINCR1_LBKM_POS                                RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_10_LINCR1_LBKM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINCR1_BF (RW) */
#define RBA_REG_LINFLEXD_10_LINCR1_BF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_10_LINCR1_BF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINCR1_MBL (RW) */
#define RBA_REG_LINFLEXD_10_LINCR1_MBL_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_10_LINCR1_MBL_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_10_LINCR1_AUTOWU (RW) */
#define RBA_REG_LINFLEXD_10_LINCR1_AUTOWU_POS                              RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_10_LINCR1_AUTOWU_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINCR1_LASE (RW) */
#define RBA_REG_LINFLEXD_10_LINCR1_LASE_POS                                RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_10_LINCR1_LASE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINCR1_CFD (RW) */
#define RBA_REG_LINFLEXD_10_LINCR1_CFD_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_10_LINCR1_CFD_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINCR1_CCD (RW) */
#define RBA_REG_LINFLEXD_10_LINCR1_CCD_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_10_LINCR1_CCD_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINIER_HRIE (RW) */
#define RBA_REG_LINFLEXD_10_LINIER_HRIE_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_10_LINIER_HRIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINIER_DTIE (RW) */
#define RBA_REG_LINFLEXD_10_LINIER_DTIE_POS                                RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_10_LINIER_DTIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINIER_DRIE (RW) */
#define RBA_REG_LINFLEXD_10_LINIER_DRIE_POS                                RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_10_LINIER_DRIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINIER_DBEIE_TOIE (RW) */
#define RBA_REG_LINFLEXD_10_LINIER_DBEIE_TOIE_POS                          RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_10_LINIER_DBEIE_TOIE_LEN                          RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINIER_DBFIE (RW) */
#define RBA_REG_LINFLEXD_10_LINIER_DBFIE_POS                               RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_10_LINIER_DBFIE_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINIER_WUIE (RW) */
#define RBA_REG_LINFLEXD_10_LINIER_WUIE_POS                                RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_10_LINIER_WUIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINIER_LSIE (RW) */
#define RBA_REG_LINFLEXD_10_LINIER_LSIE_POS                                RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_10_LINIER_LSIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINIER_BOIE (RW) */
#define RBA_REG_LINFLEXD_10_LINIER_BOIE_POS                                RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_10_LINIER_BOIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINIER_FEIE (RW) */
#define RBA_REG_LINFLEXD_10_LINIER_FEIE_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_10_LINIER_FEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINIER_HEIE (RW) */
#define RBA_REG_LINFLEXD_10_LINIER_HEIE_POS                                RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_10_LINIER_HEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINIER_CEIE (RW) */
#define RBA_REG_LINFLEXD_10_LINIER_CEIE_POS                                RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_10_LINIER_CEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINIER_BEIE (RW) */
#define RBA_REG_LINFLEXD_10_LINIER_BEIE_POS                                RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_10_LINIER_BEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINIER_OCIE (RW) */
#define RBA_REG_LINFLEXD_10_LINIER_OCIE_POS                                RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_10_LINIER_OCIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINIER_SZIE (RW) */
#define RBA_REG_LINFLEXD_10_LINIER_SZIE_POS                                RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_10_LINIER_SZIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINSR_HRF (W1C) */
#define RBA_REG_LINFLEXD_10_LINSR_HRF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_10_LINSR_HRF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINSR_DTF (W1C) */
#define RBA_REG_LINFLEXD_10_LINSR_DTF_POS                                  RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_10_LINSR_DTF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINSR_DRF (W1C) */
#define RBA_REG_LINFLEXD_10_LINSR_DRF_POS                                  RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_10_LINSR_DRF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINSR_DBEF (W1C) */
#define RBA_REG_LINFLEXD_10_LINSR_DBEF_POS                                 RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_10_LINSR_DBEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINSR_DBFF (W1C) */
#define RBA_REG_LINFLEXD_10_LINSR_DBFF_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_10_LINSR_DBFF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_10_LINSR_WUF_POS                                  RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_10_LINSR_WUF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINSR_RDI (RO) */
#define RBA_REG_LINFLEXD_10_LINSR_RDI_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_10_LINSR_RDI_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINSR_RXBUSY (RO) */
#define RBA_REG_LINFLEXD_10_LINSR_RXBUSY_POS                               RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_10_LINSR_RXBUSY_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINSR_DRBNE (W1C) */
#define RBA_REG_LINFLEXD_10_LINSR_DRBNE_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_10_LINSR_DRBNE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_10_LINSR_RMB_POS                                  RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_10_LINSR_RMB_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINSR_LINS (RO) */
#define RBA_REG_LINFLEXD_10_LINSR_LINS_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_10_LINSR_LINS_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_10_LINSR_RDC (RO) */
#define RBA_REG_LINFLEXD_10_LINSR_RDC_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_10_LINSR_RDC_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_10_LINSR_AUTOSYNC_COMP (W1C) */
#define RBA_REG_LINFLEXD_10_LINSR_AUTOSYNC_COMP_POS                        RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_10_LINSR_AUTOSYNC_COMP_LEN                        RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINESR_NF (W1C) */
#define RBA_REG_LINFLEXD_10_LINESR_NF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_10_LINESR_NF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINESR_BOF (W1C) */
#define RBA_REG_LINFLEXD_10_LINESR_BOF_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_10_LINESR_BOF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINESR_FEF (W1C) */
#define RBA_REG_LINFLEXD_10_LINESR_FEF_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_10_LINESR_FEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINESR_IDPEF (W1C) */
#define RBA_REG_LINFLEXD_10_LINESR_IDPEF_POS                               RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_10_LINESR_IDPEF_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINESR_SDEF (W1C) */
#define RBA_REG_LINFLEXD_10_LINESR_SDEF_POS                                RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_10_LINESR_SDEF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINESR_SFEF (W1C) */
#define RBA_REG_LINFLEXD_10_LINESR_SFEF_POS                                RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_10_LINESR_SFEF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINESR_CEF (W1C) */
#define RBA_REG_LINFLEXD_10_LINESR_CEF_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_10_LINESR_CEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINESR_BEF (W1C) */
#define RBA_REG_LINFLEXD_10_LINESR_BEF_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_10_LINESR_BEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINESR_OCF (W1C) */
#define RBA_REG_LINFLEXD_10_LINESR_OCF_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_10_LINESR_OCF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINESR_SZF (W1C) */
#define RBA_REG_LINFLEXD_10_LINESR_SZF_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_10_LINESR_SZF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTCR_UART (RW) */
#define RBA_REG_LINFLEXD_10_UARTCR_UART_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_10_UARTCR_UART_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTCR_WL0 (RW) */
#define RBA_REG_LINFLEXD_10_UARTCR_WL0_POS                                 RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_10_UARTCR_WL0_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTCR_PCE (RW) */
#define RBA_REG_LINFLEXD_10_UARTCR_PCE_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_10_UARTCR_PCE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTCR_PC0 (RW) */
#define RBA_REG_LINFLEXD_10_UARTCR_PC0_POS                                 RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_10_UARTCR_PC0_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTCR_TXEN (RW) */
#define RBA_REG_LINFLEXD_10_UARTCR_TXEN_POS                                RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_10_UARTCR_TXEN_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTCR_RXEN (RW) */
#define RBA_REG_LINFLEXD_10_UARTCR_RXEN_POS                                RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_10_UARTCR_RXEN_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTCR_PC1 (RW) */
#define RBA_REG_LINFLEXD_10_UARTCR_PC1_POS                                 RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_10_UARTCR_PC1_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTCR_WL1 (RW) */
#define RBA_REG_LINFLEXD_10_UARTCR_WL1_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_10_UARTCR_WL1_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTCR_TFBM (RW) */
#define RBA_REG_LINFLEXD_10_UARTCR_TFBM_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_10_UARTCR_TFBM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTCR_RFBM (RW) */
#define RBA_REG_LINFLEXD_10_UARTCR_RFBM_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_10_UARTCR_RFBM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTCR_RDFL_RFC (RW) */
#define RBA_REG_LINFLEXD_10_UARTCR_RDFL_RFC_POS                            RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_10_UARTCR_RDFL_RFC_LEN                            RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_10_UARTCR_TDFL_TFC (RW) */
#define RBA_REG_LINFLEXD_10_UARTCR_TDFL_TFC_POS                            RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_10_UARTCR_TDFL_TFC_LEN                            RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_10_UARTCR_WLS (RW) */
#define RBA_REG_LINFLEXD_10_UARTCR_WLS_POS                                 RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_10_UARTCR_WLS_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTCR_SBUR (RW) */
#define RBA_REG_LINFLEXD_10_UARTCR_SBUR_POS                                RBA_REG_LINFLEXD_UL(17)
#define RBA_REG_LINFLEXD_10_UARTCR_SBUR_LEN                                RBA_REG_LINFLEXD_UL(2)

/* RBA_REG_LINFLEXD_10_UARTCR_DTU_PCETX (RW) */
#define RBA_REG_LINFLEXD_10_UARTCR_DTU_PCETX_POS                           RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_10_UARTCR_DTU_PCETX_LEN                           RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTCR_NEF (RW) */
#define RBA_REG_LINFLEXD_10_UARTCR_NEF_POS                                 RBA_REG_LINFLEXD_UL(20)
#define RBA_REG_LINFLEXD_10_UARTCR_NEF_LEN                                 RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_10_UARTCR_ROSE (RW) */
#define RBA_REG_LINFLEXD_10_UARTCR_ROSE_POS                                RBA_REG_LINFLEXD_UL(23)
#define RBA_REG_LINFLEXD_10_UARTCR_ROSE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTCR_OSR (RW) */
#define RBA_REG_LINFLEXD_10_UARTCR_OSR_POS                                 RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_10_UARTCR_OSR_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_10_UARTCR_CSP (RW) */
#define RBA_REG_LINFLEXD_10_UARTCR_CSP_POS                                 RBA_REG_LINFLEXD_UL(28)
#define RBA_REG_LINFLEXD_10_UARTCR_CSP_LEN                                 RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_10_UARTCR_MIS (RW) */
#define RBA_REG_LINFLEXD_10_UARTCR_MIS_POS                                 RBA_REG_LINFLEXD_UL(31)
#define RBA_REG_LINFLEXD_10_UARTCR_MIS_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTSR_NF (W1C) */
#define RBA_REG_LINFLEXD_10_UARTSR_NF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_10_UARTSR_NF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTSR_DTF_TFF (RW) */
#define RBA_REG_LINFLEXD_10_UARTSR_DTF_TFF_POS                             RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_10_UARTSR_DTF_TFF_LEN                             RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTSR_DRF_RFE (RW) */
#define RBA_REG_LINFLEXD_10_UARTSR_DRF_RFE_POS                             RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_10_UARTSR_DRF_RFE_LEN                             RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTSR_TO (W1C) */
#define RBA_REG_LINFLEXD_10_UARTSR_TO_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_10_UARTSR_TO_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTSR_RFNE (RO) */
#define RBA_REG_LINFLEXD_10_UARTSR_RFNE_POS                                RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_10_UARTSR_RFNE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_10_UARTSR_WUF_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_10_UARTSR_WUF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTSR_RDI (W1C) */
#define RBA_REG_LINFLEXD_10_UARTSR_RDI_POS                                 RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_10_UARTSR_RDI_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTSR_BOF (W1C) */
#define RBA_REG_LINFLEXD_10_UARTSR_BOF_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_10_UARTSR_BOF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTSR_FEF (W1C) */
#define RBA_REG_LINFLEXD_10_UARTSR_FEF_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_10_UARTSR_FEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_10_UARTSR_RMB_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_10_UARTSR_RMB_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTSR_PE (W1C) */
#define RBA_REG_LINFLEXD_10_UARTSR_PE_POS                                  RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_10_UARTSR_PE_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_10_UARTSR_OCF (W1C) */
#define RBA_REG_LINFLEXD_10_UARTSR_OCF_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_10_UARTSR_OCF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTSR_SZF (W1C) */
#define RBA_REG_LINFLEXD_10_UARTSR_SZF_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_10_UARTSR_SZF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINTCSR_CNT (RO) */
#define RBA_REG_LINFLEXD_10_LINTCSR_CNT_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_10_LINTCSR_CNT_LEN                                RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_10_LINTCSR_TOCE (RW) */
#define RBA_REG_LINFLEXD_10_LINTCSR_TOCE_POS                               RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_10_LINTCSR_TOCE_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINTCSR_IOT (RW) */
#define RBA_REG_LINFLEXD_10_LINTCSR_IOT_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_10_LINTCSR_IOT_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINTCSR_MODE (RW) */
#define RBA_REG_LINFLEXD_10_LINTCSR_MODE_POS                               RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_10_LINTCSR_MODE_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINOCR_OC1 (RW) */
#define RBA_REG_LINFLEXD_10_LINOCR_OC1_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_10_LINOCR_OC1_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_10_LINOCR_OC2 (RW) */
#define RBA_REG_LINFLEXD_10_LINOCR_OC2_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_10_LINOCR_OC2_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_10_LINTOCR_HTO (RW) */
#define RBA_REG_LINFLEXD_10_LINTOCR_HTO_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_10_LINTOCR_HTO_LEN                                RBA_REG_LINFLEXD_UL(7)

/* RBA_REG_LINFLEXD_10_LINTOCR_RTO (RW) */
#define RBA_REG_LINFLEXD_10_LINTOCR_RTO_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_10_LINTOCR_RTO_LEN                                RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_10_LINFBRR_FBR (RW) */
#define RBA_REG_LINFLEXD_10_LINFBRR_FBR_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_10_LINFBRR_FBR_LEN                                RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_10_LINIBRR_IBR (RW) */
#define RBA_REG_LINFLEXD_10_LINIBRR_IBR_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_10_LINIBRR_IBR_LEN                                RBA_REG_LINFLEXD_UL(20)

/* RBA_REG_LINFLEXD_10_LINCFR_CF (RW) */
#define RBA_REG_LINFLEXD_10_LINCFR_CF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_10_LINCFR_CF_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_10_LINCR2_HTRQ (RW) */
#define RBA_REG_LINFLEXD_10_LINCR2_HTRQ_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_10_LINCR2_HTRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINCR2_ABRQ (RW) */
#define RBA_REG_LINFLEXD_10_LINCR2_ABRQ_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_10_LINCR2_ABRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINCR2_DTRQ (RW) */
#define RBA_REG_LINFLEXD_10_LINCR2_DTRQ_POS                                RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_10_LINCR2_DTRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINCR2_DDRQ (RW) */
#define RBA_REG_LINFLEXD_10_LINCR2_DDRQ_POS                                RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_10_LINCR2_DDRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINCR2_WURQ (RW) */
#define RBA_REG_LINFLEXD_10_LINCR2_WURQ_POS                                RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_10_LINCR2_WURQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINCR2_IOPE (RW) */
#define RBA_REG_LINFLEXD_10_LINCR2_IOPE_POS                                RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_10_LINCR2_IOPE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINCR2_IOBE (RW) */
#define RBA_REG_LINFLEXD_10_LINCR2_IOBE_POS                                RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_10_LINCR2_IOBE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_LINCR2_TBDE (RW) */
#define RBA_REG_LINFLEXD_10_LINCR2_TBDE_POS                                RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_10_LINCR2_TBDE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_BIDR_ID (RW) */
#define RBA_REG_LINFLEXD_10_BIDR_ID_POS                                    RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_10_BIDR_ID_LEN                                    RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_10_BIDR_CCS (RW) */
#define RBA_REG_LINFLEXD_10_BIDR_CCS_POS                                   RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_10_BIDR_CCS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_BIDR_DIR (RW) */
#define RBA_REG_LINFLEXD_10_BIDR_DIR_POS                                   RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_10_BIDR_DIR_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_BIDR_DFL (RW) */
#define RBA_REG_LINFLEXD_10_BIDR_DFL_POS                                   RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_10_BIDR_DFL_LEN                                   RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_10_BDRL_DATA0 (RW) */
#define RBA_REG_LINFLEXD_10_BDRL_DATA0_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_10_BDRL_DATA0_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_10_BDRL_DATA1 (RW) */
#define RBA_REG_LINFLEXD_10_BDRL_DATA1_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_10_BDRL_DATA1_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_10_BDRL_DATA2 (RW) */
#define RBA_REG_LINFLEXD_10_BDRL_DATA2_POS                                 RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_10_BDRL_DATA2_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_10_BDRL_DATA3 (RW) */
#define RBA_REG_LINFLEXD_10_BDRL_DATA3_POS                                 RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_10_BDRL_DATA3_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_10_BDRM_DATA4 (RW) */
#define RBA_REG_LINFLEXD_10_BDRM_DATA4_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_10_BDRM_DATA4_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_10_BDRM_DATA5 (RW) */
#define RBA_REG_LINFLEXD_10_BDRM_DATA5_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_10_BDRM_DATA5_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_10_BDRM_DATA6 (RW) */
#define RBA_REG_LINFLEXD_10_BDRM_DATA6_POS                                 RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_10_BDRM_DATA6_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_10_BDRM_DATA7 (RW) */
#define RBA_REG_LINFLEXD_10_BDRM_DATA7_POS                                 RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_10_BDRM_DATA7_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_10_IFER_FACT (RW) */
#define RBA_REG_LINFLEXD_10_IFER_FACT_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_10_IFER_FACT_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_10_IFMI_IFMI (RO) */
#define RBA_REG_LINFLEXD_10_IFMI_IFMI_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_10_IFMI_IFMI_LEN                                  RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_10_IFMR_IFM (RW) */
#define RBA_REG_LINFLEXD_10_IFMR_IFM_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_10_IFMR_IFM_LEN                                   RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_10_GCR_SR (RW) */
#define RBA_REG_LINFLEXD_10_GCR_SR_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_10_GCR_SR_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_GCR_STOP (RW) */
#define RBA_REG_LINFLEXD_10_GCR_STOP_POS                                   RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_10_GCR_STOP_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_GCR_RDLIS (RW) */
#define RBA_REG_LINFLEXD_10_GCR_RDLIS_POS                                  RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_10_GCR_RDLIS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_GCR_TDLIS (RW) */
#define RBA_REG_LINFLEXD_10_GCR_TDLIS_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_10_GCR_TDLIS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_GCR_RDFBM (RW) */
#define RBA_REG_LINFLEXD_10_GCR_RDFBM_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_10_GCR_RDFBM_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_GCR_TDFBM (RW) */
#define RBA_REG_LINFLEXD_10_GCR_TDFBM_POS                                  RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_10_GCR_TDFBM_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_UARTPTO_PTO (RW) */
#define RBA_REG_LINFLEXD_10_UARTPTO_PTO_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_10_UARTPTO_PTO_LEN                                RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_10_UARTCTO_CTO (RO) */
#define RBA_REG_LINFLEXD_10_UARTCTO_CTO_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_10_UARTCTO_CTO_LEN                                RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_10_DMATXE_DTE (RW) */
#define RBA_REG_LINFLEXD_10_DMATXE_DTE_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_10_DMATXE_DTE_LEN                                 RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_10_DMARXE_DRE (RW) */
#define RBA_REG_LINFLEXD_10_DMARXE_DRE_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_10_DMARXE_DRE_LEN                                 RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_10_PTD_EN (RW) */
#define RBA_REG_LINFLEXD_10_PTD_EN_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_10_PTD_EN_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_10_PTD_IFD (RW) */
#define RBA_REG_LINFLEXD_10_PTD_IFD_POS                                    RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_10_PTD_IFD_LEN                                    RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_2_LINCR1_INIT (RW) */
#define RBA_REG_LINFLEXD_2_LINCR1_INIT_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_2_LINCR1_INIT_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINCR1_SLEEP (RW) */
#define RBA_REG_LINFLEXD_2_LINCR1_SLEEP_POS                                RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_2_LINCR1_SLEEP_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINCR1_RBLM (RW) */
#define RBA_REG_LINFLEXD_2_LINCR1_RBLM_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_2_LINCR1_RBLM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINCR1_SSBL (RW) */
#define RBA_REG_LINFLEXD_2_LINCR1_SSBL_POS                                 RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_2_LINCR1_SSBL_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINCR1_MME (RW) */
#define RBA_REG_LINFLEXD_2_LINCR1_MME_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_2_LINCR1_MME_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINCR1_LBKM (RW) */
#define RBA_REG_LINFLEXD_2_LINCR1_LBKM_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_2_LINCR1_LBKM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINCR1_BF (RW) */
#define RBA_REG_LINFLEXD_2_LINCR1_BF_POS                                   RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_2_LINCR1_BF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINCR1_MBL (RW) */
#define RBA_REG_LINFLEXD_2_LINCR1_MBL_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_2_LINCR1_MBL_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_2_LINCR1_AUTOWU (RW) */
#define RBA_REG_LINFLEXD_2_LINCR1_AUTOWU_POS                               RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_2_LINCR1_AUTOWU_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINCR1_LASE (RW) */
#define RBA_REG_LINFLEXD_2_LINCR1_LASE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_2_LINCR1_LASE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINCR1_CFD (RW) */
#define RBA_REG_LINFLEXD_2_LINCR1_CFD_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_2_LINCR1_CFD_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINCR1_CCD (RW) */
#define RBA_REG_LINFLEXD_2_LINCR1_CCD_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_2_LINCR1_CCD_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINIER_HRIE (RW) */
#define RBA_REG_LINFLEXD_2_LINIER_HRIE_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_2_LINIER_HRIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINIER_DTIE (RW) */
#define RBA_REG_LINFLEXD_2_LINIER_DTIE_POS                                 RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_2_LINIER_DTIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINIER_DRIE (RW) */
#define RBA_REG_LINFLEXD_2_LINIER_DRIE_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_2_LINIER_DRIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINIER_DBEIE_TOIE (RW) */
#define RBA_REG_LINFLEXD_2_LINIER_DBEIE_TOIE_POS                           RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_2_LINIER_DBEIE_TOIE_LEN                           RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINIER_DBFIE (RW) */
#define RBA_REG_LINFLEXD_2_LINIER_DBFIE_POS                                RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_2_LINIER_DBFIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINIER_WUIE (RW) */
#define RBA_REG_LINFLEXD_2_LINIER_WUIE_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_2_LINIER_WUIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINIER_LSIE (RW) */
#define RBA_REG_LINFLEXD_2_LINIER_LSIE_POS                                 RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_2_LINIER_LSIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINIER_BOIE (RW) */
#define RBA_REG_LINFLEXD_2_LINIER_BOIE_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_2_LINIER_BOIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINIER_FEIE (RW) */
#define RBA_REG_LINFLEXD_2_LINIER_FEIE_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_2_LINIER_FEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINIER_HEIE (RW) */
#define RBA_REG_LINFLEXD_2_LINIER_HEIE_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_2_LINIER_HEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINIER_CEIE (RW) */
#define RBA_REG_LINFLEXD_2_LINIER_CEIE_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_2_LINIER_CEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINIER_BEIE (RW) */
#define RBA_REG_LINFLEXD_2_LINIER_BEIE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_2_LINIER_BEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINIER_OCIE (RW) */
#define RBA_REG_LINFLEXD_2_LINIER_OCIE_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_2_LINIER_OCIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINIER_SZIE (RW) */
#define RBA_REG_LINFLEXD_2_LINIER_SZIE_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_2_LINIER_SZIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINSR_HRF (W1C) */
#define RBA_REG_LINFLEXD_2_LINSR_HRF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_2_LINSR_HRF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINSR_DTF (W1C) */
#define RBA_REG_LINFLEXD_2_LINSR_DTF_POS                                   RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_2_LINSR_DTF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINSR_DRF (W1C) */
#define RBA_REG_LINFLEXD_2_LINSR_DRF_POS                                   RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_2_LINSR_DRF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINSR_DBEF (W1C) */
#define RBA_REG_LINFLEXD_2_LINSR_DBEF_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_2_LINSR_DBEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINSR_DBFF (W1C) */
#define RBA_REG_LINFLEXD_2_LINSR_DBFF_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_2_LINSR_DBFF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_2_LINSR_WUF_POS                                   RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_2_LINSR_WUF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINSR_RDI (RO) */
#define RBA_REG_LINFLEXD_2_LINSR_RDI_POS                                   RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_2_LINSR_RDI_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINSR_RXBUSY (RO) */
#define RBA_REG_LINFLEXD_2_LINSR_RXBUSY_POS                                RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_2_LINSR_RXBUSY_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINSR_DRBNE (W1C) */
#define RBA_REG_LINFLEXD_2_LINSR_DRBNE_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_2_LINSR_DRBNE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_2_LINSR_RMB_POS                                   RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_2_LINSR_RMB_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINSR_LINS (RO) */
#define RBA_REG_LINFLEXD_2_LINSR_LINS_POS                                  RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_2_LINSR_LINS_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_2_LINSR_RDC (RO) */
#define RBA_REG_LINFLEXD_2_LINSR_RDC_POS                                   RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_2_LINSR_RDC_LEN                                   RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_2_LINSR_AUTOSYNC_COMP (W1C) */
#define RBA_REG_LINFLEXD_2_LINSR_AUTOSYNC_COMP_POS                         RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_2_LINSR_AUTOSYNC_COMP_LEN                         RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINESR_NF (W1C) */
#define RBA_REG_LINFLEXD_2_LINESR_NF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_2_LINESR_NF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINESR_BOF (W1C) */
#define RBA_REG_LINFLEXD_2_LINESR_BOF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_2_LINESR_BOF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINESR_FEF (W1C) */
#define RBA_REG_LINFLEXD_2_LINESR_FEF_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_2_LINESR_FEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINESR_IDPEF (W1C) */
#define RBA_REG_LINFLEXD_2_LINESR_IDPEF_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_2_LINESR_IDPEF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINESR_SDEF (W1C) */
#define RBA_REG_LINFLEXD_2_LINESR_SDEF_POS                                 RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_2_LINESR_SDEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINESR_SFEF (W1C) */
#define RBA_REG_LINFLEXD_2_LINESR_SFEF_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_2_LINESR_SFEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINESR_CEF (W1C) */
#define RBA_REG_LINFLEXD_2_LINESR_CEF_POS                                  RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_2_LINESR_CEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINESR_BEF (W1C) */
#define RBA_REG_LINFLEXD_2_LINESR_BEF_POS                                  RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_2_LINESR_BEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINESR_OCF (W1C) */
#define RBA_REG_LINFLEXD_2_LINESR_OCF_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_2_LINESR_OCF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINESR_SZF (W1C) */
#define RBA_REG_LINFLEXD_2_LINESR_SZF_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_2_LINESR_SZF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTCR_UART (RW) */
#define RBA_REG_LINFLEXD_2_UARTCR_UART_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_2_UARTCR_UART_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTCR_WL0 (RW) */
#define RBA_REG_LINFLEXD_2_UARTCR_WL0_POS                                  RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_2_UARTCR_WL0_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTCR_PCE (RW) */
#define RBA_REG_LINFLEXD_2_UARTCR_PCE_POS                                  RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_2_UARTCR_PCE_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTCR_PC0 (RW) */
#define RBA_REG_LINFLEXD_2_UARTCR_PC0_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_2_UARTCR_PC0_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTCR_TXEN (RW) */
#define RBA_REG_LINFLEXD_2_UARTCR_TXEN_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_2_UARTCR_TXEN_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTCR_RXEN (RW) */
#define RBA_REG_LINFLEXD_2_UARTCR_RXEN_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_2_UARTCR_RXEN_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTCR_PC1 (RW) */
#define RBA_REG_LINFLEXD_2_UARTCR_PC1_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_2_UARTCR_PC1_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTCR_WL1 (RW) */
#define RBA_REG_LINFLEXD_2_UARTCR_WL1_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_2_UARTCR_WL1_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTCR_TFBM (RW) */
#define RBA_REG_LINFLEXD_2_UARTCR_TFBM_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_2_UARTCR_TFBM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTCR_RFBM (RW) */
#define RBA_REG_LINFLEXD_2_UARTCR_RFBM_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_2_UARTCR_RFBM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTCR_RDFL_RFC (RW) */
#define RBA_REG_LINFLEXD_2_UARTCR_RDFL_RFC_POS                             RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_2_UARTCR_RDFL_RFC_LEN                             RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_2_UARTCR_TDFL_TFC (RW) */
#define RBA_REG_LINFLEXD_2_UARTCR_TDFL_TFC_POS                             RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_2_UARTCR_TDFL_TFC_LEN                             RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_2_UARTCR_WLS (RW) */
#define RBA_REG_LINFLEXD_2_UARTCR_WLS_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_2_UARTCR_WLS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTCR_SBUR (RW) */
#define RBA_REG_LINFLEXD_2_UARTCR_SBUR_POS                                 RBA_REG_LINFLEXD_UL(17)
#define RBA_REG_LINFLEXD_2_UARTCR_SBUR_LEN                                 RBA_REG_LINFLEXD_UL(2)

/* RBA_REG_LINFLEXD_2_UARTCR_DTU_PCETX (RW) */
#define RBA_REG_LINFLEXD_2_UARTCR_DTU_PCETX_POS                            RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_2_UARTCR_DTU_PCETX_LEN                            RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTCR_NEF (RW) */
#define RBA_REG_LINFLEXD_2_UARTCR_NEF_POS                                  RBA_REG_LINFLEXD_UL(20)
#define RBA_REG_LINFLEXD_2_UARTCR_NEF_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_2_UARTCR_ROSE (RW) */
#define RBA_REG_LINFLEXD_2_UARTCR_ROSE_POS                                 RBA_REG_LINFLEXD_UL(23)
#define RBA_REG_LINFLEXD_2_UARTCR_ROSE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTCR_OSR (RW) */
#define RBA_REG_LINFLEXD_2_UARTCR_OSR_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_2_UARTCR_OSR_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_2_UARTCR_CSP (RW) */
#define RBA_REG_LINFLEXD_2_UARTCR_CSP_POS                                  RBA_REG_LINFLEXD_UL(28)
#define RBA_REG_LINFLEXD_2_UARTCR_CSP_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_2_UARTCR_MIS (RW) */
#define RBA_REG_LINFLEXD_2_UARTCR_MIS_POS                                  RBA_REG_LINFLEXD_UL(31)
#define RBA_REG_LINFLEXD_2_UARTCR_MIS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTSR_NF (W1C) */
#define RBA_REG_LINFLEXD_2_UARTSR_NF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_2_UARTSR_NF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTSR_DTF_TFF (RW) */
#define RBA_REG_LINFLEXD_2_UARTSR_DTF_TFF_POS                              RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_2_UARTSR_DTF_TFF_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTSR_DRF_RFE (RW) */
#define RBA_REG_LINFLEXD_2_UARTSR_DRF_RFE_POS                              RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_2_UARTSR_DRF_RFE_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTSR_TO (W1C) */
#define RBA_REG_LINFLEXD_2_UARTSR_TO_POS                                   RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_2_UARTSR_TO_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTSR_RFNE (RO) */
#define RBA_REG_LINFLEXD_2_UARTSR_RFNE_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_2_UARTSR_RFNE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_2_UARTSR_WUF_POS                                  RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_2_UARTSR_WUF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTSR_RDI (W1C) */
#define RBA_REG_LINFLEXD_2_UARTSR_RDI_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_2_UARTSR_RDI_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTSR_BOF (W1C) */
#define RBA_REG_LINFLEXD_2_UARTSR_BOF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_2_UARTSR_BOF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTSR_FEF (W1C) */
#define RBA_REG_LINFLEXD_2_UARTSR_FEF_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_2_UARTSR_FEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_2_UARTSR_RMB_POS                                  RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_2_UARTSR_RMB_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTSR_PE (W1C) */
#define RBA_REG_LINFLEXD_2_UARTSR_PE_POS                                   RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_2_UARTSR_PE_LEN                                   RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_2_UARTSR_OCF (W1C) */
#define RBA_REG_LINFLEXD_2_UARTSR_OCF_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_2_UARTSR_OCF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTSR_SZF (W1C) */
#define RBA_REG_LINFLEXD_2_UARTSR_SZF_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_2_UARTSR_SZF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINTCSR_CNT (RO) */
#define RBA_REG_LINFLEXD_2_LINTCSR_CNT_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_2_LINTCSR_CNT_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_2_LINTCSR_TOCE (RW) */
#define RBA_REG_LINFLEXD_2_LINTCSR_TOCE_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_2_LINTCSR_TOCE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINTCSR_IOT (RW) */
#define RBA_REG_LINFLEXD_2_LINTCSR_IOT_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_2_LINTCSR_IOT_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINTCSR_MODE (RW) */
#define RBA_REG_LINFLEXD_2_LINTCSR_MODE_POS                                RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_2_LINTCSR_MODE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINOCR_OC1 (RW) */
#define RBA_REG_LINFLEXD_2_LINOCR_OC1_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_2_LINOCR_OC1_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_2_LINOCR_OC2 (RW) */
#define RBA_REG_LINFLEXD_2_LINOCR_OC2_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_2_LINOCR_OC2_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_2_LINTOCR_HTO (RW) */
#define RBA_REG_LINFLEXD_2_LINTOCR_HTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_2_LINTOCR_HTO_LEN                                 RBA_REG_LINFLEXD_UL(7)

/* RBA_REG_LINFLEXD_2_LINTOCR_RTO (RW) */
#define RBA_REG_LINFLEXD_2_LINTOCR_RTO_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_2_LINTOCR_RTO_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_2_LINFBRR_FBR (RW) */
#define RBA_REG_LINFLEXD_2_LINFBRR_FBR_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_2_LINFBRR_FBR_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_2_LINIBRR_IBR (RW) */
#define RBA_REG_LINFLEXD_2_LINIBRR_IBR_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_2_LINIBRR_IBR_LEN                                 RBA_REG_LINFLEXD_UL(20)

/* RBA_REG_LINFLEXD_2_LINCFR_CF (RW) */
#define RBA_REG_LINFLEXD_2_LINCFR_CF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_2_LINCFR_CF_LEN                                   RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_2_LINCR2_HTRQ (RW) */
#define RBA_REG_LINFLEXD_2_LINCR2_HTRQ_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_2_LINCR2_HTRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINCR2_ABRQ (RW) */
#define RBA_REG_LINFLEXD_2_LINCR2_ABRQ_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_2_LINCR2_ABRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINCR2_DTRQ (RW) */
#define RBA_REG_LINFLEXD_2_LINCR2_DTRQ_POS                                 RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_2_LINCR2_DTRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINCR2_DDRQ (RW) */
#define RBA_REG_LINFLEXD_2_LINCR2_DDRQ_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_2_LINCR2_DDRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINCR2_WURQ (RW) */
#define RBA_REG_LINFLEXD_2_LINCR2_WURQ_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_2_LINCR2_WURQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINCR2_IOPE (RW) */
#define RBA_REG_LINFLEXD_2_LINCR2_IOPE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_2_LINCR2_IOPE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINCR2_IOBE (RW) */
#define RBA_REG_LINFLEXD_2_LINCR2_IOBE_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_2_LINCR2_IOBE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_LINCR2_TBDE (RW) */
#define RBA_REG_LINFLEXD_2_LINCR2_TBDE_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_2_LINCR2_TBDE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_BIDR_ID (RW) */
#define RBA_REG_LINFLEXD_2_BIDR_ID_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_2_BIDR_ID_LEN                                     RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_2_BIDR_CCS (RW) */
#define RBA_REG_LINFLEXD_2_BIDR_CCS_POS                                    RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_2_BIDR_CCS_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_BIDR_DIR (RW) */
#define RBA_REG_LINFLEXD_2_BIDR_DIR_POS                                    RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_2_BIDR_DIR_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_BIDR_DFL (RW) */
#define RBA_REG_LINFLEXD_2_BIDR_DFL_POS                                    RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_2_BIDR_DFL_LEN                                    RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_2_BDRL_DATA0 (RW) */
#define RBA_REG_LINFLEXD_2_BDRL_DATA0_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_2_BDRL_DATA0_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_2_BDRL_DATA1 (RW) */
#define RBA_REG_LINFLEXD_2_BDRL_DATA1_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_2_BDRL_DATA1_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_2_BDRL_DATA2 (RW) */
#define RBA_REG_LINFLEXD_2_BDRL_DATA2_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_2_BDRL_DATA2_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_2_BDRL_DATA3 (RW) */
#define RBA_REG_LINFLEXD_2_BDRL_DATA3_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_2_BDRL_DATA3_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_2_BDRM_DATA4 (RW) */
#define RBA_REG_LINFLEXD_2_BDRM_DATA4_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_2_BDRM_DATA4_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_2_BDRM_DATA5 (RW) */
#define RBA_REG_LINFLEXD_2_BDRM_DATA5_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_2_BDRM_DATA5_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_2_BDRM_DATA6 (RW) */
#define RBA_REG_LINFLEXD_2_BDRM_DATA6_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_2_BDRM_DATA6_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_2_BDRM_DATA7 (RW) */
#define RBA_REG_LINFLEXD_2_BDRM_DATA7_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_2_BDRM_DATA7_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_2_IFER_FACT (RW) */
#define RBA_REG_LINFLEXD_2_IFER_FACT_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_2_IFER_FACT_LEN                                   RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_2_IFMI_IFMI (RO) */
#define RBA_REG_LINFLEXD_2_IFMI_IFMI_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_2_IFMI_IFMI_LEN                                   RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_2_IFMR_IFM (RW) */
#define RBA_REG_LINFLEXD_2_IFMR_IFM_POS                                    RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_2_IFMR_IFM_LEN                                    RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_2_GCR_SR (RW) */
#define RBA_REG_LINFLEXD_2_GCR_SR_POS                                      RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_2_GCR_SR_LEN                                      RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_GCR_STOP (RW) */
#define RBA_REG_LINFLEXD_2_GCR_STOP_POS                                    RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_2_GCR_STOP_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_GCR_RDLIS (RW) */
#define RBA_REG_LINFLEXD_2_GCR_RDLIS_POS                                   RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_2_GCR_RDLIS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_GCR_TDLIS (RW) */
#define RBA_REG_LINFLEXD_2_GCR_TDLIS_POS                                   RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_2_GCR_TDLIS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_GCR_RDFBM (RW) */
#define RBA_REG_LINFLEXD_2_GCR_RDFBM_POS                                   RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_2_GCR_RDFBM_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_GCR_TDFBM (RW) */
#define RBA_REG_LINFLEXD_2_GCR_TDFBM_POS                                   RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_2_GCR_TDFBM_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_UARTPTO_PTO (RW) */
#define RBA_REG_LINFLEXD_2_UARTPTO_PTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_2_UARTPTO_PTO_LEN                                 RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_2_UARTCTO_CTO (RO) */
#define RBA_REG_LINFLEXD_2_UARTCTO_CTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_2_UARTCTO_CTO_LEN                                 RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_2_DMATXE_DTE (RW) */
#define RBA_REG_LINFLEXD_2_DMATXE_DTE_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_2_DMATXE_DTE_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_2_DMARXE_DRE (RW) */
#define RBA_REG_LINFLEXD_2_DMARXE_DRE_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_2_DMARXE_DRE_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_2_PTD_EN (RW) */
#define RBA_REG_LINFLEXD_2_PTD_EN_POS                                      RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_2_PTD_EN_LEN                                      RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_2_PTD_IFD (RW) */
#define RBA_REG_LINFLEXD_2_PTD_IFD_POS                                     RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_2_PTD_IFD_LEN                                     RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_4_LINCR1_INIT (RW) */
#define RBA_REG_LINFLEXD_4_LINCR1_INIT_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_4_LINCR1_INIT_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINCR1_SLEEP (RW) */
#define RBA_REG_LINFLEXD_4_LINCR1_SLEEP_POS                                RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_4_LINCR1_SLEEP_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINCR1_RBLM (RW) */
#define RBA_REG_LINFLEXD_4_LINCR1_RBLM_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_4_LINCR1_RBLM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINCR1_SSBL (RW) */
#define RBA_REG_LINFLEXD_4_LINCR1_SSBL_POS                                 RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_4_LINCR1_SSBL_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINCR1_MME (RW) */
#define RBA_REG_LINFLEXD_4_LINCR1_MME_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_4_LINCR1_MME_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINCR1_LBKM (RW) */
#define RBA_REG_LINFLEXD_4_LINCR1_LBKM_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_4_LINCR1_LBKM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINCR1_BF (RW) */
#define RBA_REG_LINFLEXD_4_LINCR1_BF_POS                                   RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_4_LINCR1_BF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINCR1_MBL (RW) */
#define RBA_REG_LINFLEXD_4_LINCR1_MBL_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_4_LINCR1_MBL_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_4_LINCR1_AUTOWU (RW) */
#define RBA_REG_LINFLEXD_4_LINCR1_AUTOWU_POS                               RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_4_LINCR1_AUTOWU_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINCR1_LASE (RW) */
#define RBA_REG_LINFLEXD_4_LINCR1_LASE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_4_LINCR1_LASE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINCR1_CFD (RW) */
#define RBA_REG_LINFLEXD_4_LINCR1_CFD_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_4_LINCR1_CFD_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINCR1_CCD (RW) */
#define RBA_REG_LINFLEXD_4_LINCR1_CCD_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_4_LINCR1_CCD_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINIER_HRIE (RW) */
#define RBA_REG_LINFLEXD_4_LINIER_HRIE_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_4_LINIER_HRIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINIER_DTIE (RW) */
#define RBA_REG_LINFLEXD_4_LINIER_DTIE_POS                                 RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_4_LINIER_DTIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINIER_DRIE (RW) */
#define RBA_REG_LINFLEXD_4_LINIER_DRIE_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_4_LINIER_DRIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINIER_DBEIE_TOIE (RW) */
#define RBA_REG_LINFLEXD_4_LINIER_DBEIE_TOIE_POS                           RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_4_LINIER_DBEIE_TOIE_LEN                           RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINIER_DBFIE (RW) */
#define RBA_REG_LINFLEXD_4_LINIER_DBFIE_POS                                RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_4_LINIER_DBFIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINIER_WUIE (RW) */
#define RBA_REG_LINFLEXD_4_LINIER_WUIE_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_4_LINIER_WUIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINIER_LSIE (RW) */
#define RBA_REG_LINFLEXD_4_LINIER_LSIE_POS                                 RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_4_LINIER_LSIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINIER_BOIE (RW) */
#define RBA_REG_LINFLEXD_4_LINIER_BOIE_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_4_LINIER_BOIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINIER_FEIE (RW) */
#define RBA_REG_LINFLEXD_4_LINIER_FEIE_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_4_LINIER_FEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINIER_HEIE (RW) */
#define RBA_REG_LINFLEXD_4_LINIER_HEIE_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_4_LINIER_HEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINIER_CEIE (RW) */
#define RBA_REG_LINFLEXD_4_LINIER_CEIE_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_4_LINIER_CEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINIER_BEIE (RW) */
#define RBA_REG_LINFLEXD_4_LINIER_BEIE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_4_LINIER_BEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINIER_OCIE (RW) */
#define RBA_REG_LINFLEXD_4_LINIER_OCIE_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_4_LINIER_OCIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINIER_SZIE (RW) */
#define RBA_REG_LINFLEXD_4_LINIER_SZIE_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_4_LINIER_SZIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINSR_HRF (W1C) */
#define RBA_REG_LINFLEXD_4_LINSR_HRF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_4_LINSR_HRF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINSR_DTF (W1C) */
#define RBA_REG_LINFLEXD_4_LINSR_DTF_POS                                   RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_4_LINSR_DTF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINSR_DRF (W1C) */
#define RBA_REG_LINFLEXD_4_LINSR_DRF_POS                                   RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_4_LINSR_DRF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINSR_DBEF (W1C) */
#define RBA_REG_LINFLEXD_4_LINSR_DBEF_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_4_LINSR_DBEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINSR_DBFF (W1C) */
#define RBA_REG_LINFLEXD_4_LINSR_DBFF_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_4_LINSR_DBFF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_4_LINSR_WUF_POS                                   RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_4_LINSR_WUF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINSR_RDI (RO) */
#define RBA_REG_LINFLEXD_4_LINSR_RDI_POS                                   RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_4_LINSR_RDI_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINSR_RXBUSY (RO) */
#define RBA_REG_LINFLEXD_4_LINSR_RXBUSY_POS                                RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_4_LINSR_RXBUSY_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINSR_DRBNE (W1C) */
#define RBA_REG_LINFLEXD_4_LINSR_DRBNE_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_4_LINSR_DRBNE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_4_LINSR_RMB_POS                                   RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_4_LINSR_RMB_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINSR_LINS (RO) */
#define RBA_REG_LINFLEXD_4_LINSR_LINS_POS                                  RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_4_LINSR_LINS_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_4_LINSR_RDC (RO) */
#define RBA_REG_LINFLEXD_4_LINSR_RDC_POS                                   RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_4_LINSR_RDC_LEN                                   RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_4_LINSR_AUTOSYNC_COMP (W1C) */
#define RBA_REG_LINFLEXD_4_LINSR_AUTOSYNC_COMP_POS                         RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_4_LINSR_AUTOSYNC_COMP_LEN                         RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINESR_NF (W1C) */
#define RBA_REG_LINFLEXD_4_LINESR_NF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_4_LINESR_NF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINESR_BOF (W1C) */
#define RBA_REG_LINFLEXD_4_LINESR_BOF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_4_LINESR_BOF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINESR_FEF (W1C) */
#define RBA_REG_LINFLEXD_4_LINESR_FEF_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_4_LINESR_FEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINESR_IDPEF (W1C) */
#define RBA_REG_LINFLEXD_4_LINESR_IDPEF_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_4_LINESR_IDPEF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINESR_SDEF (W1C) */
#define RBA_REG_LINFLEXD_4_LINESR_SDEF_POS                                 RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_4_LINESR_SDEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINESR_SFEF (W1C) */
#define RBA_REG_LINFLEXD_4_LINESR_SFEF_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_4_LINESR_SFEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINESR_CEF (W1C) */
#define RBA_REG_LINFLEXD_4_LINESR_CEF_POS                                  RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_4_LINESR_CEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINESR_BEF (W1C) */
#define RBA_REG_LINFLEXD_4_LINESR_BEF_POS                                  RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_4_LINESR_BEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINESR_OCF (W1C) */
#define RBA_REG_LINFLEXD_4_LINESR_OCF_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_4_LINESR_OCF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINESR_SZF (W1C) */
#define RBA_REG_LINFLEXD_4_LINESR_SZF_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_4_LINESR_SZF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTCR_UART (RW) */
#define RBA_REG_LINFLEXD_4_UARTCR_UART_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_4_UARTCR_UART_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTCR_WL0 (RW) */
#define RBA_REG_LINFLEXD_4_UARTCR_WL0_POS                                  RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_4_UARTCR_WL0_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTCR_PCE (RW) */
#define RBA_REG_LINFLEXD_4_UARTCR_PCE_POS                                  RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_4_UARTCR_PCE_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTCR_PC0 (RW) */
#define RBA_REG_LINFLEXD_4_UARTCR_PC0_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_4_UARTCR_PC0_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTCR_TXEN (RW) */
#define RBA_REG_LINFLEXD_4_UARTCR_TXEN_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_4_UARTCR_TXEN_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTCR_RXEN (RW) */
#define RBA_REG_LINFLEXD_4_UARTCR_RXEN_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_4_UARTCR_RXEN_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTCR_PC1 (RW) */
#define RBA_REG_LINFLEXD_4_UARTCR_PC1_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_4_UARTCR_PC1_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTCR_WL1 (RW) */
#define RBA_REG_LINFLEXD_4_UARTCR_WL1_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_4_UARTCR_WL1_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTCR_TFBM (RW) */
#define RBA_REG_LINFLEXD_4_UARTCR_TFBM_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_4_UARTCR_TFBM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTCR_RFBM (RW) */
#define RBA_REG_LINFLEXD_4_UARTCR_RFBM_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_4_UARTCR_RFBM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTCR_RDFL_RFC (RW) */
#define RBA_REG_LINFLEXD_4_UARTCR_RDFL_RFC_POS                             RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_4_UARTCR_RDFL_RFC_LEN                             RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_4_UARTCR_TDFL_TFC (RW) */
#define RBA_REG_LINFLEXD_4_UARTCR_TDFL_TFC_POS                             RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_4_UARTCR_TDFL_TFC_LEN                             RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_4_UARTCR_WLS (RW) */
#define RBA_REG_LINFLEXD_4_UARTCR_WLS_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_4_UARTCR_WLS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTCR_SBUR (RW) */
#define RBA_REG_LINFLEXD_4_UARTCR_SBUR_POS                                 RBA_REG_LINFLEXD_UL(17)
#define RBA_REG_LINFLEXD_4_UARTCR_SBUR_LEN                                 RBA_REG_LINFLEXD_UL(2)

/* RBA_REG_LINFLEXD_4_UARTCR_DTU_PCETX (RW) */
#define RBA_REG_LINFLEXD_4_UARTCR_DTU_PCETX_POS                            RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_4_UARTCR_DTU_PCETX_LEN                            RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTCR_NEF (RW) */
#define RBA_REG_LINFLEXD_4_UARTCR_NEF_POS                                  RBA_REG_LINFLEXD_UL(20)
#define RBA_REG_LINFLEXD_4_UARTCR_NEF_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_4_UARTCR_ROSE (RW) */
#define RBA_REG_LINFLEXD_4_UARTCR_ROSE_POS                                 RBA_REG_LINFLEXD_UL(23)
#define RBA_REG_LINFLEXD_4_UARTCR_ROSE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTCR_OSR (RW) */
#define RBA_REG_LINFLEXD_4_UARTCR_OSR_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_4_UARTCR_OSR_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_4_UARTCR_CSP (RW) */
#define RBA_REG_LINFLEXD_4_UARTCR_CSP_POS                                  RBA_REG_LINFLEXD_UL(28)
#define RBA_REG_LINFLEXD_4_UARTCR_CSP_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_4_UARTCR_MIS (RW) */
#define RBA_REG_LINFLEXD_4_UARTCR_MIS_POS                                  RBA_REG_LINFLEXD_UL(31)
#define RBA_REG_LINFLEXD_4_UARTCR_MIS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTSR_NF (W1C) */
#define RBA_REG_LINFLEXD_4_UARTSR_NF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_4_UARTSR_NF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTSR_DTF_TFF (RW) */
#define RBA_REG_LINFLEXD_4_UARTSR_DTF_TFF_POS                              RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_4_UARTSR_DTF_TFF_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTSR_DRF_RFE (RW) */
#define RBA_REG_LINFLEXD_4_UARTSR_DRF_RFE_POS                              RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_4_UARTSR_DRF_RFE_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTSR_TO (W1C) */
#define RBA_REG_LINFLEXD_4_UARTSR_TO_POS                                   RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_4_UARTSR_TO_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTSR_RFNE (RO) */
#define RBA_REG_LINFLEXD_4_UARTSR_RFNE_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_4_UARTSR_RFNE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_4_UARTSR_WUF_POS                                  RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_4_UARTSR_WUF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTSR_RDI (W1C) */
#define RBA_REG_LINFLEXD_4_UARTSR_RDI_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_4_UARTSR_RDI_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTSR_BOF (W1C) */
#define RBA_REG_LINFLEXD_4_UARTSR_BOF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_4_UARTSR_BOF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTSR_FEF (W1C) */
#define RBA_REG_LINFLEXD_4_UARTSR_FEF_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_4_UARTSR_FEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_4_UARTSR_RMB_POS                                  RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_4_UARTSR_RMB_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTSR_PE (W1C) */
#define RBA_REG_LINFLEXD_4_UARTSR_PE_POS                                   RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_4_UARTSR_PE_LEN                                   RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_4_UARTSR_OCF (W1C) */
#define RBA_REG_LINFLEXD_4_UARTSR_OCF_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_4_UARTSR_OCF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTSR_SZF (W1C) */
#define RBA_REG_LINFLEXD_4_UARTSR_SZF_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_4_UARTSR_SZF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINTCSR_CNT (RO) */
#define RBA_REG_LINFLEXD_4_LINTCSR_CNT_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_4_LINTCSR_CNT_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_4_LINTCSR_TOCE (RW) */
#define RBA_REG_LINFLEXD_4_LINTCSR_TOCE_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_4_LINTCSR_TOCE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINTCSR_IOT (RW) */
#define RBA_REG_LINFLEXD_4_LINTCSR_IOT_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_4_LINTCSR_IOT_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINTCSR_MODE (RW) */
#define RBA_REG_LINFLEXD_4_LINTCSR_MODE_POS                                RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_4_LINTCSR_MODE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINOCR_OC1 (RW) */
#define RBA_REG_LINFLEXD_4_LINOCR_OC1_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_4_LINOCR_OC1_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_4_LINOCR_OC2 (RW) */
#define RBA_REG_LINFLEXD_4_LINOCR_OC2_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_4_LINOCR_OC2_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_4_LINTOCR_HTO (RW) */
#define RBA_REG_LINFLEXD_4_LINTOCR_HTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_4_LINTOCR_HTO_LEN                                 RBA_REG_LINFLEXD_UL(7)

/* RBA_REG_LINFLEXD_4_LINTOCR_RTO (RW) */
#define RBA_REG_LINFLEXD_4_LINTOCR_RTO_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_4_LINTOCR_RTO_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_4_LINFBRR_FBR (RW) */
#define RBA_REG_LINFLEXD_4_LINFBRR_FBR_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_4_LINFBRR_FBR_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_4_LINIBRR_IBR (RW) */
#define RBA_REG_LINFLEXD_4_LINIBRR_IBR_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_4_LINIBRR_IBR_LEN                                 RBA_REG_LINFLEXD_UL(20)

/* RBA_REG_LINFLEXD_4_LINCFR_CF (RW) */
#define RBA_REG_LINFLEXD_4_LINCFR_CF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_4_LINCFR_CF_LEN                                   RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_4_LINCR2_HTRQ (RW) */
#define RBA_REG_LINFLEXD_4_LINCR2_HTRQ_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_4_LINCR2_HTRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINCR2_ABRQ (RW) */
#define RBA_REG_LINFLEXD_4_LINCR2_ABRQ_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_4_LINCR2_ABRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINCR2_DTRQ (RW) */
#define RBA_REG_LINFLEXD_4_LINCR2_DTRQ_POS                                 RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_4_LINCR2_DTRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINCR2_DDRQ (RW) */
#define RBA_REG_LINFLEXD_4_LINCR2_DDRQ_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_4_LINCR2_DDRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINCR2_WURQ (RW) */
#define RBA_REG_LINFLEXD_4_LINCR2_WURQ_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_4_LINCR2_WURQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINCR2_IOPE (RW) */
#define RBA_REG_LINFLEXD_4_LINCR2_IOPE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_4_LINCR2_IOPE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINCR2_IOBE (RW) */
#define RBA_REG_LINFLEXD_4_LINCR2_IOBE_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_4_LINCR2_IOBE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_LINCR2_TBDE (RW) */
#define RBA_REG_LINFLEXD_4_LINCR2_TBDE_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_4_LINCR2_TBDE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_BIDR_ID (RW) */
#define RBA_REG_LINFLEXD_4_BIDR_ID_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_4_BIDR_ID_LEN                                     RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_4_BIDR_CCS (RW) */
#define RBA_REG_LINFLEXD_4_BIDR_CCS_POS                                    RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_4_BIDR_CCS_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_BIDR_DIR (RW) */
#define RBA_REG_LINFLEXD_4_BIDR_DIR_POS                                    RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_4_BIDR_DIR_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_BIDR_DFL (RW) */
#define RBA_REG_LINFLEXD_4_BIDR_DFL_POS                                    RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_4_BIDR_DFL_LEN                                    RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_4_BDRL_DATA0 (RW) */
#define RBA_REG_LINFLEXD_4_BDRL_DATA0_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_4_BDRL_DATA0_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_4_BDRL_DATA1 (RW) */
#define RBA_REG_LINFLEXD_4_BDRL_DATA1_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_4_BDRL_DATA1_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_4_BDRL_DATA2 (RW) */
#define RBA_REG_LINFLEXD_4_BDRL_DATA2_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_4_BDRL_DATA2_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_4_BDRL_DATA3 (RW) */
#define RBA_REG_LINFLEXD_4_BDRL_DATA3_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_4_BDRL_DATA3_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_4_BDRM_DATA4 (RW) */
#define RBA_REG_LINFLEXD_4_BDRM_DATA4_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_4_BDRM_DATA4_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_4_BDRM_DATA5 (RW) */
#define RBA_REG_LINFLEXD_4_BDRM_DATA5_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_4_BDRM_DATA5_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_4_BDRM_DATA6 (RW) */
#define RBA_REG_LINFLEXD_4_BDRM_DATA6_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_4_BDRM_DATA6_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_4_BDRM_DATA7 (RW) */
#define RBA_REG_LINFLEXD_4_BDRM_DATA7_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_4_BDRM_DATA7_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_4_IFER_FACT (RW) */
#define RBA_REG_LINFLEXD_4_IFER_FACT_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_4_IFER_FACT_LEN                                   RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_4_IFMI_IFMI (RO) */
#define RBA_REG_LINFLEXD_4_IFMI_IFMI_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_4_IFMI_IFMI_LEN                                   RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_4_IFMR_IFM (RW) */
#define RBA_REG_LINFLEXD_4_IFMR_IFM_POS                                    RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_4_IFMR_IFM_LEN                                    RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_4_GCR_SR (RW) */
#define RBA_REG_LINFLEXD_4_GCR_SR_POS                                      RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_4_GCR_SR_LEN                                      RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_GCR_STOP (RW) */
#define RBA_REG_LINFLEXD_4_GCR_STOP_POS                                    RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_4_GCR_STOP_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_GCR_RDLIS (RW) */
#define RBA_REG_LINFLEXD_4_GCR_RDLIS_POS                                   RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_4_GCR_RDLIS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_GCR_TDLIS (RW) */
#define RBA_REG_LINFLEXD_4_GCR_TDLIS_POS                                   RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_4_GCR_TDLIS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_GCR_RDFBM (RW) */
#define RBA_REG_LINFLEXD_4_GCR_RDFBM_POS                                   RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_4_GCR_RDFBM_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_GCR_TDFBM (RW) */
#define RBA_REG_LINFLEXD_4_GCR_TDFBM_POS                                   RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_4_GCR_TDFBM_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_UARTPTO_PTO (RW) */
#define RBA_REG_LINFLEXD_4_UARTPTO_PTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_4_UARTPTO_PTO_LEN                                 RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_4_UARTCTO_CTO (RO) */
#define RBA_REG_LINFLEXD_4_UARTCTO_CTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_4_UARTCTO_CTO_LEN                                 RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_4_DMATXE_DTE (RW) */
#define RBA_REG_LINFLEXD_4_DMATXE_DTE_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_4_DMATXE_DTE_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_4_DMARXE_DRE (RW) */
#define RBA_REG_LINFLEXD_4_DMARXE_DRE_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_4_DMARXE_DRE_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_4_PTD_EN (RW) */
#define RBA_REG_LINFLEXD_4_PTD_EN_POS                                      RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_4_PTD_EN_LEN                                      RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_4_PTD_IFD (RW) */
#define RBA_REG_LINFLEXD_4_PTD_IFD_POS                                     RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_4_PTD_IFD_LEN                                     RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_9_LINCR1_INIT (RW) */
#define RBA_REG_LINFLEXD_9_LINCR1_INIT_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_9_LINCR1_INIT_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINCR1_SLEEP (RW) */
#define RBA_REG_LINFLEXD_9_LINCR1_SLEEP_POS                                RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_9_LINCR1_SLEEP_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINCR1_RBLM (RW) */
#define RBA_REG_LINFLEXD_9_LINCR1_RBLM_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_9_LINCR1_RBLM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINCR1_SSBL (RW) */
#define RBA_REG_LINFLEXD_9_LINCR1_SSBL_POS                                 RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_9_LINCR1_SSBL_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINCR1_MME (RW) */
#define RBA_REG_LINFLEXD_9_LINCR1_MME_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_9_LINCR1_MME_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINCR1_LBKM (RW) */
#define RBA_REG_LINFLEXD_9_LINCR1_LBKM_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_9_LINCR1_LBKM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINCR1_BF (RW) */
#define RBA_REG_LINFLEXD_9_LINCR1_BF_POS                                   RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_9_LINCR1_BF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINCR1_MBL (RW) */
#define RBA_REG_LINFLEXD_9_LINCR1_MBL_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_9_LINCR1_MBL_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_9_LINCR1_AUTOWU (RW) */
#define RBA_REG_LINFLEXD_9_LINCR1_AUTOWU_POS                               RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_9_LINCR1_AUTOWU_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINCR1_LASE (RW) */
#define RBA_REG_LINFLEXD_9_LINCR1_LASE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_9_LINCR1_LASE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINCR1_CFD (RW) */
#define RBA_REG_LINFLEXD_9_LINCR1_CFD_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_9_LINCR1_CFD_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINCR1_CCD (RW) */
#define RBA_REG_LINFLEXD_9_LINCR1_CCD_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_9_LINCR1_CCD_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINIER_HRIE (RW) */
#define RBA_REG_LINFLEXD_9_LINIER_HRIE_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_9_LINIER_HRIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINIER_DTIE (RW) */
#define RBA_REG_LINFLEXD_9_LINIER_DTIE_POS                                 RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_9_LINIER_DTIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINIER_DRIE (RW) */
#define RBA_REG_LINFLEXD_9_LINIER_DRIE_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_9_LINIER_DRIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINIER_DBEIE_TOIE (RW) */
#define RBA_REG_LINFLEXD_9_LINIER_DBEIE_TOIE_POS                           RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_9_LINIER_DBEIE_TOIE_LEN                           RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINIER_DBFIE (RW) */
#define RBA_REG_LINFLEXD_9_LINIER_DBFIE_POS                                RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_9_LINIER_DBFIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINIER_WUIE (RW) */
#define RBA_REG_LINFLEXD_9_LINIER_WUIE_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_9_LINIER_WUIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINIER_LSIE (RW) */
#define RBA_REG_LINFLEXD_9_LINIER_LSIE_POS                                 RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_9_LINIER_LSIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINIER_BOIE (RW) */
#define RBA_REG_LINFLEXD_9_LINIER_BOIE_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_9_LINIER_BOIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINIER_FEIE (RW) */
#define RBA_REG_LINFLEXD_9_LINIER_FEIE_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_9_LINIER_FEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINIER_HEIE (RW) */
#define RBA_REG_LINFLEXD_9_LINIER_HEIE_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_9_LINIER_HEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINIER_CEIE (RW) */
#define RBA_REG_LINFLEXD_9_LINIER_CEIE_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_9_LINIER_CEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINIER_BEIE (RW) */
#define RBA_REG_LINFLEXD_9_LINIER_BEIE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_9_LINIER_BEIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINIER_OCIE (RW) */
#define RBA_REG_LINFLEXD_9_LINIER_OCIE_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_9_LINIER_OCIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINIER_SZIE (RW) */
#define RBA_REG_LINFLEXD_9_LINIER_SZIE_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_9_LINIER_SZIE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINSR_HRF (W1C) */
#define RBA_REG_LINFLEXD_9_LINSR_HRF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_9_LINSR_HRF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINSR_DTF (W1C) */
#define RBA_REG_LINFLEXD_9_LINSR_DTF_POS                                   RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_9_LINSR_DTF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINSR_DRF (W1C) */
#define RBA_REG_LINFLEXD_9_LINSR_DRF_POS                                   RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_9_LINSR_DRF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINSR_DBEF (W1C) */
#define RBA_REG_LINFLEXD_9_LINSR_DBEF_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_9_LINSR_DBEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINSR_DBFF (W1C) */
#define RBA_REG_LINFLEXD_9_LINSR_DBFF_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_9_LINSR_DBFF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_9_LINSR_WUF_POS                                   RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_9_LINSR_WUF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINSR_RDI (RO) */
#define RBA_REG_LINFLEXD_9_LINSR_RDI_POS                                   RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_9_LINSR_RDI_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINSR_RXBUSY (RO) */
#define RBA_REG_LINFLEXD_9_LINSR_RXBUSY_POS                                RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_9_LINSR_RXBUSY_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINSR_DRBNE (W1C) */
#define RBA_REG_LINFLEXD_9_LINSR_DRBNE_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_9_LINSR_DRBNE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_9_LINSR_RMB_POS                                   RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_9_LINSR_RMB_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINSR_LINS (RO) */
#define RBA_REG_LINFLEXD_9_LINSR_LINS_POS                                  RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_9_LINSR_LINS_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_9_LINSR_RDC (RO) */
#define RBA_REG_LINFLEXD_9_LINSR_RDC_POS                                   RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_9_LINSR_RDC_LEN                                   RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_9_LINSR_AUTOSYNC_COMP (W1C) */
#define RBA_REG_LINFLEXD_9_LINSR_AUTOSYNC_COMP_POS                         RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_9_LINSR_AUTOSYNC_COMP_LEN                         RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINESR_NF (W1C) */
#define RBA_REG_LINFLEXD_9_LINESR_NF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_9_LINESR_NF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINESR_BOF (W1C) */
#define RBA_REG_LINFLEXD_9_LINESR_BOF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_9_LINESR_BOF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINESR_FEF (W1C) */
#define RBA_REG_LINFLEXD_9_LINESR_FEF_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_9_LINESR_FEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINESR_IDPEF (W1C) */
#define RBA_REG_LINFLEXD_9_LINESR_IDPEF_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_9_LINESR_IDPEF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINESR_SDEF (W1C) */
#define RBA_REG_LINFLEXD_9_LINESR_SDEF_POS                                 RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_9_LINESR_SDEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINESR_SFEF (W1C) */
#define RBA_REG_LINFLEXD_9_LINESR_SFEF_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_9_LINESR_SFEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINESR_CEF (W1C) */
#define RBA_REG_LINFLEXD_9_LINESR_CEF_POS                                  RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_9_LINESR_CEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINESR_BEF (W1C) */
#define RBA_REG_LINFLEXD_9_LINESR_BEF_POS                                  RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_9_LINESR_BEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINESR_OCF (W1C) */
#define RBA_REG_LINFLEXD_9_LINESR_OCF_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_9_LINESR_OCF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINESR_SZF (W1C) */
#define RBA_REG_LINFLEXD_9_LINESR_SZF_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_9_LINESR_SZF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTCR_UART (RW) */
#define RBA_REG_LINFLEXD_9_UARTCR_UART_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_9_UARTCR_UART_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTCR_WL0 (RW) */
#define RBA_REG_LINFLEXD_9_UARTCR_WL0_POS                                  RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_9_UARTCR_WL0_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTCR_PCE (RW) */
#define RBA_REG_LINFLEXD_9_UARTCR_PCE_POS                                  RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_9_UARTCR_PCE_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTCR_PC0 (RW) */
#define RBA_REG_LINFLEXD_9_UARTCR_PC0_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_9_UARTCR_PC0_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTCR_TXEN (RW) */
#define RBA_REG_LINFLEXD_9_UARTCR_TXEN_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_9_UARTCR_TXEN_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTCR_RXEN (RW) */
#define RBA_REG_LINFLEXD_9_UARTCR_RXEN_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_9_UARTCR_RXEN_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTCR_PC1 (RW) */
#define RBA_REG_LINFLEXD_9_UARTCR_PC1_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_9_UARTCR_PC1_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTCR_WL1 (RW) */
#define RBA_REG_LINFLEXD_9_UARTCR_WL1_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_9_UARTCR_WL1_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTCR_TFBM (RW) */
#define RBA_REG_LINFLEXD_9_UARTCR_TFBM_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_9_UARTCR_TFBM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTCR_RFBM (RW) */
#define RBA_REG_LINFLEXD_9_UARTCR_RFBM_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_9_UARTCR_RFBM_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTCR_RDFL_RFC (RW) */
#define RBA_REG_LINFLEXD_9_UARTCR_RDFL_RFC_POS                             RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_9_UARTCR_RDFL_RFC_LEN                             RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_9_UARTCR_TDFL_TFC (RW) */
#define RBA_REG_LINFLEXD_9_UARTCR_TDFL_TFC_POS                             RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_9_UARTCR_TDFL_TFC_LEN                             RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_9_UARTCR_WLS (RW) */
#define RBA_REG_LINFLEXD_9_UARTCR_WLS_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_9_UARTCR_WLS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTCR_SBUR (RW) */
#define RBA_REG_LINFLEXD_9_UARTCR_SBUR_POS                                 RBA_REG_LINFLEXD_UL(17)
#define RBA_REG_LINFLEXD_9_UARTCR_SBUR_LEN                                 RBA_REG_LINFLEXD_UL(2)

/* RBA_REG_LINFLEXD_9_UARTCR_DTU_PCETX (RW) */
#define RBA_REG_LINFLEXD_9_UARTCR_DTU_PCETX_POS                            RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_9_UARTCR_DTU_PCETX_LEN                            RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTCR_NEF (RW) */
#define RBA_REG_LINFLEXD_9_UARTCR_NEF_POS                                  RBA_REG_LINFLEXD_UL(20)
#define RBA_REG_LINFLEXD_9_UARTCR_NEF_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_9_UARTCR_ROSE (RW) */
#define RBA_REG_LINFLEXD_9_UARTCR_ROSE_POS                                 RBA_REG_LINFLEXD_UL(23)
#define RBA_REG_LINFLEXD_9_UARTCR_ROSE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTCR_OSR (RW) */
#define RBA_REG_LINFLEXD_9_UARTCR_OSR_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_9_UARTCR_OSR_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_9_UARTCR_CSP (RW) */
#define RBA_REG_LINFLEXD_9_UARTCR_CSP_POS                                  RBA_REG_LINFLEXD_UL(28)
#define RBA_REG_LINFLEXD_9_UARTCR_CSP_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_9_UARTCR_MIS (RW) */
#define RBA_REG_LINFLEXD_9_UARTCR_MIS_POS                                  RBA_REG_LINFLEXD_UL(31)
#define RBA_REG_LINFLEXD_9_UARTCR_MIS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTSR_NF (W1C) */
#define RBA_REG_LINFLEXD_9_UARTSR_NF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_9_UARTSR_NF_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTSR_DTF_TFF (RW) */
#define RBA_REG_LINFLEXD_9_UARTSR_DTF_TFF_POS                              RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_9_UARTSR_DTF_TFF_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTSR_DRF_RFE (RW) */
#define RBA_REG_LINFLEXD_9_UARTSR_DRF_RFE_POS                              RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_9_UARTSR_DRF_RFE_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTSR_TO (W1C) */
#define RBA_REG_LINFLEXD_9_UARTSR_TO_POS                                   RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_9_UARTSR_TO_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTSR_RFNE (RO) */
#define RBA_REG_LINFLEXD_9_UARTSR_RFNE_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_9_UARTSR_RFNE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_9_UARTSR_WUF_POS                                  RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_9_UARTSR_WUF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTSR_RDI (W1C) */
#define RBA_REG_LINFLEXD_9_UARTSR_RDI_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_9_UARTSR_RDI_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTSR_BOF (W1C) */
#define RBA_REG_LINFLEXD_9_UARTSR_BOF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_9_UARTSR_BOF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTSR_FEF (W1C) */
#define RBA_REG_LINFLEXD_9_UARTSR_FEF_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_9_UARTSR_FEF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_9_UARTSR_RMB_POS                                  RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_9_UARTSR_RMB_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTSR_PE (W1C) */
#define RBA_REG_LINFLEXD_9_UARTSR_PE_POS                                   RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_9_UARTSR_PE_LEN                                   RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_9_UARTSR_OCF (W1C) */
#define RBA_REG_LINFLEXD_9_UARTSR_OCF_POS                                  RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_9_UARTSR_OCF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTSR_SZF (W1C) */
#define RBA_REG_LINFLEXD_9_UARTSR_SZF_POS                                  RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_9_UARTSR_SZF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINTCSR_CNT (RO) */
#define RBA_REG_LINFLEXD_9_LINTCSR_CNT_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_9_LINTCSR_CNT_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_9_LINTCSR_TOCE (RW) */
#define RBA_REG_LINFLEXD_9_LINTCSR_TOCE_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_9_LINTCSR_TOCE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINTCSR_IOT (RW) */
#define RBA_REG_LINFLEXD_9_LINTCSR_IOT_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_9_LINTCSR_IOT_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINTCSR_MODE (RW) */
#define RBA_REG_LINFLEXD_9_LINTCSR_MODE_POS                                RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_9_LINTCSR_MODE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINOCR_OC1 (RW) */
#define RBA_REG_LINFLEXD_9_LINOCR_OC1_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_9_LINOCR_OC1_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_9_LINOCR_OC2 (RW) */
#define RBA_REG_LINFLEXD_9_LINOCR_OC2_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_9_LINOCR_OC2_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_9_LINTOCR_HTO (RW) */
#define RBA_REG_LINFLEXD_9_LINTOCR_HTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_9_LINTOCR_HTO_LEN                                 RBA_REG_LINFLEXD_UL(7)

/* RBA_REG_LINFLEXD_9_LINTOCR_RTO (RW) */
#define RBA_REG_LINFLEXD_9_LINTOCR_RTO_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_9_LINTOCR_RTO_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_9_LINFBRR_FBR (RW) */
#define RBA_REG_LINFLEXD_9_LINFBRR_FBR_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_9_LINFBRR_FBR_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_9_LINIBRR_IBR (RW) */
#define RBA_REG_LINFLEXD_9_LINIBRR_IBR_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_9_LINIBRR_IBR_LEN                                 RBA_REG_LINFLEXD_UL(20)

/* RBA_REG_LINFLEXD_9_LINCFR_CF (RW) */
#define RBA_REG_LINFLEXD_9_LINCFR_CF_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_9_LINCFR_CF_LEN                                   RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_9_LINCR2_HTRQ (RW) */
#define RBA_REG_LINFLEXD_9_LINCR2_HTRQ_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_9_LINCR2_HTRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINCR2_ABRQ (RW) */
#define RBA_REG_LINFLEXD_9_LINCR2_ABRQ_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_9_LINCR2_ABRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINCR2_DTRQ (RW) */
#define RBA_REG_LINFLEXD_9_LINCR2_DTRQ_POS                                 RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_9_LINCR2_DTRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINCR2_DDRQ (RW) */
#define RBA_REG_LINFLEXD_9_LINCR2_DDRQ_POS                                 RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_9_LINCR2_DDRQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINCR2_WURQ (RW) */
#define RBA_REG_LINFLEXD_9_LINCR2_WURQ_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_9_LINCR2_WURQ_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINCR2_IOPE (RW) */
#define RBA_REG_LINFLEXD_9_LINCR2_IOPE_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_9_LINCR2_IOPE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINCR2_IOBE (RW) */
#define RBA_REG_LINFLEXD_9_LINCR2_IOBE_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_9_LINCR2_IOBE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_LINCR2_TBDE (RW) */
#define RBA_REG_LINFLEXD_9_LINCR2_TBDE_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_9_LINCR2_TBDE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_BIDR_ID (RW) */
#define RBA_REG_LINFLEXD_9_BIDR_ID_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_9_BIDR_ID_LEN                                     RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_9_BIDR_CCS (RW) */
#define RBA_REG_LINFLEXD_9_BIDR_CCS_POS                                    RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_9_BIDR_CCS_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_BIDR_DIR (RW) */
#define RBA_REG_LINFLEXD_9_BIDR_DIR_POS                                    RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_9_BIDR_DIR_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_BIDR_DFL (RW) */
#define RBA_REG_LINFLEXD_9_BIDR_DFL_POS                                    RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_9_BIDR_DFL_LEN                                    RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_9_BDRL_DATA0 (RW) */
#define RBA_REG_LINFLEXD_9_BDRL_DATA0_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_9_BDRL_DATA0_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_9_BDRL_DATA1 (RW) */
#define RBA_REG_LINFLEXD_9_BDRL_DATA1_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_9_BDRL_DATA1_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_9_BDRL_DATA2 (RW) */
#define RBA_REG_LINFLEXD_9_BDRL_DATA2_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_9_BDRL_DATA2_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_9_BDRL_DATA3 (RW) */
#define RBA_REG_LINFLEXD_9_BDRL_DATA3_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_9_BDRL_DATA3_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_9_BDRM_DATA4 (RW) */
#define RBA_REG_LINFLEXD_9_BDRM_DATA4_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_9_BDRM_DATA4_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_9_BDRM_DATA5 (RW) */
#define RBA_REG_LINFLEXD_9_BDRM_DATA5_POS                                  RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_9_BDRM_DATA5_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_9_BDRM_DATA6 (RW) */
#define RBA_REG_LINFLEXD_9_BDRM_DATA6_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_9_BDRM_DATA6_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_9_BDRM_DATA7 (RW) */
#define RBA_REG_LINFLEXD_9_BDRM_DATA7_POS                                  RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_9_BDRM_DATA7_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_9_IFER_FACT (RW) */
#define RBA_REG_LINFLEXD_9_IFER_FACT_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_9_IFER_FACT_LEN                                   RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_9_IFMI_IFMI (RO) */
#define RBA_REG_LINFLEXD_9_IFMI_IFMI_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_9_IFMI_IFMI_LEN                                   RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_9_IFMR_IFM (RW) */
#define RBA_REG_LINFLEXD_9_IFMR_IFM_POS                                    RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_9_IFMR_IFM_LEN                                    RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_9_GCR_SR (RW) */
#define RBA_REG_LINFLEXD_9_GCR_SR_POS                                      RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_9_GCR_SR_LEN                                      RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_GCR_STOP (RW) */
#define RBA_REG_LINFLEXD_9_GCR_STOP_POS                                    RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_9_GCR_STOP_LEN                                    RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_GCR_RDLIS (RW) */
#define RBA_REG_LINFLEXD_9_GCR_RDLIS_POS                                   RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_9_GCR_RDLIS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_GCR_TDLIS (RW) */
#define RBA_REG_LINFLEXD_9_GCR_TDLIS_POS                                   RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_9_GCR_TDLIS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_GCR_RDFBM (RW) */
#define RBA_REG_LINFLEXD_9_GCR_RDFBM_POS                                   RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_9_GCR_RDFBM_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_GCR_TDFBM (RW) */
#define RBA_REG_LINFLEXD_9_GCR_TDFBM_POS                                   RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_9_GCR_TDFBM_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_UARTPTO_PTO (RW) */
#define RBA_REG_LINFLEXD_9_UARTPTO_PTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_9_UARTPTO_PTO_LEN                                 RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_9_UARTCTO_CTO (RO) */
#define RBA_REG_LINFLEXD_9_UARTCTO_CTO_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_9_UARTCTO_CTO_LEN                                 RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_9_DMATXE_DTE (RW) */
#define RBA_REG_LINFLEXD_9_DMATXE_DTE_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_9_DMATXE_DTE_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_9_DMARXE_DRE (RW) */
#define RBA_REG_LINFLEXD_9_DMARXE_DRE_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_9_DMARXE_DRE_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_9_PTD_EN (RW) */
#define RBA_REG_LINFLEXD_9_PTD_EN_POS                                      RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_9_PTD_EN_LEN                                      RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_9_PTD_IFD (RW) */
#define RBA_REG_LINFLEXD_9_PTD_IFD_POS                                     RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_9_PTD_IFD_LEN                                     RBA_REG_LINFLEXD_UL(5)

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
