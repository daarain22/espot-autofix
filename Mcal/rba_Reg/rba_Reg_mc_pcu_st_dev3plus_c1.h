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

#ifndef RBA_MC_PCU_ST_DEV3PLUS_C1_H
#define RBA_MC_PCU_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_MC_PCU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module MC_PCU on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 PCU_PCONF[2];                                    //[0xF7FA0000...0xF7FA0004] : Power Domain #0 Configuration Register
    volatile uint32 RESERVED0[14];                                   //[0xF7FA0008...0xF7FA003F] : reserved space
    volatile uint32 PCU_PSTAT;                                       //[0xF7FA0040] : Power Domain Status Register
} rba_Reg_MC_PCU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_MC_PCU_tst MC_PCU        RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_MC_PCU_PCU_PCONFx_RST (RO) */
#define RBA_REG_MC_PCU_PCU_PCONFx_RST_POS                                  RBA_REG_MC_PCU_UL(0)
#define RBA_REG_MC_PCU_PCU_PCONFx_RST_LEN                                  RBA_REG_MC_PCU_UL(1)

/* RBA_REG_MC_PCU_PCU_PCONFx_TEST (RO) */
#define RBA_REG_MC_PCU_PCU_PCONFx_TEST_POS                                 RBA_REG_MC_PCU_UL(1)
#define RBA_REG_MC_PCU_PCU_PCONFx_TEST_LEN                                 RBA_REG_MC_PCU_UL(1)

/* RBA_REG_MC_PCU_PCU_PCONFx_SAFE (RO) */
#define RBA_REG_MC_PCU_PCU_PCONFx_SAFE_POS                                 RBA_REG_MC_PCU_UL(2)
#define RBA_REG_MC_PCU_PCU_PCONFx_SAFE_LEN                                 RBA_REG_MC_PCU_UL(1)

/* RBA_REG_MC_PCU_PCU_PCONFx_DRUN (RO) */
#define RBA_REG_MC_PCU_PCU_PCONFx_DRUN_POS                                 RBA_REG_MC_PCU_UL(3)
#define RBA_REG_MC_PCU_PCU_PCONFx_DRUN_LEN                                 RBA_REG_MC_PCU_UL(1)

/* RBA_REG_MC_PCU_PCU_PCONFx_RUN0 (RO) */
#define RBA_REG_MC_PCU_PCU_PCONFx_RUN0_POS                                 RBA_REG_MC_PCU_UL(4)
#define RBA_REG_MC_PCU_PCU_PCONFx_RUN0_LEN                                 RBA_REG_MC_PCU_UL(1)

/* RBA_REG_MC_PCU_PCU_PCONFx_RUN1 (RO) */
#define RBA_REG_MC_PCU_PCU_PCONFx_RUN1_POS                                 RBA_REG_MC_PCU_UL(5)
#define RBA_REG_MC_PCU_PCU_PCONFx_RUN1_LEN                                 RBA_REG_MC_PCU_UL(1)

/* RBA_REG_MC_PCU_PCU_PCONFx_RUN2 (RO) */
#define RBA_REG_MC_PCU_PCU_PCONFx_RUN2_POS                                 RBA_REG_MC_PCU_UL(6)
#define RBA_REG_MC_PCU_PCU_PCONFx_RUN2_LEN                                 RBA_REG_MC_PCU_UL(1)

/* RBA_REG_MC_PCU_PCU_PCONFx_RUN3 (RO) */
#define RBA_REG_MC_PCU_PCU_PCONFx_RUN3_POS                                 RBA_REG_MC_PCU_UL(7)
#define RBA_REG_MC_PCU_PCU_PCONFx_RUN3_LEN                                 RBA_REG_MC_PCU_UL(1)

/* RBA_REG_MC_PCU_PCU_PCONFx_HALT (RO) */
#define RBA_REG_MC_PCU_PCU_PCONFx_HALT_POS                                 RBA_REG_MC_PCU_UL(8)
#define RBA_REG_MC_PCU_PCU_PCONFx_HALT_LEN                                 RBA_REG_MC_PCU_UL(1)

/* RBA_REG_MC_PCU_PCU_PCONFx_STOP (RO) */
#define RBA_REG_MC_PCU_PCU_PCONFx_STOP_POS                                 RBA_REG_MC_PCU_UL(10)
#define RBA_REG_MC_PCU_PCU_PCONFx_STOP_LEN                                 RBA_REG_MC_PCU_UL(1)

/* RBA_REG_MC_PCU_PCU_PCONFx_STBY0 (RO) */
#define RBA_REG_MC_PCU_PCU_PCONFx_STBY0_POS                                RBA_REG_MC_PCU_UL(13)
#define RBA_REG_MC_PCU_PCU_PCONFx_STBY0_LEN                                RBA_REG_MC_PCU_UL(1)

/* RBA_REG_MC_PCU_PCU_PSTAT_PD0 (RO) */
#define RBA_REG_MC_PCU_PCU_PSTAT_PD0_POS                                   RBA_REG_MC_PCU_UL(0)
#define RBA_REG_MC_PCU_PCU_PSTAT_PD0_LEN                                   RBA_REG_MC_PCU_UL(1)

/* RBA_REG_MC_PCU_PCU_PSTAT_PD1 (RO) */
#define RBA_REG_MC_PCU_PCU_PSTAT_PD1_POS                                   RBA_REG_MC_PCU_UL(1)
#define RBA_REG_MC_PCU_PCU_PSTAT_PD1_LEN                                   RBA_REG_MC_PCU_UL(1)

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
