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

#ifndef RBA_JTAGM_JDP_DEV2_C2_H
#define RBA_JTAGM_JDP_DEV2_C2_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_JTAGM_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module JTAGM on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 MCR;                                             //[0xFFF48000] : Module Configuration Register
    volatile uint32 SR;                                              //[0xFFF48004] : Status Register in DIGRF mode
    volatile uint32 DOR[4];                                          //[0xFFF48008...0xFFF48014] : Data Out Register 0
    volatile uint32 RXCRC;                                           //[0xFFF48018] : Receive CRC Register
    volatile uint32 DIR[2];                                          //[0xFFF4801C...0xFFF48020] : Data Input Register 0
} rba_Reg_JTAGM_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */

extern rba_Reg_JTAGM_tst JTAGM          RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_JTAGM_MCR_SWRESET (RW) */
#define RBA_REG_JTAGM_MCR_SWRESET_POS                                      RBA_REG_JTAGM_UL(31)
#define RBA_REG_JTAGM_MCR_SWRESET_LEN                                      RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_MCR_EVTO0_SENSE (WO) */
#define RBA_REG_JTAGM_MCR_EVTO0_SENSE_POS                                  RBA_REG_JTAGM_UL(29)
#define RBA_REG_JTAGM_MCR_EVTO0_SENSE_LEN                                  RBA_REG_JTAGM_UL(2)

/* RBA_REG_JTAGM_MCR_EVTO1_SENSE (WO) */
#define RBA_REG_JTAGM_MCR_EVTO1_SENSE_POS                                  RBA_REG_JTAGM_UL(27)
#define RBA_REG_JTAGM_MCR_EVTO1_SENSE_LEN                                  RBA_REG_JTAGM_UL(2)

/* RBA_REG_JTAGM_MCR_EVTO_IE (WO) */
#define RBA_REG_JTAGM_MCR_EVTO_IE_POS                                      RBA_REG_JTAGM_UL(26)
#define RBA_REG_JTAGM_MCR_EVTO_IE_LEN                                      RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_MCR_EVTI0_ASSERT (WO) */
#define RBA_REG_JTAGM_MCR_EVTI0_ASSERT_POS                                 RBA_REG_JTAGM_UL(25)
#define RBA_REG_JTAGM_MCR_EVTI0_ASSERT_LEN                                 RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_MCR_EVTI1_ASSERT (WO) */
#define RBA_REG_JTAGM_MCR_EVTI1_ASSERT_POS                                 RBA_REG_JTAGM_UL(24)
#define RBA_REG_JTAGM_MCR_EVTI1_ASSERT_LEN                                 RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_MCR_INTER_JTAG_FRAME_TIMER (RW) */
#define RBA_REG_JTAGM_MCR_INTER_JTAG_FRAME_TIMER_POS                       RBA_REG_JTAGM_UL(8)
#define RBA_REG_JTAGM_MCR_INTER_JTAG_FRAME_TIMER_LEN                       RBA_REG_JTAGM_UL(6)

/* RBA_REG_JTAGM_MCR_SIE (RW) */
#define RBA_REG_JTAGM_MCR_SIE_POS                                          RBA_REG_JTAGM_UL(6)
#define RBA_REG_JTAGM_MCR_SIE_LEN                                          RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_MCR_IIE (RW) */
#define RBA_REG_JTAGM_MCR_IIE_POS                                          RBA_REG_JTAGM_UL(5)
#define RBA_REG_JTAGM_MCR_IIE_LEN                                          RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_MCR_TCKSEL (RW) */
#define RBA_REG_JTAGM_MCR_TCKSEL_POS                                       RBA_REG_JTAGM_UL(2)
#define RBA_REG_JTAGM_MCR_TCKSEL_LEN                                       RBA_REG_JTAGM_UL(3)

/* RBA_REG_JTAGM_MCR_JTAGM_JCOMP (RW) */
#define RBA_REG_JTAGM_MCR_JTAGM_JCOMP_POS                                  RBA_REG_JTAGM_UL(1)
#define RBA_REG_JTAGM_MCR_JTAGM_JCOMP_LEN                                  RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_MCR_DTM (RW) */
#define RBA_REG_JTAGM_MCR_DTM_POS                                          RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_MCR_DTM_LEN                                          RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_OVERRUN (RW) */
#define RBA_REG_JTAGM_SR_OVERRUN_POS                                       RBA_REG_JTAGM_UL(31)
#define RBA_REG_JTAGM_SR_OVERRUN_LEN                                       RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_TXGOOD (RO) */
#define RBA_REG_JTAGM_SR_TXGOOD_POS                                        RBA_REG_JTAGM_UL(29)
#define RBA_REG_JTAGM_SR_TXGOOD_LEN                                        RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_TXERROR (RO) */
#define RBA_REG_JTAGM_SR_TXERROR_POS                                       RBA_REG_JTAGM_UL(28)
#define RBA_REG_JTAGM_SR_TXERROR_LEN                                       RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_RXOVFL (RO) */
#define RBA_REG_JTAGM_SR_RXOVFL_POS                                        RBA_REG_JTAGM_UL(27)
#define RBA_REG_JTAGM_SR_RXOVFL_LEN                                        RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_INVFPS (RO) */
#define RBA_REG_JTAGM_SR_INVFPS_POS                                        RBA_REG_JTAGM_UL(26)
#define RBA_REG_JTAGM_SR_INVFPS_LEN                                        RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_INVICLC (RO) */
#define RBA_REG_JTAGM_SR_INVICLC_POS                                       RBA_REG_JTAGM_UL(25)
#define RBA_REG_JTAGM_SR_INVICLC_LEN                                       RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_ILLLCT (RO) */
#define RBA_REG_JTAGM_SR_ILLLCT_POS                                        RBA_REG_JTAGM_UL(24)
#define RBA_REG_JTAGM_SR_ILLLCT_LEN                                        RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_LVDSEN (RO) */
#define RBA_REG_JTAGM_SR_LVDSEN_POS                                        RBA_REG_JTAGM_UL(22)
#define RBA_REG_JTAGM_SR_LVDSEN_LEN                                        RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_JTAGEN (RO) */
#define RBA_REG_JTAGM_SR_JTAGEN_POS                                        RBA_REG_JTAGM_UL(21)
#define RBA_REG_JTAGM_SR_JTAGEN_LEN                                        RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_LVDSSAFE (RO) */
#define RBA_REG_JTAGM_SR_LVDSSAFE_POS                                      RBA_REG_JTAGM_UL(20)
#define RBA_REG_JTAGM_SR_LVDSSAFE_LEN                                      RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_JTAGSAFE (RO) */
#define RBA_REG_JTAGM_SR_JTAGSAFE_POS                                      RBA_REG_JTAGM_UL(19)
#define RBA_REG_JTAGM_SR_JTAGSAFE_LEN                                      RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_LVDSESC (RO) */
#define RBA_REG_JTAGM_SR_LVDSESC_POS                                       RBA_REG_JTAGM_UL(18)
#define RBA_REG_JTAGM_SR_LVDSESC_LEN                                       RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_LFASTEN (RO) */
#define RBA_REG_JTAGM_SR_LFASTEN_POS                                       RBA_REG_JTAGM_UL(17)
#define RBA_REG_JTAGM_SR_LFASTEN_LEN                                       RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_TOOL (RO) */
#define RBA_REG_JTAGM_SR_TOOL_POS                                          RBA_REG_JTAGM_UL(16)
#define RBA_REG_JTAGM_SR_TOOL_LEN                                          RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_EVTO0_EDGE (RO) */
#define RBA_REG_JTAGM_SR_EVTO0_EDGE_POS                                    RBA_REG_JTAGM_UL(15)
#define RBA_REG_JTAGM_SR_EVTO0_EDGE_LEN                                    RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_EVTO1_EDGE (RO) */
#define RBA_REG_JTAGM_SR_EVTO1_EDGE_POS                                    RBA_REG_JTAGM_UL(14)
#define RBA_REG_JTAGM_SR_EVTO1_EDGE_LEN                                    RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_SPU_INT_CLR (RW) */
#define RBA_REG_JTAGM_SR_SPU_INT_CLR_POS                                   RBA_REG_JTAGM_UL(13)
#define RBA_REG_JTAGM_SR_SPU_INT_CLR_LEN                                   RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_SPU_INT (RO) */
#define RBA_REG_JTAGM_SR_SPU_INT_POS                                       RBA_REG_JTAGM_UL(12)
#define RBA_REG_JTAGM_SR_SPU_INT_LEN                                       RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_CRC_ERR (RO) */
#define RBA_REG_JTAGM_SR_CRC_ERR_POS                                       RBA_REG_JTAGM_UL(11)
#define RBA_REG_JTAGM_SR_CRC_ERR_LEN                                       RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_NEXUS_ERR (RO) */
#define RBA_REG_JTAGM_SR_NEXUS_ERR_POS                                     RBA_REG_JTAGM_UL(10)
#define RBA_REG_JTAGM_SR_NEXUS_ERR_LEN                                     RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_IDLE (RO) */
#define RBA_REG_JTAGM_SR_IDLE_POS                                          RBA_REG_JTAGM_UL(9)
#define RBA_REG_JTAGM_SR_IDLE_LEN                                          RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_NR (RO) */
#define RBA_REG_JTAGM_SR_NR_POS                                            RBA_REG_JTAGM_UL(8)
#define RBA_REG_JTAGM_SR_NR_LEN                                            RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_CRC (RO) */
#define RBA_REG_JTAGM_SR_CRC_POS                                           RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_SR_CRC_LEN                                           RBA_REG_JTAGM_UL(8)

/* RBA_REG_JTAGM_DOR0_TMS_HIGH (RW) */
#define RBA_REG_JTAGM_DOR0_TMS_HIGH_POS                                    RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_DOR0_TMS_HIGH_LEN                                    RBA_REG_JTAGM_UL(32)

/* RBA_REG_JTAGM_DOR1_TMS_LOW (RW) */
#define RBA_REG_JTAGM_DOR1_TMS_LOW_POS                                     RBA_REG_JTAGM_UL(4)
#define RBA_REG_JTAGM_DOR1_TMS_LOW_LEN                                     RBA_REG_JTAGM_UL(28)

/* RBA_REG_JTAGM_DOR2_TDI_HIGH (RW) */
#define RBA_REG_JTAGM_DOR2_TDI_HIGH_POS                                    RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_DOR2_TDI_HIGH_LEN                                    RBA_REG_JTAGM_UL(32)

/* RBA_REG_JTAGM_DOR3_TDI_LOW (RW) */
#define RBA_REG_JTAGM_DOR3_TDI_LOW_POS                                     RBA_REG_JTAGM_UL(4)
#define RBA_REG_JTAGM_DOR3_TDI_LOW_LEN                                     RBA_REG_JTAGM_UL(28)

/* RBA_REG_JTAGM_DOR3_SEND (WO) */
#define RBA_REG_JTAGM_DOR3_SEND_POS                                        RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_DOR3_SEND_LEN                                        RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_RXCRC_CRC (RO) */
#define RBA_REG_JTAGM_RXCRC_CRC_POS                                        RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_RXCRC_CRC_LEN                                        RBA_REG_JTAGM_UL(8)

/* RBA_REG_JTAGM_DIR0_TDO_LOW (RO) */
#define RBA_REG_JTAGM_DIR0_TDO_LOW_POS                                     RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_DIR0_TDO_LOW_LEN                                     RBA_REG_JTAGM_UL(32)

/* RBA_REG_JTAGM_DIR1_TDO_HIGH (RO) */
#define RBA_REG_JTAGM_DIR1_TDO_HIGH_POS                                    RBA_REG_JTAGM_UL(4)
#define RBA_REG_JTAGM_DIR1_TDO_HIGH_LEN                                    RBA_REG_JTAGM_UL(28)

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
