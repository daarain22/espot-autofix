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

 #ifndef RBA_CIFEP_IFX_DEV4B_H
 #define RBA_CIFEP_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_CIFEP_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module CIFEP on TC29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 IC_CTRL;                                         //[0xF00E4900] : Extra Path 1 Image Cropping Control Register
    volatile uint32 IC_RECENTER;                                     //[0xF00E4904] : Extra Path 1 Image Cropping Recenter Register
    volatile uint32 H_OFFS;                                          //[0xF00E4908] : Extra Path 1 Image Cropping Horizontal Offset of Output Window Register
    volatile uint32 V_OFFS;                                          //[0xF00E490C] : Extra Path 1 Image Cropping Vertical Offset Of Output Window Register
    volatile uint32 H_SIZE;                                          //[0xF00E4910] : Extra Path 1 Image Cropping Output Horizontal Picture Size Register
    volatile uint32 V_SIZE;                                          //[0xF00E4914] : Extra Path 1 Image Cropping Output Vertical Picture Size Register
    volatile uint32 IC_MAX_DX;                                       //[0xF00E4918] : Extra Path 1 Image Cropping Maximum Horizontal Displacement Register
    volatile uint32 IC_MAX_DY;                                       //[0xF00E491C] : Extra Path 1 Image Cropping Maximum Vertical Displacement Register
    volatile uint32 IC_DISPLACE;                                     //[0xF00E4920] : Extra Path 1 Image Cropping Camera Displacement Register
    volatile uint32 H_OFFS_SHD;                                      //[0xF00E4924] : Extra Path 1 Image Current Horizontal Offset Of Output Window Shadow Register
    volatile uint32 V_OFFS_SHD;                                      //[0xF00E4928] : Extra Path 1 Image Current Vertical Offset Of Output Window Shadow Register
    volatile uint32 H_SIZE_SHD;                                      //[0xF00E492C] : Extra Path 1 Image Current Output Horizontal Picture Size Shadow Register
    volatile uint32 V_SIZE_SHD;                                      //[0xF00E4930] : Extra Path 1 Image Current Output Vertical Picture Size Shadow Register
    volatile uint32 RESERVED0[51];                                   //[0xF00E4934...0xF00E49FF] : reserved space
} rba_Reg_CIF_Ep_tst;

typedef struct
{
    rba_Reg_CIF_Ep_tst             EP_1;
    rba_Reg_CIF_Ep_tst             EP_2;
    rba_Reg_CIF_Ep_tst             EP_3;
    rba_Reg_CIF_Ep_tst             EP_4;
    rba_Reg_CIF_Ep_tst             EP_5;
} rba_Reg_CIFEP_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_CIFEP_tst CIFEP          RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_CIFEP_1_IC_CTRL_IC_EN (RW) */
#define RBA_REG_CIFEP_1_IC_CTRL_IC_EN_POS                                  RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_1_IC_CTRL_IC_EN_LEN                                  RBA_REG_CIFEP_UL(1)

/* RBA_REG_CIFEP_1_IC_RECENTER_RECENTER (RW) */
#define RBA_REG_CIFEP_1_IC_RECENTER_RECENTER_POS                           RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_1_IC_RECENTER_RECENTER_LEN                           RBA_REG_CIFEP_UL(3)

/* RBA_REG_CIFEP_1_IC_H_OFFS_H_OFFS (RW) */
#define RBA_REG_CIFEP_1_IC_H_OFFS_H_OFFS_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_1_IC_H_OFFS_H_OFFS_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_1_IC_V_OFFS_V_OFFS (RW) */
#define RBA_REG_CIFEP_1_IC_V_OFFS_V_OFFS_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_1_IC_V_OFFS_V_OFFS_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_1_IC_H_SIZE_H_SIZE (RW) */
#define RBA_REG_CIFEP_1_IC_H_SIZE_H_SIZE_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_1_IC_H_SIZE_H_SIZE_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_1_IC_V_SIZE_V_SIZE (RW) */
#define RBA_REG_CIFEP_1_IC_V_SIZE_V_SIZE_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_1_IC_V_SIZE_V_SIZE_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_1_IC_MAX_DX_MAX_DX (RW) */
#define RBA_REG_CIFEP_1_IC_MAX_DX_MAX_DX_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_1_IC_MAX_DX_MAX_DX_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_1_IC_MAX_DY_MAX_DY (RW) */
#define RBA_REG_CIFEP_1_IC_MAX_DY_MAX_DY_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_1_IC_MAX_DY_MAX_DY_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_1_IC_DISPLACE_DX (RW) */
#define RBA_REG_CIFEP_1_IC_DISPLACE_DX_POS                                 RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_1_IC_DISPLACE_DX_LEN                                 RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_1_IC_DISPLACE_DY (RW) */
#define RBA_REG_CIFEP_1_IC_DISPLACE_DY_POS                                 RBA_REG_CIFEP_UL(16)
#define RBA_REG_CIFEP_1_IC_DISPLACE_DY_LEN                                 RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_1_IC_H_OFFS_SHD_H_OFFS_SHD (R) */
#define RBA_REG_CIFEP_1_IC_H_OFFS_SHD_H_OFFS_SHD_POS                       RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_1_IC_H_OFFS_SHD_H_OFFS_SHD_LEN                       RBA_REG_CIFEP_UL(13)

/* RBA_REG_CIFEP_1_IC_V_OFFS_SHD_V_OFFS_SHD (R) */
#define RBA_REG_CIFEP_1_IC_V_OFFS_SHD_V_OFFS_SHD_POS                       RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_1_IC_V_OFFS_SHD_V_OFFS_SHD_LEN                       RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_1_IC_H_SIZE_SHD_H_SIZE_SHD (R) */
#define RBA_REG_CIFEP_1_IC_H_SIZE_SHD_H_SIZE_SHD_POS                       RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_1_IC_H_SIZE_SHD_H_SIZE_SHD_LEN                       RBA_REG_CIFEP_UL(13)

/* RBA_REG_CIFEP_1_IC_V_SIZE_SHD_V_SIZE_SHD (R) */
#define RBA_REG_CIFEP_1_IC_V_SIZE_SHD_V_SIZE_SHD_POS                       RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_1_IC_V_SIZE_SHD_V_SIZE_SHD_LEN                       RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_2_IC_CTRL_IC_EN (RW) */
#define RBA_REG_CIFEP_2_IC_CTRL_IC_EN_POS                                  RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_2_IC_CTRL_IC_EN_LEN                                  RBA_REG_CIFEP_UL(1)

/* RBA_REG_CIFEP_2_IC_RECENTER_RECENTER (RW) */
#define RBA_REG_CIFEP_2_IC_RECENTER_RECENTER_POS                           RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_2_IC_RECENTER_RECENTER_LEN                           RBA_REG_CIFEP_UL(3)

/* RBA_REG_CIFEP_2_IC_H_OFFS_H_OFFS (RW) */
#define RBA_REG_CIFEP_2_IC_H_OFFS_H_OFFS_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_2_IC_H_OFFS_H_OFFS_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_2_IC_V_OFFS_V_OFFS (RW) */
#define RBA_REG_CIFEP_2_IC_V_OFFS_V_OFFS_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_2_IC_V_OFFS_V_OFFS_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_2_IC_H_SIZE_H_SIZE (RW) */
#define RBA_REG_CIFEP_2_IC_H_SIZE_H_SIZE_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_2_IC_H_SIZE_H_SIZE_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_2_IC_V_SIZE_V_SIZE (RW) */
#define RBA_REG_CIFEP_2_IC_V_SIZE_V_SIZE_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_2_IC_V_SIZE_V_SIZE_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_2_IC_MAX_DX_MAX_DX (RW) */
#define RBA_REG_CIFEP_2_IC_MAX_DX_MAX_DX_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_2_IC_MAX_DX_MAX_DX_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_2_IC_MAX_DY_MAX_DY (RW) */
#define RBA_REG_CIFEP_2_IC_MAX_DY_MAX_DY_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_2_IC_MAX_DY_MAX_DY_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_2_IC_DISPLACE_DX (RW) */
#define RBA_REG_CIFEP_2_IC_DISPLACE_DX_POS                                 RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_2_IC_DISPLACE_DX_LEN                                 RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_2_IC_DISPLACE_DY (RW) */
#define RBA_REG_CIFEP_2_IC_DISPLACE_DY_POS                                 RBA_REG_CIFEP_UL(16)
#define RBA_REG_CIFEP_2_IC_DISPLACE_DY_LEN                                 RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_2_IC_H_OFFS_SHD_H_OFFS_SHD (R) */
#define RBA_REG_CIFEP_2_IC_H_OFFS_SHD_H_OFFS_SHD_POS                       RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_2_IC_H_OFFS_SHD_H_OFFS_SHD_LEN                       RBA_REG_CIFEP_UL(13)

/* RBA_REG_CIFEP_2_IC_V_OFFS_SHD_V_OFFS_SHD (R) */
#define RBA_REG_CIFEP_2_IC_V_OFFS_SHD_V_OFFS_SHD_POS                       RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_2_IC_V_OFFS_SHD_V_OFFS_SHD_LEN                       RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_2_IC_H_SIZE_SHD_H_SIZE_SHD (R) */
#define RBA_REG_CIFEP_2_IC_H_SIZE_SHD_H_SIZE_SHD_POS                       RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_2_IC_H_SIZE_SHD_H_SIZE_SHD_LEN                       RBA_REG_CIFEP_UL(13)

/* RBA_REG_CIFEP_2_IC_V_SIZE_SHD_V_SIZE_SHD (R) */
#define RBA_REG_CIFEP_2_IC_V_SIZE_SHD_V_SIZE_SHD_POS                       RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_2_IC_V_SIZE_SHD_V_SIZE_SHD_LEN                       RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_3_IC_CTRL_IC_EN (RW) */
#define RBA_REG_CIFEP_3_IC_CTRL_IC_EN_POS                                  RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_3_IC_CTRL_IC_EN_LEN                                  RBA_REG_CIFEP_UL(1)

/* RBA_REG_CIFEP_3_IC_RECENTER_RECENTER (RW) */
#define RBA_REG_CIFEP_3_IC_RECENTER_RECENTER_POS                           RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_3_IC_RECENTER_RECENTER_LEN                           RBA_REG_CIFEP_UL(3)

/* RBA_REG_CIFEP_3_IC_H_OFFS_H_OFFS (RW) */
#define RBA_REG_CIFEP_3_IC_H_OFFS_H_OFFS_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_3_IC_H_OFFS_H_OFFS_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_3_IC_V_OFFS_V_OFFS (RW) */
#define RBA_REG_CIFEP_3_IC_V_OFFS_V_OFFS_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_3_IC_V_OFFS_V_OFFS_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_3_IC_H_SIZE_H_SIZE (RW) */
#define RBA_REG_CIFEP_3_IC_H_SIZE_H_SIZE_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_3_IC_H_SIZE_H_SIZE_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_3_IC_V_SIZE_V_SIZE (RW) */
#define RBA_REG_CIFEP_3_IC_V_SIZE_V_SIZE_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_3_IC_V_SIZE_V_SIZE_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_3_IC_MAX_DX_MAX_DX (RW) */
#define RBA_REG_CIFEP_3_IC_MAX_DX_MAX_DX_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_3_IC_MAX_DX_MAX_DX_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_3_IC_MAX_DY_MAX_DY (RW) */
#define RBA_REG_CIFEP_3_IC_MAX_DY_MAX_DY_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_3_IC_MAX_DY_MAX_DY_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_3_IC_DISPLACE_DX (RW) */
#define RBA_REG_CIFEP_3_IC_DISPLACE_DX_POS                                 RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_3_IC_DISPLACE_DX_LEN                                 RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_3_IC_DISPLACE_DY (RW) */
#define RBA_REG_CIFEP_3_IC_DISPLACE_DY_POS                                 RBA_REG_CIFEP_UL(16)
#define RBA_REG_CIFEP_3_IC_DISPLACE_DY_LEN                                 RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_3_IC_H_OFFS_SHD_H_OFFS_SHD (R) */
#define RBA_REG_CIFEP_3_IC_H_OFFS_SHD_H_OFFS_SHD_POS                       RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_3_IC_H_OFFS_SHD_H_OFFS_SHD_LEN                       RBA_REG_CIFEP_UL(13)

/* RBA_REG_CIFEP_3_IC_V_OFFS_SHD_V_OFFS_SHD (R) */
#define RBA_REG_CIFEP_3_IC_V_OFFS_SHD_V_OFFS_SHD_POS                       RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_3_IC_V_OFFS_SHD_V_OFFS_SHD_LEN                       RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_3_IC_H_SIZE_SHD_H_SIZE_SHD (R) */
#define RBA_REG_CIFEP_3_IC_H_SIZE_SHD_H_SIZE_SHD_POS                       RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_3_IC_H_SIZE_SHD_H_SIZE_SHD_LEN                       RBA_REG_CIFEP_UL(13)

/* RBA_REG_CIFEP_3_IC_V_SIZE_SHD_V_SIZE_SHD (R) */
#define RBA_REG_CIFEP_3_IC_V_SIZE_SHD_V_SIZE_SHD_POS                       RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_3_IC_V_SIZE_SHD_V_SIZE_SHD_LEN                       RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_4_IC_CTRL_IC_EN (RW) */
#define RBA_REG_CIFEP_4_IC_CTRL_IC_EN_POS                                  RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_4_IC_CTRL_IC_EN_LEN                                  RBA_REG_CIFEP_UL(1)

/* RBA_REG_CIFEP_4_IC_RECENTER_RECENTER (RW) */
#define RBA_REG_CIFEP_4_IC_RECENTER_RECENTER_POS                           RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_4_IC_RECENTER_RECENTER_LEN                           RBA_REG_CIFEP_UL(3)

/* RBA_REG_CIFEP_4_IC_H_OFFS_H_OFFS (RW) */
#define RBA_REG_CIFEP_4_IC_H_OFFS_H_OFFS_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_4_IC_H_OFFS_H_OFFS_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_4_IC_V_OFFS_V_OFFS (RW) */
#define RBA_REG_CIFEP_4_IC_V_OFFS_V_OFFS_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_4_IC_V_OFFS_V_OFFS_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_4_IC_H_SIZE_H_SIZE (RW) */
#define RBA_REG_CIFEP_4_IC_H_SIZE_H_SIZE_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_4_IC_H_SIZE_H_SIZE_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_4_IC_V_SIZE_V_SIZE (RW) */
#define RBA_REG_CIFEP_4_IC_V_SIZE_V_SIZE_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_4_IC_V_SIZE_V_SIZE_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_4_IC_MAX_DX_MAX_DX (RW) */
#define RBA_REG_CIFEP_4_IC_MAX_DX_MAX_DX_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_4_IC_MAX_DX_MAX_DX_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_4_IC_MAX_DY_MAX_DY (RW) */
#define RBA_REG_CIFEP_4_IC_MAX_DY_MAX_DY_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_4_IC_MAX_DY_MAX_DY_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_4_IC_DISPLACE_DX (RW) */
#define RBA_REG_CIFEP_4_IC_DISPLACE_DX_POS                                 RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_4_IC_DISPLACE_DX_LEN                                 RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_4_IC_DISPLACE_DY (RW) */
#define RBA_REG_CIFEP_4_IC_DISPLACE_DY_POS                                 RBA_REG_CIFEP_UL(16)
#define RBA_REG_CIFEP_4_IC_DISPLACE_DY_LEN                                 RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_4_IC_H_OFFS_SHD_H_OFFS_SHD (R) */
#define RBA_REG_CIFEP_4_IC_H_OFFS_SHD_H_OFFS_SHD_POS                       RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_4_IC_H_OFFS_SHD_H_OFFS_SHD_LEN                       RBA_REG_CIFEP_UL(13)

/* RBA_REG_CIFEP_4_IC_V_OFFS_SHD_V_OFFS_SHD (R) */
#define RBA_REG_CIFEP_4_IC_V_OFFS_SHD_V_OFFS_SHD_POS                       RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_4_IC_V_OFFS_SHD_V_OFFS_SHD_LEN                       RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_4_IC_H_SIZE_SHD_H_SIZE_SHD (R) */
#define RBA_REG_CIFEP_4_IC_H_SIZE_SHD_H_SIZE_SHD_POS                       RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_4_IC_H_SIZE_SHD_H_SIZE_SHD_LEN                       RBA_REG_CIFEP_UL(13)

/* RBA_REG_CIFEP_4_IC_V_SIZE_SHD_V_SIZE_SHD (R) */
#define RBA_REG_CIFEP_4_IC_V_SIZE_SHD_V_SIZE_SHD_POS                       RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_4_IC_V_SIZE_SHD_V_SIZE_SHD_LEN                       RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_5_IC_CTRL_IC_EN (RW) */
#define RBA_REG_CIFEP_5_IC_CTRL_IC_EN_POS                                  RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_5_IC_CTRL_IC_EN_LEN                                  RBA_REG_CIFEP_UL(1)

/* RBA_REG_CIFEP_5_IC_RECENTER_RECENTER (RW) */
#define RBA_REG_CIFEP_5_IC_RECENTER_RECENTER_POS                           RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_5_IC_RECENTER_RECENTER_LEN                           RBA_REG_CIFEP_UL(3)

/* RBA_REG_CIFEP_5_IC_H_OFFS_H_OFFS (RW) */
#define RBA_REG_CIFEP_5_IC_H_OFFS_H_OFFS_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_5_IC_H_OFFS_H_OFFS_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_5_IC_V_OFFS_V_OFFS (RW) */
#define RBA_REG_CIFEP_5_IC_V_OFFS_V_OFFS_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_5_IC_V_OFFS_V_OFFS_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_5_IC_H_SIZE_H_SIZE (RW) */
#define RBA_REG_CIFEP_5_IC_H_SIZE_H_SIZE_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_5_IC_H_SIZE_H_SIZE_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_5_IC_V_SIZE_V_SIZE (RW) */
#define RBA_REG_CIFEP_5_IC_V_SIZE_V_SIZE_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_5_IC_V_SIZE_V_SIZE_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_5_IC_MAX_DX_MAX_DX (RW) */
#define RBA_REG_CIFEP_5_IC_MAX_DX_MAX_DX_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_5_IC_MAX_DX_MAX_DX_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_5_IC_MAX_DY_MAX_DY (RW) */
#define RBA_REG_CIFEP_5_IC_MAX_DY_MAX_DY_POS                               RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_5_IC_MAX_DY_MAX_DY_LEN                               RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_5_IC_DISPLACE_DX (RW) */
#define RBA_REG_CIFEP_5_IC_DISPLACE_DX_POS                                 RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_5_IC_DISPLACE_DX_LEN                                 RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_5_IC_DISPLACE_DY (RW) */
#define RBA_REG_CIFEP_5_IC_DISPLACE_DY_POS                                 RBA_REG_CIFEP_UL(16)
#define RBA_REG_CIFEP_5_IC_DISPLACE_DY_LEN                                 RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_5_IC_H_OFFS_SHD_H_OFFS_SHD (R) */
#define RBA_REG_CIFEP_5_IC_H_OFFS_SHD_H_OFFS_SHD_POS                       RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_5_IC_H_OFFS_SHD_H_OFFS_SHD_LEN                       RBA_REG_CIFEP_UL(13)

/* RBA_REG_CIFEP_5_IC_V_OFFS_SHD_V_OFFS_SHD (R) */
#define RBA_REG_CIFEP_5_IC_V_OFFS_SHD_V_OFFS_SHD_POS                       RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_5_IC_V_OFFS_SHD_V_OFFS_SHD_LEN                       RBA_REG_CIFEP_UL(12)

/* RBA_REG_CIFEP_5_IC_H_SIZE_SHD_H_SIZE_SHD (R) */
#define RBA_REG_CIFEP_5_IC_H_SIZE_SHD_H_SIZE_SHD_POS                       RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_5_IC_H_SIZE_SHD_H_SIZE_SHD_LEN                       RBA_REG_CIFEP_UL(13)

/* RBA_REG_CIFEP_5_IC_V_SIZE_SHD_V_SIZE_SHD (R) */
#define RBA_REG_CIFEP_5_IC_V_SIZE_SHD_V_SIZE_SHD_POS                       RBA_REG_CIFEP_UL(0)
#define RBA_REG_CIFEP_5_IC_V_SIZE_SHD_V_SIZE_SHD_LEN                       RBA_REG_CIFEP_UL(12)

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
