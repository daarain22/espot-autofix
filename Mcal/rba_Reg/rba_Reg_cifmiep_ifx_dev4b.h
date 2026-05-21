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

 #ifndef RBA_CIFMIEP_IFX_DEV4B_H
 #define RBA_CIFMIEP_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_CIFMIEP_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module CIFMIEP on TC29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 CTRL;                                            //[0xF00E5500] : Memory Interface Extra Path 1 Control Register
    volatile uint32 INIT;                                            //[0xF00E5504] : Memory Interface Extra Path 1 Control Register For Address Init And Skip Function Register
    volatile uint32 BASE_AD_INIT;                                    //[0xF00E5508] : Memory Interface Base Address For Extra Path 1 Data Buffer Register
    volatile uint32 SIZE_INIT;                                       //[0xF00E550C] : Memory Interface Size of Extra Path 1 Data Buffer Register
    volatile uint32 OFFS_CNT_INIT;                                   //[0xF00E5510] : Memory Interface Offset Counter Init Value For Extra Path 1 Buffer Register
    volatile uint32 OFFS_CNT_START;                                  //[0xF00E5514] : Memory Interface Offset Counter Start Value For Extra Path 1 Register
    volatile uint32 IRQ_OFFS_INIT;                                   //[0xF00E5518] : Memory Interface Fill Level Interrupt Offset Value For Extra Path 1 Register
    volatile uint32 CTRL_SHD;                                        //[0xF00E551C] : Memory Interface Extra Path 1 Control Internal Shadow Register
    volatile uint32 BASE_AD_SHD;                                     //[0xF00E5520] : Memory Interface Base Address Shadow Register for Extra Path 1 Buffer Register
    volatile uint32 SIZE_SHD;                                        //[0xF00E5524] : Memory Interface Size Shadow Register of Extra Path 1 Buffer Register
    volatile uint32 OFFS_CNT_SHD;                                    //[0xF00E5528] : Memory Interface Current Offset Counter of Extra Path 1 Buffer Register
    volatile uint32 IRQ_OFFS_SHD;                                    //[0xF00E552C] : Memory Interface Shadow Register of Fill Level Interrupt Offset Value For Extra Path 1 Register
    volatile uint32 RESERVED1[52];                                   //[0xF00E5530...0xF00E55FF] : reserved space
} rba_Reg_CIF_Miep_tst;

typedef struct
{
    volatile uint32 STA_ERR;                                         //[0xF00E5400] : Extra Path Error Register
    volatile uint32 STA_ERR_CLR;                                     //[0xF00E5404] : Extra Path Error Clear Register
    volatile uint32 IMSC;                                            //[0xF00E5408] : MI Extra Path Interrupt Mask '1': interrupt active, '0': interrupt masked
    volatile uint32 RIS;                                             //[0xF00E540C] : MI Extra Path Raw Interrupt Status Register
    volatile uint32 MIS;                                             //[0xF00E5410] : MI Extra Path Masked Interrupt Status Register
    volatile uint32 ICR;                                             //[0xF00E5414] : MI Extra Path Interrupt Clear Register
    volatile uint32 ISR;                                             //[0xF00E5418] : MI Extra Path Interrupt Set Register
    volatile uint32 RESERVED0[57];                                   //[0xF00E541C...0xF00E54FF] : reserved space
    rba_Reg_CIF_Miep_tst           MIEP_1;
    rba_Reg_CIF_Miep_tst           MIEP_2;
    rba_Reg_CIF_Miep_tst           MIEP_3;
    rba_Reg_CIF_Miep_tst           MIEP_4;
    rba_Reg_CIF_Miep_tst           MIEP_5;
} rba_Reg_CIFMIEP_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_CIFMIEP_tst CIFMIEP      RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_CIFMIEP_STA_ERR_EP_1_IC_SIZE_ERR (R) */
#define RBA_REG_CIFMIEP_STA_ERR_EP_1_IC_SIZE_ERR_POS                       RBA_REG_CIFMIEP_UL(1)
#define RBA_REG_CIFMIEP_STA_ERR_EP_1_IC_SIZE_ERR_LEN                       RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_STA_ERR_EP_2_IC_SIZE_ERR (R) */
#define RBA_REG_CIFMIEP_STA_ERR_EP_2_IC_SIZE_ERR_POS                       RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_STA_ERR_EP_2_IC_SIZE_ERR_LEN                       RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_STA_ERR_EP_3_IC_SIZE_ERR (R) */
#define RBA_REG_CIFMIEP_STA_ERR_EP_3_IC_SIZE_ERR_POS                       RBA_REG_CIFMIEP_UL(3)
#define RBA_REG_CIFMIEP_STA_ERR_EP_3_IC_SIZE_ERR_LEN                       RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_STA_ERR_EP_4_IC_SIZE_ERR (R) */
#define RBA_REG_CIFMIEP_STA_ERR_EP_4_IC_SIZE_ERR_POS                       RBA_REG_CIFMIEP_UL(4)
#define RBA_REG_CIFMIEP_STA_ERR_EP_4_IC_SIZE_ERR_LEN                       RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_STA_ERR_EP_5_IC_SIZE_ERR (R) */
#define RBA_REG_CIFMIEP_STA_ERR_EP_5_IC_SIZE_ERR_POS                       RBA_REG_CIFMIEP_UL(5)
#define RBA_REG_CIFMIEP_STA_ERR_EP_5_IC_SIZE_ERR_LEN                       RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_STA_ERR_EP_1_FIFO_FULL (R) */
#define RBA_REG_CIFMIEP_STA_ERR_EP_1_FIFO_FULL_POS                         RBA_REG_CIFMIEP_UL(17)
#define RBA_REG_CIFMIEP_STA_ERR_EP_1_FIFO_FULL_LEN                         RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_STA_ERR_EP_2_FIFO_FULL (R) */
#define RBA_REG_CIFMIEP_STA_ERR_EP_2_FIFO_FULL_POS                         RBA_REG_CIFMIEP_UL(18)
#define RBA_REG_CIFMIEP_STA_ERR_EP_2_FIFO_FULL_LEN                         RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_STA_ERR_EP_3_FIFO_FULL (R) */
#define RBA_REG_CIFMIEP_STA_ERR_EP_3_FIFO_FULL_POS                         RBA_REG_CIFMIEP_UL(19)
#define RBA_REG_CIFMIEP_STA_ERR_EP_3_FIFO_FULL_LEN                         RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_STA_ERR_EP_4_FIFO_FULL (R) */
#define RBA_REG_CIFMIEP_STA_ERR_EP_4_FIFO_FULL_POS                         RBA_REG_CIFMIEP_UL(20)
#define RBA_REG_CIFMIEP_STA_ERR_EP_4_FIFO_FULL_LEN                         RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_STA_ERR_EP_5_FIFO_FULL (R) */
#define RBA_REG_CIFMIEP_STA_ERR_EP_5_FIFO_FULL_POS                         RBA_REG_CIFMIEP_UL(21)
#define RBA_REG_CIFMIEP_STA_ERR_EP_5_FIFO_FULL_LEN                         RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_STA_ERR_CLR_EP_1_IC_SIZE_ERR_CLR (W) */
#define RBA_REG_CIFMIEP_STA_ERR_CLR_EP_1_IC_SIZE_ERR_CLR_POS               RBA_REG_CIFMIEP_UL(1)
#define RBA_REG_CIFMIEP_STA_ERR_CLR_EP_1_IC_SIZE_ERR_CLR_LEN               RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_STA_ERR_CLR_EP_2_IC_SIZE_ERR_CLR (W) */
#define RBA_REG_CIFMIEP_STA_ERR_CLR_EP_2_IC_SIZE_ERR_CLR_POS               RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_STA_ERR_CLR_EP_2_IC_SIZE_ERR_CLR_LEN               RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_STA_ERR_CLR_EP_3_IC_SIZE_ERR_CLR (W) */
#define RBA_REG_CIFMIEP_STA_ERR_CLR_EP_3_IC_SIZE_ERR_CLR_POS               RBA_REG_CIFMIEP_UL(3)
#define RBA_REG_CIFMIEP_STA_ERR_CLR_EP_3_IC_SIZE_ERR_CLR_LEN               RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_STA_ERR_CLR_EP_4_IC_SIZE_ERR_CLR (W) */
#define RBA_REG_CIFMIEP_STA_ERR_CLR_EP_4_IC_SIZE_ERR_CLR_POS               RBA_REG_CIFMIEP_UL(4)
#define RBA_REG_CIFMIEP_STA_ERR_CLR_EP_4_IC_SIZE_ERR_CLR_LEN               RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_STA_ERR_CLR_EP_5_IC_SIZE_ERR_CLR (W) */
#define RBA_REG_CIFMIEP_STA_ERR_CLR_EP_5_IC_SIZE_ERR_CLR_POS               RBA_REG_CIFMIEP_UL(5)
#define RBA_REG_CIFMIEP_STA_ERR_CLR_EP_5_IC_SIZE_ERR_CLR_LEN               RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_IMSC_FRAME_END_EP_1 (RW) */
#define RBA_REG_CIFMIEP_IMSC_FRAME_END_EP_1_POS                            RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_IMSC_FRAME_END_EP_1_LEN                            RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_IMSC_FILL_EP_1 (RW) */
#define RBA_REG_CIFMIEP_IMSC_FILL_EP_1_POS                                 RBA_REG_CIFMIEP_UL(1)
#define RBA_REG_CIFMIEP_IMSC_FILL_EP_1_LEN                                 RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_IMSC_WRAP_EP_1 (RW) */
#define RBA_REG_CIFMIEP_IMSC_WRAP_EP_1_POS                                 RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_IMSC_WRAP_EP_1_LEN                                 RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_IMSC_MBLK_LINE_EP_1 (RW) */
#define RBA_REG_CIFMIEP_IMSC_MBLK_LINE_EP_1_POS                            RBA_REG_CIFMIEP_UL(3)
#define RBA_REG_CIFMIEP_IMSC_MBLK_LINE_EP_1_LEN                            RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_IMSC_FRAME_END_EP_2 (RW) */
#define RBA_REG_CIFMIEP_IMSC_FRAME_END_EP_2_POS                            RBA_REG_CIFMIEP_UL(4)
#define RBA_REG_CIFMIEP_IMSC_FRAME_END_EP_2_LEN                            RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_IMSC_FILL_EP_2 (RW) */
#define RBA_REG_CIFMIEP_IMSC_FILL_EP_2_POS                                 RBA_REG_CIFMIEP_UL(5)
#define RBA_REG_CIFMIEP_IMSC_FILL_EP_2_LEN                                 RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_IMSC_WRAP_EP_2 (RW) */
#define RBA_REG_CIFMIEP_IMSC_WRAP_EP_2_POS                                 RBA_REG_CIFMIEP_UL(6)
#define RBA_REG_CIFMIEP_IMSC_WRAP_EP_2_LEN                                 RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_IMSC_MBLK_LINE_EP_2 (RW) */
#define RBA_REG_CIFMIEP_IMSC_MBLK_LINE_EP_2_POS                            RBA_REG_CIFMIEP_UL(7)
#define RBA_REG_CIFMIEP_IMSC_MBLK_LINE_EP_2_LEN                            RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_IMSC_FRAME_END_EP_3 (RW) */
#define RBA_REG_CIFMIEP_IMSC_FRAME_END_EP_3_POS                            RBA_REG_CIFMIEP_UL(8)
#define RBA_REG_CIFMIEP_IMSC_FRAME_END_EP_3_LEN                            RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_IMSC_FILL_EP_3 (RW) */
#define RBA_REG_CIFMIEP_IMSC_FILL_EP_3_POS                                 RBA_REG_CIFMIEP_UL(9)
#define RBA_REG_CIFMIEP_IMSC_FILL_EP_3_LEN                                 RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_IMSC_WRAP_EP_3 (RW) */
#define RBA_REG_CIFMIEP_IMSC_WRAP_EP_3_POS                                 RBA_REG_CIFMIEP_UL(10)
#define RBA_REG_CIFMIEP_IMSC_WRAP_EP_3_LEN                                 RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_IMSC_MBLK_LINE_EP_3 (RW) */
#define RBA_REG_CIFMIEP_IMSC_MBLK_LINE_EP_3_POS                            RBA_REG_CIFMIEP_UL(11)
#define RBA_REG_CIFMIEP_IMSC_MBLK_LINE_EP_3_LEN                            RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_IMSC_FRAME_END_EP_4 (RW) */
#define RBA_REG_CIFMIEP_IMSC_FRAME_END_EP_4_POS                            RBA_REG_CIFMIEP_UL(12)
#define RBA_REG_CIFMIEP_IMSC_FRAME_END_EP_4_LEN                            RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_IMSC_FILL_EP_4 (RW) */
#define RBA_REG_CIFMIEP_IMSC_FILL_EP_4_POS                                 RBA_REG_CIFMIEP_UL(13)
#define RBA_REG_CIFMIEP_IMSC_FILL_EP_4_LEN                                 RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_IMSC_WRAP_EP_4 (RW) */
#define RBA_REG_CIFMIEP_IMSC_WRAP_EP_4_POS                                 RBA_REG_CIFMIEP_UL(14)
#define RBA_REG_CIFMIEP_IMSC_WRAP_EP_4_LEN                                 RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_IMSC_MBLK_LINE_EP_4 (RW) */
#define RBA_REG_CIFMIEP_IMSC_MBLK_LINE_EP_4_POS                            RBA_REG_CIFMIEP_UL(15)
#define RBA_REG_CIFMIEP_IMSC_MBLK_LINE_EP_4_LEN                            RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_IMSC_FRAME_END_EP_5 (RW) */
#define RBA_REG_CIFMIEP_IMSC_FRAME_END_EP_5_POS                            RBA_REG_CIFMIEP_UL(16)
#define RBA_REG_CIFMIEP_IMSC_FRAME_END_EP_5_LEN                            RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_IMSC_FILL_EP_5 (RW) */
#define RBA_REG_CIFMIEP_IMSC_FILL_EP_5_POS                                 RBA_REG_CIFMIEP_UL(17)
#define RBA_REG_CIFMIEP_IMSC_FILL_EP_5_LEN                                 RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_IMSC_WRAP_EP_5 (RW) */
#define RBA_REG_CIFMIEP_IMSC_WRAP_EP_5_POS                                 RBA_REG_CIFMIEP_UL(18)
#define RBA_REG_CIFMIEP_IMSC_WRAP_EP_5_LEN                                 RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_IMSC_MBLK_LINE_EP_5 (RW) */
#define RBA_REG_CIFMIEP_IMSC_MBLK_LINE_EP_5_POS                            RBA_REG_CIFMIEP_UL(19)
#define RBA_REG_CIFMIEP_IMSC_MBLK_LINE_EP_5_LEN                            RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_RIS_FRAME_END_EP_1 (R) */
#define RBA_REG_CIFMIEP_RIS_FRAME_END_EP_1_POS                             RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_RIS_FRAME_END_EP_1_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_RIS_FILL_EP_1 (R) */
#define RBA_REG_CIFMIEP_RIS_FILL_EP_1_POS                                  RBA_REG_CIFMIEP_UL(1)
#define RBA_REG_CIFMIEP_RIS_FILL_EP_1_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_RIS_WRAP_EP_1 (R) */
#define RBA_REG_CIFMIEP_RIS_WRAP_EP_1_POS                                  RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_RIS_WRAP_EP_1_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_RIS_MBLK_LINE_EP_1 (R) */
#define RBA_REG_CIFMIEP_RIS_MBLK_LINE_EP_1_POS                             RBA_REG_CIFMIEP_UL(3)
#define RBA_REG_CIFMIEP_RIS_MBLK_LINE_EP_1_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_RIS_FRAME_END_EP_2 (R) */
#define RBA_REG_CIFMIEP_RIS_FRAME_END_EP_2_POS                             RBA_REG_CIFMIEP_UL(4)
#define RBA_REG_CIFMIEP_RIS_FRAME_END_EP_2_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_RIS_FILL_EP_2 (R) */
#define RBA_REG_CIFMIEP_RIS_FILL_EP_2_POS                                  RBA_REG_CIFMIEP_UL(5)
#define RBA_REG_CIFMIEP_RIS_FILL_EP_2_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_RIS_WRAP_EP_2 (R) */
#define RBA_REG_CIFMIEP_RIS_WRAP_EP_2_POS                                  RBA_REG_CIFMIEP_UL(6)
#define RBA_REG_CIFMIEP_RIS_WRAP_EP_2_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_RIS_MBLK_LINE_EP_2 (R) */
#define RBA_REG_CIFMIEP_RIS_MBLK_LINE_EP_2_POS                             RBA_REG_CIFMIEP_UL(7)
#define RBA_REG_CIFMIEP_RIS_MBLK_LINE_EP_2_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_RIS_FRAME_END_EP_3 (R) */
#define RBA_REG_CIFMIEP_RIS_FRAME_END_EP_3_POS                             RBA_REG_CIFMIEP_UL(8)
#define RBA_REG_CIFMIEP_RIS_FRAME_END_EP_3_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_RIS_FILL_EP_3 (R) */
#define RBA_REG_CIFMIEP_RIS_FILL_EP_3_POS                                  RBA_REG_CIFMIEP_UL(9)
#define RBA_REG_CIFMIEP_RIS_FILL_EP_3_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_RIS_WRAP_EP_3 (R) */
#define RBA_REG_CIFMIEP_RIS_WRAP_EP_3_POS                                  RBA_REG_CIFMIEP_UL(10)
#define RBA_REG_CIFMIEP_RIS_WRAP_EP_3_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_RIS_MBLK_LINE_EP_3 (R) */
#define RBA_REG_CIFMIEP_RIS_MBLK_LINE_EP_3_POS                             RBA_REG_CIFMIEP_UL(11)
#define RBA_REG_CIFMIEP_RIS_MBLK_LINE_EP_3_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_RIS_FRAME_END_EP_4 (R) */
#define RBA_REG_CIFMIEP_RIS_FRAME_END_EP_4_POS                             RBA_REG_CIFMIEP_UL(12)
#define RBA_REG_CIFMIEP_RIS_FRAME_END_EP_4_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_RIS_FILL_EP_4 (R) */
#define RBA_REG_CIFMIEP_RIS_FILL_EP_4_POS                                  RBA_REG_CIFMIEP_UL(13)
#define RBA_REG_CIFMIEP_RIS_FILL_EP_4_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_RIS_WRAP_EP_4 (R) */
#define RBA_REG_CIFMIEP_RIS_WRAP_EP_4_POS                                  RBA_REG_CIFMIEP_UL(14)
#define RBA_REG_CIFMIEP_RIS_WRAP_EP_4_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_RIS_MBLK_LINE_EP_4 (R) */
#define RBA_REG_CIFMIEP_RIS_MBLK_LINE_EP_4_POS                             RBA_REG_CIFMIEP_UL(15)
#define RBA_REG_CIFMIEP_RIS_MBLK_LINE_EP_4_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_RIS_FRAME_END_EP_5 (R) */
#define RBA_REG_CIFMIEP_RIS_FRAME_END_EP_5_POS                             RBA_REG_CIFMIEP_UL(16)
#define RBA_REG_CIFMIEP_RIS_FRAME_END_EP_5_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_RIS_FILL_EP_5 (R) */
#define RBA_REG_CIFMIEP_RIS_FILL_EP_5_POS                                  RBA_REG_CIFMIEP_UL(17)
#define RBA_REG_CIFMIEP_RIS_FILL_EP_5_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_RIS_WRAP_EP_5 (R) */
#define RBA_REG_CIFMIEP_RIS_WRAP_EP_5_POS                                  RBA_REG_CIFMIEP_UL(18)
#define RBA_REG_CIFMIEP_RIS_WRAP_EP_5_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_RIS_MBLK_LINE_EP_5 (R) */
#define RBA_REG_CIFMIEP_RIS_MBLK_LINE_EP_5_POS                             RBA_REG_CIFMIEP_UL(19)
#define RBA_REG_CIFMIEP_RIS_MBLK_LINE_EP_5_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_MIS_FRAME_END_EP_1 (R) */
#define RBA_REG_CIFMIEP_MIS_FRAME_END_EP_1_POS                             RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_MIS_FRAME_END_EP_1_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_MIS_FILL_EP_1 (R) */
#define RBA_REG_CIFMIEP_MIS_FILL_EP_1_POS                                  RBA_REG_CIFMIEP_UL(1)
#define RBA_REG_CIFMIEP_MIS_FILL_EP_1_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_MIS_WRAP_EP_1 (R) */
#define RBA_REG_CIFMIEP_MIS_WRAP_EP_1_POS                                  RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_MIS_WRAP_EP_1_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_MIS_MBLK_LINE_EP_1 (R) */
#define RBA_REG_CIFMIEP_MIS_MBLK_LINE_EP_1_POS                             RBA_REG_CIFMIEP_UL(3)
#define RBA_REG_CIFMIEP_MIS_MBLK_LINE_EP_1_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_MIS_FRAME_END_EP_2 (R) */
#define RBA_REG_CIFMIEP_MIS_FRAME_END_EP_2_POS                             RBA_REG_CIFMIEP_UL(4)
#define RBA_REG_CIFMIEP_MIS_FRAME_END_EP_2_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_MIS_FILL_EP_2 (R) */
#define RBA_REG_CIFMIEP_MIS_FILL_EP_2_POS                                  RBA_REG_CIFMIEP_UL(5)
#define RBA_REG_CIFMIEP_MIS_FILL_EP_2_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_MIS_WRAP_EP_2 (R) */
#define RBA_REG_CIFMIEP_MIS_WRAP_EP_2_POS                                  RBA_REG_CIFMIEP_UL(6)
#define RBA_REG_CIFMIEP_MIS_WRAP_EP_2_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_MIS_MBLK_LINE_EP_2 (R) */
#define RBA_REG_CIFMIEP_MIS_MBLK_LINE_EP_2_POS                             RBA_REG_CIFMIEP_UL(7)
#define RBA_REG_CIFMIEP_MIS_MBLK_LINE_EP_2_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_MIS_FRAME_END_EP_3 (R) */
#define RBA_REG_CIFMIEP_MIS_FRAME_END_EP_3_POS                             RBA_REG_CIFMIEP_UL(8)
#define RBA_REG_CIFMIEP_MIS_FRAME_END_EP_3_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_MIS_FILL_EP_3 (R) */
#define RBA_REG_CIFMIEP_MIS_FILL_EP_3_POS                                  RBA_REG_CIFMIEP_UL(9)
#define RBA_REG_CIFMIEP_MIS_FILL_EP_3_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_MIS_WRAP_EP_3 (R) */
#define RBA_REG_CIFMIEP_MIS_WRAP_EP_3_POS                                  RBA_REG_CIFMIEP_UL(10)
#define RBA_REG_CIFMIEP_MIS_WRAP_EP_3_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_MIS_MBLK_LINE_EP_3 (R) */
#define RBA_REG_CIFMIEP_MIS_MBLK_LINE_EP_3_POS                             RBA_REG_CIFMIEP_UL(11)
#define RBA_REG_CIFMIEP_MIS_MBLK_LINE_EP_3_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_MIS_FRAME_END_EP_4 (R) */
#define RBA_REG_CIFMIEP_MIS_FRAME_END_EP_4_POS                             RBA_REG_CIFMIEP_UL(12)
#define RBA_REG_CIFMIEP_MIS_FRAME_END_EP_4_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_MIS_FILL_EP_4 (R) */
#define RBA_REG_CIFMIEP_MIS_FILL_EP_4_POS                                  RBA_REG_CIFMIEP_UL(13)
#define RBA_REG_CIFMIEP_MIS_FILL_EP_4_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_MIS_WRAP_EP_4 (R) */
#define RBA_REG_CIFMIEP_MIS_WRAP_EP_4_POS                                  RBA_REG_CIFMIEP_UL(14)
#define RBA_REG_CIFMIEP_MIS_WRAP_EP_4_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_MIS_MBLK_LINE_EP_4 (R) */
#define RBA_REG_CIFMIEP_MIS_MBLK_LINE_EP_4_POS                             RBA_REG_CIFMIEP_UL(15)
#define RBA_REG_CIFMIEP_MIS_MBLK_LINE_EP_4_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_MIS_FRAME_END_EP_5 (R) */
#define RBA_REG_CIFMIEP_MIS_FRAME_END_EP_5_POS                             RBA_REG_CIFMIEP_UL(16)
#define RBA_REG_CIFMIEP_MIS_FRAME_END_EP_5_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_MIS_FILL_EP_5 (R) */
#define RBA_REG_CIFMIEP_MIS_FILL_EP_5_POS                                  RBA_REG_CIFMIEP_UL(17)
#define RBA_REG_CIFMIEP_MIS_FILL_EP_5_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_MIS_WRAP_EP_5 (R) */
#define RBA_REG_CIFMIEP_MIS_WRAP_EP_5_POS                                  RBA_REG_CIFMIEP_UL(18)
#define RBA_REG_CIFMIEP_MIS_WRAP_EP_5_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_MIS_MBLK_LINE_EP_5 (R) */
#define RBA_REG_CIFMIEP_MIS_MBLK_LINE_EP_5_POS                             RBA_REG_CIFMIEP_UL(19)
#define RBA_REG_CIFMIEP_MIS_MBLK_LINE_EP_5_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ICR_FRAME_END_EP_1 (W) */
#define RBA_REG_CIFMIEP_ICR_FRAME_END_EP_1_POS                             RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_ICR_FRAME_END_EP_1_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ICR_FILL_EP_1 (W) */
#define RBA_REG_CIFMIEP_ICR_FILL_EP_1_POS                                  RBA_REG_CIFMIEP_UL(1)
#define RBA_REG_CIFMIEP_ICR_FILL_EP_1_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ICR_WRAP_EP_1 (W) */
#define RBA_REG_CIFMIEP_ICR_WRAP_EP_1_POS                                  RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_ICR_WRAP_EP_1_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ICR_MBLK_LINE_EP_1 (W) */
#define RBA_REG_CIFMIEP_ICR_MBLK_LINE_EP_1_POS                             RBA_REG_CIFMIEP_UL(3)
#define RBA_REG_CIFMIEP_ICR_MBLK_LINE_EP_1_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ICR_FRAME_END_EP_2 (W) */
#define RBA_REG_CIFMIEP_ICR_FRAME_END_EP_2_POS                             RBA_REG_CIFMIEP_UL(4)
#define RBA_REG_CIFMIEP_ICR_FRAME_END_EP_2_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ICR_FILL_EP_2 (W) */
#define RBA_REG_CIFMIEP_ICR_FILL_EP_2_POS                                  RBA_REG_CIFMIEP_UL(5)
#define RBA_REG_CIFMIEP_ICR_FILL_EP_2_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ICR_WRAP_EP_2 (W) */
#define RBA_REG_CIFMIEP_ICR_WRAP_EP_2_POS                                  RBA_REG_CIFMIEP_UL(6)
#define RBA_REG_CIFMIEP_ICR_WRAP_EP_2_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ICR_FRAME_END_EP_3 (W) */
#define RBA_REG_CIFMIEP_ICR_FRAME_END_EP_3_POS                             RBA_REG_CIFMIEP_UL(8)
#define RBA_REG_CIFMIEP_ICR_FRAME_END_EP_3_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ICR_FILL_EP_3 (W) */
#define RBA_REG_CIFMIEP_ICR_FILL_EP_3_POS                                  RBA_REG_CIFMIEP_UL(9)
#define RBA_REG_CIFMIEP_ICR_FILL_EP_3_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ICR_WRAP_EP_3 (W) */
#define RBA_REG_CIFMIEP_ICR_WRAP_EP_3_POS                                  RBA_REG_CIFMIEP_UL(10)
#define RBA_REG_CIFMIEP_ICR_WRAP_EP_3_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ICR_MBLK_LINE_EP_3 (W) */
#define RBA_REG_CIFMIEP_ICR_MBLK_LINE_EP_3_POS                             RBA_REG_CIFMIEP_UL(11)
#define RBA_REG_CIFMIEP_ICR_MBLK_LINE_EP_3_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ICR_FRAME_END_EP_4 (W) */
#define RBA_REG_CIFMIEP_ICR_FRAME_END_EP_4_POS                             RBA_REG_CIFMIEP_UL(12)
#define RBA_REG_CIFMIEP_ICR_FRAME_END_EP_4_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ICR_FILL_EP_4 (W) */
#define RBA_REG_CIFMIEP_ICR_FILL_EP_4_POS                                  RBA_REG_CIFMIEP_UL(13)
#define RBA_REG_CIFMIEP_ICR_FILL_EP_4_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ICR_WRAP_EP_4 (W) */
#define RBA_REG_CIFMIEP_ICR_WRAP_EP_4_POS                                  RBA_REG_CIFMIEP_UL(14)
#define RBA_REG_CIFMIEP_ICR_WRAP_EP_4_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ICR_MBLK_LINE_EP_4 (W) */
#define RBA_REG_CIFMIEP_ICR_MBLK_LINE_EP_4_POS                             RBA_REG_CIFMIEP_UL(15)
#define RBA_REG_CIFMIEP_ICR_MBLK_LINE_EP_4_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ICR_FRAME_END_EP_5 (W) */
#define RBA_REG_CIFMIEP_ICR_FRAME_END_EP_5_POS                             RBA_REG_CIFMIEP_UL(16)
#define RBA_REG_CIFMIEP_ICR_FRAME_END_EP_5_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ICR_FILL_EP_5 (W) */
#define RBA_REG_CIFMIEP_ICR_FILL_EP_5_POS                                  RBA_REG_CIFMIEP_UL(17)
#define RBA_REG_CIFMIEP_ICR_FILL_EP_5_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ICR_WRAP_EP_5 (W) */
#define RBA_REG_CIFMIEP_ICR_WRAP_EP_5_POS                                  RBA_REG_CIFMIEP_UL(18)
#define RBA_REG_CIFMIEP_ICR_WRAP_EP_5_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ICR_MBLK_LINE_EP_5 (W) */
#define RBA_REG_CIFMIEP_ICR_MBLK_LINE_EP_5_POS                             RBA_REG_CIFMIEP_UL(19)
#define RBA_REG_CIFMIEP_ICR_MBLK_LINE_EP_5_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ISR_FRAME_END_EP_1 (W) */
#define RBA_REG_CIFMIEP_ISR_FRAME_END_EP_1_POS                             RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_ISR_FRAME_END_EP_1_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ISR_FILL_EP_1 (W) */
#define RBA_REG_CIFMIEP_ISR_FILL_EP_1_POS                                  RBA_REG_CIFMIEP_UL(1)
#define RBA_REG_CIFMIEP_ISR_FILL_EP_1_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ISR_WRAP_EP_1 (W) */
#define RBA_REG_CIFMIEP_ISR_WRAP_EP_1_POS                                  RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_ISR_WRAP_EP_1_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ISR_MBLK_LINE_EP_1 (W) */
#define RBA_REG_CIFMIEP_ISR_MBLK_LINE_EP_1_POS                             RBA_REG_CIFMIEP_UL(3)
#define RBA_REG_CIFMIEP_ISR_MBLK_LINE_EP_1_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ISR_FRAME_END_EP_2 (W) */
#define RBA_REG_CIFMIEP_ISR_FRAME_END_EP_2_POS                             RBA_REG_CIFMIEP_UL(4)
#define RBA_REG_CIFMIEP_ISR_FRAME_END_EP_2_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ISR_FILL_EP_2 (W) */
#define RBA_REG_CIFMIEP_ISR_FILL_EP_2_POS                                  RBA_REG_CIFMIEP_UL(5)
#define RBA_REG_CIFMIEP_ISR_FILL_EP_2_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ISR_WRAP_EP_2 (W) */
#define RBA_REG_CIFMIEP_ISR_WRAP_EP_2_POS                                  RBA_REG_CIFMIEP_UL(6)
#define RBA_REG_CIFMIEP_ISR_WRAP_EP_2_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ISR_MBLK_LINE_EP_2 (W) */
#define RBA_REG_CIFMIEP_ISR_MBLK_LINE_EP_2_POS                             RBA_REG_CIFMIEP_UL(7)
#define RBA_REG_CIFMIEP_ISR_MBLK_LINE_EP_2_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ISR_FRAME_END_EP_3 (W) */
#define RBA_REG_CIFMIEP_ISR_FRAME_END_EP_3_POS                             RBA_REG_CIFMIEP_UL(8)
#define RBA_REG_CIFMIEP_ISR_FRAME_END_EP_3_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ISR_FILL_EP_3 (W) */
#define RBA_REG_CIFMIEP_ISR_FILL_EP_3_POS                                  RBA_REG_CIFMIEP_UL(9)
#define RBA_REG_CIFMIEP_ISR_FILL_EP_3_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ISR_WRAP_EP_3 (W) */
#define RBA_REG_CIFMIEP_ISR_WRAP_EP_3_POS                                  RBA_REG_CIFMIEP_UL(10)
#define RBA_REG_CIFMIEP_ISR_WRAP_EP_3_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ISR_MBLK_LINE_EP_3 (W) */
#define RBA_REG_CIFMIEP_ISR_MBLK_LINE_EP_3_POS                             RBA_REG_CIFMIEP_UL(11)
#define RBA_REG_CIFMIEP_ISR_MBLK_LINE_EP_3_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ISR_FRAME_END_EP_4 (W) */
#define RBA_REG_CIFMIEP_ISR_FRAME_END_EP_4_POS                             RBA_REG_CIFMIEP_UL(12)
#define RBA_REG_CIFMIEP_ISR_FRAME_END_EP_4_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ISR_FILL_EP_4 (W) */
#define RBA_REG_CIFMIEP_ISR_FILL_EP_4_POS                                  RBA_REG_CIFMIEP_UL(13)
#define RBA_REG_CIFMIEP_ISR_FILL_EP_4_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ISR_WRAP_EP_4 (W) */
#define RBA_REG_CIFMIEP_ISR_WRAP_EP_4_POS                                  RBA_REG_CIFMIEP_UL(14)
#define RBA_REG_CIFMIEP_ISR_WRAP_EP_4_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ISR_MBLK_LINE_EP_4 (W) */
#define RBA_REG_CIFMIEP_ISR_MBLK_LINE_EP_4_POS                             RBA_REG_CIFMIEP_UL(15)
#define RBA_REG_CIFMIEP_ISR_MBLK_LINE_EP_4_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ISR_FRAME_END_EP_5 (W) */
#define RBA_REG_CIFMIEP_ISR_FRAME_END_EP_5_POS                             RBA_REG_CIFMIEP_UL(16)
#define RBA_REG_CIFMIEP_ISR_FRAME_END_EP_5_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ISR_FILL_EP_5 (W) */
#define RBA_REG_CIFMIEP_ISR_FILL_EP_5_POS                                  RBA_REG_CIFMIEP_UL(17)
#define RBA_REG_CIFMIEP_ISR_FILL_EP_5_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ISR_WRAP_EP_5 (W) */
#define RBA_REG_CIFMIEP_ISR_WRAP_EP_5_POS                                  RBA_REG_CIFMIEP_UL(18)
#define RBA_REG_CIFMIEP_ISR_WRAP_EP_5_LEN                                  RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_ISR_MBLK_LINE_EP_5 (W) */
#define RBA_REG_CIFMIEP_ISR_MBLK_LINE_EP_5_POS                             RBA_REG_CIFMIEP_UL(19)
#define RBA_REG_CIFMIEP_ISR_MBLK_LINE_EP_5_LEN                             RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_1_CTRL_EP_ENABLE (RW) */
#define RBA_REG_CIFMIEP_1_CTRL_EP_ENABLE_POS                               RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_1_CTRL_EP_ENABLE_LEN                               RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_1_CTRL_BYTE_SWAP (RW) */
#define RBA_REG_CIFMIEP_1_CTRL_BYTE_SWAP_POS                               RBA_REG_CIFMIEP_UL(7)
#define RBA_REG_CIFMIEP_1_CTRL_BYTE_SWAP_LEN                               RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_1_CTRL_INIT_BASE_EN (RW) */
#define RBA_REG_CIFMIEP_1_CTRL_INIT_BASE_EN_POS                            RBA_REG_CIFMIEP_UL(20)
#define RBA_REG_CIFMIEP_1_CTRL_INIT_BASE_EN_LEN                            RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_1_CTRL_INIT_OFFSET_EN (RW) */
#define RBA_REG_CIFMIEP_1_CTRL_INIT_OFFSET_EN_POS                          RBA_REG_CIFMIEP_UL(21)
#define RBA_REG_CIFMIEP_1_CTRL_INIT_OFFSET_EN_LEN                          RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_1_CTRL_EP_WRITE_FORMAT (RW) */
#define RBA_REG_CIFMIEP_1_CTRL_EP_WRITE_FORMAT_POS                         RBA_REG_CIFMIEP_UL(22)
#define RBA_REG_CIFMIEP_1_CTRL_EP_WRITE_FORMAT_LEN                         RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_1_INIT_MI_EP_SKIP (W) */
#define RBA_REG_CIFMIEP_1_INIT_MI_EP_SKIP_POS                              RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_1_INIT_MI_EP_SKIP_LEN                              RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_1_INIT_MI_EP_CFG_UPD (W) */
#define RBA_REG_CIFMIEP_1_INIT_MI_EP_CFG_UPD_POS                           RBA_REG_CIFMIEP_UL(4)
#define RBA_REG_CIFMIEP_1_INIT_MI_EP_CFG_UPD_LEN                           RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_1_BASE_AD_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_1_BASE_AD_INIT_FIXED_TO_00_POS                     RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_1_BASE_AD_INIT_FIXED_TO_00_LEN                     RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_1_BASE_AD_INIT_EP_BASE_AD_INIT (RW) */
#define RBA_REG_CIFMIEP_1_BASE_AD_INIT_EP_BASE_AD_INIT_POS                 RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_1_BASE_AD_INIT_EP_BASE_AD_INIT_LEN                 RBA_REG_CIFMIEP_UL(30)

/* RBA_REG_CIFMIEP_1_SIZE_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_1_SIZE_INIT_FIXED_TO_00_POS                        RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_1_SIZE_INIT_FIXED_TO_00_LEN                        RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_1_SIZE_INIT_EP_SIZE_INIT (RW) */
#define RBA_REG_CIFMIEP_1_SIZE_INIT_EP_SIZE_INIT_POS                       RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_1_SIZE_INIT_EP_SIZE_INIT_LEN                       RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_1_OFFS_CNT_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_1_OFFS_CNT_INIT_FIXED_TO_00_POS                    RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_1_OFFS_CNT_INIT_FIXED_TO_00_LEN                    RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_1_OFFS_CNT_INIT_EP_OFFS_CNT_INIT (RW) */
#define RBA_REG_CIFMIEP_1_OFFS_CNT_INIT_EP_OFFS_CNT_INIT_POS               RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_1_OFFS_CNT_INIT_EP_OFFS_CNT_INIT_LEN               RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_1_OFFS_CNT_START_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_1_OFFS_CNT_START_FIXED_TO_00_POS                   RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_1_OFFS_CNT_START_FIXED_TO_00_LEN                   RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_1_OFFS_CNT_START_EP_OFFS_CNT_START (R) */
#define RBA_REG_CIFMIEP_1_OFFS_CNT_START_EP_OFFS_CNT_START_POS             RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_1_OFFS_CNT_START_EP_OFFS_CNT_START_LEN             RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_1_IRQ_OFFS_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_1_IRQ_OFFS_INIT_FIXED_TO_00_POS                    RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_1_IRQ_OFFS_INIT_FIXED_TO_00_LEN                    RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_1_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT (RW) */
#define RBA_REG_CIFMIEP_1_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT_POS               RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_1_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT_LEN               RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_1_CTRL_SHD_EP_ENABLE_IN (R) */
#define RBA_REG_CIFMIEP_1_CTRL_SHD_EP_ENABLE_IN_POS                        RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_1_CTRL_SHD_EP_ENABLE_IN_LEN                        RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_1_CTRL_SHD_EP_ENABLE_OUT (R) */
#define RBA_REG_CIFMIEP_1_CTRL_SHD_EP_ENABLE_OUT_POS                       RBA_REG_CIFMIEP_UL(16)
#define RBA_REG_CIFMIEP_1_CTRL_SHD_EP_ENABLE_OUT_LEN                       RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_1_BASE_AD_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_1_BASE_AD_SHD_FIXED_TO_00_POS                      RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_1_BASE_AD_SHD_FIXED_TO_00_LEN                      RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_1_BASE_AD_SHD_EP_BASE_AD (R) */
#define RBA_REG_CIFMIEP_1_BASE_AD_SHD_EP_BASE_AD_POS                       RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_1_BASE_AD_SHD_EP_BASE_AD_LEN                       RBA_REG_CIFMIEP_UL(30)

/* RBA_REG_CIFMIEP_1_SIZE_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_1_SIZE_SHD_FIXED_TO_00_POS                         RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_1_SIZE_SHD_FIXED_TO_00_LEN                         RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_1_SIZE_SHD_EP_SIZE (R) */
#define RBA_REG_CIFMIEP_1_SIZE_SHD_EP_SIZE_POS                             RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_1_SIZE_SHD_EP_SIZE_LEN                             RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_1_OFFS_CNT_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_1_OFFS_CNT_SHD_FIXED_TO_00_POS                     RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_1_OFFS_CNT_SHD_FIXED_TO_00_LEN                     RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_1_OFFS_CNT_SHD_EP_OFFS_CNT (R) */
#define RBA_REG_CIFMIEP_1_OFFS_CNT_SHD_EP_OFFS_CNT_POS                     RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_1_OFFS_CNT_SHD_EP_OFFS_CNT_LEN                     RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_1_IRQ_OFFS_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_1_IRQ_OFFS_SHD_FIXED_TO_00_POS                     RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_1_IRQ_OFFS_SHD_FIXED_TO_00_LEN                     RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_1_IRQ_OFFS_SHD_EP_IRQ_OFFS (R) */
#define RBA_REG_CIFMIEP_1_IRQ_OFFS_SHD_EP_IRQ_OFFS_POS                     RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_1_IRQ_OFFS_SHD_EP_IRQ_OFFS_LEN                     RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_2_CTRL_EP_ENABLE (RW) */
#define RBA_REG_CIFMIEP_2_CTRL_EP_ENABLE_POS                               RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_2_CTRL_EP_ENABLE_LEN                               RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_2_CTRL_BYTE_SWAP (RW) */
#define RBA_REG_CIFMIEP_2_CTRL_BYTE_SWAP_POS                               RBA_REG_CIFMIEP_UL(7)
#define RBA_REG_CIFMIEP_2_CTRL_BYTE_SWAP_LEN                               RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_2_CTRL_INIT_BASE_EN (RW) */
#define RBA_REG_CIFMIEP_2_CTRL_INIT_BASE_EN_POS                            RBA_REG_CIFMIEP_UL(20)
#define RBA_REG_CIFMIEP_2_CTRL_INIT_BASE_EN_LEN                            RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_2_CTRL_INIT_OFFSET_EN (RW) */
#define RBA_REG_CIFMIEP_2_CTRL_INIT_OFFSET_EN_POS                          RBA_REG_CIFMIEP_UL(21)
#define RBA_REG_CIFMIEP_2_CTRL_INIT_OFFSET_EN_LEN                          RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_2_CTRL_EP_WRITE_FORMAT (RW) */
#define RBA_REG_CIFMIEP_2_CTRL_EP_WRITE_FORMAT_POS                         RBA_REG_CIFMIEP_UL(22)
#define RBA_REG_CIFMIEP_2_CTRL_EP_WRITE_FORMAT_LEN                         RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_2_INIT_MI_EP_SKIP (W) */
#define RBA_REG_CIFMIEP_2_INIT_MI_EP_SKIP_POS                              RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_2_INIT_MI_EP_SKIP_LEN                              RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_2_INIT_MI_EP_CFG_UPD (W) */
#define RBA_REG_CIFMIEP_2_INIT_MI_EP_CFG_UPD_POS                           RBA_REG_CIFMIEP_UL(4)
#define RBA_REG_CIFMIEP_2_INIT_MI_EP_CFG_UPD_LEN                           RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_2_BASE_AD_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_2_BASE_AD_INIT_FIXED_TO_00_POS                     RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_2_BASE_AD_INIT_FIXED_TO_00_LEN                     RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_2_BASE_AD_INIT_EP_BASE_AD_INIT (RW) */
#define RBA_REG_CIFMIEP_2_BASE_AD_INIT_EP_BASE_AD_INIT_POS                 RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_2_BASE_AD_INIT_EP_BASE_AD_INIT_LEN                 RBA_REG_CIFMIEP_UL(30)

/* RBA_REG_CIFMIEP_2_SIZE_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_2_SIZE_INIT_FIXED_TO_00_POS                        RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_2_SIZE_INIT_FIXED_TO_00_LEN                        RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_2_SIZE_INIT_EP_SIZE_INIT (RW) */
#define RBA_REG_CIFMIEP_2_SIZE_INIT_EP_SIZE_INIT_POS                       RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_2_SIZE_INIT_EP_SIZE_INIT_LEN                       RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_2_OFFS_CNT_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_2_OFFS_CNT_INIT_FIXED_TO_00_POS                    RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_2_OFFS_CNT_INIT_FIXED_TO_00_LEN                    RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_2_OFFS_CNT_INIT_EP_OFFS_CNT_INIT (RW) */
#define RBA_REG_CIFMIEP_2_OFFS_CNT_INIT_EP_OFFS_CNT_INIT_POS               RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_2_OFFS_CNT_INIT_EP_OFFS_CNT_INIT_LEN               RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_2_OFFS_CNT_START_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_2_OFFS_CNT_START_FIXED_TO_00_POS                   RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_2_OFFS_CNT_START_FIXED_TO_00_LEN                   RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_2_OFFS_CNT_START_EP_OFFS_CNT_START (R) */
#define RBA_REG_CIFMIEP_2_OFFS_CNT_START_EP_OFFS_CNT_START_POS             RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_2_OFFS_CNT_START_EP_OFFS_CNT_START_LEN             RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_2_IRQ_OFFS_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_2_IRQ_OFFS_INIT_FIXED_TO_00_POS                    RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_2_IRQ_OFFS_INIT_FIXED_TO_00_LEN                    RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_2_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT (RW) */
#define RBA_REG_CIFMIEP_2_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT_POS               RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_2_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT_LEN               RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_2_CTRL_SHD_EP_ENABLE_IN (R) */
#define RBA_REG_CIFMIEP_2_CTRL_SHD_EP_ENABLE_IN_POS                        RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_2_CTRL_SHD_EP_ENABLE_IN_LEN                        RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_2_CTRL_SHD_EP_ENABLE_OUT (R) */
#define RBA_REG_CIFMIEP_2_CTRL_SHD_EP_ENABLE_OUT_POS                       RBA_REG_CIFMIEP_UL(16)
#define RBA_REG_CIFMIEP_2_CTRL_SHD_EP_ENABLE_OUT_LEN                       RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_2_BASE_AD_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_2_BASE_AD_SHD_FIXED_TO_00_POS                      RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_2_BASE_AD_SHD_FIXED_TO_00_LEN                      RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_2_BASE_AD_SHD_EP_BASE_AD (R) */
#define RBA_REG_CIFMIEP_2_BASE_AD_SHD_EP_BASE_AD_POS                       RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_2_BASE_AD_SHD_EP_BASE_AD_LEN                       RBA_REG_CIFMIEP_UL(30)

/* RBA_REG_CIFMIEP_2_SIZE_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_2_SIZE_SHD_FIXED_TO_00_POS                         RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_2_SIZE_SHD_FIXED_TO_00_LEN                         RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_2_SIZE_SHD_EP_SIZE (R) */
#define RBA_REG_CIFMIEP_2_SIZE_SHD_EP_SIZE_POS                             RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_2_SIZE_SHD_EP_SIZE_LEN                             RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_2_OFFS_CNT_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_2_OFFS_CNT_SHD_FIXED_TO_00_POS                     RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_2_OFFS_CNT_SHD_FIXED_TO_00_LEN                     RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_2_OFFS_CNT_SHD_EP_OFFS_CNT (R) */
#define RBA_REG_CIFMIEP_2_OFFS_CNT_SHD_EP_OFFS_CNT_POS                     RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_2_OFFS_CNT_SHD_EP_OFFS_CNT_LEN                     RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_2_IRQ_OFFS_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_2_IRQ_OFFS_SHD_FIXED_TO_00_POS                     RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_2_IRQ_OFFS_SHD_FIXED_TO_00_LEN                     RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_2_IRQ_OFFS_SHD_EP_IRQ_OFFS (R) */
#define RBA_REG_CIFMIEP_2_IRQ_OFFS_SHD_EP_IRQ_OFFS_POS                     RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_2_IRQ_OFFS_SHD_EP_IRQ_OFFS_LEN                     RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_3_CTRL_EP_ENABLE (RW) */
#define RBA_REG_CIFMIEP_3_CTRL_EP_ENABLE_POS                               RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_3_CTRL_EP_ENABLE_LEN                               RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_3_CTRL_BYTE_SWAP (RW) */
#define RBA_REG_CIFMIEP_3_CTRL_BYTE_SWAP_POS                               RBA_REG_CIFMIEP_UL(7)
#define RBA_REG_CIFMIEP_3_CTRL_BYTE_SWAP_LEN                               RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_3_CTRL_INIT_BASE_EN (RW) */
#define RBA_REG_CIFMIEP_3_CTRL_INIT_BASE_EN_POS                            RBA_REG_CIFMIEP_UL(20)
#define RBA_REG_CIFMIEP_3_CTRL_INIT_BASE_EN_LEN                            RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_3_CTRL_INIT_OFFSET_EN (RW) */
#define RBA_REG_CIFMIEP_3_CTRL_INIT_OFFSET_EN_POS                          RBA_REG_CIFMIEP_UL(21)
#define RBA_REG_CIFMIEP_3_CTRL_INIT_OFFSET_EN_LEN                          RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_3_CTRL_EP_WRITE_FORMAT (RW) */
#define RBA_REG_CIFMIEP_3_CTRL_EP_WRITE_FORMAT_POS                         RBA_REG_CIFMIEP_UL(22)
#define RBA_REG_CIFMIEP_3_CTRL_EP_WRITE_FORMAT_LEN                         RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_3_INIT_MI_EP_SKIP (W) */
#define RBA_REG_CIFMIEP_3_INIT_MI_EP_SKIP_POS                              RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_3_INIT_MI_EP_SKIP_LEN                              RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_3_INIT_MI_EP_CFG_UPD (W) */
#define RBA_REG_CIFMIEP_3_INIT_MI_EP_CFG_UPD_POS                           RBA_REG_CIFMIEP_UL(4)
#define RBA_REG_CIFMIEP_3_INIT_MI_EP_CFG_UPD_LEN                           RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_3_BASE_AD_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_3_BASE_AD_INIT_FIXED_TO_00_POS                     RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_3_BASE_AD_INIT_FIXED_TO_00_LEN                     RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_3_BASE_AD_INIT_EP_BASE_AD_INIT (RW) */
#define RBA_REG_CIFMIEP_3_BASE_AD_INIT_EP_BASE_AD_INIT_POS                 RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_3_BASE_AD_INIT_EP_BASE_AD_INIT_LEN                 RBA_REG_CIFMIEP_UL(30)

/* RBA_REG_CIFMIEP_3_SIZE_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_3_SIZE_INIT_FIXED_TO_00_POS                        RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_3_SIZE_INIT_FIXED_TO_00_LEN                        RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_3_SIZE_INIT_EP_SIZE_INIT (RW) */
#define RBA_REG_CIFMIEP_3_SIZE_INIT_EP_SIZE_INIT_POS                       RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_3_SIZE_INIT_EP_SIZE_INIT_LEN                       RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_3_OFFS_CNT_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_3_OFFS_CNT_INIT_FIXED_TO_00_POS                    RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_3_OFFS_CNT_INIT_FIXED_TO_00_LEN                    RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_3_OFFS_CNT_INIT_EP_OFFS_CNT_INIT (RW) */
#define RBA_REG_CIFMIEP_3_OFFS_CNT_INIT_EP_OFFS_CNT_INIT_POS               RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_3_OFFS_CNT_INIT_EP_OFFS_CNT_INIT_LEN               RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_3_OFFS_CNT_START_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_3_OFFS_CNT_START_FIXED_TO_00_POS                   RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_3_OFFS_CNT_START_FIXED_TO_00_LEN                   RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_3_OFFS_CNT_START_EP_OFFS_CNT_START (R) */
#define RBA_REG_CIFMIEP_3_OFFS_CNT_START_EP_OFFS_CNT_START_POS             RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_3_OFFS_CNT_START_EP_OFFS_CNT_START_LEN             RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_3_IRQ_OFFS_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_3_IRQ_OFFS_INIT_FIXED_TO_00_POS                    RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_3_IRQ_OFFS_INIT_FIXED_TO_00_LEN                    RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_3_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT (RW) */
#define RBA_REG_CIFMIEP_3_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT_POS               RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_3_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT_LEN               RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_3_CTRL_SHD_EP_ENABLE_IN (R) */
#define RBA_REG_CIFMIEP_3_CTRL_SHD_EP_ENABLE_IN_POS                        RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_3_CTRL_SHD_EP_ENABLE_IN_LEN                        RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_3_CTRL_SHD_EP_ENABLE_OUT (R) */
#define RBA_REG_CIFMIEP_3_CTRL_SHD_EP_ENABLE_OUT_POS                       RBA_REG_CIFMIEP_UL(16)
#define RBA_REG_CIFMIEP_3_CTRL_SHD_EP_ENABLE_OUT_LEN                       RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_3_BASE_AD_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_3_BASE_AD_SHD_FIXED_TO_00_POS                      RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_3_BASE_AD_SHD_FIXED_TO_00_LEN                      RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_3_BASE_AD_SHD_EP_BASE_AD (R) */
#define RBA_REG_CIFMIEP_3_BASE_AD_SHD_EP_BASE_AD_POS                       RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_3_BASE_AD_SHD_EP_BASE_AD_LEN                       RBA_REG_CIFMIEP_UL(30)

/* RBA_REG_CIFMIEP_3_SIZE_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_3_SIZE_SHD_FIXED_TO_00_POS                         RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_3_SIZE_SHD_FIXED_TO_00_LEN                         RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_3_SIZE_SHD_EP_SIZE (R) */
#define RBA_REG_CIFMIEP_3_SIZE_SHD_EP_SIZE_POS                             RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_3_SIZE_SHD_EP_SIZE_LEN                             RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_3_OFFS_CNT_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_3_OFFS_CNT_SHD_FIXED_TO_00_POS                     RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_3_OFFS_CNT_SHD_FIXED_TO_00_LEN                     RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_3_OFFS_CNT_SHD_EP_OFFS_CNT (R) */
#define RBA_REG_CIFMIEP_3_OFFS_CNT_SHD_EP_OFFS_CNT_POS                     RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_3_OFFS_CNT_SHD_EP_OFFS_CNT_LEN                     RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_3_IRQ_OFFS_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_3_IRQ_OFFS_SHD_FIXED_TO_00_POS                     RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_3_IRQ_OFFS_SHD_FIXED_TO_00_LEN                     RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_3_IRQ_OFFS_SHD_EP_IRQ_OFFS (R) */
#define RBA_REG_CIFMIEP_3_IRQ_OFFS_SHD_EP_IRQ_OFFS_POS                     RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_3_IRQ_OFFS_SHD_EP_IRQ_OFFS_LEN                     RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_4_CTRL_EP_ENABLE (RW) */
#define RBA_REG_CIFMIEP_4_CTRL_EP_ENABLE_POS                               RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_4_CTRL_EP_ENABLE_LEN                               RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_4_CTRL_BYTE_SWAP (RW) */
#define RBA_REG_CIFMIEP_4_CTRL_BYTE_SWAP_POS                               RBA_REG_CIFMIEP_UL(7)
#define RBA_REG_CIFMIEP_4_CTRL_BYTE_SWAP_LEN                               RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_4_CTRL_INIT_BASE_EN (RW) */
#define RBA_REG_CIFMIEP_4_CTRL_INIT_BASE_EN_POS                            RBA_REG_CIFMIEP_UL(20)
#define RBA_REG_CIFMIEP_4_CTRL_INIT_BASE_EN_LEN                            RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_4_CTRL_INIT_OFFSET_EN (RW) */
#define RBA_REG_CIFMIEP_4_CTRL_INIT_OFFSET_EN_POS                          RBA_REG_CIFMIEP_UL(21)
#define RBA_REG_CIFMIEP_4_CTRL_INIT_OFFSET_EN_LEN                          RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_4_CTRL_EP_WRITE_FORMAT (RW) */
#define RBA_REG_CIFMIEP_4_CTRL_EP_WRITE_FORMAT_POS                         RBA_REG_CIFMIEP_UL(22)
#define RBA_REG_CIFMIEP_4_CTRL_EP_WRITE_FORMAT_LEN                         RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_4_INIT_MI_EP_SKIP (W) */
#define RBA_REG_CIFMIEP_4_INIT_MI_EP_SKIP_POS                              RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_4_INIT_MI_EP_SKIP_LEN                              RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_4_INIT_MI_EP_CFG_UPD (W) */
#define RBA_REG_CIFMIEP_4_INIT_MI_EP_CFG_UPD_POS                           RBA_REG_CIFMIEP_UL(4)
#define RBA_REG_CIFMIEP_4_INIT_MI_EP_CFG_UPD_LEN                           RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_4_BASE_AD_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_4_BASE_AD_INIT_FIXED_TO_00_POS                     RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_4_BASE_AD_INIT_FIXED_TO_00_LEN                     RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_4_BASE_AD_INIT_EP_BASE_AD_INIT (RW) */
#define RBA_REG_CIFMIEP_4_BASE_AD_INIT_EP_BASE_AD_INIT_POS                 RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_4_BASE_AD_INIT_EP_BASE_AD_INIT_LEN                 RBA_REG_CIFMIEP_UL(30)

/* RBA_REG_CIFMIEP_4_SIZE_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_4_SIZE_INIT_FIXED_TO_00_POS                        RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_4_SIZE_INIT_FIXED_TO_00_LEN                        RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_4_SIZE_INIT_EP_SIZE_INIT (RW) */
#define RBA_REG_CIFMIEP_4_SIZE_INIT_EP_SIZE_INIT_POS                       RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_4_SIZE_INIT_EP_SIZE_INIT_LEN                       RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_4_OFFS_CNT_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_4_OFFS_CNT_INIT_FIXED_TO_00_POS                    RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_4_OFFS_CNT_INIT_FIXED_TO_00_LEN                    RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_4_OFFS_CNT_INIT_EP_OFFS_CNT_INIT (RW) */
#define RBA_REG_CIFMIEP_4_OFFS_CNT_INIT_EP_OFFS_CNT_INIT_POS               RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_4_OFFS_CNT_INIT_EP_OFFS_CNT_INIT_LEN               RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_4_OFFS_CNT_START_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_4_OFFS_CNT_START_FIXED_TO_00_POS                   RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_4_OFFS_CNT_START_FIXED_TO_00_LEN                   RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_4_OFFS_CNT_START_EP_OFFS_CNT_START (R) */
#define RBA_REG_CIFMIEP_4_OFFS_CNT_START_EP_OFFS_CNT_START_POS             RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_4_OFFS_CNT_START_EP_OFFS_CNT_START_LEN             RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_4_IRQ_OFFS_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_4_IRQ_OFFS_INIT_FIXED_TO_00_POS                    RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_4_IRQ_OFFS_INIT_FIXED_TO_00_LEN                    RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_4_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT (RW) */
#define RBA_REG_CIFMIEP_4_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT_POS               RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_4_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT_LEN               RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_4_CTRL_SHD_EP_ENABLE_IN (R) */
#define RBA_REG_CIFMIEP_4_CTRL_SHD_EP_ENABLE_IN_POS                        RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_4_CTRL_SHD_EP_ENABLE_IN_LEN                        RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_4_CTRL_SHD_EP_ENABLE_OUT (R) */
#define RBA_REG_CIFMIEP_4_CTRL_SHD_EP_ENABLE_OUT_POS                       RBA_REG_CIFMIEP_UL(16)
#define RBA_REG_CIFMIEP_4_CTRL_SHD_EP_ENABLE_OUT_LEN                       RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_4_BASE_AD_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_4_BASE_AD_SHD_FIXED_TO_00_POS                      RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_4_BASE_AD_SHD_FIXED_TO_00_LEN                      RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_4_BASE_AD_SHD_EP_BASE_AD (R) */
#define RBA_REG_CIFMIEP_4_BASE_AD_SHD_EP_BASE_AD_POS                       RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_4_BASE_AD_SHD_EP_BASE_AD_LEN                       RBA_REG_CIFMIEP_UL(30)

/* RBA_REG_CIFMIEP_4_SIZE_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_4_SIZE_SHD_FIXED_TO_00_POS                         RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_4_SIZE_SHD_FIXED_TO_00_LEN                         RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_4_SIZE_SHD_EP_SIZE (R) */
#define RBA_REG_CIFMIEP_4_SIZE_SHD_EP_SIZE_POS                             RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_4_SIZE_SHD_EP_SIZE_LEN                             RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_4_OFFS_CNT_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_4_OFFS_CNT_SHD_FIXED_TO_00_POS                     RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_4_OFFS_CNT_SHD_FIXED_TO_00_LEN                     RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_4_OFFS_CNT_SHD_EP_OFFS_CNT (R) */
#define RBA_REG_CIFMIEP_4_OFFS_CNT_SHD_EP_OFFS_CNT_POS                     RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_4_OFFS_CNT_SHD_EP_OFFS_CNT_LEN                     RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_4_IRQ_OFFS_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_4_IRQ_OFFS_SHD_FIXED_TO_00_POS                     RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_4_IRQ_OFFS_SHD_FIXED_TO_00_LEN                     RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_4_IRQ_OFFS_SHD_EP_IRQ_OFFS (R) */
#define RBA_REG_CIFMIEP_4_IRQ_OFFS_SHD_EP_IRQ_OFFS_POS                     RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_4_IRQ_OFFS_SHD_EP_IRQ_OFFS_LEN                     RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_5_CTRL_EP_ENABLE (RW) */
#define RBA_REG_CIFMIEP_5_CTRL_EP_ENABLE_POS                               RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_5_CTRL_EP_ENABLE_LEN                               RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_5_CTRL_BYTE_SWAP (RW) */
#define RBA_REG_CIFMIEP_5_CTRL_BYTE_SWAP_POS                               RBA_REG_CIFMIEP_UL(7)
#define RBA_REG_CIFMIEP_5_CTRL_BYTE_SWAP_LEN                               RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_5_CTRL_INIT_BASE_EN (RW) */
#define RBA_REG_CIFMIEP_5_CTRL_INIT_BASE_EN_POS                            RBA_REG_CIFMIEP_UL(20)
#define RBA_REG_CIFMIEP_5_CTRL_INIT_BASE_EN_LEN                            RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_5_CTRL_INIT_OFFSET_EN (RW) */
#define RBA_REG_CIFMIEP_5_CTRL_INIT_OFFSET_EN_POS                          RBA_REG_CIFMIEP_UL(21)
#define RBA_REG_CIFMIEP_5_CTRL_INIT_OFFSET_EN_LEN                          RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_5_CTRL_EP_WRITE_FORMAT (RW) */
#define RBA_REG_CIFMIEP_5_CTRL_EP_WRITE_FORMAT_POS                         RBA_REG_CIFMIEP_UL(22)
#define RBA_REG_CIFMIEP_5_CTRL_EP_WRITE_FORMAT_LEN                         RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_5_INIT_MI_EP_SKIP (W) */
#define RBA_REG_CIFMIEP_5_INIT_MI_EP_SKIP_POS                              RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_5_INIT_MI_EP_SKIP_LEN                              RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_5_INIT_MI_EP_CFG_UPD (W) */
#define RBA_REG_CIFMIEP_5_INIT_MI_EP_CFG_UPD_POS                           RBA_REG_CIFMIEP_UL(4)
#define RBA_REG_CIFMIEP_5_INIT_MI_EP_CFG_UPD_LEN                           RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_5_BASE_AD_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_5_BASE_AD_INIT_FIXED_TO_00_POS                     RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_5_BASE_AD_INIT_FIXED_TO_00_LEN                     RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_5_BASE_AD_INIT_EP_BASE_AD_INIT (RW) */
#define RBA_REG_CIFMIEP_5_BASE_AD_INIT_EP_BASE_AD_INIT_POS                 RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_5_BASE_AD_INIT_EP_BASE_AD_INIT_LEN                 RBA_REG_CIFMIEP_UL(30)

/* RBA_REG_CIFMIEP_5_SIZE_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_5_SIZE_INIT_FIXED_TO_00_POS                        RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_5_SIZE_INIT_FIXED_TO_00_LEN                        RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_5_SIZE_INIT_EP_SIZE_INIT (RW) */
#define RBA_REG_CIFMIEP_5_SIZE_INIT_EP_SIZE_INIT_POS                       RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_5_SIZE_INIT_EP_SIZE_INIT_LEN                       RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_5_OFFS_CNT_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_5_OFFS_CNT_INIT_FIXED_TO_00_POS                    RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_5_OFFS_CNT_INIT_FIXED_TO_00_LEN                    RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_5_OFFS_CNT_INIT_EP_OFFS_CNT_INIT (RW) */
#define RBA_REG_CIFMIEP_5_OFFS_CNT_INIT_EP_OFFS_CNT_INIT_POS               RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_5_OFFS_CNT_INIT_EP_OFFS_CNT_INIT_LEN               RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_5_OFFS_CNT_START_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_5_OFFS_CNT_START_FIXED_TO_00_POS                   RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_5_OFFS_CNT_START_FIXED_TO_00_LEN                   RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_5_OFFS_CNT_START_EP_OFFS_CNT_START (R) */
#define RBA_REG_CIFMIEP_5_OFFS_CNT_START_EP_OFFS_CNT_START_POS             RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_5_OFFS_CNT_START_EP_OFFS_CNT_START_LEN             RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_5_IRQ_OFFS_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_5_IRQ_OFFS_INIT_FIXED_TO_00_POS                    RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_5_IRQ_OFFS_INIT_FIXED_TO_00_LEN                    RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_5_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT (RW) */
#define RBA_REG_CIFMIEP_5_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT_POS               RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_5_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT_LEN               RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_5_CTRL_SHD_EP_ENABLE_IN (R) */
#define RBA_REG_CIFMIEP_5_CTRL_SHD_EP_ENABLE_IN_POS                        RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_5_CTRL_SHD_EP_ENABLE_IN_LEN                        RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_5_CTRL_SHD_EP_ENABLE_OUT (R) */
#define RBA_REG_CIFMIEP_5_CTRL_SHD_EP_ENABLE_OUT_POS                       RBA_REG_CIFMIEP_UL(16)
#define RBA_REG_CIFMIEP_5_CTRL_SHD_EP_ENABLE_OUT_LEN                       RBA_REG_CIFMIEP_UL(1)

/* RBA_REG_CIFMIEP_5_BASE_AD_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_5_BASE_AD_SHD_FIXED_TO_00_POS                      RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_5_BASE_AD_SHD_FIXED_TO_00_LEN                      RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_5_BASE_AD_SHD_EP_BASE_AD (R) */
#define RBA_REG_CIFMIEP_5_BASE_AD_SHD_EP_BASE_AD_POS                       RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_5_BASE_AD_SHD_EP_BASE_AD_LEN                       RBA_REG_CIFMIEP_UL(30)

/* RBA_REG_CIFMIEP_5_SIZE_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_5_SIZE_SHD_FIXED_TO_00_POS                         RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_5_SIZE_SHD_FIXED_TO_00_LEN                         RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_5_SIZE_SHD_EP_SIZE (R) */
#define RBA_REG_CIFMIEP_5_SIZE_SHD_EP_SIZE_POS                             RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_5_SIZE_SHD_EP_SIZE_LEN                             RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_5_OFFS_CNT_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_5_OFFS_CNT_SHD_FIXED_TO_00_POS                     RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_5_OFFS_CNT_SHD_FIXED_TO_00_LEN                     RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_5_OFFS_CNT_SHD_EP_OFFS_CNT (R) */
#define RBA_REG_CIFMIEP_5_OFFS_CNT_SHD_EP_OFFS_CNT_POS                     RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_5_OFFS_CNT_SHD_EP_OFFS_CNT_LEN                     RBA_REG_CIFMIEP_UL(22)

/* RBA_REG_CIFMIEP_5_IRQ_OFFS_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMIEP_5_IRQ_OFFS_SHD_FIXED_TO_00_POS                     RBA_REG_CIFMIEP_UL(0)
#define RBA_REG_CIFMIEP_5_IRQ_OFFS_SHD_FIXED_TO_00_LEN                     RBA_REG_CIFMIEP_UL(2)

/* RBA_REG_CIFMIEP_5_IRQ_OFFS_SHD_EP_IRQ_OFFS (R) */
#define RBA_REG_CIFMIEP_5_IRQ_OFFS_SHD_EP_IRQ_OFFS_POS                     RBA_REG_CIFMIEP_UL(2)
#define RBA_REG_CIFMIEP_5_IRQ_OFFS_SHD_EP_IRQ_OFFS_LEN                     RBA_REG_CIFMIEP_UL(22)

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
