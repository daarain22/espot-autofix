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

 #ifndef RBA_FPU_IFX_DEV3D_H
 #define RBA_FPU_IFX_DEV3D_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_FPU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module FPU on TC27x-D-C
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* This defines can only be used with _mtcr() _mfcr(). They are NOT usable with __mtcr __mfcr */
#define RBA_REG_FPU_TRAP_CON_MXCR_OFFSET        0xA000
#define RBA_REG_FPU_TRAP_PC_MXCR_OFFSET            0xA004
#define RBA_REG_FPU_TRAP_OPC_MXCR_OFFSET        0xA008
#define RBA_REG_FPU_TRAP_SRC1_MXCR_OFFSET        0xA010
#define RBA_REG_FPU_TRAP_SRC2_MXCR_OFFSET        0xA014
#define RBA_REG_FPU_TRAP_SRC3_MXCR_OFFSET        0xA018
#if 0
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 TRAP_CON;                                        //[0xF881A000] : CPU0 Trap Control Register
    volatile uint32 TRAP_PC;                                         //[0xF881A004] : CPU0 Trapping Instruction Program Counter Register
    volatile uint32 TRAP_OPC;                                        //[0xF881A008] : CPU0 Trapping Instruction Opcode Register
    volatile uint32 RESERVED0[1];                                    //[0xF881A00C...0xF881A00F] : reserved space
    volatile uint32 TRAP_SRC1;                                       //[0xF881A010] : CPU0 Trapping Instruction Operand Register
    volatile uint32 TRAP_SRC2;                                       //[0xF881A014] : CPU0 Trapping Instruction Operand Register
    volatile uint32 TRAP_SRC3;                                       //[0xF881A018] : Trapping Instruction Operand Register
} rba_Reg_FPU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_FPU_tst FPU0             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_FPU_tst FPU1             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_FPU_tst FPU2             RBA_REG_ATTR_MEM_BSS_SECTION;

#endif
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

/* RBA_REG_FPU_TRAP_CON_TST (RH) */
#define RBA_REG_FPU_TRAP_CON_TST_POS                                       RBA_REG_FPU_UL(0)
#define RBA_REG_FPU_TRAP_CON_TST_LEN                                       RBA_REG_FPU_UL(1)

/* RBA_REG_FPU_TRAP_CON_TCL (W) */
#define RBA_REG_FPU_TRAP_CON_TCL_POS                                       RBA_REG_FPU_UL(1)
#define RBA_REG_FPU_TRAP_CON_TCL_LEN                                       RBA_REG_FPU_UL(1)

/* RBA_REG_FPU_TRAP_CON_RM (RH) */
#define RBA_REG_FPU_TRAP_CON_RM_POS                                        RBA_REG_FPU_UL(8)
#define RBA_REG_FPU_TRAP_CON_RM_LEN                                        RBA_REG_FPU_UL(2)

/* RBA_REG_FPU_TRAP_CON_FXE (RW) */
#define RBA_REG_FPU_TRAP_CON_FXE_POS                                       RBA_REG_FPU_UL(18)
#define RBA_REG_FPU_TRAP_CON_FXE_LEN                                       RBA_REG_FPU_UL(1)

/* RBA_REG_FPU_TRAP_CON_FUE (RW) */
#define RBA_REG_FPU_TRAP_CON_FUE_POS                                       RBA_REG_FPU_UL(19)
#define RBA_REG_FPU_TRAP_CON_FUE_LEN                                       RBA_REG_FPU_UL(1)

/* RBA_REG_FPU_TRAP_CON_FZE (RW) */
#define RBA_REG_FPU_TRAP_CON_FZE_POS                                       RBA_REG_FPU_UL(20)
#define RBA_REG_FPU_TRAP_CON_FZE_LEN                                       RBA_REG_FPU_UL(1)

/* RBA_REG_FPU_TRAP_CON_FVE (RW) */
#define RBA_REG_FPU_TRAP_CON_FVE_POS                                       RBA_REG_FPU_UL(21)
#define RBA_REG_FPU_TRAP_CON_FVE_LEN                                       RBA_REG_FPU_UL(1)

/* RBA_REG_FPU_TRAP_CON_FIE (RW) */
#define RBA_REG_FPU_TRAP_CON_FIE_POS                                       RBA_REG_FPU_UL(22)
#define RBA_REG_FPU_TRAP_CON_FIE_LEN                                       RBA_REG_FPU_UL(1)

/* RBA_REG_FPU_TRAP_CON_FX (RH) */
#define RBA_REG_FPU_TRAP_CON_FX_POS                                        RBA_REG_FPU_UL(26)
#define RBA_REG_FPU_TRAP_CON_FX_LEN                                        RBA_REG_FPU_UL(1)

/* RBA_REG_FPU_TRAP_CON_FU (RH) */
#define RBA_REG_FPU_TRAP_CON_FU_POS                                        RBA_REG_FPU_UL(27)
#define RBA_REG_FPU_TRAP_CON_FU_LEN                                        RBA_REG_FPU_UL(1)

/* RBA_REG_FPU_TRAP_CON_FZ (RH) */
#define RBA_REG_FPU_TRAP_CON_FZ_POS                                        RBA_REG_FPU_UL(28)
#define RBA_REG_FPU_TRAP_CON_FZ_LEN                                        RBA_REG_FPU_UL(1)

/* RBA_REG_FPU_TRAP_CON_FV (RH) */
#define RBA_REG_FPU_TRAP_CON_FV_POS                                        RBA_REG_FPU_UL(29)
#define RBA_REG_FPU_TRAP_CON_FV_LEN                                        RBA_REG_FPU_UL(1)

/* RBA_REG_FPU_TRAP_CON_FI (RH) */
#define RBA_REG_FPU_TRAP_CON_FI_POS                                        RBA_REG_FPU_UL(30)
#define RBA_REG_FPU_TRAP_CON_FI_LEN                                        RBA_REG_FPU_UL(1)

/* RBA_REG_FPU_TRAP_PC_PC (RH) */
#define RBA_REG_FPU_TRAP_PC_PC_POS                                         RBA_REG_FPU_UL(0)
#define RBA_REG_FPU_TRAP_PC_PC_LEN                                         RBA_REG_FPU_UL(32)

/* RBA_REG_FPU_TRAP_OPC_OPC (RH) */
#define RBA_REG_FPU_TRAP_OPC_OPC_POS                                       RBA_REG_FPU_UL(0)
#define RBA_REG_FPU_TRAP_OPC_OPC_LEN                                       RBA_REG_FPU_UL(8)

/* RBA_REG_FPU_TRAP_OPC_FMT (RH) */
#define RBA_REG_FPU_TRAP_OPC_FMT_POS                                       RBA_REG_FPU_UL(8)
#define RBA_REG_FPU_TRAP_OPC_FMT_LEN                                       RBA_REG_FPU_UL(1)

/* RBA_REG_FPU_TRAP_OPC_DREG (RH) */
#define RBA_REG_FPU_TRAP_OPC_DREG_POS                                      RBA_REG_FPU_UL(16)
#define RBA_REG_FPU_TRAP_OPC_DREG_LEN                                      RBA_REG_FPU_UL(4)

/* RBA_REG_FPU_TRAP_SRC1_SRC1 (RH) */
#define RBA_REG_FPU_TRAP_SRC1_SRC1_POS                                     RBA_REG_FPU_UL(0)
#define RBA_REG_FPU_TRAP_SRC1_SRC1_LEN                                     RBA_REG_FPU_UL(32)

/* RBA_REG_FPU_TRAP_SRC2_SRC2 (RH) */
#define RBA_REG_FPU_TRAP_SRC2_SRC2_POS                                     RBA_REG_FPU_UL(0)
#define RBA_REG_FPU_TRAP_SRC2_SRC2_LEN                                     RBA_REG_FPU_UL(32)

/* RBA_REG_FPU_TRAP_SRC3_SRC3 (RH) */
#define RBA_REG_FPU_TRAP_SRC3_SRC3_POS                                     RBA_REG_FPU_UL(0)
#define RBA_REG_FPU_TRAP_SRC3_SRC3_LEN                                     RBA_REG_FPU_UL(32)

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
