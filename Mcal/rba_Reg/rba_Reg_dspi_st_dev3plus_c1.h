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

#ifndef RBA_DSPI_ST_DEV3PLUS_C1_H
#define RBA_DSPI_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_DSPI_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module DSPI on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{                                           // base address 0xFFE70000 taken from DSPI_0
    volatile uint32 MCR;                                             // [0xFFE70000] : Module Configuration Register
    volatile uint32 HCR;                                             //[0xFBE78004] : DSPI Hardware Configuration Register
    volatile uint32 TCR;                                             // [0xFFE70008] : Transfer Count Register
    volatile uint32 CTAR[8];                                         // [0xFFE7000C...0xFFE70028] : Clock and Transfer Attributes Register
    volatile uint32 SR;                                              // [0xFFE7002C] : Status Register
    volatile uint32 RSER;                                            // [0xFFE70030] : DMA/Interrupt Request Select and Enable Register
    volatile uint32 PUSHR;                                           // [0xFFE70034] : PUSH TX FIFO Register In Master Mode
    volatile uint32 POPR;                                            // [0xFFE70038] : POP RX FIFO Register
    volatile uint32 TXFR[4];                                         // [0xFFE7003C...0xFFE70048] : Transmit FIFO Registers
    volatile uint32 RESERVED1[12];                                   // [0xFFE7004C...0xFFE7007B] : reserved space
    volatile uint32 RXFR[4];                                         // [0xFFE7007C...0xFFE70088] : Receive FIFO Registers
    volatile uint32 RESERVED2[12];                                   // [0xFFE7008C...0xFFE700BB] : reserved space
    volatile uint32 DSICR0;                                          // [0xFFE700BC] : DSI Configuration Register 0
    volatile uint32 SDR0;                                            // [0xFFE700C0] : DSI Serialization Data Register 0
    volatile uint32 ASDR0;                                           // [0xFFE700C4] : DSI Alternate Serialization Data Register 0
    volatile uint32 COMPR0;                                          // [0xFFE700C8] : DSI Transmit Comparison Register 0
    volatile uint32 DDR0;                                            // [0xFFE700CC] : DSI Deserialization Data Register 0
    volatile uint32 DSICR1;                                          // [0xFFE700D0] : DSI Configuration Register 1
    volatile uint32 SSR0;                                            // [0xFFE700D4] : DSI Serialization Source Select Register 0
    volatile uint32 PISR[4];                                         // [0xFFE700D8...0xFFE700E4] : DSI Parallel Input Select Register 0 - 3
    volatile uint32 DIMR0;                                           // [0xFFE700E8] : DSI Deserialized Data Interrupt Mask Register 0
    volatile uint32 DPIR0;                                           // [0xFFE700EC] : DSI Deserialized Data Polarity Interrupt Register 0
    volatile uint32 SDR1;                                            // [0xFFE700F0] : DSI Serialization Data Register 1
    volatile uint32 ASDR1;                                           // [0xFFE700F4] : DSI Alternate Serialization Data Register 1
    volatile uint32 COMPR1;                                          // [0xFFE700F8] : DSI Transmit Comparison Register 1
    volatile uint32 DDR1;                                            // [0xFFE700FC] : DSI Deserialization Data Register 1
    volatile uint32 SSR1;                                            // [0xFFE70100] : DSI Serialization Source Select Register 1
    volatile uint32 PISR4_7[4];                                      // [0xFFE70104...0xFFE70110] : DSI Parallel Input Select Register 4 - 7
    volatile uint32 DIMR1;                                           // [0xFFE70114] : DSI Deserialized Data Interrupt Mask Register 1
    volatile uint32 DPIR1;                                           // [0xFFE70118] : DSI Deserialized Data Polarity Interrupt Register 1
    volatile uint32 CTARE[8];                                        // [0xFFE7011C...0xFFE70138] : Clock and Transfer Attributes Register Extended
    volatile uint32 SREX;                                            // [0xFFE7013C] : Status Register Extended
} rba_Reg_DSPI_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */

extern rba_Reg_DSPI_tst DSPI_0          RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_DSPI_tst DSPI_1          RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_DSPI_tst DSPI_2          RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_DSPI_tst DSPI_3          RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_DSPI_tst DSPI_4          RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_DSPI_tst DSPI_5          RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_DSPI_tst DSPI_6          RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_DSPI_tst DSPI_7          RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_DSPI_tst DSPI_8          RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_DSPI_tst DSPI_9          RBA_REG_ATTR_MEM_BSS_SECTION;

/*
 ***************************************************************************************************
 * Definitions of bits and bit fields.
 * Each bit(field) is defined by its position and length.
 *
 * Example:
 *                       /- length -\
 *           0000 0000 00xx xxxx xxxx 0000 0000 0000
 *           |                      ^              |
 *      Bit 31                      |              Bit 0
 *                                  +-- position
 *
 * Access mode flags:  R  - bit(field) can only be read
 *                     W  - bit(field) can only be written
 *                     RW - bit(field) can be read and written
 *                     H  - bit(field) can also be modified by hardware
 *                          (such as a status bit).
 *                          This symbol can be combined with RW or R
 *
 ***************************************************************************************************
 */

/* RBA_REG_DSPI_MCR_HALT (RW) */
#define RBA_REG_DSPI_MCR_HALT_POS                                          RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_MCR_HALT_LEN                                          RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_MCR_PES (RW) */
#define RBA_REG_DSPI_MCR_PES_POS                                           RBA_REG_DSPI_UL(1)
#define RBA_REG_DSPI_MCR_PES_LEN                                           RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_MCR_FCPCS (RW) */
#define RBA_REG_DSPI_MCR_FCPCS_POS                                         RBA_REG_DSPI_UL(2)
#define RBA_REG_DSPI_MCR_FCPCS_LEN                                         RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_MCR_XSPI (RW) */
#define RBA_REG_DSPI_MCR_XSPI_POS                                          RBA_REG_DSPI_UL(3)
#define RBA_REG_DSPI_MCR_XSPI_LEN                                          RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_MCR_SMPL_PT (RW) */
#define RBA_REG_DSPI_MCR_SMPL_PT_POS                                       RBA_REG_DSPI_UL(8)
#define RBA_REG_DSPI_MCR_SMPL_PT_LEN                                       RBA_REG_DSPI_UL(2)

/* RBA_REG_DSPI_MCR_CLR_RXF (WORZ) */
#define RBA_REG_DSPI_MCR_CLR_RXF_POS                                       RBA_REG_DSPI_UL(10)
#define RBA_REG_DSPI_MCR_CLR_RXF_LEN                                       RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_MCR_CLR_TXF (WORZ) */
#define RBA_REG_DSPI_MCR_CLR_TXF_POS                                       RBA_REG_DSPI_UL(11)
#define RBA_REG_DSPI_MCR_CLR_TXF_LEN                                       RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_MCR_DIS_RXF (RW) */
#define RBA_REG_DSPI_MCR_DIS_RXF_POS                                       RBA_REG_DSPI_UL(12)
#define RBA_REG_DSPI_MCR_DIS_RXF_LEN                                       RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_MCR_DIS_TXF (RW) */
#define RBA_REG_DSPI_MCR_DIS_TXF_POS                                       RBA_REG_DSPI_UL(13)
#define RBA_REG_DSPI_MCR_DIS_TXF_LEN                                       RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_MCR_MDIS (RW) */
#define RBA_REG_DSPI_MCR_MDIS_POS                                          RBA_REG_DSPI_UL(14)
#define RBA_REG_DSPI_MCR_MDIS_LEN                                          RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_MCR_PCSIS (RW) */
#define RBA_REG_DSPI_MCR_PCSIS_POS                                         RBA_REG_DSPI_UL(16)
#define RBA_REG_DSPI_MCR_PCSIS_LEN                                         RBA_REG_DSPI_UL(8)

/* RBA_REG_DSPI_MCR_ROOE (RW) */
#define RBA_REG_DSPI_MCR_ROOE_POS                                          RBA_REG_DSPI_UL(24)
#define RBA_REG_DSPI_MCR_ROOE_LEN                                          RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_MCR_PCSSE (RW) */
#define RBA_REG_DSPI_MCR_PCSSE_POS                                         RBA_REG_DSPI_UL(25)
#define RBA_REG_DSPI_MCR_PCSSE_LEN                                         RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_MCR_MTFE (RW) */
#define RBA_REG_DSPI_MCR_MTFE_POS                                          RBA_REG_DSPI_UL(26)
#define RBA_REG_DSPI_MCR_MTFE_LEN                                          RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_MCR_FRZ (RW) */
#define RBA_REG_DSPI_MCR_FRZ_POS                                           RBA_REG_DSPI_UL(27)
#define RBA_REG_DSPI_MCR_FRZ_LEN                                           RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_MCR_DCONF (RW) */
#define RBA_REG_DSPI_MCR_DCONF_POS                                         RBA_REG_DSPI_UL(28)
#define RBA_REG_DSPI_MCR_DCONF_LEN                                         RBA_REG_DSPI_UL(2)

/* RBA_REG_DSPI_MCR_CONT_SCKE (RW) */
#define RBA_REG_DSPI_MCR_CONT_SCKE_POS                                     RBA_REG_DSPI_UL(30)
#define RBA_REG_DSPI_MCR_CONT_SCKE_LEN                                     RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_MCR_MSTR (RW) */
#define RBA_REG_DSPI_MCR_MSTR_POS                                          RBA_REG_DSPI_UL(31)
#define RBA_REG_DSPI_MCR_MSTR_LEN                                          RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_HCR_ITSB_EN (RO) */
#define RBA_REG_DSPI_HCR_ITSB_EN_POS                                       RBA_REG_DSPI_UL(8)
#define RBA_REG_DSPI_HCR_ITSB_EN_LEN                                       RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_HCR_TSB_EN (RO) */
#define RBA_REG_DSPI_HCR_TSB_EN_POS                                        RBA_REG_DSPI_UL(9)
#define RBA_REG_DSPI_HCR_TSB_EN_LEN                                        RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_HCR_SLV_MODE (RO) */
#define RBA_REG_DSPI_HCR_SLV_MODE_POS                                      RBA_REG_DSPI_UL(10)
#define RBA_REG_DSPI_HCR_SLV_MODE_LEN                                      RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_HCR_MSTR_MODE (RO) */
#define RBA_REG_DSPI_HCR_MSTR_MODE_POS                                     RBA_REG_DSPI_UL(11)
#define RBA_REG_DSPI_HCR_MSTR_MODE_LEN                                     RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_HCR_CMDFR (RO) */
#define RBA_REG_DSPI_HCR_CMDFR_POS                                         RBA_REG_DSPI_UL(12)
#define RBA_REG_DSPI_HCR_CMDFR_LEN                                         RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_HCR_RXFR (RO) */
#define RBA_REG_DSPI_HCR_RXFR_POS                                          RBA_REG_DSPI_UL(16)
#define RBA_REG_DSPI_HCR_RXFR_LEN                                          RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_HCR_TXFR (RO) */
#define RBA_REG_DSPI_HCR_TXFR_POS                                          RBA_REG_DSPI_UL(20)
#define RBA_REG_DSPI_HCR_TXFR_LEN                                          RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_HCR_CTAR (RO) */
#define RBA_REG_DSPI_HCR_CTAR_POS                                          RBA_REG_DSPI_UL(24)
#define RBA_REG_DSPI_HCR_CTAR_LEN                                          RBA_REG_DSPI_UL(3)

/* RBA_REG_DSPI_HCR_XSPI (RO) */
#define RBA_REG_DSPI_HCR_XSPI_POS                                          RBA_REG_DSPI_UL(27)
#define RBA_REG_DSPI_HCR_XSPI_LEN                                          RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_HCR_PISR_EX (RO) */
#define RBA_REG_DSPI_HCR_PISR_EX_POS                                       RBA_REG_DSPI_UL(28)
#define RBA_REG_DSPI_HCR_PISR_EX_LEN                                       RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_HCR_DSI64 (RO) */
#define RBA_REG_DSPI_HCR_DSI64_POS                                         RBA_REG_DSPI_UL(29)
#define RBA_REG_DSPI_HCR_DSI64_LEN                                         RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_HCR_PISR (RO) */
#define RBA_REG_DSPI_HCR_PISR_POS                                          RBA_REG_DSPI_UL(30)
#define RBA_REG_DSPI_HCR_PISR_LEN                                          RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_HCR_DSI (RO) */
#define RBA_REG_DSPI_HCR_DSI_POS                                           RBA_REG_DSPI_UL(31)
#define RBA_REG_DSPI_HCR_DSI_LEN                                           RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_TCR_SPI_TCNT (RW) */
#define RBA_REG_DSPI_TCR_SPI_TCNT_POS                                      RBA_REG_DSPI_UL(16)
#define RBA_REG_DSPI_TCR_SPI_TCNT_LEN                                      RBA_REG_DSPI_UL(16)

/* RBA_REG_DSPI_CTARx_BR (RW) */
#define RBA_REG_DSPI_CTARx_BR_POS                                          RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_CTARx_BR_LEN                                          RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_CTARx_DT (RW) */
#define RBA_REG_DSPI_CTARx_DT_POS                                          RBA_REG_DSPI_UL(4)
#define RBA_REG_DSPI_CTARx_DT_LEN                                          RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_CTARx_ASC (RW) */
#define RBA_REG_DSPI_CTARx_ASC_POS                                         RBA_REG_DSPI_UL(8)
#define RBA_REG_DSPI_CTARx_ASC_LEN                                         RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_CTARx_CSSCK (RW) */
#define RBA_REG_DSPI_CTARx_CSSCK_POS                                       RBA_REG_DSPI_UL(12)
#define RBA_REG_DSPI_CTARx_CSSCK_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_CTARx_PBR (RW) */
#define RBA_REG_DSPI_CTARx_PBR_POS                                         RBA_REG_DSPI_UL(16)
#define RBA_REG_DSPI_CTARx_PBR_LEN                                         RBA_REG_DSPI_UL(2)

/* RBA_REG_DSPI_CTARx_PDT (RW) */
#define RBA_REG_DSPI_CTARx_PDT_POS                                         RBA_REG_DSPI_UL(18)
#define RBA_REG_DSPI_CTARx_PDT_LEN                                         RBA_REG_DSPI_UL(2)

/* RBA_REG_DSPI_CTARx_PASC (RW) */
#define RBA_REG_DSPI_CTARx_PASC_POS                                        RBA_REG_DSPI_UL(20)
#define RBA_REG_DSPI_CTARx_PASC_LEN                                        RBA_REG_DSPI_UL(2)

/* RBA_REG_DSPI_CTARx_PCSSCK (RW) */
#define RBA_REG_DSPI_CTARx_PCSSCK_POS                                      RBA_REG_DSPI_UL(22)
#define RBA_REG_DSPI_CTARx_PCSSCK_LEN                                      RBA_REG_DSPI_UL(2)

/* RBA_REG_DSPI_CTARx_LSBFE (RW) */
#define RBA_REG_DSPI_CTARx_LSBFE_POS                                       RBA_REG_DSPI_UL(24)
#define RBA_REG_DSPI_CTARx_LSBFE_LEN                                       RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_CTARx_CPHA (RW) */
#define RBA_REG_DSPI_CTARx_CPHA_POS                                        RBA_REG_DSPI_UL(25)
#define RBA_REG_DSPI_CTARx_CPHA_LEN                                        RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_CTARx_CPOL (RW) */
#define RBA_REG_DSPI_CTARx_CPOL_POS                                        RBA_REG_DSPI_UL(26)
#define RBA_REG_DSPI_CTARx_CPOL_LEN                                        RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_CTARx_FMSZ (RW) */
#define RBA_REG_DSPI_CTARx_FMSZ_POS                                        RBA_REG_DSPI_UL(27)
#define RBA_REG_DSPI_CTARx_FMSZ_LEN                                        RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_CTARx_DBR (RW) */
#define RBA_REG_DSPI_CTARx_DBR_POS                                         RBA_REG_DSPI_UL(31)
#define RBA_REG_DSPI_CTARx_DBR_LEN                                         RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_CTARx_FMSZ5 (RW) in slave mode */
#define RBA_REG_DSPI_CTARx_SLAVE_FMSZ5_POS                                 RBA_REG_DSPI_UL(22)
#define RBA_REG_DSPI_CTARx_SLAVE_FMSZ5_LEN                                 RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_CTARx_PP (RW) in slave mode */
#define RBA_REG_DSPI_CTARx_SLAVE_PP_POS                                    RBA_REG_DSPI_UL(23)
#define RBA_REG_DSPI_CTARx_SLAVE_PP_LEN                                    RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_CTARx_PE (RW) in slave mode */
#define RBA_REG_DSPI_CTARx_SLAVE_PE_POS                                    RBA_REG_DSPI_UL(24)
#define RBA_REG_DSPI_CTARx_SLAVE_PE_LEN                                    RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_CTARx_CPHA (RW) in slave mode */
#define RBA_REG_DSPI_CTARx_SLAVE_CPHA_POS                                  RBA_REG_DSPI_UL(25)
#define RBA_REG_DSPI_CTARx_SLAVE_CPHA_LEN                                  RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_CTARx_CPOL (RW) in slave mode */
#define RBA_REG_DSPI_CTARx_SLAVE_CPOL_POS                                  RBA_REG_DSPI_UL(26)
#define RBA_REG_DSPI_CTARx_SLAVE_CPOL_LEN                                  RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_CTARx_FMSZ (RW) in slave mode */
#define RBA_REG_DSPI_CTARx_SLAVE_FMSZ_POS                                  RBA_REG_DSPI_UL(27)
#define RBA_REG_DSPI_CTARx_SLAVE_FMSZ_LEN                                  RBA_REG_DSPI_UL(5)

/* RBA_REG_DSPI_SR_POPNXTPTR (RO) */
#define RBA_REG_DSPI_SR_POPNXTPTR_POS                                      RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_SR_POPNXTPTR_LEN                                      RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_SR_RXCTR (RO) */
#define RBA_REG_DSPI_SR_RXCTR_POS                                          RBA_REG_DSPI_UL(4)
#define RBA_REG_DSPI_SR_RXCTR_LEN                                          RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_SR_TXNXTPTR (RO) */
#define RBA_REG_DSPI_SR_TXNXTPTR_POS                                       RBA_REG_DSPI_UL(8)
#define RBA_REG_DSPI_SR_TXNXTPTR_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_SR_TXCTR (RO) */
#define RBA_REG_DSPI_SR_TXCTR_POS                                          RBA_REG_DSPI_UL(12)
#define RBA_REG_DSPI_SR_TXCTR_LEN                                          RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_SR_CMDFFF (W1C) */
#define RBA_REG_DSPI_SR_CMDFFF_POS                                         RBA_REG_DSPI_UL(16)
#define RBA_REG_DSPI_SR_CMDFFF_LEN                                         RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_SR_RFDF (W1C) */
#define RBA_REG_DSPI_SR_RFDF_POS                                           RBA_REG_DSPI_UL(17)
#define RBA_REG_DSPI_SR_RFDF_LEN                                           RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_SR_TFIWF (W1C) */
#define RBA_REG_DSPI_SR_TFIWF_POS                                          RBA_REG_DSPI_UL(18)
#define RBA_REG_DSPI_SR_TFIWF_LEN                                          RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_SR_RFOF (W1C) */
#define RBA_REG_DSPI_SR_RFOF_POS                                           RBA_REG_DSPI_UL(19)
#define RBA_REG_DSPI_SR_RFOF_LEN                                           RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_SR_DDIF (W1C) */
#define RBA_REG_DSPI_SR_DDIF_POS                                           RBA_REG_DSPI_UL(20)
#define RBA_REG_DSPI_SR_DDIF_LEN                                           RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_SR_SPEF (W1C) */
#define RBA_REG_DSPI_SR_SPEF_POS                                           RBA_REG_DSPI_UL(21)
#define RBA_REG_DSPI_SR_SPEF_LEN                                           RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_SR_DPEF (W1C) */
#define RBA_REG_DSPI_SR_DPEF_POS                                           RBA_REG_DSPI_UL(22)
#define RBA_REG_DSPI_SR_DPEF_LEN                                           RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_SR_CMDTCF (W1C) */
#define RBA_REG_DSPI_SR_CMDTCF_POS                                         RBA_REG_DSPI_UL(23)
#define RBA_REG_DSPI_SR_CMDTCF_LEN                                         RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_SR_BSYF (RO) */
#define RBA_REG_DSPI_SR_BSYF_POS                                           RBA_REG_DSPI_UL(24)
#define RBA_REG_DSPI_SR_BSYF_LEN                                           RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_SR_TFFF (W1C) */
#define RBA_REG_DSPI_SR_TFFF_POS                                           RBA_REG_DSPI_UL(25)
#define RBA_REG_DSPI_SR_TFFF_LEN                                           RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_SR_DSITCF (W1C) */
#define RBA_REG_DSPI_SR_DSITCF_POS                                         RBA_REG_DSPI_UL(26)
#define RBA_REG_DSPI_SR_DSITCF_LEN                                         RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_SR_TFUF (W1C) */
#define RBA_REG_DSPI_SR_TFUF_POS                                           RBA_REG_DSPI_UL(27)
#define RBA_REG_DSPI_SR_TFUF_LEN                                           RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_SR_EOQF (W1C) */
#define RBA_REG_DSPI_SR_EOQF_POS                                           RBA_REG_DSPI_UL(28)
#define RBA_REG_DSPI_SR_EOQF_LEN                                           RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_SR_SPITCF (W1C) */
#define RBA_REG_DSPI_SR_SPITCF_POS                                         RBA_REG_DSPI_UL(29)
#define RBA_REG_DSPI_SR_SPITCF_LEN                                         RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_SR_TXRXS (W1C) */
#define RBA_REG_DSPI_SR_TXRXS_POS                                          RBA_REG_DSPI_UL(30)
#define RBA_REG_DSPI_SR_TXRXS_LEN                                          RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_SR_TCF (W1C) */
#define RBA_REG_DSPI_SR_TCF_POS                                            RBA_REG_DSPI_UL(31)
#define RBA_REG_DSPI_SR_TCF_LEN                                            RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_RSER_DDIF_DIRS (RW) */
#define RBA_REG_DSPI_RSER_DDIF_DIRS_POS                                    RBA_REG_DSPI_UL(14)
#define RBA_REG_DSPI_RSER_DDIF_DIRS_LEN                                    RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_RSER_CMDFFF_DIRS (RW) */
#define RBA_REG_DSPI_RSER_CMDFFF_DIRS_POS                                  RBA_REG_DSPI_UL(15)
#define RBA_REG_DSPI_RSER_CMDFFF_DIRS_LEN                                  RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_RSER_RFDF_DIRS (RW) */
#define RBA_REG_DSPI_RSER_RFDF_DIRS_POS                                    RBA_REG_DSPI_UL(16)
#define RBA_REG_DSPI_RSER_RFDF_DIRS_LEN                                    RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_RSER_RFDF_RE (RW) */
#define RBA_REG_DSPI_RSER_RFDF_RE_POS                                      RBA_REG_DSPI_UL(17)
#define RBA_REG_DSPI_RSER_RFDF_RE_LEN                                      RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_RSER_TFIWF_RE (RW) */
#define RBA_REG_DSPI_RSER_TFIWF_RE_POS                                     RBA_REG_DSPI_UL(18)
#define RBA_REG_DSPI_RSER_TFIWF_RE_LEN                                     RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_RSER_RFOF_RE (RW) */
#define RBA_REG_DSPI_RSER_RFOF_RE_POS                                      RBA_REG_DSPI_UL(19)
#define RBA_REG_DSPI_RSER_RFOF_RE_LEN                                      RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_RSER_DDIF_RE (RW) */
#define RBA_REG_DSPI_RSER_DDIF_RE_POS                                      RBA_REG_DSPI_UL(20)
#define RBA_REG_DSPI_RSER_DDIF_RE_LEN                                      RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_RSER_SPEF_RE (RW) */
#define RBA_REG_DSPI_RSER_SPEF_RE_POS                                      RBA_REG_DSPI_UL(21)
#define RBA_REG_DSPI_RSER_SPEF_RE_LEN                                      RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_RSER_DPEF_RE (RW) */
#define RBA_REG_DSPI_RSER_DPEF_RE_POS                                      RBA_REG_DSPI_UL(22)
#define RBA_REG_DSPI_RSER_DPEF_RE_LEN                                      RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_RSER_CMDTCF_RE (RW) */
#define RBA_REG_DSPI_RSER_CMDTCF_RE_POS                                    RBA_REG_DSPI_UL(23)
#define RBA_REG_DSPI_RSER_CMDTCF_RE_LEN                                    RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_RSER_TFFF_DIRS (RW) */
#define RBA_REG_DSPI_RSER_TFFF_DIRS_POS                                    RBA_REG_DSPI_UL(24)
#define RBA_REG_DSPI_RSER_TFFF_DIRS_LEN                                    RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_RSER_TFFF_RE (RW) */
#define RBA_REG_DSPI_RSER_TFFF_RE_POS                                      RBA_REG_DSPI_UL(25)
#define RBA_REG_DSPI_RSER_TFFF_RE_LEN                                      RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_RSER_DSITCF_RE (RW) */
#define RBA_REG_DSPI_RSER_DSITCF_RE_POS                                    RBA_REG_DSPI_UL(26)
#define RBA_REG_DSPI_RSER_DSITCF_RE_LEN                                    RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_RSER_TFUF_RE (RW) */
#define RBA_REG_DSPI_RSER_TFUF_RE_POS                                      RBA_REG_DSPI_UL(27)
#define RBA_REG_DSPI_RSER_TFUF_RE_LEN                                      RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_RSER_EOQF_RE (RW) */
#define RBA_REG_DSPI_RSER_EOQF_RE_POS                                      RBA_REG_DSPI_UL(28)
#define RBA_REG_DSPI_RSER_EOQF_RE_LEN                                      RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_RSER_SPITCF_RE (RW) */
#define RBA_REG_DSPI_RSER_SPITCF_RE_POS                                    RBA_REG_DSPI_UL(29)
#define RBA_REG_DSPI_RSER_SPITCF_RE_LEN                                    RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_RSER_CMDFFF_RE (RW) */
#define RBA_REG_DSPI_RSER_CMDFFF_RE_POS                                    RBA_REG_DSPI_UL(30)
#define RBA_REG_DSPI_RSER_CMDFFF_RE_LEN                                    RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_RSER_TCF_RE (RW) */
#define RBA_REG_DSPI_RSER_TCF_RE_POS                                       RBA_REG_DSPI_UL(31)
#define RBA_REG_DSPI_RSER_TCF_RE_LEN                                       RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_PUSHR_TXDATA (RW) */
#define RBA_REG_DSPI_PUSHR_TXDATA_POS                                      RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_PUSHR_TXDATA_LEN                                      RBA_REG_DSPI_UL(16)

/* RBA_REG_DSPI_PUSHR_PCS (RW) */
#define RBA_REG_DSPI_PUSHR_PCS_POS                                         RBA_REG_DSPI_UL(16)
#define RBA_REG_DSPI_PUSHR_PCS_LEN                                         RBA_REG_DSPI_UL(8)

/* RBA_REG_DSPI_PUSHR_PP_MCSC (RW) */
#define RBA_REG_DSPI_PUSHR_PP_MCSC_POS                                     RBA_REG_DSPI_UL(24)
#define RBA_REG_DSPI_PUSHR_PP_MCSC_LEN                                     RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_PUSHR_PE_MASC (RW) */
#define RBA_REG_DSPI_PUSHR_PE_MASC_POS                                     RBA_REG_DSPI_UL(25)
#define RBA_REG_DSPI_PUSHR_PE_MASC_LEN                                     RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_PUSHR_CTCNT (RW) */
#define RBA_REG_DSPI_PUSHR_CTCNT_POS                                       RBA_REG_DSPI_UL(26)
#define RBA_REG_DSPI_PUSHR_CTCNT_LEN                                       RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_PUSHR_EOQ (RW) */
#define RBA_REG_DSPI_PUSHR_EOQ_POS                                         RBA_REG_DSPI_UL(27)
#define RBA_REG_DSPI_PUSHR_EOQ_LEN                                         RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_PUSHR_CTAS (RW) */
#define RBA_REG_DSPI_PUSHR_CTAS_POS                                        RBA_REG_DSPI_UL(28)
#define RBA_REG_DSPI_PUSHR_CTAS_LEN                                        RBA_REG_DSPI_UL(3)

/* RBA_REG_DSPI_PUSHR_CONT (RW) */
#define RBA_REG_DSPI_PUSHR_CONT_POS                                        RBA_REG_DSPI_UL(31)
#define RBA_REG_DSPI_PUSHR_CONT_LEN                                        RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_POPR_RXDATA (RO) */
#define RBA_REG_DSPI_POPR_RXDATA_POS                                       RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_POPR_RXDATA_LEN                                       RBA_REG_DSPI_UL(32)

/* RBA_REG_DSPI_TXFRx_TXDATA (RO) */
#define RBA_REG_DSPI_TXFRx_TXDATA_POS                                      RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_TXFRx_TXDATA_LEN                                      RBA_REG_DSPI_UL(16)

/* RBA_REG_DSPI_TXFRx_TXCMD_TXDATA (RO) */
#define RBA_REG_DSPI_TXFRx_TXCMD_TXDATA_POS                                RBA_REG_DSPI_UL(16)
#define RBA_REG_DSPI_TXFRx_TXCMD_TXDATA_LEN                                RBA_REG_DSPI_UL(16)

/* RBA_REG_DSPI_RXFRx_RXDATA (RO) */
#define RBA_REG_DSPI_RXFRx_RXDATA_POS                                      RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_RXFRx_RXDATA_LEN                                      RBA_REG_DSPI_UL(32)

/* RBA_REG_DSPI_DSICR0_DPCSX (RW) */
#define RBA_REG_DSPI_DSICR0_DPCSX_POS                                      RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_DSICR0_DPCSX_LEN                                      RBA_REG_DSPI_UL(8)

/* RBA_REG_DSPI_DSICR0_PP (RW) */
#define RBA_REG_DSPI_DSICR0_PP_POS                                         RBA_REG_DSPI_UL(8)
#define RBA_REG_DSPI_DSICR0_PP_LEN                                         RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_DSICR0_PE (RW) */
#define RBA_REG_DSPI_DSICR0_PE_POS                                         RBA_REG_DSPI_UL(9)
#define RBA_REG_DSPI_DSICR0_PE_LEN                                         RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_DSICR0_PES (RW) */
#define RBA_REG_DSPI_DSICR0_PES_POS                                        RBA_REG_DSPI_UL(10)
#define RBA_REG_DSPI_DSICR0_PES_LEN                                        RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_DSICR0_DMS (RW) */
#define RBA_REG_DSPI_DSICR0_DMS_POS                                        RBA_REG_DSPI_UL(11)
#define RBA_REG_DSPI_DSICR0_DMS_LEN                                        RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_DSICR0_DSICTAS (RW) */
#define RBA_REG_DSPI_DSICR0_DSICTAS_POS                                    RBA_REG_DSPI_UL(12)
#define RBA_REG_DSPI_DSICR0_DSICTAS_LEN                                    RBA_REG_DSPI_UL(3)

/* RBA_REG_DSPI_DSICR0_DCONT (RW) */
#define RBA_REG_DSPI_DSICR0_DCONT_POS                                      RBA_REG_DSPI_UL(15)
#define RBA_REG_DSPI_DSICR0_DCONT_LEN                                      RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_DSICR0_CID (RW) */
#define RBA_REG_DSPI_DSICR0_CID_POS                                        RBA_REG_DSPI_UL(16)
#define RBA_REG_DSPI_DSICR0_CID_LEN                                        RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_DSICR0_TXSS (RW) */
#define RBA_REG_DSPI_DSICR0_TXSS_POS                                       RBA_REG_DSPI_UL(19)
#define RBA_REG_DSPI_DSICR0_TXSS_LEN                                       RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_DSICR0_TSBC (RW) */
#define RBA_REG_DSPI_DSICR0_TSBC_POS                                       RBA_REG_DSPI_UL(20)
#define RBA_REG_DSPI_DSICR0_TSBC_LEN                                       RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_DSICR0_ITSB (RW) */
#define RBA_REG_DSPI_DSICR0_ITSB_POS                                       RBA_REG_DSPI_UL(21)
#define RBA_REG_DSPI_DSICR0_ITSB_LEN                                       RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_DSICR0_FMSZ5 (RW) */
#define RBA_REG_DSPI_DSICR0_FMSZ5_POS                                      RBA_REG_DSPI_UL(23)
#define RBA_REG_DSPI_DSICR0_FMSZ5_LEN                                      RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_DSICR0_MTOCNT (RW) */
#define RBA_REG_DSPI_DSICR0_MTOCNT_POS                                     RBA_REG_DSPI_UL(24)
#define RBA_REG_DSPI_DSICR0_MTOCNT_LEN                                     RBA_REG_DSPI_UL(6)

/* RBA_REG_DSPI_DSICR0_FMSZ4 (RW) */
#define RBA_REG_DSPI_DSICR0_FMSZ4_POS                                      RBA_REG_DSPI_UL(30)
#define RBA_REG_DSPI_DSICR0_FMSZ4_LEN                                      RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_SDR0_SER_DATA (RO) */
#define RBA_REG_DSPI_SDR0_SER_DATA_POS                                     RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_SDR0_SER_DATA_LEN                                     RBA_REG_DSPI_UL(32)

/* RBA_REG_DSPI_ASDR0_ASER_DATA (RW) */
#define RBA_REG_DSPI_ASDR0_ASER_DATA_POS                                   RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_ASDR0_ASER_DATA_LEN                                   RBA_REG_DSPI_UL(32)

/* RBA_REG_DSPI_COMPR0_COMP_DATA (RO) */
#define RBA_REG_DSPI_COMPR0_COMP_DATA_POS                                  RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_COMPR0_COMP_DATA_LEN                                  RBA_REG_DSPI_UL(32)

/* RBA_REG_DSPI_DDR0_DESER_DATA (RO) */
#define RBA_REG_DSPI_DDR0_DESER_DATA_POS                                   RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_DDR0_DESER_DATA_LEN                                   RBA_REG_DSPI_UL(32)

/* RBA_REG_DSPI_DSICR1_DPCS1_X (RW) */
#define RBA_REG_DSPI_DSICR1_DPCS1_X_POS                                    RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_DSICR1_DPCS1_X_LEN                                    RBA_REG_DSPI_UL(8)

/* RBA_REG_DSPI_DSICR1_TRGPRD (RW) */
#define RBA_REG_DSPI_DSICR1_TRGPRD_POS                                     RBA_REG_DSPI_UL(8)
#define RBA_REG_DSPI_DSICR1_TRGPRD_LEN                                     RBA_REG_DSPI_UL(8)

/* RBA_REG_DSPI_DSICR1_DSE0 (RW) */
#define RBA_REG_DSPI_DSICR1_DSE0_POS                                       RBA_REG_DSPI_UL(16)
#define RBA_REG_DSPI_DSICR1_DSE0_LEN                                       RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_DSICR1_DSE1 (RW) */
#define RBA_REG_DSPI_DSICR1_DSE1_POS                                       RBA_REG_DSPI_UL(17)
#define RBA_REG_DSPI_DSICR1_DSE1_LEN                                       RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_DSICR1_DSI64E (RW) */
#define RBA_REG_DSPI_DSICR1_DSI64E_POS                                     RBA_REG_DSPI_UL(18)
#define RBA_REG_DSPI_DSICR1_DSI64E_LEN                                     RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_DSICR1_TSBCNT (RW) */
#define RBA_REG_DSPI_DSICR1_TSBCNT_POS                                     RBA_REG_DSPI_UL(24)
#define RBA_REG_DSPI_DSICR1_TSBCNT_LEN                                     RBA_REG_DSPI_UL(6)

/* RBA_REG_DSPI_SSR0_SS (RW) */
#define RBA_REG_DSPI_SSR0_SS_POS                                           RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_SSR0_SS_LEN                                           RBA_REG_DSPI_UL(32)

/* RBA_REG_DSPI_PISR0_IPS0 (RW) */
#define RBA_REG_DSPI_PISR0_IPS0_POS                                        RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_PISR0_IPS0_LEN                                        RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR0_IPS1 (RW) */
#define RBA_REG_DSPI_PISR0_IPS1_POS                                        RBA_REG_DSPI_UL(4)
#define RBA_REG_DSPI_PISR0_IPS1_LEN                                        RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR0_IPS2 (RW) */
#define RBA_REG_DSPI_PISR0_IPS2_POS                                        RBA_REG_DSPI_UL(8)
#define RBA_REG_DSPI_PISR0_IPS2_LEN                                        RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR0_IPS3 (RW) */
#define RBA_REG_DSPI_PISR0_IPS3_POS                                        RBA_REG_DSPI_UL(12)
#define RBA_REG_DSPI_PISR0_IPS3_LEN                                        RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR0_IPS4 (RW) */
#define RBA_REG_DSPI_PISR0_IPS4_POS                                        RBA_REG_DSPI_UL(16)
#define RBA_REG_DSPI_PISR0_IPS4_LEN                                        RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR0_IPS5 (RW) */
#define RBA_REG_DSPI_PISR0_IPS5_POS                                        RBA_REG_DSPI_UL(20)
#define RBA_REG_DSPI_PISR0_IPS5_LEN                                        RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR0_IPS6 (RW) */
#define RBA_REG_DSPI_PISR0_IPS6_POS                                        RBA_REG_DSPI_UL(24)
#define RBA_REG_DSPI_PISR0_IPS6_LEN                                        RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR0_IPS7 (RW) */
#define RBA_REG_DSPI_PISR0_IPS7_POS                                        RBA_REG_DSPI_UL(28)
#define RBA_REG_DSPI_PISR0_IPS7_LEN                                        RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR1_IPS8 (RW) */
#define RBA_REG_DSPI_PISR1_IPS8_POS                                        RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_PISR1_IPS8_LEN                                        RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR1_IPS9 (RW) */
#define RBA_REG_DSPI_PISR1_IPS9_POS                                        RBA_REG_DSPI_UL(4)
#define RBA_REG_DSPI_PISR1_IPS9_LEN                                        RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR1_IPS10 (RW) */
#define RBA_REG_DSPI_PISR1_IPS10_POS                                       RBA_REG_DSPI_UL(8)
#define RBA_REG_DSPI_PISR1_IPS10_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR1_IPS11 (RW) */
#define RBA_REG_DSPI_PISR1_IPS11_POS                                       RBA_REG_DSPI_UL(12)
#define RBA_REG_DSPI_PISR1_IPS11_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR1_IPS12 (RW) */
#define RBA_REG_DSPI_PISR1_IPS12_POS                                       RBA_REG_DSPI_UL(16)
#define RBA_REG_DSPI_PISR1_IPS12_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR1_IPS13 (RW) */
#define RBA_REG_DSPI_PISR1_IPS13_POS                                       RBA_REG_DSPI_UL(20)
#define RBA_REG_DSPI_PISR1_IPS13_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR1_IPS14 (RW) */
#define RBA_REG_DSPI_PISR1_IPS14_POS                                       RBA_REG_DSPI_UL(24)
#define RBA_REG_DSPI_PISR1_IPS14_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR1_IPS15 (RW) */
#define RBA_REG_DSPI_PISR1_IPS15_POS                                       RBA_REG_DSPI_UL(28)
#define RBA_REG_DSPI_PISR1_IPS15_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR2_IPS16 (RW) */
#define RBA_REG_DSPI_PISR2_IPS16_POS                                       RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_PISR2_IPS16_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR2_IPS17 (RW) */
#define RBA_REG_DSPI_PISR2_IPS17_POS                                       RBA_REG_DSPI_UL(4)
#define RBA_REG_DSPI_PISR2_IPS17_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR2_IPS18 (RW) */
#define RBA_REG_DSPI_PISR2_IPS18_POS                                       RBA_REG_DSPI_UL(8)
#define RBA_REG_DSPI_PISR2_IPS18_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR2_IPS19 (RW) */
#define RBA_REG_DSPI_PISR2_IPS19_POS                                       RBA_REG_DSPI_UL(12)
#define RBA_REG_DSPI_PISR2_IPS19_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR2_IPS20 (RW) */
#define RBA_REG_DSPI_PISR2_IPS20_POS                                       RBA_REG_DSPI_UL(16)
#define RBA_REG_DSPI_PISR2_IPS20_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR2_IPS21 (RW) */
#define RBA_REG_DSPI_PISR2_IPS21_POS                                       RBA_REG_DSPI_UL(20)
#define RBA_REG_DSPI_PISR2_IPS21_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR2_IPS22 (RW) */
#define RBA_REG_DSPI_PISR2_IPS22_POS                                       RBA_REG_DSPI_UL(24)
#define RBA_REG_DSPI_PISR2_IPS22_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR2_IPS23 (RW) */
#define RBA_REG_DSPI_PISR2_IPS23_POS                                       RBA_REG_DSPI_UL(28)
#define RBA_REG_DSPI_PISR2_IPS23_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR3_IPS24 (RW) */
#define RBA_REG_DSPI_PISR3_IPS24_POS                                       RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_PISR3_IPS24_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR3_IPS25 (RW) */
#define RBA_REG_DSPI_PISR3_IPS25_POS                                       RBA_REG_DSPI_UL(4)
#define RBA_REG_DSPI_PISR3_IPS25_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR3_IPS26 (RW) */
#define RBA_REG_DSPI_PISR3_IPS26_POS                                       RBA_REG_DSPI_UL(8)
#define RBA_REG_DSPI_PISR3_IPS26_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR3_IPS27 (RW) */
#define RBA_REG_DSPI_PISR3_IPS27_POS                                       RBA_REG_DSPI_UL(12)
#define RBA_REG_DSPI_PISR3_IPS27_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR3_IPS28 (RW) */
#define RBA_REG_DSPI_PISR3_IPS28_POS                                       RBA_REG_DSPI_UL(16)
#define RBA_REG_DSPI_PISR3_IPS28_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR3_IPS29 (RW) */
#define RBA_REG_DSPI_PISR3_IPS29_POS                                       RBA_REG_DSPI_UL(20)
#define RBA_REG_DSPI_PISR3_IPS29_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR3_IPS30 (RW) */
#define RBA_REG_DSPI_PISR3_IPS30_POS                                       RBA_REG_DSPI_UL(24)
#define RBA_REG_DSPI_PISR3_IPS30_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR3_IPS31 (RW) */
#define RBA_REG_DSPI_PISR3_IPS31_POS                                       RBA_REG_DSPI_UL(28)
#define RBA_REG_DSPI_PISR3_IPS31_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_DIMR0_MASK (RW) */
#define RBA_REG_DSPI_DIMR0_MASK_POS                                        RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_DIMR0_MASK_LEN                                        RBA_REG_DSPI_UL(32)

/* RBA_REG_DSPI_DPIR0_DP (RW) */
#define RBA_REG_DSPI_DPIR0_DP_POS                                          RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_DPIR0_DP_LEN                                          RBA_REG_DSPI_UL(32)

/* RBA_REG_DSPI_SDR1_SER_DATA (RO) */
#define RBA_REG_DSPI_SDR1_SER_DATA_POS                                     RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_SDR1_SER_DATA_LEN                                     RBA_REG_DSPI_UL(32)

/* RBA_REG_DSPI_ASDR1_ASER_DATA (RW) */
#define RBA_REG_DSPI_ASDR1_ASER_DATA_POS                                   RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_ASDR1_ASER_DATA_LEN                                   RBA_REG_DSPI_UL(32)

/* RBA_REG_DSPI_COMPR1_COMP_DATA (RO) */
#define RBA_REG_DSPI_COMPR1_COMP_DATA_POS                                  RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_COMPR1_COMP_DATA_LEN                                  RBA_REG_DSPI_UL(32)

/* RBA_REG_DSPI_DDR1_DESER_DATA (RO) */
#define RBA_REG_DSPI_DDR1_DESER_DATA_POS                                   RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_DDR1_DESER_DATA_LEN                                   RBA_REG_DSPI_UL(32)

/* RBA_REG_DSPI_SSR1_SS (RW) */
#define RBA_REG_DSPI_SSR1_SS_POS                                           RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_SSR1_SS_LEN                                           RBA_REG_DSPI_UL(32)

/* RBA_REG_DSPI_PISR4_IPS32 (RW) */
#define RBA_REG_DSPI_PISR4_IPS32_POS                                       RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_PISR4_IPS32_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR4_IPS33 (RW) */
#define RBA_REG_DSPI_PISR4_IPS33_POS                                       RBA_REG_DSPI_UL(4)
#define RBA_REG_DSPI_PISR4_IPS33_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR4_IPS34 (RW) */
#define RBA_REG_DSPI_PISR4_IPS34_POS                                       RBA_REG_DSPI_UL(8)
#define RBA_REG_DSPI_PISR4_IPS34_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR4_IPS35 (RW) */
#define RBA_REG_DSPI_PISR4_IPS35_POS                                       RBA_REG_DSPI_UL(12)
#define RBA_REG_DSPI_PISR4_IPS35_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR4_IPS36 (RW) */
#define RBA_REG_DSPI_PISR4_IPS36_POS                                       RBA_REG_DSPI_UL(16)
#define RBA_REG_DSPI_PISR4_IPS36_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR4_IPS37 (RW) */
#define RBA_REG_DSPI_PISR4_IPS37_POS                                       RBA_REG_DSPI_UL(20)
#define RBA_REG_DSPI_PISR4_IPS37_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR4_IPS38 (RW) */
#define RBA_REG_DSPI_PISR4_IPS38_POS                                       RBA_REG_DSPI_UL(24)
#define RBA_REG_DSPI_PISR4_IPS38_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR4_IPS39 (RW) */
#define RBA_REG_DSPI_PISR4_IPS39_POS                                       RBA_REG_DSPI_UL(28)
#define RBA_REG_DSPI_PISR4_IPS39_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR5_IPS40 (RW) */
#define RBA_REG_DSPI_PISR5_IPS40_POS                                       RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_PISR5_IPS40_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR5_IPS41 (RW) */
#define RBA_REG_DSPI_PISR5_IPS41_POS                                       RBA_REG_DSPI_UL(4)
#define RBA_REG_DSPI_PISR5_IPS41_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR5_IPS42 (RW) */
#define RBA_REG_DSPI_PISR5_IPS42_POS                                       RBA_REG_DSPI_UL(8)
#define RBA_REG_DSPI_PISR5_IPS42_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR5_IPS43 (RW) */
#define RBA_REG_DSPI_PISR5_IPS43_POS                                       RBA_REG_DSPI_UL(12)
#define RBA_REG_DSPI_PISR5_IPS43_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR5_IPS44 (RW) */
#define RBA_REG_DSPI_PISR5_IPS44_POS                                       RBA_REG_DSPI_UL(16)
#define RBA_REG_DSPI_PISR5_IPS44_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR5_IPS45 (RW) */
#define RBA_REG_DSPI_PISR5_IPS45_POS                                       RBA_REG_DSPI_UL(20)
#define RBA_REG_DSPI_PISR5_IPS45_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR5_IPS46 (RW) */
#define RBA_REG_DSPI_PISR5_IPS46_POS                                       RBA_REG_DSPI_UL(24)
#define RBA_REG_DSPI_PISR5_IPS46_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR5_IPS47 (RW) */
#define RBA_REG_DSPI_PISR5_IPS47_POS                                       RBA_REG_DSPI_UL(28)
#define RBA_REG_DSPI_PISR5_IPS47_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR6_IPS48 (RW) */
#define RBA_REG_DSPI_PISR6_IPS48_POS                                       RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_PISR6_IPS48_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR6_IPS49 (RW) */
#define RBA_REG_DSPI_PISR6_IPS49_POS                                       RBA_REG_DSPI_UL(4)
#define RBA_REG_DSPI_PISR6_IPS49_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR6_IPS50 (RW) */
#define RBA_REG_DSPI_PISR6_IPS50_POS                                       RBA_REG_DSPI_UL(8)
#define RBA_REG_DSPI_PISR6_IPS50_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR6_IPS51 (RW) */
#define RBA_REG_DSPI_PISR6_IPS51_POS                                       RBA_REG_DSPI_UL(12)
#define RBA_REG_DSPI_PISR6_IPS51_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR6_IPS52 (RW) */
#define RBA_REG_DSPI_PISR6_IPS52_POS                                       RBA_REG_DSPI_UL(16)
#define RBA_REG_DSPI_PISR6_IPS52_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR6_IPS53 (RW) */
#define RBA_REG_DSPI_PISR6_IPS53_POS                                       RBA_REG_DSPI_UL(20)
#define RBA_REG_DSPI_PISR6_IPS53_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR6_IPS54 (RW) */
#define RBA_REG_DSPI_PISR6_IPS54_POS                                       RBA_REG_DSPI_UL(24)
#define RBA_REG_DSPI_PISR6_IPS54_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR6_IPS55 (RW) */
#define RBA_REG_DSPI_PISR6_IPS55_POS                                       RBA_REG_DSPI_UL(28)
#define RBA_REG_DSPI_PISR6_IPS55_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR7_IPS56 (RW) */
#define RBA_REG_DSPI_PISR7_IPS56_POS                                       RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_PISR7_IPS56_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR7_IPS57 (RW) */
#define RBA_REG_DSPI_PISR7_IPS57_POS                                       RBA_REG_DSPI_UL(4)
#define RBA_REG_DSPI_PISR7_IPS57_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR7_IPS58 (RW) */
#define RBA_REG_DSPI_PISR7_IPS58_POS                                       RBA_REG_DSPI_UL(8)
#define RBA_REG_DSPI_PISR7_IPS58_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR7_IPS59 (RW) */
#define RBA_REG_DSPI_PISR7_IPS59_POS                                       RBA_REG_DSPI_UL(12)
#define RBA_REG_DSPI_PISR7_IPS59_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR7_IPS60 (RW) */
#define RBA_REG_DSPI_PISR7_IPS60_POS                                       RBA_REG_DSPI_UL(16)
#define RBA_REG_DSPI_PISR7_IPS60_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR7_IPS61 (RW) */
#define RBA_REG_DSPI_PISR7_IPS61_POS                                       RBA_REG_DSPI_UL(20)
#define RBA_REG_DSPI_PISR7_IPS61_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR7_IPS62 (RW) */
#define RBA_REG_DSPI_PISR7_IPS62_POS                                       RBA_REG_DSPI_UL(24)
#define RBA_REG_DSPI_PISR7_IPS62_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_PISR7_IPS63 (RW) */
#define RBA_REG_DSPI_PISR7_IPS63_POS                                       RBA_REG_DSPI_UL(28)
#define RBA_REG_DSPI_PISR7_IPS63_LEN                                       RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_DIMR1_MASK (RW) */
#define RBA_REG_DSPI_DIMR1_MASK_POS                                        RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_DIMR1_MASK_LEN                                        RBA_REG_DSPI_UL(32)

/* RBA_REG_DSPI_DPIR1_DP (RW) */
#define RBA_REG_DSPI_DPIR1_DP_POS                                          RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_DPIR1_DP_LEN                                          RBA_REG_DSPI_UL(32)

/* RBA_REG_DSPI_CTAREx_DTCP (RW) */
#define RBA_REG_DSPI_CTAREx_DTCP_POS                                       RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_CTAREx_DTCP_LEN                                       RBA_REG_DSPI_UL(11)

/* RBA_REG_DSPI_CTAREx_FMSZE (RW) */
#define RBA_REG_DSPI_CTAREx_FMSZE_POS                                      RBA_REG_DSPI_UL(16)
#define RBA_REG_DSPI_CTAREx_FMSZE_LEN                                      RBA_REG_DSPI_UL(1)

/* RBA_REG_DSPI_SREX_CMDNXTPTR (RO) */
#define RBA_REG_DSPI_SREX_CMDNXTPTR_POS                                    RBA_REG_DSPI_UL(0)
#define RBA_REG_DSPI_SREX_CMDNXTPTR_LEN                                    RBA_REG_DSPI_UL(4)

/* RBA_REG_DSPI_SREX_CMDCTR (RW) */
#define RBA_REG_DSPI_SREX_CMDCTR_POS                                       RBA_REG_DSPI_UL(4)
#define RBA_REG_DSPI_SREX_CMDCTR_LEN                                       RBA_REG_DSPI_UL(4)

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
