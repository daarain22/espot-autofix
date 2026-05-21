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

#ifndef RBA_JTAGM_JDP_DEV2_H
#define RBA_JTAGM_JDP_DEV2_H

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
    volatile uint32 SR_DIGRF;                                        //[0xFFF48004] : Status Register in DIGRF mode
    volatile uint32 DOR[4];                                          //[0xFFF48008...0xFFF48014] : Data Out Register 0
    volatile uint32 RXCRC;                                           //[0xFFF48018] : Receive CRC Register
    volatile uint32 DIR[2];                                          //[0xFFF4801C] : Data Input Register 0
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
#define RBA_REG_JTAGM_MCR_SWRESET_POS                                      RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_MCR_SWRESET_LEN                                      RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_MCR_EVTO0_SENSE (WO) */
#define RBA_REG_JTAGM_MCR_EVTO0_SENSE_POS                                  RBA_REG_JTAGM_UL(1)
#define RBA_REG_JTAGM_MCR_EVTO0_SENSE_LEN                                  RBA_REG_JTAGM_UL(2)

/* RBA_REG_JTAGM_MCR_EVTO1_SENSE (WO) */
#define RBA_REG_JTAGM_MCR_EVTO1_SENSE_POS                                  RBA_REG_JTAGM_UL(3)
#define RBA_REG_JTAGM_MCR_EVTO1_SENSE_LEN                                  RBA_REG_JTAGM_UL(2)

/* RBA_REG_JTAGM_MCR_EVTO_IE (WO) */
#define RBA_REG_JTAGM_MCR_EVTO_IE_POS                                      RBA_REG_JTAGM_UL(5)
#define RBA_REG_JTAGM_MCR_EVTO_IE_LEN                                      RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_MCR_EVTI0_ASSERT (WO) */
#define RBA_REG_JTAGM_MCR_EVTI0_ASSERT_POS                                 RBA_REG_JTAGM_UL(6)
#define RBA_REG_JTAGM_MCR_EVTI0_ASSERT_LEN                                 RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_MCR_EVTI1_ASSERT (WO) */
#define RBA_REG_JTAGM_MCR_EVTI1_ASSERT_POS                                 RBA_REG_JTAGM_UL(7)
#define RBA_REG_JTAGM_MCR_EVTI1_ASSERT_LEN                                 RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_MCR_INTER_JTAG_FRAME_TIMER (RW) */
#define RBA_REG_JTAGM_MCR_INTER_JTAG_FRAME_TIMER_POS                       RBA_REG_JTAGM_UL(18)
#define RBA_REG_JTAGM_MCR_INTER_JTAG_FRAME_TIMER_LEN                       RBA_REG_JTAGM_UL(6)

/* RBA_REG_JTAGM_MCR_SIE (RW) */
#define RBA_REG_JTAGM_MCR_SIE_POS                                          RBA_REG_JTAGM_UL(25)
#define RBA_REG_JTAGM_MCR_SIE_LEN                                          RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_MCR_IIE (RW) */
#define RBA_REG_JTAGM_MCR_IIE_POS                                          RBA_REG_JTAGM_UL(26)
#define RBA_REG_JTAGM_MCR_IIE_LEN                                          RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_MCR_TCKSEL (RW) */
#define RBA_REG_JTAGM_MCR_TCKSEL_POS                                       RBA_REG_JTAGM_UL(27)
#define RBA_REG_JTAGM_MCR_TCKSEL_LEN                                       RBA_REG_JTAGM_UL(3)

/* RBA_REG_JTAGM_MCR_JTAGM_JCOMP (RW) */
#define RBA_REG_JTAGM_MCR_JTAGM_JCOMP_POS                                  RBA_REG_JTAGM_UL(30)
#define RBA_REG_JTAGM_MCR_JTAGM_JCOMP_LEN                                  RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_MCR_DTM (RW) */
#define RBA_REG_JTAGM_MCR_DTM_POS                                          RBA_REG_JTAGM_UL(31)
#define RBA_REG_JTAGM_MCR_DTM_LEN                                          RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_DIGRF_OVERRUN (RW) */
#define RBA_REG_JTAGM_SR_DIGRF_OVERRUN_POS                                 RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_SR_DIGRF_OVERRUN_LEN                                 RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_DIGRF_DIGRF_STATUS (RO) */
#define RBA_REG_JTAGM_SR_DIGRF_DIGRF_STATUS_POS                            RBA_REG_JTAGM_UL(2)
#define RBA_REG_JTAGM_SR_DIGRF_DIGRF_STATUS_LEN                            RBA_REG_JTAGM_UL(6)

/* RBA_REG_JTAGM_SR_DIGRF_DCI_STATUS (RO) */
#define RBA_REG_JTAGM_SR_DIGRF_DCI_STATUS_POS                              RBA_REG_JTAGM_UL(8)
#define RBA_REG_JTAGM_SR_DIGRF_DCI_STATUS_LEN                              RBA_REG_JTAGM_UL(8)

/* RBA_REG_JTAGM_SR_DIGRF_EVTO0_EDGE (RO) */
#define RBA_REG_JTAGM_SR_DIGRF_EVTO0_EDGE_POS                              RBA_REG_JTAGM_UL(16)
#define RBA_REG_JTAGM_SR_DIGRF_EVTO0_EDGE_LEN                              RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_DIGRF_EVTO1_EDGE (RO) */
#define RBA_REG_JTAGM_SR_DIGRF_EVTO1_EDGE_POS                              RBA_REG_JTAGM_UL(17)
#define RBA_REG_JTAGM_SR_DIGRF_EVTO1_EDGE_LEN                              RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_DIGRF_SPU_INT_CLR (RW) */
#define RBA_REG_JTAGM_SR_DIGRF_SPU_INT_CLR_POS                             RBA_REG_JTAGM_UL(18)
#define RBA_REG_JTAGM_SR_DIGRF_SPU_INT_CLR_LEN                             RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_DIGRF_SPU_INT (RO) */
#define RBA_REG_JTAGM_SR_DIGRF_SPU_INT_POS                                 RBA_REG_JTAGM_UL(19)
#define RBA_REG_JTAGM_SR_DIGRF_SPU_INT_LEN                                 RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_DIGRF_CRC_ERR (RO) */
#define RBA_REG_JTAGM_SR_DIGRF_CRC_ERR_POS                                 RBA_REG_JTAGM_UL(20)
#define RBA_REG_JTAGM_SR_DIGRF_CRC_ERR_LEN                                 RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_DIGRF_NEXUS_ERR (RO) */
#define RBA_REG_JTAGM_SR_DIGRF_NEXUS_ERR_POS                               RBA_REG_JTAGM_UL(21)
#define RBA_REG_JTAGM_SR_DIGRF_NEXUS_ERR_LEN                               RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_DIGRF_IDLE (RO) */
#define RBA_REG_JTAGM_SR_DIGRF_IDLE_POS                                    RBA_REG_JTAGM_UL(22)
#define RBA_REG_JTAGM_SR_DIGRF_IDLE_LEN                                    RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_DIGRF_NR (RO) */
#define RBA_REG_JTAGM_SR_DIGRF_NR_POS                                      RBA_REG_JTAGM_UL(23)
#define RBA_REG_JTAGM_SR_DIGRF_NR_LEN                                      RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_SR_DIGRF_CRC (RO) */
#define RBA_REG_JTAGM_SR_DIGRF_CRC_POS                                     RBA_REG_JTAGM_UL(24)
#define RBA_REG_JTAGM_SR_DIGRF_CRC_LEN                                     RBA_REG_JTAGM_UL(8)

/* RBA_REG_JTAGM_DOR0_TMS_HIGH (RW) */
#define RBA_REG_JTAGM_DOR0_TMS_HIGH_POS                                    RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_DOR0_TMS_HIGH_LEN                                    RBA_REG_JTAGM_UL(32)

/* RBA_REG_JTAGM_DOR1_TMS_LOW (RW) */
#define RBA_REG_JTAGM_DOR1_TMS_LOW_POS                                     RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_DOR1_TMS_LOW_LEN                                     RBA_REG_JTAGM_UL(28)

/* RBA_REG_JTAGM_DOR2_TDI_HIGH (RW) */
#define RBA_REG_JTAGM_DOR2_TDI_HIGH_POS                                    RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_DOR2_TDI_HIGH_LEN                                    RBA_REG_JTAGM_UL(32)

/* RBA_REG_JTAGM_DOR3_TDI_LOW (RW) */
#define RBA_REG_JTAGM_DOR3_TDI_LOW_POS                                     RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_DOR3_TDI_LOW_LEN                                     RBA_REG_JTAGM_UL(28)

/* RBA_REG_JTAGM_DOR3_SEND (WO) */
#define RBA_REG_JTAGM_DOR3_SEND_POS                                        RBA_REG_JTAGM_UL(31)
#define RBA_REG_JTAGM_DOR3_SEND_LEN                                        RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_RxCRC_CRC (RO) */
#define RBA_REG_JTAGM_RxCRC_CRC_POS                                        RBA_REG_JTAGM_UL(24)
#define RBA_REG_JTAGM_RxCRC_CRC_LEN                                        RBA_REG_JTAGM_UL(8)

/* RBA_REG_JTAGM_DIR0_TDO_LOW (RO) */
#define RBA_REG_JTAGM_DIR0_TDO_LOW_POS                                     RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_DIR0_TDO_LOW_LEN                                     RBA_REG_JTAGM_UL(32)

/* RBA_REG_JTAGM_DIR1_TDO_HIGH (RO) */
#define RBA_REG_JTAGM_DIR1_TDO_HIGH_POS                                    RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_DIR1_TDO_HIGH_LEN                                    RBA_REG_JTAGM_UL(28)

/* RBA_REG_JTAGM_BD_MCR_SWRESET (RW) */
#define RBA_REG_JTAGM_BD_MCR_SWRESET_POS                                   RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_BD_MCR_SWRESET_LEN                                   RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_BD_MCR_EVTO0_SENSE (WO) */
#define RBA_REG_JTAGM_BD_MCR_EVTO0_SENSE_POS                               RBA_REG_JTAGM_UL(1)
#define RBA_REG_JTAGM_BD_MCR_EVTO0_SENSE_LEN                               RBA_REG_JTAGM_UL(2)

/* RBA_REG_JTAGM_BD_MCR_EVTO1_SENSE (WO) */
#define RBA_REG_JTAGM_BD_MCR_EVTO1_SENSE_POS                               RBA_REG_JTAGM_UL(3)
#define RBA_REG_JTAGM_BD_MCR_EVTO1_SENSE_LEN                               RBA_REG_JTAGM_UL(2)

/* RBA_REG_JTAGM_BD_MCR_EVTO_IE (WO) */
#define RBA_REG_JTAGM_BD_MCR_EVTO_IE_POS                                   RBA_REG_JTAGM_UL(5)
#define RBA_REG_JTAGM_BD_MCR_EVTO_IE_LEN                                   RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_BD_MCR_EVTI0_ASSERT (WO) */
#define RBA_REG_JTAGM_BD_MCR_EVTI0_ASSERT_POS                              RBA_REG_JTAGM_UL(6)
#define RBA_REG_JTAGM_BD_MCR_EVTI0_ASSERT_LEN                              RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_BD_MCR_EVTI1_ASSERT (WO) */
#define RBA_REG_JTAGM_BD_MCR_EVTI1_ASSERT_POS                              RBA_REG_JTAGM_UL(7)
#define RBA_REG_JTAGM_BD_MCR_EVTI1_ASSERT_LEN                              RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_BD_MCR_INTER_JTAG_FRAME_TIMER (RW) */
#define RBA_REG_JTAGM_BD_MCR_INTER_JTAG_FRAME_TIMER_POS                    RBA_REG_JTAGM_UL(18)
#define RBA_REG_JTAGM_BD_MCR_INTER_JTAG_FRAME_TIMER_LEN                    RBA_REG_JTAGM_UL(6)

/* RBA_REG_JTAGM_BD_MCR_SIE (RW) */
#define RBA_REG_JTAGM_BD_MCR_SIE_POS                                       RBA_REG_JTAGM_UL(25)
#define RBA_REG_JTAGM_BD_MCR_SIE_LEN                                       RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_BD_MCR_IIE (RW) */
#define RBA_REG_JTAGM_BD_MCR_IIE_POS                                       RBA_REG_JTAGM_UL(26)
#define RBA_REG_JTAGM_BD_MCR_IIE_LEN                                       RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_BD_MCR_TCKSEL (RW) */
#define RBA_REG_JTAGM_BD_MCR_TCKSEL_POS                                    RBA_REG_JTAGM_UL(27)
#define RBA_REG_JTAGM_BD_MCR_TCKSEL_LEN                                    RBA_REG_JTAGM_UL(3)

/* RBA_REG_JTAGM_BD_MCR_JTAGM_JCOMP (RW) */
#define RBA_REG_JTAGM_BD_MCR_JTAGM_JCOMP_POS                               RBA_REG_JTAGM_UL(30)
#define RBA_REG_JTAGM_BD_MCR_JTAGM_JCOMP_LEN                               RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_BD_MCR_DTM (RW) */
#define RBA_REG_JTAGM_BD_MCR_DTM_POS                                       RBA_REG_JTAGM_UL(31)
#define RBA_REG_JTAGM_BD_MCR_DTM_LEN                                       RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_BD_SR_DIGRF_OVERRUN (RW) */
#define RBA_REG_JTAGM_BD_SR_DIGRF_OVERRUN_POS                              RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_BD_SR_DIGRF_OVERRUN_LEN                              RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_BD_SR_DIGRF_DIGRF_STATUS (RO) */
#define RBA_REG_JTAGM_BD_SR_DIGRF_DIGRF_STATUS_POS                         RBA_REG_JTAGM_UL(2)
#define RBA_REG_JTAGM_BD_SR_DIGRF_DIGRF_STATUS_LEN                         RBA_REG_JTAGM_UL(6)

/* RBA_REG_JTAGM_BD_SR_DIGRF_DCI_STATUS (RO) */
#define RBA_REG_JTAGM_BD_SR_DIGRF_DCI_STATUS_POS                           RBA_REG_JTAGM_UL(8)
#define RBA_REG_JTAGM_BD_SR_DIGRF_DCI_STATUS_LEN                           RBA_REG_JTAGM_UL(8)

/* RBA_REG_JTAGM_BD_SR_DIGRF_EVTO0_EDGE (RO) */
#define RBA_REG_JTAGM_BD_SR_DIGRF_EVTO0_EDGE_POS                           RBA_REG_JTAGM_UL(16)
#define RBA_REG_JTAGM_BD_SR_DIGRF_EVTO0_EDGE_LEN                           RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_BD_SR_DIGRF_EVTO1_EDGE (RO) */
#define RBA_REG_JTAGM_BD_SR_DIGRF_EVTO1_EDGE_POS                           RBA_REG_JTAGM_UL(17)
#define RBA_REG_JTAGM_BD_SR_DIGRF_EVTO1_EDGE_LEN                           RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_BD_SR_DIGRF_SPU_INT_CLR (RW) */
#define RBA_REG_JTAGM_BD_SR_DIGRF_SPU_INT_CLR_POS                          RBA_REG_JTAGM_UL(18)
#define RBA_REG_JTAGM_BD_SR_DIGRF_SPU_INT_CLR_LEN                          RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_BD_SR_DIGRF_SPU_INT (RO) */
#define RBA_REG_JTAGM_BD_SR_DIGRF_SPU_INT_POS                              RBA_REG_JTAGM_UL(19)
#define RBA_REG_JTAGM_BD_SR_DIGRF_SPU_INT_LEN                              RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_BD_SR_DIGRF_CRC_ERR (RO) */
#define RBA_REG_JTAGM_BD_SR_DIGRF_CRC_ERR_POS                              RBA_REG_JTAGM_UL(20)
#define RBA_REG_JTAGM_BD_SR_DIGRF_CRC_ERR_LEN                              RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_BD_SR_DIGRF_NEXUS_ERR (RO) */
#define RBA_REG_JTAGM_BD_SR_DIGRF_NEXUS_ERR_POS                            RBA_REG_JTAGM_UL(21)
#define RBA_REG_JTAGM_BD_SR_DIGRF_NEXUS_ERR_LEN                            RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_BD_SR_DIGRF_IDLE (RO) */
#define RBA_REG_JTAGM_BD_SR_DIGRF_IDLE_POS                                 RBA_REG_JTAGM_UL(22)
#define RBA_REG_JTAGM_BD_SR_DIGRF_IDLE_LEN                                 RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_BD_SR_DIGRF_NR (RO) */
#define RBA_REG_JTAGM_BD_SR_DIGRF_NR_POS                                   RBA_REG_JTAGM_UL(23)
#define RBA_REG_JTAGM_BD_SR_DIGRF_NR_LEN                                   RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_BD_SR_DIGRF_CRC (RO) */
#define RBA_REG_JTAGM_BD_SR_DIGRF_CRC_POS                                  RBA_REG_JTAGM_UL(24)
#define RBA_REG_JTAGM_BD_SR_DIGRF_CRC_LEN                                  RBA_REG_JTAGM_UL(8)

/* RBA_REG_JTAGM_BD_DOR0_TMS_HIGH (RW) */
#define RBA_REG_JTAGM_BD_DOR0_TMS_HIGH_POS                                 RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_BD_DOR0_TMS_HIGH_LEN                                 RBA_REG_JTAGM_UL(32)

/* RBA_REG_JTAGM_BD_DOR1_TMS_LOW (RW) */
#define RBA_REG_JTAGM_BD_DOR1_TMS_LOW_POS                                  RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_BD_DOR1_TMS_LOW_LEN                                  RBA_REG_JTAGM_UL(28)

/* RBA_REG_JTAGM_BD_DOR2_TDI_HIGH (RW) */
#define RBA_REG_JTAGM_BD_DOR2_TDI_HIGH_POS                                 RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_BD_DOR2_TDI_HIGH_LEN                                 RBA_REG_JTAGM_UL(32)

/* RBA_REG_JTAGM_BD_DOR3_TDI_LOW (RW) */
#define RBA_REG_JTAGM_BD_DOR3_TDI_LOW_POS                                  RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_BD_DOR3_TDI_LOW_LEN                                  RBA_REG_JTAGM_UL(28)

/* RBA_REG_JTAGM_BD_DOR3_SEND (WO) */
#define RBA_REG_JTAGM_BD_DOR3_SEND_POS                                     RBA_REG_JTAGM_UL(31)
#define RBA_REG_JTAGM_BD_DOR3_SEND_LEN                                     RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_BD_RxCRC_CRC (RO) */
#define RBA_REG_JTAGM_BD_RxCRC_CRC_POS                                     RBA_REG_JTAGM_UL(24)
#define RBA_REG_JTAGM_BD_RxCRC_CRC_LEN                                     RBA_REG_JTAGM_UL(8)

/* RBA_REG_JTAGM_BD_DIR0_TDO_LOW (RO) */
#define RBA_REG_JTAGM_BD_DIR0_TDO_LOW_POS                                  RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_BD_DIR0_TDO_LOW_LEN                                  RBA_REG_JTAGM_UL(32)

/* RBA_REG_JTAGM_BD_DIR1_TDO_HIGH (RO) */
#define RBA_REG_JTAGM_BD_DIR1_TDO_HIGH_POS                                 RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_BD_DIR1_TDO_HIGH_LEN                                 RBA_REG_JTAGM_UL(28)

/* RBA_REG_JTAGM_PD_MCR_SWRESET (RW) */
#define RBA_REG_JTAGM_PD_MCR_SWRESET_POS                                   RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_PD_MCR_SWRESET_LEN                                   RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_PD_MCR_EVTO0_SENSE (WO) */
#define RBA_REG_JTAGM_PD_MCR_EVTO0_SENSE_POS                               RBA_REG_JTAGM_UL(1)
#define RBA_REG_JTAGM_PD_MCR_EVTO0_SENSE_LEN                               RBA_REG_JTAGM_UL(2)

/* RBA_REG_JTAGM_PD_MCR_EVTO1_SENSE (WO) */
#define RBA_REG_JTAGM_PD_MCR_EVTO1_SENSE_POS                               RBA_REG_JTAGM_UL(3)
#define RBA_REG_JTAGM_PD_MCR_EVTO1_SENSE_LEN                               RBA_REG_JTAGM_UL(2)

/* RBA_REG_JTAGM_PD_MCR_EVTO_IE (WO) */
#define RBA_REG_JTAGM_PD_MCR_EVTO_IE_POS                                   RBA_REG_JTAGM_UL(5)
#define RBA_REG_JTAGM_PD_MCR_EVTO_IE_LEN                                   RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_PD_MCR_EVTI0_ASSERT (WO) */
#define RBA_REG_JTAGM_PD_MCR_EVTI0_ASSERT_POS                              RBA_REG_JTAGM_UL(6)
#define RBA_REG_JTAGM_PD_MCR_EVTI0_ASSERT_LEN                              RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_PD_MCR_EVTI1_ASSERT (WO) */
#define RBA_REG_JTAGM_PD_MCR_EVTI1_ASSERT_POS                              RBA_REG_JTAGM_UL(7)
#define RBA_REG_JTAGM_PD_MCR_EVTI1_ASSERT_LEN                              RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_PD_MCR_INTER_JTAG_FRAME_TIMER (RW) */
#define RBA_REG_JTAGM_PD_MCR_INTER_JTAG_FRAME_TIMER_POS                    RBA_REG_JTAGM_UL(18)
#define RBA_REG_JTAGM_PD_MCR_INTER_JTAG_FRAME_TIMER_LEN                    RBA_REG_JTAGM_UL(6)

/* RBA_REG_JTAGM_PD_MCR_SIE (RW) */
#define RBA_REG_JTAGM_PD_MCR_SIE_POS                                       RBA_REG_JTAGM_UL(25)
#define RBA_REG_JTAGM_PD_MCR_SIE_LEN                                       RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_PD_MCR_IIE (RW) */
#define RBA_REG_JTAGM_PD_MCR_IIE_POS                                       RBA_REG_JTAGM_UL(26)
#define RBA_REG_JTAGM_PD_MCR_IIE_LEN                                       RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_PD_MCR_TCKSEL (RW) */
#define RBA_REG_JTAGM_PD_MCR_TCKSEL_POS                                    RBA_REG_JTAGM_UL(27)
#define RBA_REG_JTAGM_PD_MCR_TCKSEL_LEN                                    RBA_REG_JTAGM_UL(3)

/* RBA_REG_JTAGM_PD_MCR_JTAGM_JCOMP (RW) */
#define RBA_REG_JTAGM_PD_MCR_JTAGM_JCOMP_POS                               RBA_REG_JTAGM_UL(30)
#define RBA_REG_JTAGM_PD_MCR_JTAGM_JCOMP_LEN                               RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_PD_MCR_DTM (RW) */
#define RBA_REG_JTAGM_PD_MCR_DTM_POS                                       RBA_REG_JTAGM_UL(31)
#define RBA_REG_JTAGM_PD_MCR_DTM_LEN                                       RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_PD_SR_DIGRF_OVERRUN (RW) */
#define RBA_REG_JTAGM_PD_SR_DIGRF_OVERRUN_POS                              RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_PD_SR_DIGRF_OVERRUN_LEN                              RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_PD_SR_DIGRF_DIGRF_STATUS (RO) */
#define RBA_REG_JTAGM_PD_SR_DIGRF_DIGRF_STATUS_POS                         RBA_REG_JTAGM_UL(2)
#define RBA_REG_JTAGM_PD_SR_DIGRF_DIGRF_STATUS_LEN                         RBA_REG_JTAGM_UL(6)

/* RBA_REG_JTAGM_PD_SR_DIGRF_DCI_STATUS (RO) */
#define RBA_REG_JTAGM_PD_SR_DIGRF_DCI_STATUS_POS                           RBA_REG_JTAGM_UL(8)
#define RBA_REG_JTAGM_PD_SR_DIGRF_DCI_STATUS_LEN                           RBA_REG_JTAGM_UL(8)

/* RBA_REG_JTAGM_PD_SR_DIGRF_EVTO0_EDGE (RO) */
#define RBA_REG_JTAGM_PD_SR_DIGRF_EVTO0_EDGE_POS                           RBA_REG_JTAGM_UL(16)
#define RBA_REG_JTAGM_PD_SR_DIGRF_EVTO0_EDGE_LEN                           RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_PD_SR_DIGRF_EVTO1_EDGE (RO) */
#define RBA_REG_JTAGM_PD_SR_DIGRF_EVTO1_EDGE_POS                           RBA_REG_JTAGM_UL(17)
#define RBA_REG_JTAGM_PD_SR_DIGRF_EVTO1_EDGE_LEN                           RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_PD_SR_DIGRF_SPU_INT_CLR (RW) */
#define RBA_REG_JTAGM_PD_SR_DIGRF_SPU_INT_CLR_POS                          RBA_REG_JTAGM_UL(18)
#define RBA_REG_JTAGM_PD_SR_DIGRF_SPU_INT_CLR_LEN                          RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_PD_SR_DIGRF_SPU_INT (RO) */
#define RBA_REG_JTAGM_PD_SR_DIGRF_SPU_INT_POS                              RBA_REG_JTAGM_UL(19)
#define RBA_REG_JTAGM_PD_SR_DIGRF_SPU_INT_LEN                              RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_PD_SR_DIGRF_CRC_ERR (RO) */
#define RBA_REG_JTAGM_PD_SR_DIGRF_CRC_ERR_POS                              RBA_REG_JTAGM_UL(20)
#define RBA_REG_JTAGM_PD_SR_DIGRF_CRC_ERR_LEN                              RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_PD_SR_DIGRF_NEXUS_ERR (RO) */
#define RBA_REG_JTAGM_PD_SR_DIGRF_NEXUS_ERR_POS                            RBA_REG_JTAGM_UL(21)
#define RBA_REG_JTAGM_PD_SR_DIGRF_NEXUS_ERR_LEN                            RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_PD_SR_DIGRF_IDLE (RO) */
#define RBA_REG_JTAGM_PD_SR_DIGRF_IDLE_POS                                 RBA_REG_JTAGM_UL(22)
#define RBA_REG_JTAGM_PD_SR_DIGRF_IDLE_LEN                                 RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_PD_SR_DIGRF_NR (RO) */
#define RBA_REG_JTAGM_PD_SR_DIGRF_NR_POS                                   RBA_REG_JTAGM_UL(23)
#define RBA_REG_JTAGM_PD_SR_DIGRF_NR_LEN                                   RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_PD_SR_DIGRF_CRC (RO) */
#define RBA_REG_JTAGM_PD_SR_DIGRF_CRC_POS                                  RBA_REG_JTAGM_UL(24)
#define RBA_REG_JTAGM_PD_SR_DIGRF_CRC_LEN                                  RBA_REG_JTAGM_UL(8)

/* RBA_REG_JTAGM_PD_DOR0_TMS_HIGH (RW) */
#define RBA_REG_JTAGM_PD_DOR0_TMS_HIGH_POS                                 RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_PD_DOR0_TMS_HIGH_LEN                                 RBA_REG_JTAGM_UL(32)

/* RBA_REG_JTAGM_PD_DOR1_TMS_LOW (RW) */
#define RBA_REG_JTAGM_PD_DOR1_TMS_LOW_POS                                  RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_PD_DOR1_TMS_LOW_LEN                                  RBA_REG_JTAGM_UL(28)

/* RBA_REG_JTAGM_PD_DOR2_TDI_HIGH (RW) */
#define RBA_REG_JTAGM_PD_DOR2_TDI_HIGH_POS                                 RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_PD_DOR2_TDI_HIGH_LEN                                 RBA_REG_JTAGM_UL(32)

/* RBA_REG_JTAGM_PD_DOR3_TDI_LOW (RW) */
#define RBA_REG_JTAGM_PD_DOR3_TDI_LOW_POS                                  RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_PD_DOR3_TDI_LOW_LEN                                  RBA_REG_JTAGM_UL(28)

/* RBA_REG_JTAGM_PD_DOR3_SEND (WO) */
#define RBA_REG_JTAGM_PD_DOR3_SEND_POS                                     RBA_REG_JTAGM_UL(31)
#define RBA_REG_JTAGM_PD_DOR3_SEND_LEN                                     RBA_REG_JTAGM_UL(1)

/* RBA_REG_JTAGM_PD_RxCRC_CRC (RO) */
#define RBA_REG_JTAGM_PD_RxCRC_CRC_POS                                     RBA_REG_JTAGM_UL(24)
#define RBA_REG_JTAGM_PD_RxCRC_CRC_LEN                                     RBA_REG_JTAGM_UL(8)

/* RBA_REG_JTAGM_PD_DIR0_TDO_LOW (RO) */
#define RBA_REG_JTAGM_PD_DIR0_TDO_LOW_POS                                  RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_PD_DIR0_TDO_LOW_LEN                                  RBA_REG_JTAGM_UL(32)

/* RBA_REG_JTAGM_PD_DIR1_TDO_HIGH (RO) */
#define RBA_REG_JTAGM_PD_DIR1_TDO_HIGH_POS                                 RBA_REG_JTAGM_UL(0)
#define RBA_REG_JTAGM_PD_DIR1_TDO_HIGH_LEN                                 RBA_REG_JTAGM_UL(28)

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
