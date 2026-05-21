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

#ifndef RBA_CCCU_ST_DEV3PLUS_C1_H
#define RBA_CCCU_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_CCCU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module CCCU on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CREL;                                            //[0xF7F04000] : Core Release Register
    volatile uint32 CCFG;                                            //[0xF7F04004] : Calibration Configuration Register
    volatile uint32 CSTAT;                                           //[0xF7F04008] : Calibration Status Register
    volatile uint32 CWD;                                             //[0xF7F0400C] : Calibration Watchdog Register
    volatile uint32 CUIR;                                            //[0xF7F04010] : CU Interrupt Register
    volatile uint32 CUIE;                                            //[0xF7F04014] : CU Interrupt Enable Register
} rba_Reg_CCCU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_CCCU_tst CCCU            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_CCCU_CREL_DAY (RO) */
#define RBA_REG_CCCU_CREL_DAY_POS                                          RBA_REG_CCCU_UL(0)
#define RBA_REG_CCCU_CREL_DAY_LEN                                          RBA_REG_CCCU_UL(8)

/* RBA_REG_CCCU_CREL_MON (RO) */
#define RBA_REG_CCCU_CREL_MON_POS                                          RBA_REG_CCCU_UL(8)
#define RBA_REG_CCCU_CREL_MON_LEN                                          RBA_REG_CCCU_UL(8)

/* RBA_REG_CCCU_CREL_YEAR (RO) */
#define RBA_REG_CCCU_CREL_YEAR_POS                                         RBA_REG_CCCU_UL(16)
#define RBA_REG_CCCU_CREL_YEAR_LEN                                         RBA_REG_CCCU_UL(4)

/* RBA_REG_CCCU_CREL_SUBSTEP (RO) */
#define RBA_REG_CCCU_CREL_SUBSTEP_POS                                      RBA_REG_CCCU_UL(20)
#define RBA_REG_CCCU_CREL_SUBSTEP_LEN                                      RBA_REG_CCCU_UL(4)

/* RBA_REG_CCCU_CREL_STEP (RO) */
#define RBA_REG_CCCU_CREL_STEP_POS                                         RBA_REG_CCCU_UL(24)
#define RBA_REG_CCCU_CREL_STEP_LEN                                         RBA_REG_CCCU_UL(4)

/* RBA_REG_CCCU_CREL_REL (RO) */
#define RBA_REG_CCCU_CREL_REL_POS                                          RBA_REG_CCCU_UL(28)
#define RBA_REG_CCCU_CREL_REL_LEN                                          RBA_REG_CCCU_UL(4)

/* RBA_REG_CCCU_CCFG_TQBT (RW) */
#define RBA_REG_CCCU_CCFG_TQBT_POS                                         RBA_REG_CCCU_UL(0)
#define RBA_REG_CCCU_CCFG_TQBT_LEN                                         RBA_REG_CCCU_UL(5)

/* RBA_REG_CCCU_CCFG_BCC (RW) */
#define RBA_REG_CCCU_CCFG_BCC_POS                                          RBA_REG_CCCU_UL(6)
#define RBA_REG_CCCU_CCFG_BCC_LEN                                          RBA_REG_CCCU_UL(1)

/* RBA_REG_CCCU_CCFG_CFL (RW) */
#define RBA_REG_CCCU_CCFG_CFL_POS                                          RBA_REG_CCCU_UL(7)
#define RBA_REG_CCCU_CCFG_CFL_LEN                                          RBA_REG_CCCU_UL(1)

/* RBA_REG_CCCU_CCFG_OCPM (RW) */
#define RBA_REG_CCCU_CCFG_OCPM_POS                                         RBA_REG_CCCU_UL(8)
#define RBA_REG_CCCU_CCFG_OCPM_LEN                                         RBA_REG_CCCU_UL(8)

/* RBA_REG_CCCU_CCFG_CDIV (RW) */
#define RBA_REG_CCCU_CCFG_CDIV_POS                                         RBA_REG_CCCU_UL(16)
#define RBA_REG_CCCU_CCFG_CDIV_LEN                                         RBA_REG_CCCU_UL(4)

/* RBA_REG_CCCU_CCFG_SWR (RW) */
#define RBA_REG_CCCU_CCFG_SWR_POS                                          RBA_REG_CCCU_UL(31)
#define RBA_REG_CCCU_CCFG_SWR_LEN                                          RBA_REG_CCCU_UL(1)

/* RBA_REG_CCCU_CSTAT_OCPC (RO) */
#define RBA_REG_CCCU_CSTAT_OCPC_POS                                        RBA_REG_CCCU_UL(0)
#define RBA_REG_CCCU_CSTAT_OCPC_LEN                                        RBA_REG_CCCU_UL(18)

/* RBA_REG_CCCU_CSTAT_TQC (RO) */
#define RBA_REG_CCCU_CSTAT_TQC_POS                                         RBA_REG_CCCU_UL(18)
#define RBA_REG_CCCU_CSTAT_TQC_LEN                                         RBA_REG_CCCU_UL(11)

/* RBA_REG_CCCU_CSTAT_CALS (RO) */
#define RBA_REG_CCCU_CSTAT_CALS_POS                                        RBA_REG_CCCU_UL(30)
#define RBA_REG_CCCU_CSTAT_CALS_LEN                                        RBA_REG_CCCU_UL(2)

/* RBA_REG_CCCU_CWD_WDC (RW) */
#define RBA_REG_CCCU_CWD_WDC_POS                                           RBA_REG_CCCU_UL(0)
#define RBA_REG_CCCU_CWD_WDC_LEN                                           RBA_REG_CCCU_UL(16)

/* RBA_REG_CCCU_CWD_WDV (RO) */
#define RBA_REG_CCCU_CWD_WDV_POS                                           RBA_REG_CCCU_UL(16)
#define RBA_REG_CCCU_CWD_WDV_LEN                                           RBA_REG_CCCU_UL(16)

/* RBA_REG_CCCU_CUIR_CWE (RW) */
#define RBA_REG_CCCU_CUIR_CWE_POS                                          RBA_REG_CCCU_UL(0)
#define RBA_REG_CCCU_CUIR_CWE_LEN                                          RBA_REG_CCCU_UL(1)

/* RBA_REG_CCCU_CUIR_CSC (RW) */
#define RBA_REG_CCCU_CUIR_CSC_POS                                          RBA_REG_CCCU_UL(1)
#define RBA_REG_CCCU_CUIR_CSC_LEN                                          RBA_REG_CCCU_UL(1)

/* RBA_REG_CCCU_CUIE_CWEE (RW) */
#define RBA_REG_CCCU_CUIE_CWEE_POS                                         RBA_REG_CCCU_UL(0)
#define RBA_REG_CCCU_CUIE_CWEE_LEN                                         RBA_REG_CCCU_UL(1)

/* RBA_REG_CCCU_CUIE_CSCE (RW) */
#define RBA_REG_CCCU_CUIE_CSCE_POS                                         RBA_REG_CCCU_UL(1)
#define RBA_REG_CCCU_CUIE_CSCE_LEN                                         RBA_REG_CCCU_UL(1)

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
