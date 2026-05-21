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

#ifndef RBA_LINFLEXD0_ST_DEV3PLUS_C1_H
#define RBA_LINFLEXD0_ST_DEV3PLUS_C1_H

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
    volatile uint32 IFCR[16];                                        //[0xF7EA804C...0xF7EA8088] : Identifier filter control registers
    volatile uint32 GCR;                                             //[0xF7EA808C] : Global Control Register
    volatile uint32 UARTPTO;                                         //[0xF7EA8090] : UART Preset Timeout Register
    volatile uint32 UARTCTO;                                         //[0xF7EA8094] : UART Current Timeout Register
    volatile uint32 DMATXE;                                          //[0xF7EA8098] : DMA Tx Enable Register
    volatile uint32 DMARXE;                                          //[0xF7EA809C] : DMA Rx Enable Register
    volatile uint32 PTD;                                             //[0xF7EA80A0] : PSI5-S Tx Delay register
} rba_Reg_LINFLEXD0_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */

extern rba_Reg_LINFLEXD0_tst LINFLEXD_0 RBA_REG_ATTR_MEM_BSS_SECTION;

/*
 ***************************************************************************************************
 * USER DEFINED DECLARATIONS START HERE! (do not remove this comment)
 ***************************************************************************************************
*/

/* for compatibility purposes with COM stack keep the old but incorrect macro */

#define RBA_REG_LINFLEXD_0_UARTSR_DTF_RFE_POS     RBA_REG_LINFLEXD_0_UARTSR_DTF_TFF_POS
#define RBA_REG_LINFLEXD_0_UARTSR_DTF_RFE_LEN     RBA_REG_LINFLEXD_0_UARTSR_DTF_TFF_LEN
#define RBA_REG_LINFLEXD_0_UARTSR_DRF_TFF_POS     RBA_REG_LINFLEXD_0_UARTSR_DRF_RFE_POS
#define RBA_REG_LINFLEXD_0_UARTSR_DRF_TFF_LEN     RBA_REG_LINFLEXD_0_UARTSR_DRF_RFE_LEN
#define RBA_REG_LINFLEXD_0_DMARXE_DTE_POS         RBA_REG_LINFLEXD_0_DMARXE_DRE_POS
#define RBA_REG_LINFLEXD_0_DMARXE_DTE_LEN         RBA_REG_LINFLEXD_0_DMARXE_DRE_LEN
#define RBA_REG_LINFLEXD_0_UARTCR_DTU_POS         RBA_REG_LINFLEXD_0_UARTCR_DTU_PCETX_POS
#define RBA_REG_LINFLEXD_0_UARTCR_DTU_LEN         RBA_REG_LINFLEXD_0_UARTCR_DTU_PCETX_LEN

/*End of Additional macros*/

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
/* Compatibility macros added additionally */

#define RBA_REG_LINFLEXD_0_UARTSR_DTF_RFE_POS                        RBA_REG_LINFLEXD_0_UARTSR_DTF_TFF_POS
#define RBA_REG_LINFLEXD_0_UARTSR_DTF_RFE_LEN                        RBA_REG_LINFLEXD_0_UARTSR_DTF_TFF_LEN

#define RBA_REG_LINFLEXD_0_UARTSR_DRF_TFF_POS                        RBA_REG_LINFLEXD_0_UARTSR_DRF_RFE_POS
#define RBA_REG_LINFLEXD_0_UARTSR_DRF_TFF_LEN                        RBA_REG_LINFLEXD_0_UARTSR_DRF_RFE_LEN

#define RBA_REG_LINFLEXD_0_DMARXE_DTE_POS                            RBA_REG_LINFLEXD_0_DMARXE_DRE_POS
#define RBA_REG_LINFLEXD_0_DMARXE_DTE_LEN                            RBA_REG_LINFLEXD_0_DMARXE_DRE_LEN

#define RBA_REG_LINFLEXD_0_UARTCR_DTU_POS                            RBA_REG_LINFLEXD_0_UARTCR_DTU_PCETX_POS
#define RBA_REG_LINFLEXD_0_UARTCR_DTU_LEN                            RBA_REG_LINFLEXD_0_UARTCR_DTU_PCETX_LEN

/*End of Additional macros*/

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

/* RBA_REG_LINFLEXD_0_IFCRx_ID (RW) */
#define RBA_REG_LINFLEXD_0_IFCRx_ID_POS                                    RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_0_IFCRx_ID_LEN                                    RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_0_IFCRx_CCS (RW) */
#define RBA_REG_LINFLEXD_0_IFCRx_CCS_POS                                   RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_0_IFCRx_CCS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_IFCRx_DIR (RW) */
#define RBA_REG_LINFLEXD_0_IFCRx_DIR_POS                                   RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_0_IFCRx_DIR_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_0_IFCRx_DFL (RW) */
#define RBA_REG_LINFLEXD_0_IFCRx_DFL_POS                                   RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_0_IFCRx_DFL_LEN                                   RBA_REG_LINFLEXD_UL(6)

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
