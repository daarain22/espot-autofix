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

 #ifndef RBA_CIFMI_IFX_DEV4B_H
 #define RBA_CIFMI_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_CIFMI_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module CIFMI on TC29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CTRL;                                            //[0xF00E3400] : Memory Interface Global Control Register
    volatile uint32 INIT;                                            //[0xF00E3404] : Memory Interface Control Register For Address Init And Skip Function Register
    volatile uint32 MP_Y_BASE_AD_INIT;                               //[0xF00E3408] : Memory Interface Base Address For Main Picture Y Component, JPEG or RAW Data Register
    volatile uint32 MP_Y_SIZE_INIT;                                  //[0xF00E340C] : Memory Interface Size of main picture Y component, JPEG or RAW data Register
    volatile uint32 MP_Y_OFFS_CNT_INIT;                              //[0xF00E3410] : Memory Interface Offset Counter Init Value For Main Picture Y, JPEG or RAW Data Register
    volatile uint32 MP_Y_OFFS_CNT_START;                             //[0xF00E3414] : Memory Interface Offset Counter Start Value For Main Picture Y, JPEG or RAW Data Register
    volatile uint32 MP_Y_IRQ_OFFS_INIT;                              //[0xF00E3418] : Memory Interface Fill Level Interrupt Offset Value For Main Picture Y, JPEG or RAW Data Register
    volatile uint32 MP_CB_BASE_AD_INIT;                              //[0xF00E341C] : Memory Interface Base Address For Main Picture Cb Component Ring Buffer Register
    volatile uint32 MP_CB_SIZE_INIT;                                 //[0xF00E3420] : Memory Interface Size Of Main Picture Cb Component Ring Buffer Register
    volatile uint32 MP_CB_OFFS_CNT_INIT;                             //[0xF00E3424] : Memory Interface Offset Counter Init Value For Main Picture Cb Component Ring Buffer Register
    volatile uint32 MP_CB_OFFS_CNT_START;                            //[0xF00E3428] : Memory Interface Offset Counter Start Value For Main Picture Cb Component Ring Buffer Register
    volatile uint32 MP_CR_BASE_AD_INIT;                              //[0xF00E342C] : Memory Interface Base Address For Main Picture Cr Component Ring Buffer Register
    volatile uint32 MP_CR_SIZE_INIT;                                 //[0xF00E3430] : Memory Interface Size Of Main Picture Cr Component Ring Buffer Register
    volatile uint32 MP_CR_OFFS_CNT_INIT;                             //[0xF00E3434] : Memory Interface Offset Counter Init value For Main Picture Cr Component Ring Buffer Register
    volatile uint32 MP_CR_OFFS_CNT_START;                            //[0xF00E3438] : Memory Interface Offset Counter Start Value For Main Picture Cr Component Ring Buffer Register
    volatile uint32 RESERVED0[13];                                   //[0xF00E343C...0xF00E346F] : reserved space
    volatile uint32 BYTE_CNT;                                        //[0xF00E3470] : Memory Interface Counter Value of JPEG or RAW Data Bytes Register
    volatile uint32 CTRL_SHD;                                        //[0xF00E3474] : Memory Interface Global Control Internal Shadow Register
    volatile uint32 MP_Y_BASE_AD_SHD;                                //[0xF00E3478] : Memory Interface Base Address Shadow Register For Main Picture Y Component, JPEG Register
    volatile uint32 MP_Y_SIZE_SHD;                                   //[0xF00E347C] : Memory Interface Size Shadow Register of Main Picture Y Component,JPEG or RAW Data Register
    volatile uint32 MP_Y_OFFS_CNT_SHD;                               //[0xF00E3480] : Memory Interface Current Offset Counter of Main Picture Y Component JPEG or RAW Register
    volatile uint32 MP_Y_IRQ_OFFS_SHD;                               //[0xF00E3484] : Memory Interface Shadow Register of Fill Level Interrupt Offset Value For Main Picture Y Register
    volatile uint32 MP_CB_BASE_AD_SHD;                               //[0xF00E3488] : Memory Interface Base Address Shadow Register For Main Picture Cb Component Ring Register
    volatile uint32 MP_CB_SIZE_SHD;                                  //[0xF00E348C] : Memory Interface Size Shadow Register Of Main Picture Cb Component Ring Buffer Register
    volatile uint32 MP_CB_OFFS_CNT_SHD;                              //[0xF00E3490] : Memory Interface Current Offset Counter Of Main Picture Cb Component Ring Buffer Register
    volatile uint32 MP_CR_BASE_AD_SHD;                               //[0xF00E3494] : Memory Interface Base Address Shadow Register For Main Picture Cr Component Ring Register
    volatile uint32 MP_CR_SIZE_SHD;                                  //[0xF00E3498] : Memory Interface Size Shadow Register Of Main Picture Cr Component Ring Buffer Register
    volatile uint32 MP_CR_OFFS_CNT_SHD;                              //[0xF00E349C] : Memory Interface Current Offset Counter Of Main Picture Cr Component Ring Buffer Register
    volatile uint32 RESERVED1[22];                                   //[0xF00E34A0...0xF00E34F7] : reserved space
    volatile uint32 IMSC;                                            //[0xF00E34F8] : MI Interrupt Mask '1' interrupt active '0' interrupt masked
    volatile uint32 RIS;                                             //[0xF00E34FC] : MI Raw Interrupt Status Register
    volatile uint32 MIS;                                             //[0xF00E3500] : MI Masked Interrupt Status Registe
    volatile uint32 ICR;                                             //[0xF00E3504] : MI Interrupt Clear Register
    volatile uint32 ISR;                                             //[0xF00E3508] : MI Interrupt Set Register
    volatile uint32 STATUS;                                          //[0xF00E350C] : MI Status Register
    volatile uint32 STATUS_CLR;                                      //[0xF00E3510] : MI Status Clear Register
} rba_Reg_CIFMI_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_CIFMI_tst CIFMI          RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_CIFMI_CTRL_MP_ENABLE (RW) */
#define RBA_REG_CIFMI_CTRL_MP_ENABLE_POS                                   RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_CTRL_MP_ENABLE_LEN                                   RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_CTRL_JPEG_ENABLE (RW) */
#define RBA_REG_CIFMI_CTRL_JPEG_ENABLE_POS                                 RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_CTRL_JPEG_ENABLE_LEN                                 RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_CTRL_RAW_ENABLE (RW) */
#define RBA_REG_CIFMI_CTRL_RAW_ENABLE_POS                                  RBA_REG_CIFMI_UL(3)
#define RBA_REG_CIFMI_CTRL_RAW_ENABLE_LEN                                  RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_CTRL_BYTE_SWAP (RW) */
#define RBA_REG_CIFMI_CTRL_BYTE_SWAP_POS                                   RBA_REG_CIFMI_UL(7)
#define RBA_REG_CIFMI_CTRL_BYTE_SWAP_LEN                                   RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_CTRL_BURST_LEN_LUM (RW) */
#define RBA_REG_CIFMI_CTRL_BURST_LEN_LUM_POS                               RBA_REG_CIFMI_UL(16)
#define RBA_REG_CIFMI_CTRL_BURST_LEN_LUM_LEN                               RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_CTRL_BURST_LEN_CHROM (RW) */
#define RBA_REG_CIFMI_CTRL_BURST_LEN_CHROM_POS                             RBA_REG_CIFMI_UL(18)
#define RBA_REG_CIFMI_CTRL_BURST_LEN_CHROM_LEN                             RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_CTRL_INIT_BASE_EN (RW) */
#define RBA_REG_CIFMI_CTRL_INIT_BASE_EN_POS                                RBA_REG_CIFMI_UL(20)
#define RBA_REG_CIFMI_CTRL_INIT_BASE_EN_LEN                                RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_CTRL_INIT_OFFSET_EN (RW) */
#define RBA_REG_CIFMI_CTRL_INIT_OFFSET_EN_POS                              RBA_REG_CIFMI_UL(21)
#define RBA_REG_CIFMI_CTRL_INIT_OFFSET_EN_LEN                              RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_CTRL_MP_WRITE_FORMAT (RW) */
#define RBA_REG_CIFMI_CTRL_MP_WRITE_FORMAT_POS                             RBA_REG_CIFMI_UL(22)
#define RBA_REG_CIFMI_CTRL_MP_WRITE_FORMAT_LEN                             RBA_REG_CIFMI_UL(2)

/* RBA_REG_CIFMI_INIT_MI_SKIP (W) */
#define RBA_REG_CIFMI_INIT_MI_SKIP_POS                                     RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_INIT_MI_SKIP_LEN                                     RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_INIT_MI_CFG_UPD (W) */
#define RBA_REG_CIFMI_INIT_MI_CFG_UPD_POS                                  RBA_REG_CIFMI_UL(4)
#define RBA_REG_CIFMI_INIT_MI_CFG_UPD_LEN                                  RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_MP_Y_BASE_AD_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMI_MP_Y_BASE_AD_INIT_FIXED_TO_00_POS                    RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_MP_Y_BASE_AD_INIT_FIXED_TO_00_LEN                    RBA_REG_CIFMI_UL(2)

/* RBA_REG_CIFMI_MP_Y_BASE_AD_INIT_MP_Y_BASE_AD_INIT (RW) */
#define RBA_REG_CIFMI_MP_Y_BASE_AD_INIT_MP_Y_BASE_AD_INIT_POS              RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_MP_Y_BASE_AD_INIT_MP_Y_BASE_AD_INIT_LEN              RBA_REG_CIFMI_UL(30)

/* RBA_REG_CIFMI_MP_Y_SIZE_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMI_MP_Y_SIZE_INIT_FIXED_TO_00_POS                       RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_MP_Y_SIZE_INIT_FIXED_TO_00_LEN                       RBA_REG_CIFMI_UL(2)

/* RBA_REG_CIFMI_MP_Y_SIZE_INIT_MP_Y_SIZE_INIT (RW) */
#define RBA_REG_CIFMI_MP_Y_SIZE_INIT_MP_Y_SIZE_INIT_POS                    RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_MP_Y_SIZE_INIT_MP_Y_SIZE_INIT_LEN                    RBA_REG_CIFMI_UL(22)

/* RBA_REG_CIFMI_MP_Y_OFFS_CNT_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMI_MP_Y_OFFS_CNT_INIT_FIXED_TO_00_POS                   RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_MP_Y_OFFS_CNT_INIT_FIXED_TO_00_LEN                   RBA_REG_CIFMI_UL(2)

/* RBA_REG_CIFMI_MP_Y_OFFS_CNT_INIT_MP_Y_OFFS_CNT_INIT (RW) */
#define RBA_REG_CIFMI_MP_Y_OFFS_CNT_INIT_MP_Y_OFFS_CNT_INIT_POS            RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_MP_Y_OFFS_CNT_INIT_MP_Y_OFFS_CNT_INIT_LEN            RBA_REG_CIFMI_UL(22)

/* RBA_REG_CIFMI_MP_Y_OFFS_CNT_START_FIXED_TO_00 (R) */
#define RBA_REG_CIFMI_MP_Y_OFFS_CNT_START_FIXED_TO_00_POS                  RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_MP_Y_OFFS_CNT_START_FIXED_TO_00_LEN                  RBA_REG_CIFMI_UL(2)

/* RBA_REG_CIFMI_MP_Y_OFFS_CNT_START_MP_Y_OFFS_CNT_START (R) */
#define RBA_REG_CIFMI_MP_Y_OFFS_CNT_START_MP_Y_OFFS_CNT_START_POS          RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_MP_Y_OFFS_CNT_START_MP_Y_OFFS_CNT_START_LEN          RBA_REG_CIFMI_UL(22)

/* RBA_REG_CIFMI_MP_Y_IRQ_OFFS_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMI_MP_Y_IRQ_OFFS_INIT_FIXED_TO_00_POS                   RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_MP_Y_IRQ_OFFS_INIT_FIXED_TO_00_LEN                   RBA_REG_CIFMI_UL(2)

/* RBA_REG_CIFMI_MP_Y_IRQ_OFFS_INIT_MP_Y_IRQ_OFFS_INIT (RW) */
#define RBA_REG_CIFMI_MP_Y_IRQ_OFFS_INIT_MP_Y_IRQ_OFFS_INIT_POS            RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_MP_Y_IRQ_OFFS_INIT_MP_Y_IRQ_OFFS_INIT_LEN            RBA_REG_CIFMI_UL(22)

/* RBA_REG_CIFMI_MP_CB_BASE_AD_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMI_MP_CB_BASE_AD_INIT_FIXED_TO_00_POS                   RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_MP_CB_BASE_AD_INIT_FIXED_TO_00_LEN                   RBA_REG_CIFMI_UL(2)

/* RBA_REG_CIFMI_MP_CB_BASE_AD_INIT_MP_CB_BASEAD_INIT (RW) */
#define RBA_REG_CIFMI_MP_CB_BASE_AD_INIT_MP_CB_BASEAD_INIT_POS             RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_MP_CB_BASE_AD_INIT_MP_CB_BASEAD_INIT_LEN             RBA_REG_CIFMI_UL(30)

/* RBA_REG_CIFMI_MP_CB_SIZE_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMI_MP_CB_SIZE_INIT_FIXED_TO_00_POS                      RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_MP_CB_SIZE_INIT_FIXED_TO_00_LEN                      RBA_REG_CIFMI_UL(2)

/* RBA_REG_CIFMI_MP_CB_SIZE_INIT_MP_CB_SIZE_INIT (RW) */
#define RBA_REG_CIFMI_MP_CB_SIZE_INIT_MP_CB_SIZE_INIT_POS                  RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_MP_CB_SIZE_INIT_MP_CB_SIZE_INIT_LEN                  RBA_REG_CIFMI_UL(22)

/* RBA_REG_CIFMI_MP_CB_OFFS_CNT_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMI_MP_CB_OFFS_CNT_INIT_FIXED_TO_00_POS                  RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_MP_CB_OFFS_CNT_INIT_FIXED_TO_00_LEN                  RBA_REG_CIFMI_UL(2)

/* RBA_REG_CIFMI_MP_CB_OFFS_CNT_INIT_MP_CB_OFFS_CNT_INIT (RW) */
#define RBA_REG_CIFMI_MP_CB_OFFS_CNT_INIT_MP_CB_OFFS_CNT_INIT_POS          RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_MP_CB_OFFS_CNT_INIT_MP_CB_OFFS_CNT_INIT_LEN          RBA_REG_CIFMI_UL(22)

/* RBA_REG_CIFMI_MP_CB_OFFS_CNT_START_FIXED_TO_00 (R) */
#define RBA_REG_CIFMI_MP_CB_OFFS_CNT_START_FIXED_TO_00_POS                 RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_MP_CB_OFFS_CNT_START_FIXED_TO_00_LEN                 RBA_REG_CIFMI_UL(2)

/* RBA_REG_CIFMI_MP_CB_OFFS_CNT_START_MP_CB_OFFS_CNT_START (R) */
#define RBA_REG_CIFMI_MP_CB_OFFS_CNT_START_MP_CB_OFFS_CNT_START_POS        RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_MP_CB_OFFS_CNT_START_MP_CB_OFFS_CNT_START_LEN        RBA_REG_CIFMI_UL(22)

/* RBA_REG_CIFMI_MP_CR_BASE_AD_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMI_MP_CR_BASE_AD_INIT_FIXED_TO_00_POS                   RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_MP_CR_BASE_AD_INIT_FIXED_TO_00_LEN                   RBA_REG_CIFMI_UL(2)

/* RBA_REG_CIFMI_MP_CR_BASE_AD_INIT_MP_CR_BASE_AD_INIT (RW) */
#define RBA_REG_CIFMI_MP_CR_BASE_AD_INIT_MP_CR_BASE_AD_INIT_POS            RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_MP_CR_BASE_AD_INIT_MP_CR_BASE_AD_INIT_LEN            RBA_REG_CIFMI_UL(30)

/* RBA_REG_CIFMI_MP_CR_SIZE_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMI_MP_CR_SIZE_INIT_FIXED_TO_00_POS                      RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_MP_CR_SIZE_INIT_FIXED_TO_00_LEN                      RBA_REG_CIFMI_UL(2)

/* RBA_REG_CIFMI_MP_CR_SIZE_INIT_MP_CR_SIZE_INIT (RW) */
#define RBA_REG_CIFMI_MP_CR_SIZE_INIT_MP_CR_SIZE_INIT_POS                  RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_MP_CR_SIZE_INIT_MP_CR_SIZE_INIT_LEN                  RBA_REG_CIFMI_UL(22)

/* RBA_REG_CIFMI_MP_CR_OFFS_CNT_INIT_FIXED_TO_00 (R) */
#define RBA_REG_CIFMI_MP_CR_OFFS_CNT_INIT_FIXED_TO_00_POS                  RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_MP_CR_OFFS_CNT_INIT_FIXED_TO_00_LEN                  RBA_REG_CIFMI_UL(2)

/* RBA_REG_CIFMI_MP_CR_OFFS_CNT_INIT_MP_CR_OFFS_CNT_INIT (RW) */
#define RBA_REG_CIFMI_MP_CR_OFFS_CNT_INIT_MP_CR_OFFS_CNT_INIT_POS          RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_MP_CR_OFFS_CNT_INIT_MP_CR_OFFS_CNT_INIT_LEN          RBA_REG_CIFMI_UL(22)

/* RBA_REG_CIFMI_MP_CR_OFFS_CNT_START_FIXED_TO_00 (R) */
#define RBA_REG_CIFMI_MP_CR_OFFS_CNT_START_FIXED_TO_00_POS                 RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_MP_CR_OFFS_CNT_START_FIXED_TO_00_LEN                 RBA_REG_CIFMI_UL(2)

/* RBA_REG_CIFMI_MP_CR_OFFS_CNT_START_MP_CR_OFFS_CNT_START (R) */
#define RBA_REG_CIFMI_MP_CR_OFFS_CNT_START_MP_CR_OFFS_CNT_START_POS        RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_MP_CR_OFFS_CNT_START_MP_CR_OFFS_CNT_START_LEN        RBA_REG_CIFMI_UL(22)

/* RBA_REG_CIFMI_BYTE_CNT_BYTE_CNT (R) */
#define RBA_REG_CIFMI_BYTE_CNT_BYTE_CNT_POS                                RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_BYTE_CNT_BYTE_CNT_LEN                                RBA_REG_CIFMI_UL(24)

/* RBA_REG_CIFMI_CTRL_SHD_MP_ENABLE_IN (R) */
#define RBA_REG_CIFMI_CTRL_SHD_MP_ENABLE_IN_POS                            RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_CTRL_SHD_MP_ENABLE_IN_LEN                            RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_CTRL_SHD_JPEG_ENABLE_IN (R) */
#define RBA_REG_CIFMI_CTRL_SHD_JPEG_ENABLE_IN_POS                          RBA_REG_CIFMI_UL(4)
#define RBA_REG_CIFMI_CTRL_SHD_JPEG_ENABLE_IN_LEN                          RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_CTRL_SHD_RAW_ENABLE_IN (R) */
#define RBA_REG_CIFMI_CTRL_SHD_RAW_ENABLE_IN_POS                           RBA_REG_CIFMI_UL(5)
#define RBA_REG_CIFMI_CTRL_SHD_RAW_ENABLE_IN_LEN                           RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_CTRL_SHD_MP_ENABLE_OUT (R) */
#define RBA_REG_CIFMI_CTRL_SHD_MP_ENABLE_OUT_POS                           RBA_REG_CIFMI_UL(16)
#define RBA_REG_CIFMI_CTRL_SHD_MP_ENABLE_OUT_LEN                           RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_CTRL_SHD_JPEG_ENABLE_OUT (R) */
#define RBA_REG_CIFMI_CTRL_SHD_JPEG_ENABLE_OUT_POS                         RBA_REG_CIFMI_UL(18)
#define RBA_REG_CIFMI_CTRL_SHD_JPEG_ENABLE_OUT_LEN                         RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_CTRL_SHD_RAW_ENABLE_OUT (R) */
#define RBA_REG_CIFMI_CTRL_SHD_RAW_ENABLE_OUT_POS                          RBA_REG_CIFMI_UL(19)
#define RBA_REG_CIFMI_CTRL_SHD_RAW_ENABLE_OUT_LEN                          RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_MP_Y_BASE_AD_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMI_MP_Y_BASE_AD_SHD_FIXED_TO_00_POS                     RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_MP_Y_BASE_AD_SHD_FIXED_TO_00_LEN                     RBA_REG_CIFMI_UL(2)

/* RBA_REG_CIFMI_MP_Y_BASE_AD_SHD_MP_Y_BASE_AD (R) */
#define RBA_REG_CIFMI_MP_Y_BASE_AD_SHD_MP_Y_BASE_AD_POS                    RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_MP_Y_BASE_AD_SHD_MP_Y_BASE_AD_LEN                    RBA_REG_CIFMI_UL(30)

/* RBA_REG_CIFMI_MP_Y_SIZE_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMI_MP_Y_SIZE_SHD_FIXED_TO_00_POS                        RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_MP_Y_SIZE_SHD_FIXED_TO_00_LEN                        RBA_REG_CIFMI_UL(2)

/* RBA_REG_CIFMI_MP_Y_SIZE_SHD_MP_Y_SIZE (R) */
#define RBA_REG_CIFMI_MP_Y_SIZE_SHD_MP_Y_SIZE_POS                          RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_MP_Y_SIZE_SHD_MP_Y_SIZE_LEN                          RBA_REG_CIFMI_UL(22)

/* RBA_REG_CIFMI_MP_Y_OFFS_CNT_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMI_MP_Y_OFFS_CNT_SHD_FIXED_TO_00_POS                    RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_MP_Y_OFFS_CNT_SHD_FIXED_TO_00_LEN                    RBA_REG_CIFMI_UL(2)

/* RBA_REG_CIFMI_MP_Y_OFFS_CNT_SHD_MP_Y_OFFS_CNT (R) */
#define RBA_REG_CIFMI_MP_Y_OFFS_CNT_SHD_MP_Y_OFFS_CNT_POS                  RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_MP_Y_OFFS_CNT_SHD_MP_Y_OFFS_CNT_LEN                  RBA_REG_CIFMI_UL(22)

/* RBA_REG_CIFMI_MP_Y_IRQ_OFFS_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMI_MP_Y_IRQ_OFFS_SHD_FIXED_TO_00_POS                    RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_MP_Y_IRQ_OFFS_SHD_FIXED_TO_00_LEN                    RBA_REG_CIFMI_UL(2)

/* RBA_REG_CIFMI_MP_Y_IRQ_OFFS_SHD_MP_Y_IRQ_OFFS (R) */
#define RBA_REG_CIFMI_MP_Y_IRQ_OFFS_SHD_MP_Y_IRQ_OFFS_POS                  RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_MP_Y_IRQ_OFFS_SHD_MP_Y_IRQ_OFFS_LEN                  RBA_REG_CIFMI_UL(22)

/* RBA_REG_CIFMI_MP_CB_BASE_AD_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMI_MP_CB_BASE_AD_SHD_FIXED_TO_00_POS                    RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_MP_CB_BASE_AD_SHD_FIXED_TO_00_LEN                    RBA_REG_CIFMI_UL(2)

/* RBA_REG_CIFMI_MP_CB_BASE_AD_SHD_MP_CB_BASE_AD (R) */
#define RBA_REG_CIFMI_MP_CB_BASE_AD_SHD_MP_CB_BASE_AD_POS                  RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_MP_CB_BASE_AD_SHD_MP_CB_BASE_AD_LEN                  RBA_REG_CIFMI_UL(30)

/* RBA_REG_CIFMI_MP_CB_SIZE_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMI_MP_CB_SIZE_SHD_FIXED_TO_00_POS                       RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_MP_CB_SIZE_SHD_FIXED_TO_00_LEN                       RBA_REG_CIFMI_UL(2)

/* RBA_REG_CIFMI_MP_CB_SIZE_SHD_MP_CB_SIZE (R) */
#define RBA_REG_CIFMI_MP_CB_SIZE_SHD_MP_CB_SIZE_POS                        RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_MP_CB_SIZE_SHD_MP_CB_SIZE_LEN                        RBA_REG_CIFMI_UL(22)

/* RBA_REG_CIFMI_MP_CB_OFFS_CNT_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMI_MP_CB_OFFS_CNT_SHD_FIXED_TO_00_POS                   RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_MP_CB_OFFS_CNT_SHD_FIXED_TO_00_LEN                   RBA_REG_CIFMI_UL(2)

/* RBA_REG_CIFMI_MP_CB_OFFS_CNT_SHD_MP_CB_OFFS_CNT (R) */
#define RBA_REG_CIFMI_MP_CB_OFFS_CNT_SHD_MP_CB_OFFS_CNT_POS                RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_MP_CB_OFFS_CNT_SHD_MP_CB_OFFS_CNT_LEN                RBA_REG_CIFMI_UL(22)

/* RBA_REG_CIFMI_MP_CR_BASE_AD_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMI_MP_CR_BASE_AD_SHD_FIXED_TO_00_POS                    RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_MP_CR_BASE_AD_SHD_FIXED_TO_00_LEN                    RBA_REG_CIFMI_UL(2)

/* RBA_REG_CIFMI_MP_CR_BASE_AD_SHD_MP_CR_BASE_AD (R) */
#define RBA_REG_CIFMI_MP_CR_BASE_AD_SHD_MP_CR_BASE_AD_POS                  RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_MP_CR_BASE_AD_SHD_MP_CR_BASE_AD_LEN                  RBA_REG_CIFMI_UL(30)

/* RBA_REG_CIFMI_MP_CR_SIZE_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMI_MP_CR_SIZE_SHD_FIXED_TO_00_POS                       RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_MP_CR_SIZE_SHD_FIXED_TO_00_LEN                       RBA_REG_CIFMI_UL(2)

/* RBA_REG_CIFMI_MP_CR_SIZE_SHD_MP_CR_SIZE (R) */
#define RBA_REG_CIFMI_MP_CR_SIZE_SHD_MP_CR_SIZE_POS                        RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_MP_CR_SIZE_SHD_MP_CR_SIZE_LEN                        RBA_REG_CIFMI_UL(22)

/* RBA_REG_CIFMI_MP_CR_OFFS_CNT_SHD_FIXED_TO_00 (R) */
#define RBA_REG_CIFMI_MP_CR_OFFS_CNT_SHD_FIXED_TO_00_POS                   RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_MP_CR_OFFS_CNT_SHD_FIXED_TO_00_LEN                   RBA_REG_CIFMI_UL(2)

/* RBA_REG_CIFMI_MP_CR_OFFS_CNT_SHD_MP_CR_OFFS_CNT (R) */
#define RBA_REG_CIFMI_MP_CR_OFFS_CNT_SHD_MP_CR_OFFS_CNT_POS                RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_MP_CR_OFFS_CNT_SHD_MP_CR_OFFS_CNT_LEN                RBA_REG_CIFMI_UL(22)

/* RBA_REG_CIFMI_IMSC_MP_FRAME_END (RW) */
#define RBA_REG_CIFMI_IMSC_MP_FRAME_END_POS                                RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_IMSC_MP_FRAME_END_LEN                                RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_IMSC_MBLK_LINE (RW) */
#define RBA_REG_CIFMI_IMSC_MBLK_LINE_POS                                   RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_IMSC_MBLK_LINE_LEN                                   RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_IMSC_FILL_MP_Y (RW) */
#define RBA_REG_CIFMI_IMSC_FILL_MP_Y_POS                                   RBA_REG_CIFMI_UL(3)
#define RBA_REG_CIFMI_IMSC_FILL_MP_Y_LEN                                   RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_IMSC_WRAP_MP_Y (RW) */
#define RBA_REG_CIFMI_IMSC_WRAP_MP_Y_POS                                   RBA_REG_CIFMI_UL(4)
#define RBA_REG_CIFMI_IMSC_WRAP_MP_Y_LEN                                   RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_IMSC_WRAP_MP_CB (RW) */
#define RBA_REG_CIFMI_IMSC_WRAP_MP_CB_POS                                  RBA_REG_CIFMI_UL(5)
#define RBA_REG_CIFMI_IMSC_WRAP_MP_CB_LEN                                  RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_IMSC_WRAP_MP_CR (RW) */
#define RBA_REG_CIFMI_IMSC_WRAP_MP_CR_POS                                  RBA_REG_CIFMI_UL(6)
#define RBA_REG_CIFMI_IMSC_WRAP_MP_CR_LEN                                  RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_IMSC_BUS_ERROR (RW) */
#define RBA_REG_CIFMI_IMSC_BUS_ERROR_POS                                   RBA_REG_CIFMI_UL(10)
#define RBA_REG_CIFMI_IMSC_BUS_ERROR_LEN                                   RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_RIS_MP_FRAME_END (R) */
#define RBA_REG_CIFMI_RIS_MP_FRAME_END_POS                                 RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_RIS_MP_FRAME_END_LEN                                 RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_RIS_MBLK_LINE (R) */
#define RBA_REG_CIFMI_RIS_MBLK_LINE_POS                                    RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_RIS_MBLK_LINE_LEN                                    RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_RIS_FILL_MP_Y (R) */
#define RBA_REG_CIFMI_RIS_FILL_MP_Y_POS                                    RBA_REG_CIFMI_UL(3)
#define RBA_REG_CIFMI_RIS_FILL_MP_Y_LEN                                    RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_RIS_WRAP_MP_Y (R) */
#define RBA_REG_CIFMI_RIS_WRAP_MP_Y_POS                                    RBA_REG_CIFMI_UL(4)
#define RBA_REG_CIFMI_RIS_WRAP_MP_Y_LEN                                    RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_RIS_WRAP_MP_CB (R) */
#define RBA_REG_CIFMI_RIS_WRAP_MP_CB_POS                                   RBA_REG_CIFMI_UL(5)
#define RBA_REG_CIFMI_RIS_WRAP_MP_CB_LEN                                   RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_RIS_WRAP_MP_CR (R) */
#define RBA_REG_CIFMI_RIS_WRAP_MP_CR_POS                                   RBA_REG_CIFMI_UL(6)
#define RBA_REG_CIFMI_RIS_WRAP_MP_CR_LEN                                   RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_RIS_BUS_ERROR (R) */
#define RBA_REG_CIFMI_RIS_BUS_ERROR_POS                                    RBA_REG_CIFMI_UL(10)
#define RBA_REG_CIFMI_RIS_BUS_ERROR_LEN                                    RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_MIS_MP_FRAME_END (R) */
#define RBA_REG_CIFMI_MIS_MP_FRAME_END_POS                                 RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_MIS_MP_FRAME_END_LEN                                 RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_MIS_MBLK_LINE (R) */
#define RBA_REG_CIFMI_MIS_MBLK_LINE_POS                                    RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_MIS_MBLK_LINE_LEN                                    RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_MIS_FILL_MP_Y (R) */
#define RBA_REG_CIFMI_MIS_FILL_MP_Y_POS                                    RBA_REG_CIFMI_UL(3)
#define RBA_REG_CIFMI_MIS_FILL_MP_Y_LEN                                    RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_MIS_WRAP_MP_Y (R) */
#define RBA_REG_CIFMI_MIS_WRAP_MP_Y_POS                                    RBA_REG_CIFMI_UL(4)
#define RBA_REG_CIFMI_MIS_WRAP_MP_Y_LEN                                    RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_MIS_WRAP_MP_CB (R) */
#define RBA_REG_CIFMI_MIS_WRAP_MP_CB_POS                                   RBA_REG_CIFMI_UL(5)
#define RBA_REG_CIFMI_MIS_WRAP_MP_CB_LEN                                   RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_MIS_WRAP_MP_CR (R) */
#define RBA_REG_CIFMI_MIS_WRAP_MP_CR_POS                                   RBA_REG_CIFMI_UL(6)
#define RBA_REG_CIFMI_MIS_WRAP_MP_CR_LEN                                   RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_MIS_BUS_ERROR (R) */
#define RBA_REG_CIFMI_MIS_BUS_ERROR_POS                                    RBA_REG_CIFMI_UL(10)
#define RBA_REG_CIFMI_MIS_BUS_ERROR_LEN                                    RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_ICR_MP_FRAME_END (W) */
#define RBA_REG_CIFMI_ICR_MP_FRAME_END_POS                                 RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_ICR_MP_FRAME_END_LEN                                 RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_ICR_MBLK_LINE (W) */
#define RBA_REG_CIFMI_ICR_MBLK_LINE_POS                                    RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_ICR_MBLK_LINE_LEN                                    RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_ICR_FILL_MPY (W) */
#define RBA_REG_CIFMI_ICR_FILL_MPY_POS                                     RBA_REG_CIFMI_UL(3)
#define RBA_REG_CIFMI_ICR_FILL_MPY_LEN                                     RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_ICR_WRAP_MP_Y (W) */
#define RBA_REG_CIFMI_ICR_WRAP_MP_Y_POS                                    RBA_REG_CIFMI_UL(4)
#define RBA_REG_CIFMI_ICR_WRAP_MP_Y_LEN                                    RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_ICR_WRAP_MP_CB (W) */
#define RBA_REG_CIFMI_ICR_WRAP_MP_CB_POS                                   RBA_REG_CIFMI_UL(5)
#define RBA_REG_CIFMI_ICR_WRAP_MP_CB_LEN                                   RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_ICR_WRAP_MP_CR (W) */
#define RBA_REG_CIFMI_ICR_WRAP_MP_CR_POS                                   RBA_REG_CIFMI_UL(6)
#define RBA_REG_CIFMI_ICR_WRAP_MP_CR_LEN                                   RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_ICR_BUS_ERROR (W) */
#define RBA_REG_CIFMI_ICR_BUS_ERROR_POS                                    RBA_REG_CIFMI_UL(10)
#define RBA_REG_CIFMI_ICR_BUS_ERROR_LEN                                    RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_ISR_MP_FRAME_END (W) */
#define RBA_REG_CIFMI_ISR_MP_FRAME_END_POS                                 RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_ISR_MP_FRAME_END_LEN                                 RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_ISR_MBLK_LINE (W) */
#define RBA_REG_CIFMI_ISR_MBLK_LINE_POS                                    RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_ISR_MBLK_LINE_LEN                                    RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_ISR_FILL_MP_Y (W) */
#define RBA_REG_CIFMI_ISR_FILL_MP_Y_POS                                    RBA_REG_CIFMI_UL(3)
#define RBA_REG_CIFMI_ISR_FILL_MP_Y_LEN                                    RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_ISR_WRAP_MP_Y (W) */
#define RBA_REG_CIFMI_ISR_WRAP_MP_Y_POS                                    RBA_REG_CIFMI_UL(4)
#define RBA_REG_CIFMI_ISR_WRAP_MP_Y_LEN                                    RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_ISR_WRAP_MP_CB (W) */
#define RBA_REG_CIFMI_ISR_WRAP_MP_CB_POS                                   RBA_REG_CIFMI_UL(5)
#define RBA_REG_CIFMI_ISR_WRAP_MP_CB_LEN                                   RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_ISR_WRAP_MP_CR (W) */
#define RBA_REG_CIFMI_ISR_WRAP_MP_CR_POS                                   RBA_REG_CIFMI_UL(6)
#define RBA_REG_CIFMI_ISR_WRAP_MP_CR_LEN                                   RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_ISR_BUS_ERROR (W) */
#define RBA_REG_CIFMI_ISR_BUS_ERROR_POS                                    RBA_REG_CIFMI_UL(10)
#define RBA_REG_CIFMI_ISR_BUS_ERROR_LEN                                    RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_STATUS_MP_Y_FIFO_FULL (R) */
#define RBA_REG_CIFMI_STATUS_MP_Y_FIFO_FULL_POS                            RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_STATUS_MP_Y_FIFO_FULL_LEN                            RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_STATUS_MP_CB_FIFO_FULL (R) */
#define RBA_REG_CIFMI_STATUS_MP_CB_FIFO_FULL_POS                           RBA_REG_CIFMI_UL(1)
#define RBA_REG_CIFMI_STATUS_MP_CB_FIFO_FULL_LEN                           RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_STATUS_MP_CR_FIFO_FULL (R) */
#define RBA_REG_CIFMI_STATUS_MP_CR_FIFO_FULL_POS                           RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_STATUS_MP_CR_FIFO_FULL_LEN                           RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_STATUS_BUS_WRITE_ERROR (R) */
#define RBA_REG_CIFMI_STATUS_BUS_WRITE_ERROR_POS                           RBA_REG_CIFMI_UL(8)
#define RBA_REG_CIFMI_STATUS_BUS_WRITE_ERROR_LEN                           RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_STATUS_CLR_MP_Y_FIFO_FULL (W) */
#define RBA_REG_CIFMI_STATUS_CLR_MP_Y_FIFO_FULL_POS                        RBA_REG_CIFMI_UL(0)
#define RBA_REG_CIFMI_STATUS_CLR_MP_Y_FIFO_FULL_LEN                        RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_STATUS_CLR_MP_CB_FIFO_FULL (W) */
#define RBA_REG_CIFMI_STATUS_CLR_MP_CB_FIFO_FULL_POS                       RBA_REG_CIFMI_UL(1)
#define RBA_REG_CIFMI_STATUS_CLR_MP_CB_FIFO_FULL_LEN                       RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_STATUS_CLR_MP_CR_FIFO_FULL (W) */
#define RBA_REG_CIFMI_STATUS_CLR_MP_CR_FIFO_FULL_POS                       RBA_REG_CIFMI_UL(2)
#define RBA_REG_CIFMI_STATUS_CLR_MP_CR_FIFO_FULL_LEN                       RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_STATUS_CLR_BUS_WRITE_ERROR (W) */
#define RBA_REG_CIFMI_STATUS_CLR_BUS_WRITE_ERROR_POS                       RBA_REG_CIFMI_UL(8)
#define RBA_REG_CIFMI_STATUS_CLR_BUS_WRITE_ERROR_LEN                       RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_STATUS_CLR_EP_1_FIFO_FULL (W) */
#define RBA_REG_CIFMI_STATUS_CLR_EP_1_FIFO_FULL_POS                        RBA_REG_CIFMI_UL(24)
#define RBA_REG_CIFMI_STATUS_CLR_EP_1_FIFO_FULL_LEN                        RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_STATUS_CLR_EP_2_FIFO_FULL (W) */
#define RBA_REG_CIFMI_STATUS_CLR_EP_2_FIFO_FULL_POS                        RBA_REG_CIFMI_UL(25)
#define RBA_REG_CIFMI_STATUS_CLR_EP_2_FIFO_FULL_LEN                        RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_STATUS_CLR_EP_3_FIFO_FULL (W) */
#define RBA_REG_CIFMI_STATUS_CLR_EP_3_FIFO_FULL_POS                        RBA_REG_CIFMI_UL(26)
#define RBA_REG_CIFMI_STATUS_CLR_EP_3_FIFO_FULL_LEN                        RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_STATUS_CLR_EP_4_FIFO_FULL (W) */
#define RBA_REG_CIFMI_STATUS_CLR_EP_4_FIFO_FULL_POS                        RBA_REG_CIFMI_UL(27)
#define RBA_REG_CIFMI_STATUS_CLR_EP_4_FIFO_FULL_LEN                        RBA_REG_CIFMI_UL(1)

/* RBA_REG_CIFMI_STATUS_CLR_EP_5_FIFO_FULL (W) */
#define RBA_REG_CIFMI_STATUS_CLR_EP_5_FIFO_FULL_POS                        RBA_REG_CIFMI_UL(28)
#define RBA_REG_CIFMI_STATUS_CLR_EP_5_FIFO_FULL_LEN                        RBA_REG_CIFMI_UL(1)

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
