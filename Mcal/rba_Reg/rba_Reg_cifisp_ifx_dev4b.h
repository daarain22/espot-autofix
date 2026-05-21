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

 #ifndef RBA_CIFISP_IFX_DEV4B_H
 #define RBA_CIFISP_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_CIFISP_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module CIFISP on TC29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CTRL;                                            //[0xF00E2400] : ISP Global Control Register
    volatile uint32 ACQ_PROP;                                        //[0xF00E2404] : ISP Acquisition Properties Register
    volatile uint32 ACQ_H_OFFS;                                      //[0xF00E2408] : ISP Acquisition Horizontal Offset Register
    volatile uint32 ACQ_V_OFFS;                                      //[0xF00E240C] : ISP Acquistion Vertical Offset Register
    volatile uint32 ACQ_H_SIZE;                                      //[0xF00E2410] : ISP Acquisition Horizontal Size Register
    volatile uint32 ACQ_V_SIZE;                                      //[0xF00E2414] : ISP Acquisition Vertical Size Register
    volatile uint32 ACQ_NR_FRAMES;                                   //[0xF00E2418] : ISP Acquisition Number of Frames Register
    volatile uint32 RESERVED0[94];                                   //[0xF00E241C...0xF00E2593] : reserved space
    volatile uint32 OUT_H_OFFS;                                      //[0xF00E2594] : ISP Output Window Horizontal Offset Register
    volatile uint32 OUT_V_OFFS;                                      //[0xF00E2598] : ISP Output Window Vertical Offset Register
    volatile uint32 OUT_H_SIZE;                                      //[0xF00E259C] : ISP Output Horizontal Picture Size Register
    volatile uint32 OUT_V_SIZE;                                      //[0xF00E25A0] : ISP Output Vertical Picture Size Register
    volatile uint32 RESERVED1[1];                                    //[0xF00E25A4...0xF00E25A7] : reserved space
    volatile uint32 FLAGS_SHD;                                       //[0xF00E25A8] : ISP Shadow Flags Register
    volatile uint32 OUT_H_OFFS_SHD;                                  //[0xF00E25AC] : ISP Output Window Horizontal Offset Shadow Register
    volatile uint32 OUT_V_OFFS_SHD;                                  //[0xF00E25B0] : ISP Output Window Vertical Offset Shadow Register
    volatile uint32 OUT_H_SIZE_SHD;                                  //[0xF00E25B4] : ISP Output Horizontal Picture Size Shadow Register
    volatile uint32 OUT_V_SIZE_SHD;                                  //[0xF00E25B8] : ISP Output Vertical Picture Size Shadow Register
    volatile uint32 IMSC;                                            //[0xF00E25BC] : ISP Interrupt Mask Register
    volatile uint32 RIS;                                             //[0xF00E25C0] : ISP Raw Interrupt Status Register
    volatile uint32 MIS;                                             //[0xF00E25C4] : ISP Masked Interrupt Status Register
    volatile uint32 ICR;                                             //[0xF00E25C8] : ISP Interrupt Clear Register
    volatile uint32 ISR;                                             //[0xF00E25CC] : ISP Interrupt Set Register
    volatile uint32 RESERVED2[27];                                   //[0xF00E25D0...0xF00E263B] : reserved space
    volatile uint32 ERR;                                             //[0xF00E263C] : ISP Error Register
    volatile uint32 ERR_CLR;                                         //[0xF00E2640] : ISP Error Clear Register
    volatile uint32 FRAME_COUNT;                                     //[0xF00E2644] : ISP Frame Counter Register
} rba_Reg_CIFISP_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_CIFISP_tst CIFISP        RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_CIFISP_CTRL_ISP_ENABLE (RW) */
#define RBA_REG_CIFISP_CTRL_ISP_ENABLE_POS                                 RBA_REG_CIFISP_UL(0)
#define RBA_REG_CIFISP_CTRL_ISP_ENABLE_LEN                                 RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_CTRL_ISP_MODE (RW) */
#define RBA_REG_CIFISP_CTRL_ISP_MODE_POS                                   RBA_REG_CIFISP_UL(1)
#define RBA_REG_CIFISP_CTRL_ISP_MODE_LEN                                   RBA_REG_CIFISP_UL(3)

/* RBA_REG_CIFISP_CTRL_ISP_INFORM_ENABLE (RW) */
#define RBA_REG_CIFISP_CTRL_ISP_INFORM_ENABLE_POS                          RBA_REG_CIFISP_UL(4)
#define RBA_REG_CIFISP_CTRL_ISP_INFORM_ENABLE_LEN                          RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_CTRL_ISP_CFG_UPD (W) */
#define RBA_REG_CIFISP_CTRL_ISP_CFG_UPD_POS                                RBA_REG_CIFISP_UL(9)
#define RBA_REG_CIFISP_CTRL_ISP_CFG_UPD_LEN                                RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_CTRL_ISP_GEN_CFG_UPD (W) */
#define RBA_REG_CIFISP_CTRL_ISP_GEN_CFG_UPD_POS                            RBA_REG_CIFISP_UL(10)
#define RBA_REG_CIFISP_CTRL_ISP_GEN_CFG_UPD_LEN                            RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_CTRL_ISP_CSM_Y_RANGE (RW) */
#define RBA_REG_CIFISP_CTRL_ISP_CSM_Y_RANGE_POS                            RBA_REG_CIFISP_UL(13)
#define RBA_REG_CIFISP_CTRL_ISP_CSM_Y_RANGE_LEN                            RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_CTRL_ISP_CSM_C_RANGE (RW) */
#define RBA_REG_CIFISP_CTRL_ISP_CSM_C_RANGE_POS                            RBA_REG_CIFISP_UL(14)
#define RBA_REG_CIFISP_CTRL_ISP_CSM_C_RANGE_LEN                            RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ACQ_PROP_SAMPLE_EDGE (RW) */
#define RBA_REG_CIFISP_ACQ_PROP_SAMPLE_EDGE_POS                            RBA_REG_CIFISP_UL(0)
#define RBA_REG_CIFISP_ACQ_PROP_SAMPLE_EDGE_LEN                            RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ACQ_PROP_HSYNC_POL (RW) */
#define RBA_REG_CIFISP_ACQ_PROP_HSYNC_POL_POS                              RBA_REG_CIFISP_UL(1)
#define RBA_REG_CIFISP_ACQ_PROP_HSYNC_POL_LEN                              RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ACQ_PROP_VSYNC_POL (RW) */
#define RBA_REG_CIFISP_ACQ_PROP_VSYNC_POL_POS                              RBA_REG_CIFISP_UL(2)
#define RBA_REG_CIFISP_ACQ_PROP_VSYNC_POL_LEN                              RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ACQ_PROP_CCIR_SEQ (RW) */
#define RBA_REG_CIFISP_ACQ_PROP_CCIR_SEQ_POS                               RBA_REG_CIFISP_UL(7)
#define RBA_REG_CIFISP_ACQ_PROP_CCIR_SEQ_LEN                               RBA_REG_CIFISP_UL(2)

/* RBA_REG_CIFISP_ACQ_PROP_FIELD_SELECTION (RW) */
#define RBA_REG_CIFISP_ACQ_PROP_FIELD_SELECTION_POS                        RBA_REG_CIFISP_UL(9)
#define RBA_REG_CIFISP_ACQ_PROP_FIELD_SELECTION_LEN                        RBA_REG_CIFISP_UL(2)

/* RBA_REG_CIFISP_ACQ_PROP_FIELD_INVERT (RW) */
#define RBA_REG_CIFISP_ACQ_PROP_FIELD_INVERT_POS                           RBA_REG_CIFISP_UL(11)
#define RBA_REG_CIFISP_ACQ_PROP_FIELD_INVERT_LEN                           RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ACQ_PROP_INPUT_SELECTION (RW) */
#define RBA_REG_CIFISP_ACQ_PROP_INPUT_SELECTION_POS                        RBA_REG_CIFISP_UL(12)
#define RBA_REG_CIFISP_ACQ_PROP_INPUT_SELECTION_LEN                        RBA_REG_CIFISP_UL(4)

/* RBA_REG_CIFISP_ACQ_PROP_INPUT_SELECTION_NO_APP (RW) */
#define RBA_REG_CIFISP_ACQ_PROP_INPUT_SELECTION_NO_APP_POS                 RBA_REG_CIFISP_UL(20)
#define RBA_REG_CIFISP_ACQ_PROP_INPUT_SELECTION_NO_APP_LEN                 RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ACQ_H_OFFS_ACQ_H_OFFS (RW) */
#define RBA_REG_CIFISP_ACQ_H_OFFS_ACQ_H_OFFS_POS                           RBA_REG_CIFISP_UL(0)
#define RBA_REG_CIFISP_ACQ_H_OFFS_ACQ_H_OFFS_LEN                           RBA_REG_CIFISP_UL(13)

/* RBA_REG_CIFISP_ACQ_V_OFFS_ACQ_V_OFFS (RW) */
#define RBA_REG_CIFISP_ACQ_V_OFFS_ACQ_V_OFFS_POS                           RBA_REG_CIFISP_UL(0)
#define RBA_REG_CIFISP_ACQ_V_OFFS_ACQ_V_OFFS_LEN                           RBA_REG_CIFISP_UL(12)

/* RBA_REG_CIFISP_ACQ_H_SIZE_ACQ_H_SIZE (RW) */
#define RBA_REG_CIFISP_ACQ_H_SIZE_ACQ_H_SIZE_POS                           RBA_REG_CIFISP_UL(0)
#define RBA_REG_CIFISP_ACQ_H_SIZE_ACQ_H_SIZE_LEN                           RBA_REG_CIFISP_UL(13)

/* RBA_REG_CIFISP_ACQ_V_SIZE_ACQ_V_SIZE (RW) */
#define RBA_REG_CIFISP_ACQ_V_SIZE_ACQ_V_SIZE_POS                           RBA_REG_CIFISP_UL(0)
#define RBA_REG_CIFISP_ACQ_V_SIZE_ACQ_V_SIZE_LEN                           RBA_REG_CIFISP_UL(12)

/* RBA_REG_CIFISP_ACQ_NR_FRAMES_ACQ_NR_FRAMES (RW) */
#define RBA_REG_CIFISP_ACQ_NR_FRAMES_ACQ_NR_FRAMES_POS                     RBA_REG_CIFISP_UL(0)
#define RBA_REG_CIFISP_ACQ_NR_FRAMES_ACQ_NR_FRAMES_LEN                     RBA_REG_CIFISP_UL(10)

/* RBA_REG_CIFISP_OUT_H_OFFS_ISP_OUT_H_OFFS (RW) */
#define RBA_REG_CIFISP_OUT_H_OFFS_ISP_OUT_H_OFFS_POS                       RBA_REG_CIFISP_UL(0)
#define RBA_REG_CIFISP_OUT_H_OFFS_ISP_OUT_H_OFFS_LEN                       RBA_REG_CIFISP_UL(12)

/* RBA_REG_CIFISP_OUT_V_OFFS_ISP_OUT_V_OFFS (RW) */
#define RBA_REG_CIFISP_OUT_V_OFFS_ISP_OUT_V_OFFS_POS                       RBA_REG_CIFISP_UL(0)
#define RBA_REG_CIFISP_OUT_V_OFFS_ISP_OUT_V_OFFS_LEN                       RBA_REG_CIFISP_UL(12)

/* RBA_REG_CIFISP_OUT_H_SIZE_ISP_OUT_H_SIZE (RW) */
#define RBA_REG_CIFISP_OUT_H_SIZE_ISP_OUT_H_SIZE_POS                       RBA_REG_CIFISP_UL(0)
#define RBA_REG_CIFISP_OUT_H_SIZE_ISP_OUT_H_SIZE_LEN                       RBA_REG_CIFISP_UL(12)

/* RBA_REG_CIFISP_OUT_V_SIZE_ISP_OUT_V_SIZE (RW) */
#define RBA_REG_CIFISP_OUT_V_SIZE_ISP_OUT_V_SIZE_POS                       RBA_REG_CIFISP_UL(0)
#define RBA_REG_CIFISP_OUT_V_SIZE_ISP_OUT_V_SIZE_LEN                       RBA_REG_CIFISP_UL(12)

/* RBA_REG_CIFISP_FLAGS_SHD_ISP_ENABLE_SHD (R) */
#define RBA_REG_CIFISP_FLAGS_SHD_ISP_ENABLE_SHD_POS                        RBA_REG_CIFISP_UL(0)
#define RBA_REG_CIFISP_FLAGS_SHD_ISP_ENABLE_SHD_LEN                        RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_FLAGS_SHD_ISP_INFORM_ENABLE_SHD (R) */
#define RBA_REG_CIFISP_FLAGS_SHD_ISP_INFORM_ENABLE_SHD_POS                 RBA_REG_CIFISP_UL(1)
#define RBA_REG_CIFISP_FLAGS_SHD_ISP_INFORM_ENABLE_SHD_LEN                 RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_FLAGS_SHD_INFORM_FIELD (R) */
#define RBA_REG_CIFISP_FLAGS_SHD_INFORM_FIELD_POS                          RBA_REG_CIFISP_UL(2)
#define RBA_REG_CIFISP_FLAGS_SHD_INFORM_FIELD_LEN                          RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_FLAGS_SHD_S_DATA (R) */
#define RBA_REG_CIFISP_FLAGS_SHD_S_DATA_POS                                RBA_REG_CIFISP_UL(14)
#define RBA_REG_CIFISP_FLAGS_SHD_S_DATA_LEN                                RBA_REG_CIFISP_UL(16)

/* RBA_REG_CIFISP_FLAGS_SHD_S_VSYNC (R) */
#define RBA_REG_CIFISP_FLAGS_SHD_S_VSYNC_POS                               RBA_REG_CIFISP_UL(30)
#define RBA_REG_CIFISP_FLAGS_SHD_S_VSYNC_LEN                               RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_FLAGS_SHD_S_HSYNC (R) */
#define RBA_REG_CIFISP_FLAGS_SHD_S_HSYNC_POS                               RBA_REG_CIFISP_UL(31)
#define RBA_REG_CIFISP_FLAGS_SHD_S_HSYNC_LEN                               RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_OUT_H_OFFS_SHD_ISP_OUT_H_OFFS_SHD (R) */
#define RBA_REG_CIFISP_OUT_H_OFFS_SHD_ISP_OUT_H_OFFS_SHD_POS               RBA_REG_CIFISP_UL(0)
#define RBA_REG_CIFISP_OUT_H_OFFS_SHD_ISP_OUT_H_OFFS_SHD_LEN               RBA_REG_CIFISP_UL(12)

/* RBA_REG_CIFISP_OUT_V_OFFS_SHD_ISP_OUT_V_OFFS_SHD (R) */
#define RBA_REG_CIFISP_OUT_V_OFFS_SHD_ISP_OUT_V_OFFS_SHD_POS               RBA_REG_CIFISP_UL(0)
#define RBA_REG_CIFISP_OUT_V_OFFS_SHD_ISP_OUT_V_OFFS_SHD_LEN               RBA_REG_CIFISP_UL(12)

/* RBA_REG_CIFISP_OUT_H_SIZE_SHD_ISP_OUT_H_SIZE_SHD (R) */
#define RBA_REG_CIFISP_OUT_H_SIZE_SHD_ISP_OUT_H_SIZE_SHD_POS               RBA_REG_CIFISP_UL(0)
#define RBA_REG_CIFISP_OUT_H_SIZE_SHD_ISP_OUT_H_SIZE_SHD_LEN               RBA_REG_CIFISP_UL(13)

/* RBA_REG_CIFISP_OUT_V_SIZE_SHD_ISP_OUT_V_SIZE_SHD (R) */
#define RBA_REG_CIFISP_OUT_V_SIZE_SHD_ISP_OUT_V_SIZE_SHD_POS               RBA_REG_CIFISP_UL(0)
#define RBA_REG_CIFISP_OUT_V_SIZE_SHD_ISP_OUT_V_SIZE_SHD_LEN               RBA_REG_CIFISP_UL(12)

/* RBA_REG_CIFISP_IMSC_IMSC_ISP_OFF (RW) */
#define RBA_REG_CIFISP_IMSC_IMSC_ISP_OFF_POS                               RBA_REG_CIFISP_UL(0)
#define RBA_REG_CIFISP_IMSC_IMSC_ISP_OFF_LEN                               RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_IMSC_IMSC_FRAME (RW) */
#define RBA_REG_CIFISP_IMSC_IMSC_FRAME_POS                                 RBA_REG_CIFISP_UL(1)
#define RBA_REG_CIFISP_IMSC_IMSC_FRAME_LEN                                 RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_IMSC_IMSC_DATA_LOSS (RW) */
#define RBA_REG_CIFISP_IMSC_IMSC_DATA_LOSS_POS                             RBA_REG_CIFISP_UL(2)
#define RBA_REG_CIFISP_IMSC_IMSC_DATA_LOSS_LEN                             RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_IMSC_IMSC_PIC_SIZE_ERR (RW) */
#define RBA_REG_CIFISP_IMSC_IMSC_PIC_SIZE_ERR_POS                          RBA_REG_CIFISP_UL(3)
#define RBA_REG_CIFISP_IMSC_IMSC_PIC_SIZE_ERR_LEN                          RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_IMSC_IMSC_FRAME_IN (RW) */
#define RBA_REG_CIFISP_IMSC_IMSC_FRAME_IN_POS                              RBA_REG_CIFISP_UL(5)
#define RBA_REG_CIFISP_IMSC_IMSC_FRAME_IN_LEN                              RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_IMSC_IMSC_V_START (RW) */
#define RBA_REG_CIFISP_IMSC_IMSC_V_START_POS                               RBA_REG_CIFISP_UL(6)
#define RBA_REG_CIFISP_IMSC_IMSC_V_START_LEN                               RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_IMSC_IMSC_H_START (RW) */
#define RBA_REG_CIFISP_IMSC_IMSC_H_START_POS                               RBA_REG_CIFISP_UL(7)
#define RBA_REG_CIFISP_IMSC_IMSC_H_START_LEN                               RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_IMSC_IMSC_WD_TRIG (RW) */
#define RBA_REG_CIFISP_IMSC_IMSC_WD_TRIG_POS                               RBA_REG_CIFISP_UL(19)
#define RBA_REG_CIFISP_IMSC_IMSC_WD_TRIG_LEN                               RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_RIS_RIS_ISP_OFF (R) */
#define RBA_REG_CIFISP_RIS_RIS_ISP_OFF_POS                                 RBA_REG_CIFISP_UL(0)
#define RBA_REG_CIFISP_RIS_RIS_ISP_OFF_LEN                                 RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_RIS_RIS_FRAME (R) */
#define RBA_REG_CIFISP_RIS_RIS_FRAME_POS                                   RBA_REG_CIFISP_UL(1)
#define RBA_REG_CIFISP_RIS_RIS_FRAME_LEN                                   RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_RIS_RIS_DATA_LOSS (R) */
#define RBA_REG_CIFISP_RIS_RIS_DATA_LOSS_POS                               RBA_REG_CIFISP_UL(2)
#define RBA_REG_CIFISP_RIS_RIS_DATA_LOSS_LEN                               RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_RIS_RIS_PIC_SIZE_ERR (R) */
#define RBA_REG_CIFISP_RIS_RIS_PIC_SIZE_ERR_POS                            RBA_REG_CIFISP_UL(3)
#define RBA_REG_CIFISP_RIS_RIS_PIC_SIZE_ERR_LEN                            RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_RIS_RIS_FRAME_IN (R) */
#define RBA_REG_CIFISP_RIS_RIS_FRAME_IN_POS                                RBA_REG_CIFISP_UL(5)
#define RBA_REG_CIFISP_RIS_RIS_FRAME_IN_LEN                                RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_RIS_RIS_V_START (R) */
#define RBA_REG_CIFISP_RIS_RIS_V_START_POS                                 RBA_REG_CIFISP_UL(6)
#define RBA_REG_CIFISP_RIS_RIS_V_START_LEN                                 RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_RIS_RIS_H_START (R) */
#define RBA_REG_CIFISP_RIS_RIS_H_START_POS                                 RBA_REG_CIFISP_UL(7)
#define RBA_REG_CIFISP_RIS_RIS_H_START_LEN                                 RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_RIS_RIS_WD_TRIG (R) */
#define RBA_REG_CIFISP_RIS_RIS_WD_TRIG_POS                                 RBA_REG_CIFISP_UL(19)
#define RBA_REG_CIFISP_RIS_RIS_WD_TRIG_LEN                                 RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_MIS_MIS_ISP_OFF (R) */
#define RBA_REG_CIFISP_MIS_MIS_ISP_OFF_POS                                 RBA_REG_CIFISP_UL(0)
#define RBA_REG_CIFISP_MIS_MIS_ISP_OFF_LEN                                 RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_MIS_MIS_FRAME (R) */
#define RBA_REG_CIFISP_MIS_MIS_FRAME_POS                                   RBA_REG_CIFISP_UL(1)
#define RBA_REG_CIFISP_MIS_MIS_FRAME_LEN                                   RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_MIS_MIS_DATA_LOSS (R) */
#define RBA_REG_CIFISP_MIS_MIS_DATA_LOSS_POS                               RBA_REG_CIFISP_UL(2)
#define RBA_REG_CIFISP_MIS_MIS_DATA_LOSS_LEN                               RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_MIS_MIS_PIC_SIZE_ERR (R) */
#define RBA_REG_CIFISP_MIS_MIS_PIC_SIZE_ERR_POS                            RBA_REG_CIFISP_UL(3)
#define RBA_REG_CIFISP_MIS_MIS_PIC_SIZE_ERR_LEN                            RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_MIS_MIS_FRAME_IN (R) */
#define RBA_REG_CIFISP_MIS_MIS_FRAME_IN_POS                                RBA_REG_CIFISP_UL(5)
#define RBA_REG_CIFISP_MIS_MIS_FRAME_IN_LEN                                RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_MIS_MIS_V_START (R) */
#define RBA_REG_CIFISP_MIS_MIS_V_START_POS                                 RBA_REG_CIFISP_UL(6)
#define RBA_REG_CIFISP_MIS_MIS_V_START_LEN                                 RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_MIS_MIS_H_START (R) */
#define RBA_REG_CIFISP_MIS_MIS_H_START_POS                                 RBA_REG_CIFISP_UL(7)
#define RBA_REG_CIFISP_MIS_MIS_H_START_LEN                                 RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_MIS_MIS_WD_TRIG (R) */
#define RBA_REG_CIFISP_MIS_MIS_WD_TRIG_POS                                 RBA_REG_CIFISP_UL(19)
#define RBA_REG_CIFISP_MIS_MIS_WD_TRIG_LEN                                 RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ICR_ICR_ISP_OFF (W) */
#define RBA_REG_CIFISP_ICR_ICR_ISP_OFF_POS                                 RBA_REG_CIFISP_UL(0)
#define RBA_REG_CIFISP_ICR_ICR_ISP_OFF_LEN                                 RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ICR_ICR_FRAME (W) */
#define RBA_REG_CIFISP_ICR_ICR_FRAME_POS                                   RBA_REG_CIFISP_UL(1)
#define RBA_REG_CIFISP_ICR_ICR_FRAME_LEN                                   RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ICR_ICR_DATA_LOSS (W) */
#define RBA_REG_CIFISP_ICR_ICR_DATA_LOSS_POS                               RBA_REG_CIFISP_UL(2)
#define RBA_REG_CIFISP_ICR_ICR_DATA_LOSS_LEN                               RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ICR_ICR_PIC_SIZE_ERR (W) */
#define RBA_REG_CIFISP_ICR_ICR_PIC_SIZE_ERR_POS                            RBA_REG_CIFISP_UL(3)
#define RBA_REG_CIFISP_ICR_ICR_PIC_SIZE_ERR_LEN                            RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ICR_ICR_FRAME_IN (W) */
#define RBA_REG_CIFISP_ICR_ICR_FRAME_IN_POS                                RBA_REG_CIFISP_UL(5)
#define RBA_REG_CIFISP_ICR_ICR_FRAME_IN_LEN                                RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ICR_ICR_V_START (W) */
#define RBA_REG_CIFISP_ICR_ICR_V_START_POS                                 RBA_REG_CIFISP_UL(6)
#define RBA_REG_CIFISP_ICR_ICR_V_START_LEN                                 RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ICR_ICR_H_START (W) */
#define RBA_REG_CIFISP_ICR_ICR_H_START_POS                                 RBA_REG_CIFISP_UL(7)
#define RBA_REG_CIFISP_ICR_ICR_H_START_LEN                                 RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ICR_ICR_WD_TRIG (W) */
#define RBA_REG_CIFISP_ICR_ICR_WD_TRIG_POS                                 RBA_REG_CIFISP_UL(19)
#define RBA_REG_CIFISP_ICR_ICR_WD_TRIG_LEN                                 RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ISR_ISR_ISP_OFF (W) */
#define RBA_REG_CIFISP_ISR_ISR_ISP_OFF_POS                                 RBA_REG_CIFISP_UL(0)
#define RBA_REG_CIFISP_ISR_ISR_ISP_OFF_LEN                                 RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ISR_ISR_FRAME (W) */
#define RBA_REG_CIFISP_ISR_ISR_FRAME_POS                                   RBA_REG_CIFISP_UL(1)
#define RBA_REG_CIFISP_ISR_ISR_FRAME_LEN                                   RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ISR_ISR_DATA_LOSS (W) */
#define RBA_REG_CIFISP_ISR_ISR_DATA_LOSS_POS                               RBA_REG_CIFISP_UL(2)
#define RBA_REG_CIFISP_ISR_ISR_DATA_LOSS_LEN                               RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ISR_ISR_PIC_SIZE_ERR (W) */
#define RBA_REG_CIFISP_ISR_ISR_PIC_SIZE_ERR_POS                            RBA_REG_CIFISP_UL(3)
#define RBA_REG_CIFISP_ISR_ISR_PIC_SIZE_ERR_LEN                            RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ISR_ISR_FRAME_IN (W) */
#define RBA_REG_CIFISP_ISR_ISR_FRAME_IN_POS                                RBA_REG_CIFISP_UL(5)
#define RBA_REG_CIFISP_ISR_ISR_FRAME_IN_LEN                                RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ISR_ISR_V_START (W) */
#define RBA_REG_CIFISP_ISR_ISR_V_START_POS                                 RBA_REG_CIFISP_UL(6)
#define RBA_REG_CIFISP_ISR_ISR_V_START_LEN                                 RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ISR_ISR_H_START (W) */
#define RBA_REG_CIFISP_ISR_ISR_H_START_POS                                 RBA_REG_CIFISP_UL(7)
#define RBA_REG_CIFISP_ISR_ISR_H_START_LEN                                 RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ISR_ISR_WD_TRIG (W) */
#define RBA_REG_CIFISP_ISR_ISR_WD_TRIG_POS                                 RBA_REG_CIFISP_UL(19)
#define RBA_REG_CIFISP_ISR_ISR_WD_TRIG_LEN                                 RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ERR_INFORM_SIZE_ERR (R) */
#define RBA_REG_CIFISP_ERR_INFORM_SIZE_ERR_POS                             RBA_REG_CIFISP_UL(0)
#define RBA_REG_CIFISP_ERR_INFORM_SIZE_ERR_LEN                             RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ERR_IS_SIZE_ERR (R) */
#define RBA_REG_CIFISP_ERR_IS_SIZE_ERR_POS                                 RBA_REG_CIFISP_UL(1)
#define RBA_REG_CIFISP_ERR_IS_SIZE_ERR_LEN                                 RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ERR_OUTFORM_SIZE_ERR (R) */
#define RBA_REG_CIFISP_ERR_OUTFORM_SIZE_ERR_POS                            RBA_REG_CIFISP_UL(2)
#define RBA_REG_CIFISP_ERR_OUTFORM_SIZE_ERR_LEN                            RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ERR_CLR_INFORM_SIZE_ERR_CLR (W) */
#define RBA_REG_CIFISP_ERR_CLR_INFORM_SIZE_ERR_CLR_POS                     RBA_REG_CIFISP_UL(0)
#define RBA_REG_CIFISP_ERR_CLR_INFORM_SIZE_ERR_CLR_LEN                     RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ERR_CLR_IS_SIZE_ERR_CLR (W) */
#define RBA_REG_CIFISP_ERR_CLR_IS_SIZE_ERR_CLR_POS                         RBA_REG_CIFISP_UL(1)
#define RBA_REG_CIFISP_ERR_CLR_IS_SIZE_ERR_CLR_LEN                         RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_ERR_CLR_OUTFORM_SIZE_ERR_CLR (W) */
#define RBA_REG_CIFISP_ERR_CLR_OUTFORM_SIZE_ERR_CLR_POS                    RBA_REG_CIFISP_UL(2)
#define RBA_REG_CIFISP_ERR_CLR_OUTFORM_SIZE_ERR_CLR_LEN                    RBA_REG_CIFISP_UL(1)

/* RBA_REG_CIFISP_FRAME_COUNT_FRAME_COUNTER (R) */
#define RBA_REG_CIFISP_FRAME_COUNT_FRAME_COUNTER_POS                       RBA_REG_CIFISP_UL(0)
#define RBA_REG_CIFISP_FRAME_COUNT_FRAME_COUNTER_LEN                       RBA_REG_CIFISP_UL(10)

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
