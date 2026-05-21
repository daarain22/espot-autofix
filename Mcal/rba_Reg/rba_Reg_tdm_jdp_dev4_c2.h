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

 #ifndef RBA_TDM_JDP_DEV4_C2_H
 #define RBA_TDM_JDP_DEV4_C2_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_TDM_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module TDM on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 TDRSR;                                           //[0xFFF34000] : TDR Status Register
    volatile uint32 LFPAR;                                           //[0xFFF34004] : Last Flash Programmed Address Register
    volatile uint32 DBA;                                             //[0xFFF34008] : Diary Base Address
    volatile uint32 RESERVED0[1];                                    //[0xFFF3400C...0xFFF3400F] : reserved space
    volatile uint32 STO_KEY[6];                                      //[0xFFF34010...0xFFF34020] : Software Tamper Override Key Region
} rba_Reg_TDM_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_TDM_tst TDM              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_TDM_TDRSR_TDRSR0 (RO) */
#define RBA_REG_TDM_TDRSR_TDRSR0_POS                                       RBA_REG_TDM_UL(0)
#define RBA_REG_TDM_TDRSR_TDRSR0_LEN                                       RBA_REG_TDM_UL(1)

/* RBA_REG_TDM_TDRSR_TDRSR1 (RO) */
#define RBA_REG_TDM_TDRSR_TDRSR1_POS                                       RBA_REG_TDM_UL(1)
#define RBA_REG_TDM_TDRSR_TDRSR1_LEN                                       RBA_REG_TDM_UL(1)

/* RBA_REG_TDM_TDRSR_TDRSR2 (RO) */
#define RBA_REG_TDM_TDRSR_TDRSR2_POS                                       RBA_REG_TDM_UL(2)
#define RBA_REG_TDM_TDRSR_TDRSR2_LEN                                       RBA_REG_TDM_UL(1)

/* RBA_REG_TDM_TDRSR_TDRSR3 (RO) */
#define RBA_REG_TDM_TDRSR_TDRSR3_POS                                       RBA_REG_TDM_UL(3)
#define RBA_REG_TDM_TDRSR_TDRSR3_LEN                                       RBA_REG_TDM_UL(1)

/* RBA_REG_TDM_TDRSR_TDRSR4 (RO) */
#define RBA_REG_TDM_TDRSR_TDRSR4_POS                                       RBA_REG_TDM_UL(4)
#define RBA_REG_TDM_TDRSR_TDRSR4_LEN                                       RBA_REG_TDM_UL(1)

/* RBA_REG_TDM_TDRSR_TDRSR5 (RO) */
#define RBA_REG_TDM_TDRSR_TDRSR5_POS                                       RBA_REG_TDM_UL(5)
#define RBA_REG_TDM_TDRSR_TDRSR5_LEN                                       RBA_REG_TDM_UL(1)

/* RBA_REG_TDM_LFPAR_LFPAR (RO) */
#define RBA_REG_TDM_LFPAR_LFPAR_POS                                        RBA_REG_TDM_UL(0)
#define RBA_REG_TDM_LFPAR_LFPAR_LEN                                        RBA_REG_TDM_UL(24)

/* RBA_REG_TDM_DBA_DBA (RO) */
#define RBA_REG_TDM_DBA_DBA_POS                                            RBA_REG_TDM_UL(0)
#define RBA_REG_TDM_DBA_DBA_LEN                                            RBA_REG_TDM_UL(32)

/* RBA_REG_TDM_STO_KEYx_STO_KEY (RO) */
#define RBA_REG_TDM_STO_KEYx_STO_KEY_POS                                   RBA_REG_TDM_UL(0)
#define RBA_REG_TDM_STO_KEYx_STO_KEY_LEN                                   RBA_REG_TDM_UL(32)

/* Compatibility macros */

/* RBA_REG_TDM_TDRSR_TDRS5 (RO) */
#define RBA_REG_TDM_TDRSR_TDRS5_POS                                        RBA_REG_TDM_UL(5)
#define RBA_REG_TDM_TDRSR_TDRS5_LEN                                        RBA_REG_TDM_UL(1)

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
