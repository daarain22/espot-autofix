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

 #ifndef RBA_LINFLEXD_JDP_DEV4_C2_H
 #define RBA_LINFLEXD_JDP_DEV4_C2_H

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
    volatile uint32 LINCR1;                                          //[0xFFEA8000] : LIN Control Register 1
    volatile uint32 LINIER;                                          //[0xFFEA8004] : LIN Interrupt enable register
    volatile uint32 LINSR;                                           //[0xFFEA8008] : LIN Status Register
    volatile uint32 LINESR;                                          //[0xFFEA800C] : LIN Error Status Register
    volatile uint32 UARTCR;                                          //[0xFFEA8010] : UART Mode Control Register
    volatile uint32 UARTSR;                                          //[0xFFEA8014] : UART Mode Status Register
    volatile uint32 LINTCSR;                                         //[0xFFEA8018] : LIN Time-Out Control Status Register
    volatile uint32 LINOCR;                                          //[0xFFEA801C] : LIN Output Compare Register
    volatile uint32 LINTOCR;                                         //[0xFFEA8020] : LIN Time-Out Control Register
    volatile uint32 LINFBRR;                                         //[0xFFEA8024] : LIN Fractional Baud Rate Register
    volatile uint32 LINIBRR;                                         //[0xFFEA8028] : LIN Integer Baud Rate Register
    volatile uint32 LINCFR;                                          //[0xFFEA802C] : LIN Checksum Field Register
    volatile uint32 LINCR2;                                          //[0xFFEA8030] : LIN Control Register 2
    volatile uint32 BIDR;                                            //[0xFFEA8034] : Buffer Identifier Register
    volatile uint32 BDRL;                                            //[0xFFEA8038] : Buffer Data Register Least Significant
    volatile uint32 BDRM;                                            //[0xFFEA803C] : Buffer Data Register Most Significant
    volatile uint32 IFER;                                            //[0xFFEA8040] : Identifier Filter Enable Register
    volatile uint32 IFMI;                                            //[0xFFEA8044] : Identifier Filter Match Index
    volatile uint32 IFMR;                                            //[0xFFEA8048] : Identifier Filter Mode Register
    volatile uint32 GCR;                                             //[0xFFEA808C] : Global Control Register
    volatile uint32 UARTPTO;                                         //[0xFFEA8090] : UART Preset Timeout Register
    volatile uint32 UARTCTO;                                         //[0xFFEA8094] : UART Current Timeout Register
    volatile uint32 DMATXE;                                          //[0xFFEA8098] : DMA Tx Enable Register
    volatile uint32 DMARXE;                                          //[0xFFEA809C] : DMA Rx Enable Register
    volatile uint32 PTD;                                             //[0xFFEA80A0] : PSI5-S Tx Delay register
} rba_Reg_LINFLEXD_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */

extern rba_Reg_LINFLEXD_tst LINFLEXD_15 RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_LINFLEXD_tst LINFLEXD_2  RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_LINFLEXD_tst LINFLEXD_14 RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_LINFLEXD_tst LINFLEXD_16 RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_LINFLEXD_tst LINFLEXD_1  RBA_REG_ATTR_MEM_BSS_SECTION;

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
#define RBA_REG_LINFLEXD_1_UARTCR_DTU_POS         RBA_REG_LINFLEXD_UARTCR_DTU_PCETX_POS
#define RBA_REG_LINFLEXD_1_UARTCR_DTU_LEN         RBA_REG_LINFLEXD_UARTCR_DTU_PCETX_LEN

#define RBA_REG_LINFLEXD_2_UARTSR_DTF_RFE_POS     RBA_REG_LINFLEXD_2_UARTSR_DTF_TFF_POS
#define RBA_REG_LINFLEXD_2_UARTSR_DTF_RFE_LEN     RBA_REG_LINFLEXD_2_UARTSR_DTF_TFF_LEN
#define RBA_REG_LINFLEXD_2_UARTSR_DRF_TFF_POS     RBA_REG_LINFLEXD_2_UARTSR_DRF_RFE_POS
#define RBA_REG_LINFLEXD_2_UARTSR_DRF_TFF_LEN     RBA_REG_LINFLEXD_2_UARTSR_DRF_RFE_LEN
#define RBA_REG_LINFLEXD_2_DMARXE_DTE_POS         RBA_REG_LINFLEXD_2_DMARXE_DRE_POS
#define RBA_REG_LINFLEXD_2_DMARXE_DTE_LEN         RBA_REG_LINFLEXD_2_DMARXE_DRE_LEN
#define RBA_REG_LINFLEXD_2_UARTCR_DTU_POS         RBA_REG_LINFLEXD_UARTCR_DTU_PCETX_POS
#define RBA_REG_LINFLEXD_2_UARTCR_DTU_LEN         RBA_REG_LINFLEXD_UARTCR_DTU_PCETX_LEN

#define RBA_REG_LINFLEXD_14_UARTSR_DTF_RFE_POS     RBA_REG_LINFLEXD_14_UARTSR_DTF_TFF_POS
#define RBA_REG_LINFLEXD_14_UARTSR_DTF_RFE_LEN     RBA_REG_LINFLEXD_14_UARTSR_DTF_TFF_LEN
#define RBA_REG_LINFLEXD_14_UARTSR_DRF_TFF_POS     RBA_REG_LINFLEXD_14_UARTSR_DRF_RFE_POS
#define RBA_REG_LINFLEXD_14_UARTSR_DRF_TFF_LEN     RBA_REG_LINFLEXD_14_UARTSR_DRF_RFE_LEN
#define RBA_REG_LINFLEXD_14_DMARXE_DTE_POS         RBA_REG_LINFLEXD_14_DMARXE_DRE_POS
#define RBA_REG_LINFLEXD_14_DMARXE_DTE_LEN         RBA_REG_LINFLEXD_14_DMARXE_DRE_LEN
#define RBA_REG_LINFLEXD_2_UARTCR_DTU_POS         RBA_REG_LINFLEXD_UARTCR_DTU_PCETX_POS
#define RBA_REG_LINFLEXD_2_UARTCR_DTU_LEN         RBA_REG_LINFLEXD_UARTCR_DTU_PCETX_LEN

#define RBA_REG_LINFLEXD_15_UARTSR_DTF_RFE_POS     RBA_REG_LINFLEXD_15_UARTSR_DTF_TFF_POS
#define RBA_REG_LINFLEXD_15_UARTSR_DTF_RFE_LEN     RBA_REG_LINFLEXD_15_UARTSR_DTF_TFF_LEN
#define RBA_REG_LINFLEXD_15_UARTSR_DRF_TFF_POS     RBA_REG_LINFLEXD_15_UARTSR_DRF_RFE_POS
#define RBA_REG_LINFLEXD_15_UARTSR_DRF_TFF_LEN     RBA_REG_LINFLEXD_15_UARTSR_DRF_RFE_LEN
#define RBA_REG_LINFLEXD_15_DMARXE_DTE_POS         RBA_REG_LINFLEXD_15_DMARXE_DRE_POS
#define RBA_REG_LINFLEXD_15_DMARXE_DTE_LEN         RBA_REG_LINFLEXD_15_DMARXE_DRE_LEN
#define RBA_REG_LINFLEXD_15_UARTCR_DTU_POS         RBA_REG_LINFLEXD_UARTCR_DTU_PCETX_POS
#define RBA_REG_LINFLEXD_15_UARTCR_DTU_LEN         RBA_REG_LINFLEXD_UARTCR_DTU_PCETX_LEN

#define RBA_REG_LINFLEXD_16_UARTSR_DTF_RFE_POS     RBA_REG_LINFLEXD_16_UARTSR_DTF_TFF_POS
#define RBA_REG_LINFLEXD_16_UARTSR_DTF_RFE_LEN     RBA_REG_LINFLEXD_16_UARTSR_DTF_TFF_LEN
#define RBA_REG_LINFLEXD_16_UARTSR_DRF_TFF_POS     RBA_REG_LINFLEXD_16_UARTSR_DRF_RFE_POS
#define RBA_REG_LINFLEXD_16_UARTSR_DRF_TFF_LEN     RBA_REG_LINFLEXD_16_UARTSR_DRF_RFE_LEN
#define RBA_REG_LINFLEXD_16_DMARXE_DTE_POS         RBA_REG_LINFLEXD_16_DMARXE_DRE_POS
#define RBA_REG_LINFLEXD_16_DMARXE_DTE_LEN         RBA_REG_LINFLEXD_16_DMARXE_DRE_LEN
#define RBA_REG_LINFLEXD_16_UARTCR_DTU_POS         RBA_REG_LINFLEXD_UARTCR_DTU_PCETX_POS
#define RBA_REG_LINFLEXD_16_UARTCR_DTU_LEN         RBA_REG_LINFLEXD_UARTCR_DTU_PCETX_LEN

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

/* RBA_REG_LINFLEXD_16_LINCR1_INIT (RW) */
#define RBA_REG_LINFLEXD_16_LINCR1_INIT_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_16_LINCR1_INIT_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINCR1_SLEEP (RW) */
#define RBA_REG_LINFLEXD_16_LINCR1_SLEEP_POS                               RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_16_LINCR1_SLEEP_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINCR1_RBLM (RW) */
#define RBA_REG_LINFLEXD_16_LINCR1_RBLM_POS                                RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_16_LINCR1_RBLM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINCR1_SSBL (RW) */
#define RBA_REG_LINFLEXD_16_LINCR1_SSBL_POS                                RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_16_LINCR1_SSBL_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINCR1_MME (RW) */
#define RBA_REG_LINFLEXD_16_LINCR1_MME_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_16_LINCR1_MME_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINCR1_LBKM (RW) */
#define RBA_REG_LINFLEXD_16_LINCR1_LBKM_POS                                RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_16_LINCR1_LBKM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINCR1_BF (RW) */
#define RBA_REG_LINFLEXD_16_LINCR1_BF_POS                                  RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_16_LINCR1_BF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINCR1_MBL (RW) */
#define RBA_REG_LINFLEXD_16_LINCR1_MBL_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_16_LINCR1_MBL_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_16_LINCR1_AUTOWU (RW) */
#define RBA_REG_LINFLEXD_16_LINCR1_AUTOWU_POS                              RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_16_LINCR1_AUTOWU_LEN                              RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINCR1_LASE (RW) */
#define RBA_REG_LINFLEXD_16_LINCR1_LASE_POS                                RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_16_LINCR1_LASE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINCR1_CFD (RW) */
#define RBA_REG_LINFLEXD_16_LINCR1_CFD_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_16_LINCR1_CFD_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINCR1_CCD (RW) */
#define RBA_REG_LINFLEXD_16_LINCR1_CCD_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_16_LINCR1_CCD_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINIER_HRIE (RW) */
#define RBA_REG_LINFLEXD_16_LINIER_HRIE_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_16_LINIER_HRIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINIER_DTIE (RW) */
#define RBA_REG_LINFLEXD_16_LINIER_DTIE_POS                                RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_16_LINIER_DTIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINIER_DRIE (RW) */
#define RBA_REG_LINFLEXD_16_LINIER_DRIE_POS                                RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_16_LINIER_DRIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINIER_DBEIE_TOIE (RW) */
#define RBA_REG_LINFLEXD_16_LINIER_DBEIE_TOIE_POS                          RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_16_LINIER_DBEIE_TOIE_LEN                          RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINIER_DBFIE (RW) */
#define RBA_REG_LINFLEXD_16_LINIER_DBFIE_POS                               RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_16_LINIER_DBFIE_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINIER_WUIE (RW) */
#define RBA_REG_LINFLEXD_16_LINIER_WUIE_POS                                RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_16_LINIER_WUIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINIER_LSIE (RW) */
#define RBA_REG_LINFLEXD_16_LINIER_LSIE_POS                                RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_16_LINIER_LSIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINIER_BOIE (RW) */
#define RBA_REG_LINFLEXD_16_LINIER_BOIE_POS                                RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_16_LINIER_BOIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINIER_FEIE (RW) */
#define RBA_REG_LINFLEXD_16_LINIER_FEIE_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_16_LINIER_FEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINIER_HEIE (RW) */
#define RBA_REG_LINFLEXD_16_LINIER_HEIE_POS                                RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_16_LINIER_HEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINIER_CEIE (RW) */
#define RBA_REG_LINFLEXD_16_LINIER_CEIE_POS                                RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_16_LINIER_CEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINIER_BEIE (RW) */
#define RBA_REG_LINFLEXD_16_LINIER_BEIE_POS                                RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_16_LINIER_BEIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINIER_OCIE (RW) */
#define RBA_REG_LINFLEXD_16_LINIER_OCIE_POS                                RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_16_LINIER_OCIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINIER_SZIE (RW) */
#define RBA_REG_LINFLEXD_16_LINIER_SZIE_POS                                RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_16_LINIER_SZIE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINSR_HRF (W1C) */
#define RBA_REG_LINFLEXD_16_LINSR_HRF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_16_LINSR_HRF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINSR_DTF (W1C) */
#define RBA_REG_LINFLEXD_16_LINSR_DTF_POS                                  RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_16_LINSR_DTF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINSR_DRF (W1C) */
#define RBA_REG_LINFLEXD_16_LINSR_DRF_POS                                  RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_16_LINSR_DRF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINSR_DBEF (W1C) */
#define RBA_REG_LINFLEXD_16_LINSR_DBEF_POS                                 RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_16_LINSR_DBEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINSR_DBFF (W1C) */
#define RBA_REG_LINFLEXD_16_LINSR_DBFF_POS                                 RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_16_LINSR_DBFF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_16_LINSR_WUF_POS                                  RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_16_LINSR_WUF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINSR_RDI (RO) */
#define RBA_REG_LINFLEXD_16_LINSR_RDI_POS                                  RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_16_LINSR_RDI_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINSR_RXBUSY (RO) */
#define RBA_REG_LINFLEXD_16_LINSR_RXBUSY_POS                               RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_16_LINSR_RXBUSY_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINSR_DRBNE (W1C) */
#define RBA_REG_LINFLEXD_16_LINSR_DRBNE_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_16_LINSR_DRBNE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_16_LINSR_RMB_POS                                  RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_16_LINSR_RMB_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINSR_LINS (RO) */
#define RBA_REG_LINFLEXD_16_LINSR_LINS_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_16_LINSR_LINS_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_16_LINSR_RDC (RO) */
#define RBA_REG_LINFLEXD_16_LINSR_RDC_POS                                  RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_16_LINSR_RDC_LEN                                  RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_16_LINSR_AUTOSYNC_COMP (W1C) */
#define RBA_REG_LINFLEXD_16_LINSR_AUTOSYNC_COMP_POS                        RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_16_LINSR_AUTOSYNC_COMP_LEN                        RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINESR_NF (W1C) */
#define RBA_REG_LINFLEXD_16_LINESR_NF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_16_LINESR_NF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINESR_BOF (W1C) */
#define RBA_REG_LINFLEXD_16_LINESR_BOF_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_16_LINESR_BOF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINESR_FEF (W1C) */
#define RBA_REG_LINFLEXD_16_LINESR_FEF_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_16_LINESR_FEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINESR_IDPEF (W1C) */
#define RBA_REG_LINFLEXD_16_LINESR_IDPEF_POS                               RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_16_LINESR_IDPEF_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINESR_SDEF (W1C) */
#define RBA_REG_LINFLEXD_16_LINESR_SDEF_POS                                RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_16_LINESR_SDEF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINESR_SFEF (W1C) */
#define RBA_REG_LINFLEXD_16_LINESR_SFEF_POS                                RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_16_LINESR_SFEF_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINESR_CEF (W1C) */
#define RBA_REG_LINFLEXD_16_LINESR_CEF_POS                                 RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_16_LINESR_CEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINESR_BEF (W1C) */
#define RBA_REG_LINFLEXD_16_LINESR_BEF_POS                                 RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_16_LINESR_BEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINESR_OCF (W1C) */
#define RBA_REG_LINFLEXD_16_LINESR_OCF_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_16_LINESR_OCF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINESR_SZF (W1C) */
#define RBA_REG_LINFLEXD_16_LINESR_SZF_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_16_LINESR_SZF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTCR_UART (RW) */
#define RBA_REG_LINFLEXD_16_UARTCR_UART_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_16_UARTCR_UART_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTCR_WL0 (RW) */
#define RBA_REG_LINFLEXD_16_UARTCR_WL0_POS                                 RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_16_UARTCR_WL0_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTCR_PCE (RW) */
#define RBA_REG_LINFLEXD_16_UARTCR_PCE_POS                                 RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_16_UARTCR_PCE_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTCR_PC0 (RW) */
#define RBA_REG_LINFLEXD_16_UARTCR_PC0_POS                                 RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_16_UARTCR_PC0_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTCR_TXEN (RW) */
#define RBA_REG_LINFLEXD_16_UARTCR_TXEN_POS                                RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_16_UARTCR_TXEN_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTCR_RXEN (RW) */
#define RBA_REG_LINFLEXD_16_UARTCR_RXEN_POS                                RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_16_UARTCR_RXEN_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTCR_PC1 (RW) */
#define RBA_REG_LINFLEXD_16_UARTCR_PC1_POS                                 RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_16_UARTCR_PC1_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTCR_WL1 (RW) */
#define RBA_REG_LINFLEXD_16_UARTCR_WL1_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_16_UARTCR_WL1_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTCR_TFBM (RW) */
#define RBA_REG_LINFLEXD_16_UARTCR_TFBM_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_16_UARTCR_TFBM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTCR_RFBM (RW) */
#define RBA_REG_LINFLEXD_16_UARTCR_RFBM_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_16_UARTCR_RFBM_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTCR_RDFL_RFC (RW) */
#define RBA_REG_LINFLEXD_16_UARTCR_RDFL_RFC_POS                            RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_16_UARTCR_RDFL_RFC_LEN                            RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_16_UARTCR_TDFL_TFC (RW) */
#define RBA_REG_LINFLEXD_16_UARTCR_TDFL_TFC_POS                            RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_16_UARTCR_TDFL_TFC_LEN                            RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_16_UARTCR_WLS (RW) */
#define RBA_REG_LINFLEXD_16_UARTCR_WLS_POS                                 RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_16_UARTCR_WLS_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTCR_SBUR (RW) */
#define RBA_REG_LINFLEXD_16_UARTCR_SBUR_POS                                RBA_REG_LINFLEXD_UL(17)
#define RBA_REG_LINFLEXD_16_UARTCR_SBUR_LEN                                RBA_REG_LINFLEXD_UL(2)

/* RBA_REG_LINFLEXD_16_UARTCR_DTU_PCETX (RW) */
#define RBA_REG_LINFLEXD_16_UARTCR_DTU_PCETX_POS                           RBA_REG_LINFLEXD_UL(19)
#define RBA_REG_LINFLEXD_16_UARTCR_DTU_PCETX_LEN                           RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTCR_NEF (RW) */
#define RBA_REG_LINFLEXD_16_UARTCR_NEF_POS                                 RBA_REG_LINFLEXD_UL(20)
#define RBA_REG_LINFLEXD_16_UARTCR_NEF_LEN                                 RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_16_UARTCR_ROSE (RW) */
#define RBA_REG_LINFLEXD_16_UARTCR_ROSE_POS                                RBA_REG_LINFLEXD_UL(23)
#define RBA_REG_LINFLEXD_16_UARTCR_ROSE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTCR_OSR (RW) */
#define RBA_REG_LINFLEXD_16_UARTCR_OSR_POS                                 RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_16_UARTCR_OSR_LEN                                 RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_16_UARTCR_CSP (RW) */
#define RBA_REG_LINFLEXD_16_UARTCR_CSP_POS                                 RBA_REG_LINFLEXD_UL(28)
#define RBA_REG_LINFLEXD_16_UARTCR_CSP_LEN                                 RBA_REG_LINFLEXD_UL(3)

/* RBA_REG_LINFLEXD_16_UARTCR_MIS (RW) */
#define RBA_REG_LINFLEXD_16_UARTCR_MIS_POS                                 RBA_REG_LINFLEXD_UL(31)
#define RBA_REG_LINFLEXD_16_UARTCR_MIS_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTSR_NF (W1C) */
#define RBA_REG_LINFLEXD_16_UARTSR_NF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_16_UARTSR_NF_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTSR_DTF_TFF (RW) */
#define RBA_REG_LINFLEXD_16_UARTSR_DTF_TFF_POS                             RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_16_UARTSR_DTF_TFF_LEN                             RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTSR_DRF_RFE (RW) */
#define RBA_REG_LINFLEXD_16_UARTSR_DRF_RFE_POS                             RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_16_UARTSR_DRF_RFE_LEN                             RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTSR_TO (W1C) */
#define RBA_REG_LINFLEXD_16_UARTSR_TO_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_16_UARTSR_TO_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTSR_RFNE (RO) */
#define RBA_REG_LINFLEXD_16_UARTSR_RFNE_POS                                RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_16_UARTSR_RFNE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTSR_WUF (W1C) */
#define RBA_REG_LINFLEXD_16_UARTSR_WUF_POS                                 RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_16_UARTSR_WUF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTSR_RDI (W1C) */
#define RBA_REG_LINFLEXD_16_UARTSR_RDI_POS                                 RBA_REG_LINFLEXD_UL(6)
#define RBA_REG_LINFLEXD_16_UARTSR_RDI_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTSR_BOF (W1C) */
#define RBA_REG_LINFLEXD_16_UARTSR_BOF_POS                                 RBA_REG_LINFLEXD_UL(7)
#define RBA_REG_LINFLEXD_16_UARTSR_BOF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTSR_FEF (W1C) */
#define RBA_REG_LINFLEXD_16_UARTSR_FEF_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_16_UARTSR_FEF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTSR_RMB (W1C) */
#define RBA_REG_LINFLEXD_16_UARTSR_RMB_POS                                 RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_16_UARTSR_RMB_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTSR_PE (W1C) */
#define RBA_REG_LINFLEXD_16_UARTSR_PE_POS                                  RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_16_UARTSR_PE_LEN                                  RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_16_UARTSR_OCF (W1C) */
#define RBA_REG_LINFLEXD_16_UARTSR_OCF_POS                                 RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_16_UARTSR_OCF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTSR_SZF (W1C) */
#define RBA_REG_LINFLEXD_16_UARTSR_SZF_POS                                 RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_16_UARTSR_SZF_LEN                                 RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINTCSR_CNT (RO) */
#define RBA_REG_LINFLEXD_16_LINTCSR_CNT_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_16_LINTCSR_CNT_LEN                                RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_16_LINTCSR_TOCE (RW) */
#define RBA_REG_LINFLEXD_16_LINTCSR_TOCE_POS                               RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_16_LINTCSR_TOCE_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINTCSR_IOT (RW) */
#define RBA_REG_LINFLEXD_16_LINTCSR_IOT_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_16_LINTCSR_IOT_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINTCSR_MODE (RW) */
#define RBA_REG_LINFLEXD_16_LINTCSR_MODE_POS                               RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_16_LINTCSR_MODE_LEN                               RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINOCR_OC1 (RW) */
#define RBA_REG_LINFLEXD_16_LINOCR_OC1_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_16_LINOCR_OC1_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_16_LINOCR_OC2 (RW) */
#define RBA_REG_LINFLEXD_16_LINOCR_OC2_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_16_LINOCR_OC2_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_16_LINTOCR_HTO (RW) */
#define RBA_REG_LINFLEXD_16_LINTOCR_HTO_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_16_LINTOCR_HTO_LEN                                RBA_REG_LINFLEXD_UL(7)

/* RBA_REG_LINFLEXD_16_LINTOCR_RTO (RW) */
#define RBA_REG_LINFLEXD_16_LINTOCR_RTO_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_16_LINTOCR_RTO_LEN                                RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_16_LINFBRR_FBR (RW) */
#define RBA_REG_LINFLEXD_16_LINFBRR_FBR_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_16_LINFBRR_FBR_LEN                                RBA_REG_LINFLEXD_UL(4)

/* RBA_REG_LINFLEXD_16_LINIBRR_IBR (RW) */
#define RBA_REG_LINFLEXD_16_LINIBRR_IBR_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_16_LINIBRR_IBR_LEN                                RBA_REG_LINFLEXD_UL(20)

/* RBA_REG_LINFLEXD_16_LINCFR_CF (RW) */
#define RBA_REG_LINFLEXD_16_LINCFR_CF_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_16_LINCFR_CF_LEN                                  RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_16_LINCR2_HTRQ (RW) */
#define RBA_REG_LINFLEXD_16_LINCR2_HTRQ_POS                                RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_16_LINCR2_HTRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINCR2_ABRQ (RW) */
#define RBA_REG_LINFLEXD_16_LINCR2_ABRQ_POS                                RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_16_LINCR2_ABRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINCR2_DTRQ (RW) */
#define RBA_REG_LINFLEXD_16_LINCR2_DTRQ_POS                                RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_16_LINCR2_DTRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINCR2_DDRQ (RW) */
#define RBA_REG_LINFLEXD_16_LINCR2_DDRQ_POS                                RBA_REG_LINFLEXD_UL(11)
#define RBA_REG_LINFLEXD_16_LINCR2_DDRQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINCR2_WURQ (RW) */
#define RBA_REG_LINFLEXD_16_LINCR2_WURQ_POS                                RBA_REG_LINFLEXD_UL(12)
#define RBA_REG_LINFLEXD_16_LINCR2_WURQ_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINCR2_IOPE (RW) */
#define RBA_REG_LINFLEXD_16_LINCR2_IOPE_POS                                RBA_REG_LINFLEXD_UL(13)
#define RBA_REG_LINFLEXD_16_LINCR2_IOPE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINCR2_IOBE (RW) */
#define RBA_REG_LINFLEXD_16_LINCR2_IOBE_POS                                RBA_REG_LINFLEXD_UL(14)
#define RBA_REG_LINFLEXD_16_LINCR2_IOBE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_LINCR2_TBDE (RW) */
#define RBA_REG_LINFLEXD_16_LINCR2_TBDE_POS                                RBA_REG_LINFLEXD_UL(15)
#define RBA_REG_LINFLEXD_16_LINCR2_TBDE_LEN                                RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_BIDR_ID (RW) */
#define RBA_REG_LINFLEXD_16_BIDR_ID_POS                                    RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_16_BIDR_ID_LEN                                    RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_16_BIDR_CCS (RW) */
#define RBA_REG_LINFLEXD_16_BIDR_CCS_POS                                   RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_16_BIDR_CCS_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_BIDR_DIR (RW) */
#define RBA_REG_LINFLEXD_16_BIDR_DIR_POS                                   RBA_REG_LINFLEXD_UL(9)
#define RBA_REG_LINFLEXD_16_BIDR_DIR_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_BIDR_DFL (RW) */
#define RBA_REG_LINFLEXD_16_BIDR_DFL_POS                                   RBA_REG_LINFLEXD_UL(10)
#define RBA_REG_LINFLEXD_16_BIDR_DFL_LEN                                   RBA_REG_LINFLEXD_UL(6)

/* RBA_REG_LINFLEXD_16_BDRL_DATA0 (RW) */
#define RBA_REG_LINFLEXD_16_BDRL_DATA0_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_16_BDRL_DATA0_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_16_BDRL_DATA1 (RW) */
#define RBA_REG_LINFLEXD_16_BDRL_DATA1_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_16_BDRL_DATA1_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_16_BDRL_DATA2 (RW) */
#define RBA_REG_LINFLEXD_16_BDRL_DATA2_POS                                 RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_16_BDRL_DATA2_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_16_BDRL_DATA3 (RW) */
#define RBA_REG_LINFLEXD_16_BDRL_DATA3_POS                                 RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_16_BDRL_DATA3_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_16_BDRM_DATA4 (RW) */
#define RBA_REG_LINFLEXD_16_BDRM_DATA4_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_16_BDRM_DATA4_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_16_BDRM_DATA5 (RW) */
#define RBA_REG_LINFLEXD_16_BDRM_DATA5_POS                                 RBA_REG_LINFLEXD_UL(8)
#define RBA_REG_LINFLEXD_16_BDRM_DATA5_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_16_BDRM_DATA6 (RW) */
#define RBA_REG_LINFLEXD_16_BDRM_DATA6_POS                                 RBA_REG_LINFLEXD_UL(16)
#define RBA_REG_LINFLEXD_16_BDRM_DATA6_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_16_BDRM_DATA7 (RW) */
#define RBA_REG_LINFLEXD_16_BDRM_DATA7_POS                                 RBA_REG_LINFLEXD_UL(24)
#define RBA_REG_LINFLEXD_16_BDRM_DATA7_LEN                                 RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_16_IFER_FACT (RW) */
#define RBA_REG_LINFLEXD_16_IFER_FACT_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_16_IFER_FACT_LEN                                  RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_16_IFMI_IFMI (RO) */
#define RBA_REG_LINFLEXD_16_IFMI_IFMI_POS                                  RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_16_IFMI_IFMI_LEN                                  RBA_REG_LINFLEXD_UL(5)

/* RBA_REG_LINFLEXD_16_IFMR_IFM (RW) */
#define RBA_REG_LINFLEXD_16_IFMR_IFM_POS                                   RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_16_IFMR_IFM_LEN                                   RBA_REG_LINFLEXD_UL(8)

/* RBA_REG_LINFLEXD_16_GCR_SR (RW) */
#define RBA_REG_LINFLEXD_16_GCR_SR_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_16_GCR_SR_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_GCR_STOP (RW) */
#define RBA_REG_LINFLEXD_16_GCR_STOP_POS                                   RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_16_GCR_STOP_LEN                                   RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_GCR_RDLIS (RW) */
#define RBA_REG_LINFLEXD_16_GCR_RDLIS_POS                                  RBA_REG_LINFLEXD_UL(2)
#define RBA_REG_LINFLEXD_16_GCR_RDLIS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_GCR_TDLIS (RW) */
#define RBA_REG_LINFLEXD_16_GCR_TDLIS_POS                                  RBA_REG_LINFLEXD_UL(3)
#define RBA_REG_LINFLEXD_16_GCR_TDLIS_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_GCR_RDFBM (RW) */
#define RBA_REG_LINFLEXD_16_GCR_RDFBM_POS                                  RBA_REG_LINFLEXD_UL(4)
#define RBA_REG_LINFLEXD_16_GCR_RDFBM_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_GCR_TDFBM (RW) */
#define RBA_REG_LINFLEXD_16_GCR_TDFBM_POS                                  RBA_REG_LINFLEXD_UL(5)
#define RBA_REG_LINFLEXD_16_GCR_TDFBM_LEN                                  RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_UARTPTO_PTO (RW) */
#define RBA_REG_LINFLEXD_16_UARTPTO_PTO_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_16_UARTPTO_PTO_LEN                                RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_16_UARTCTO_CTO (RO) */
#define RBA_REG_LINFLEXD_16_UARTCTO_CTO_POS                                RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_16_UARTCTO_CTO_LEN                                RBA_REG_LINFLEXD_UL(12)

/* RBA_REG_LINFLEXD_16_DMATXE_DTE (RW) */
#define RBA_REG_LINFLEXD_16_DMATXE_DTE_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_16_DMATXE_DTE_LEN                                 RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_16_DMARXE_DRE (RW) */
#define RBA_REG_LINFLEXD_16_DMARXE_DRE_POS                                 RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_16_DMARXE_DRE_LEN                                 RBA_REG_LINFLEXD_UL(16)

/* RBA_REG_LINFLEXD_16_PTD_EN (RW) */
#define RBA_REG_LINFLEXD_16_PTD_EN_POS                                     RBA_REG_LINFLEXD_UL(0)
#define RBA_REG_LINFLEXD_16_PTD_EN_LEN                                     RBA_REG_LINFLEXD_UL(1)

/* RBA_REG_LINFLEXD_16_PTD_IFD (RW) */
#define RBA_REG_LINFLEXD_16_PTD_IFD_POS                                    RBA_REG_LINFLEXD_UL(1)
#define RBA_REG_LINFLEXD_16_PTD_IFD_LEN                                    RBA_REG_LINFLEXD_UL(5)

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
