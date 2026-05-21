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

 #ifndef RBA_CIFISPIS_IFX_DEV4B_H
 #define RBA_CIFISPIS_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_CIFISPIS_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module CIFISPIS on TC29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CTRL;                                            //[0xF00E4300] : ISP Image Stabilization Control Register
    volatile uint32 RECENTER;                                        //[0xF00E4304] : ISP Image Stabilization Recenter Register
    volatile uint32 H_OFFS;                                          //[0xF00E4308] : ISP Image Stabilization Horizontal Offset Of Output Window Register
    volatile uint32 V_OFFS;                                          //[0xF00E430C] : ISP Image Stabilization Vertical Offset Of Output Window Register
    volatile uint32 H_SIZE;                                          //[0xF00E4310] : ISP Image Stabilization Output Horizontal Picture Size Register
    volatile uint32 V_SIZE;                                          //[0xF00E4314] : ISP Image Stabilization Output Vertical Picture Size Register
    volatile uint32 MAX_DX;                                          //[0xF00E4318] : ISP Image Stabilization Maximum Horizontal Displacement Register
    volatile uint32 MAX_DY;                                          //[0xF00E431C] : ISP Image Stabilization Maximum Vertical Displacement Register
    volatile uint32 DISPLACE;                                        //[0xF00E4320] : ISP Image Stabilization Camera Displacement Register
    volatile uint32 H_OFFS_SHD;                                      //[0xF00E4324] : SP Image Current Horizontal Offset Of Output Window Shadow Register
    volatile uint32 V_OFFS_SHD;                                      //[0xF00E4328] : ISP Image Current Vertical Offset Of Output Window Shadow Register
    volatile uint32 H_SIZE_SHD;                                      //[0xF00E432C] : ISP Image Current Output Horizontal Picture Size Shadow Register
    volatile uint32 V_SIZE_SHD;                                      //[0xF00E4330] : ISP Image Current Output Vertical Picture Size Shadow Register
} rba_Reg_CIFISPIS_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_CIFISPIS_tst CIFISPIS    RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_CIFISPIS_CTRL_IS_EN (RW) */
#define RBA_REG_CIFISPIS_CTRL_IS_EN_POS                                    RBA_REG_CIFISPIS_UL(0)
#define RBA_REG_CIFISPIS_CTRL_IS_EN_LEN                                    RBA_REG_CIFISPIS_UL(1)

/* RBA_REG_CIFISPIS_RECENTER_RECENTER (RW) */
#define RBA_REG_CIFISPIS_RECENTER_RECENTER_POS                             RBA_REG_CIFISPIS_UL(0)
#define RBA_REG_CIFISPIS_RECENTER_RECENTER_LEN                             RBA_REG_CIFISPIS_UL(3)

/* RBA_REG_CIFISPIS_H_OFFS_IS_H_OFFS (RW) */
#define RBA_REG_CIFISPIS_H_OFFS_IS_H_OFFS_POS                              RBA_REG_CIFISPIS_UL(0)
#define RBA_REG_CIFISPIS_H_OFFS_IS_H_OFFS_LEN                              RBA_REG_CIFISPIS_UL(12)

/* RBA_REG_CIFISPIS_V_OFFS_IS_V_OFFS (RW) */
#define RBA_REG_CIFISPIS_V_OFFS_IS_V_OFFS_POS                              RBA_REG_CIFISPIS_UL(0)
#define RBA_REG_CIFISPIS_V_OFFS_IS_V_OFFS_LEN                              RBA_REG_CIFISPIS_UL(12)

/* RBA_REG_CIFISPIS_H_SIZE_IS_H_SIZE (RW) */
#define RBA_REG_CIFISPIS_H_SIZE_IS_H_SIZE_POS                              RBA_REG_CIFISPIS_UL(0)
#define RBA_REG_CIFISPIS_H_SIZE_IS_H_SIZE_LEN                              RBA_REG_CIFISPIS_UL(12)

/* RBA_REG_CIFISPIS_V_SIZE_IS_V_SIZE (RW) */
#define RBA_REG_CIFISPIS_V_SIZE_IS_V_SIZE_POS                              RBA_REG_CIFISPIS_UL(0)
#define RBA_REG_CIFISPIS_V_SIZE_IS_V_SIZE_LEN                              RBA_REG_CIFISPIS_UL(12)

/* RBA_REG_CIFISPIS_MAX_DX_IS_MAX_DX (RW) */
#define RBA_REG_CIFISPIS_MAX_DX_IS_MAX_DX_POS                              RBA_REG_CIFISPIS_UL(0)
#define RBA_REG_CIFISPIS_MAX_DX_IS_MAX_DX_LEN                              RBA_REG_CIFISPIS_UL(12)

/* RBA_REG_CIFISPIS_MAX_DY_IS_MAX_DY (RW) */
#define RBA_REG_CIFISPIS_MAX_DY_IS_MAX_DY_POS                              RBA_REG_CIFISPIS_UL(0)
#define RBA_REG_CIFISPIS_MAX_DY_IS_MAX_DY_LEN                              RBA_REG_CIFISPIS_UL(12)

/* RBA_REG_CIFISPIS_DISPLACE_DX (RW) */
#define RBA_REG_CIFISPIS_DISPLACE_DX_POS                                   RBA_REG_CIFISPIS_UL(0)
#define RBA_REG_CIFISPIS_DISPLACE_DX_LEN                                   RBA_REG_CIFISPIS_UL(12)

/* RBA_REG_CIFISPIS_DISPLACE_DY (RW) */
#define RBA_REG_CIFISPIS_DISPLACE_DY_POS                                   RBA_REG_CIFISPIS_UL(16)
#define RBA_REG_CIFISPIS_DISPLACE_DY_LEN                                   RBA_REG_CIFISPIS_UL(12)

/* RBA_REG_CIFISPIS_H_OFFS_SHD_IS_H_OFFS_SHD (R) */
#define RBA_REG_CIFISPIS_H_OFFS_SHD_IS_H_OFFS_SHD_POS                      RBA_REG_CIFISPIS_UL(0)
#define RBA_REG_CIFISPIS_H_OFFS_SHD_IS_H_OFFS_SHD_LEN                      RBA_REG_CIFISPIS_UL(13)

/* RBA_REG_CIFISPIS_V_OFFS_SHD_IS_V_OFFS_SHD (R) */
#define RBA_REG_CIFISPIS_V_OFFS_SHD_IS_V_OFFS_SHD_POS                      RBA_REG_CIFISPIS_UL(0)
#define RBA_REG_CIFISPIS_V_OFFS_SHD_IS_V_OFFS_SHD_LEN                      RBA_REG_CIFISPIS_UL(12)

/* RBA_REG_CIFISPIS_H_SIZE_SHD_ISP_H_SIZE_SHD (R) */
#define RBA_REG_CIFISPIS_H_SIZE_SHD_ISP_H_SIZE_SHD_POS                     RBA_REG_CIFISPIS_UL(0)
#define RBA_REG_CIFISPIS_H_SIZE_SHD_ISP_H_SIZE_SHD_LEN                     RBA_REG_CIFISPIS_UL(13)

/* RBA_REG_CIFISPIS_V_SIZE_SHD_ISP_V_SIZE_SHD (R) */
#define RBA_REG_CIFISPIS_V_SIZE_SHD_ISP_V_SIZE_SHD_POS                     RBA_REG_CIFISPIS_UL(0)
#define RBA_REG_CIFISPIS_V_SIZE_SHD_ISP_V_SIZE_SHD_LEN                     RBA_REG_CIFISPIS_UL(12)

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
