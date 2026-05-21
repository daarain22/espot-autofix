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

#ifndef RBA_I2C_JDP_DEV4_H
#define RBA_I2C_JDP_DEV4_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_I2C_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module I2C on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint8 IBAD;                                             //[0xFBE68000] : I2C Bus Address Register
    volatile uint8 IBFD;                                             //[0xFBE68001] : I2C Bus Frequency Divider Register
    volatile uint8 IBCR;                                             //[0xFBE68002] : I2C Bus Control Register
    volatile uint8 IBSR;                                             //[0xFBE68003] : I2C Bus Status Register
    volatile uint8 IBDR;                                             //[0xFBE68004] : I2C Bus Data I/O Register
    volatile uint8 IBIC;                                             //[0xFBE68005] : I2C Bus Interrupt Config Register
    volatile uint8 IBDBG;                                            //[0xFBE68006] : I2C Bus Debug Register
} rba_Reg_I2C_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_I2C_tst I2C0             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_I2C_tst I2C1             RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_I2C_IBAD_ADR (RW) */
#define RBA_REG_I2C_IBAD_ADR_POS                                           RBA_REG_I2C_UL(1)
#define RBA_REG_I2C_IBAD_ADR_LEN                                           RBA_REG_I2C_UL(7)

/* RBA_REG_I2C_IBFD_IBC (RW) */
#define RBA_REG_I2C_IBFD_IBC_POS                                           RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_IBFD_IBC_LEN                                           RBA_REG_I2C_UL(8)

/* RBA_REG_I2C_IBCR_DMAEN (RW) */
#define RBA_REG_I2C_IBCR_DMAEN_POS                                         RBA_REG_I2C_UL(1)
#define RBA_REG_I2C_IBCR_DMAEN_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_IBCR_RSTA (WORZ) */
#define RBA_REG_I2C_IBCR_RSTA_POS                                          RBA_REG_I2C_UL(2)
#define RBA_REG_I2C_IBCR_RSTA_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_IBCR_NOACK (RW) */
#define RBA_REG_I2C_IBCR_NOACK_POS                                         RBA_REG_I2C_UL(3)
#define RBA_REG_I2C_IBCR_NOACK_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_IBCR_TXRX (RW) */
#define RBA_REG_I2C_IBCR_TXRX_POS                                          RBA_REG_I2C_UL(4)
#define RBA_REG_I2C_IBCR_TXRX_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_IBCR_MSSL (RW) */
#define RBA_REG_I2C_IBCR_MSSL_POS                                          RBA_REG_I2C_UL(5)
#define RBA_REG_I2C_IBCR_MSSL_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_IBCR_IBIE (RW) */
#define RBA_REG_I2C_IBCR_IBIE_POS                                          RBA_REG_I2C_UL(6)
#define RBA_REG_I2C_IBCR_IBIE_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_IBCR_MDIS (RW) */
#define RBA_REG_I2C_IBCR_MDIS_POS                                          RBA_REG_I2C_UL(7)
#define RBA_REG_I2C_IBCR_MDIS_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_IBSR_RXAK (RO) */
#define RBA_REG_I2C_IBSR_RXAK_POS                                          RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_IBSR_RXAK_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_IBSR_IBIF (W1C) */
#define RBA_REG_I2C_IBSR_IBIF_POS                                          RBA_REG_I2C_UL(1)
#define RBA_REG_I2C_IBSR_IBIF_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_IBSR_SRW (RO) */
#define RBA_REG_I2C_IBSR_SRW_POS                                           RBA_REG_I2C_UL(2)
#define RBA_REG_I2C_IBSR_SRW_LEN                                           RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_IBSR_IBAL (W1C) */
#define RBA_REG_I2C_IBSR_IBAL_POS                                          RBA_REG_I2C_UL(4)
#define RBA_REG_I2C_IBSR_IBAL_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_IBSR_IBB (RO) */
#define RBA_REG_I2C_IBSR_IBB_POS                                           RBA_REG_I2C_UL(5)
#define RBA_REG_I2C_IBSR_IBB_LEN                                           RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_IBSR_IAAS (RO) */
#define RBA_REG_I2C_IBSR_IAAS_POS                                          RBA_REG_I2C_UL(6)
#define RBA_REG_I2C_IBSR_IAAS_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_IBSR_TCF (RO) */
#define RBA_REG_I2C_IBSR_TCF_POS                                           RBA_REG_I2C_UL(7)
#define RBA_REG_I2C_IBSR_TCF_LEN                                           RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_IBDR_DATA (RW) */
#define RBA_REG_I2C_IBDR_DATA_POS                                          RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_IBDR_DATA_LEN                                          RBA_REG_I2C_UL(8)

/* RBA_REG_I2C_IBIC_BIIE (RW) */
#define RBA_REG_I2C_IBIC_BIIE_POS                                          RBA_REG_I2C_UL(7)
#define RBA_REG_I2C_IBIC_BIIE_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_IBDBG_IPG_DEBUG_EN (RW) */
#define RBA_REG_I2C_IBDBG_IPG_DEBUG_EN_POS                                 RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_IBDBG_IPG_DEBUG_EN_LEN                                 RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_IBDBG_IPG_DEBUG_HALTED (RO) */
#define RBA_REG_I2C_IBDBG_IPG_DEBUG_HALTED_POS                             RBA_REG_I2C_UL(1)
#define RBA_REG_I2C_IBDBG_IPG_DEBUG_HALTED_LEN                             RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_IBAD_ADR (RW) */
#define RBA_REG_I2C1_IBAD_ADR_POS                                          RBA_REG_I2C_UL(1)
#define RBA_REG_I2C1_IBAD_ADR_LEN                                          RBA_REG_I2C_UL(7)

/* RBA_REG_I2C1_IBFD_IBC (RW) */
#define RBA_REG_I2C1_IBFD_IBC_POS                                          RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_IBFD_IBC_LEN                                          RBA_REG_I2C_UL(8)

/* RBA_REG_I2C1_IBCR_IBSDOZE (RW) */
#define RBA_REG_I2C1_IBCR_IBSDOZE_POS                                      RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_IBCR_IBSDOZE_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_IBCR_DMAEN (RW) */
#define RBA_REG_I2C1_IBCR_DMAEN_POS                                        RBA_REG_I2C_UL(1)
#define RBA_REG_I2C1_IBCR_DMAEN_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_IBCR_RSTA (WORZ) */
#define RBA_REG_I2C1_IBCR_RSTA_POS                                         RBA_REG_I2C_UL(2)
#define RBA_REG_I2C1_IBCR_RSTA_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_IBCR_NOACK (RW) */
#define RBA_REG_I2C1_IBCR_NOACK_POS                                        RBA_REG_I2C_UL(3)
#define RBA_REG_I2C1_IBCR_NOACK_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_IBCR_TXRX (RW) */
#define RBA_REG_I2C1_IBCR_TXRX_POS                                         RBA_REG_I2C_UL(4)
#define RBA_REG_I2C1_IBCR_TXRX_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_IBCR_MSSL (RW) */
#define RBA_REG_I2C1_IBCR_MSSL_POS                                         RBA_REG_I2C_UL(5)
#define RBA_REG_I2C1_IBCR_MSSL_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_IBCR_IBIE (RW) */
#define RBA_REG_I2C1_IBCR_IBIE_POS                                         RBA_REG_I2C_UL(6)
#define RBA_REG_I2C1_IBCR_IBIE_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_IBCR_MDIS (RW) */
#define RBA_REG_I2C1_IBCR_MDIS_POS                                         RBA_REG_I2C_UL(7)
#define RBA_REG_I2C1_IBCR_MDIS_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_IBSR_RXAK (RO) */
#define RBA_REG_I2C1_IBSR_RXAK_POS                                         RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_IBSR_RXAK_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_IBSR_IBIF (W1C) */
#define RBA_REG_I2C1_IBSR_IBIF_POS                                         RBA_REG_I2C_UL(1)
#define RBA_REG_I2C1_IBSR_IBIF_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_IBSR_SRW (RO) */
#define RBA_REG_I2C1_IBSR_SRW_POS                                          RBA_REG_I2C_UL(2)
#define RBA_REG_I2C1_IBSR_SRW_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_IBSR_IBAL (W1C) */
#define RBA_REG_I2C1_IBSR_IBAL_POS                                         RBA_REG_I2C_UL(4)
#define RBA_REG_I2C1_IBSR_IBAL_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_IBSR_IBB (RO) */
#define RBA_REG_I2C1_IBSR_IBB_POS                                          RBA_REG_I2C_UL(5)
#define RBA_REG_I2C1_IBSR_IBB_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_IBSR_IAAS (RO) */
#define RBA_REG_I2C1_IBSR_IAAS_POS                                         RBA_REG_I2C_UL(6)
#define RBA_REG_I2C1_IBSR_IAAS_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_IBSR_TCF (RO) */
#define RBA_REG_I2C1_IBSR_TCF_POS                                          RBA_REG_I2C_UL(7)
#define RBA_REG_I2C1_IBSR_TCF_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_IBDR_DATA (RW) */
#define RBA_REG_I2C1_IBDR_DATA_POS                                         RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_IBDR_DATA_LEN                                         RBA_REG_I2C_UL(8)

/* RBA_REG_I2C1_IBIC_BIIE (RW) */
#define RBA_REG_I2C1_IBIC_BIIE_POS                                         RBA_REG_I2C_UL(7)
#define RBA_REG_I2C1_IBIC_BIIE_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_IBDBG_IPG_DEBUG_EN (RW) */
#define RBA_REG_I2C1_IBDBG_IPG_DEBUG_EN_POS                                RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_IBDBG_IPG_DEBUG_EN_LEN                                RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_IBDBG_IPG_DEBUG_HALTED (RO) */
#define RBA_REG_I2C1_IBDBG_IPG_DEBUG_HALTED_POS                            RBA_REG_I2C_UL(1)
#define RBA_REG_I2C1_IBDBG_IPG_DEBUG_HALTED_LEN                            RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_IBAD_ADR (RW) */
#define RBA_REG_I2C0_IBAD_ADR_POS                                          RBA_REG_I2C_UL(1)
#define RBA_REG_I2C0_IBAD_ADR_LEN                                          RBA_REG_I2C_UL(7)

/* RBA_REG_I2C0_IBFD_IBC (RW) */
#define RBA_REG_I2C0_IBFD_IBC_POS                                          RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_IBFD_IBC_LEN                                          RBA_REG_I2C_UL(8)

/* RBA_REG_I2C0_IBCR_IBSDOZE (RW) */
#define RBA_REG_I2C0_IBCR_IBSDOZE_POS                                      RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_IBCR_IBSDOZE_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_IBCR_DMAEN (RW) */
#define RBA_REG_I2C0_IBCR_DMAEN_POS                                        RBA_REG_I2C_UL(1)
#define RBA_REG_I2C0_IBCR_DMAEN_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_IBCR_RSTA (WORZ) */
#define RBA_REG_I2C0_IBCR_RSTA_POS                                         RBA_REG_I2C_UL(2)
#define RBA_REG_I2C0_IBCR_RSTA_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_IBCR_NOACK (RW) */
#define RBA_REG_I2C0_IBCR_NOACK_POS                                        RBA_REG_I2C_UL(3)
#define RBA_REG_I2C0_IBCR_NOACK_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_IBCR_TXRX (RW) */
#define RBA_REG_I2C0_IBCR_TXRX_POS                                         RBA_REG_I2C_UL(4)
#define RBA_REG_I2C0_IBCR_TXRX_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_IBCR_MSSL (RW) */
#define RBA_REG_I2C0_IBCR_MSSL_POS                                         RBA_REG_I2C_UL(5)
#define RBA_REG_I2C0_IBCR_MSSL_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_IBCR_IBIE (RW) */
#define RBA_REG_I2C0_IBCR_IBIE_POS                                         RBA_REG_I2C_UL(6)
#define RBA_REG_I2C0_IBCR_IBIE_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_IBCR_MDIS (RW) */
#define RBA_REG_I2C0_IBCR_MDIS_POS                                         RBA_REG_I2C_UL(7)
#define RBA_REG_I2C0_IBCR_MDIS_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_IBSR_RXAK (RO) */
#define RBA_REG_I2C0_IBSR_RXAK_POS                                         RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_IBSR_RXAK_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_IBSR_IBIF (W1C) */
#define RBA_REG_I2C0_IBSR_IBIF_POS                                         RBA_REG_I2C_UL(1)
#define RBA_REG_I2C0_IBSR_IBIF_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_IBSR_SRW (RO) */
#define RBA_REG_I2C0_IBSR_SRW_POS                                          RBA_REG_I2C_UL(2)
#define RBA_REG_I2C0_IBSR_SRW_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_IBSR_IBAL (W1C) */
#define RBA_REG_I2C0_IBSR_IBAL_POS                                         RBA_REG_I2C_UL(4)
#define RBA_REG_I2C0_IBSR_IBAL_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_IBSR_IBB (RO) */
#define RBA_REG_I2C0_IBSR_IBB_POS                                          RBA_REG_I2C_UL(5)
#define RBA_REG_I2C0_IBSR_IBB_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_IBSR_IAAS (RO) */
#define RBA_REG_I2C0_IBSR_IAAS_POS                                         RBA_REG_I2C_UL(6)
#define RBA_REG_I2C0_IBSR_IAAS_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_IBSR_TCF (RO) */
#define RBA_REG_I2C0_IBSR_TCF_POS                                          RBA_REG_I2C_UL(7)
#define RBA_REG_I2C0_IBSR_TCF_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_IBDR_DATA (RW) */
#define RBA_REG_I2C0_IBDR_DATA_POS                                         RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_IBDR_DATA_LEN                                         RBA_REG_I2C_UL(8)

/* RBA_REG_I2C0_IBIC_BIIE (RW) */
#define RBA_REG_I2C0_IBIC_BIIE_POS                                         RBA_REG_I2C_UL(7)
#define RBA_REG_I2C0_IBIC_BIIE_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_IBDBG_IPG_DEBUG_EN (RW) */
#define RBA_REG_I2C0_IBDBG_IPG_DEBUG_EN_POS                                RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_IBDBG_IPG_DEBUG_EN_LEN                                RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_IBDBG_IPG_DEBUG_HALTED (RO) */
#define RBA_REG_I2C0_IBDBG_IPG_DEBUG_HALTED_POS                            RBA_REG_I2C_UL(1)
#define RBA_REG_I2C0_IBDBG_IPG_DEBUG_HALTED_LEN                            RBA_REG_I2C_UL(1)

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
