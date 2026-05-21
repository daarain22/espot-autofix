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

#ifndef RBA_RTC_API_ST_DEV3PLUS_C1_H
#define RBA_RTC_API_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_RTC_API_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module RTC_API on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 RTCSUPV;                                         //[0xF7F94000] : RTC Supervisor Control Register
    volatile uint32 RTCC;                                            //[0xF7F94004] : RTC Control Register
    volatile uint32 RTCS;                                            //[0xF7F94008] : RTC Status Register
    volatile uint32 RTCCNT;                                          //[0xF7F9400C] : RTC Counter Register
} rba_Reg_RTC_API_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_RTC_API_tst RTC_API      RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_RTC_API_RTCSUPV_SUPV (RW) */
#define RBA_REG_RTC_API_RTCSUPV_SUPV_POS                                   RBA_REG_RTC_API_UL(31)
#define RBA_REG_RTC_API_RTCSUPV_SUPV_LEN                                   RBA_REG_RTC_API_UL(1)

/* RBA_REG_RTC_API_RTCC_APIVAL (RW) */
#define RBA_REG_RTC_API_RTCC_APIVAL_POS                                    RBA_REG_RTC_API_UL(0)
#define RBA_REG_RTC_API_RTCC_APIVAL_LEN                                    RBA_REG_RTC_API_UL(10)

/* RBA_REG_RTC_API_RTCC_DIV32EN (RW) */
#define RBA_REG_RTC_API_RTCC_DIV32EN_POS                                   RBA_REG_RTC_API_UL(10)
#define RBA_REG_RTC_API_RTCC_DIV32EN_LEN                                   RBA_REG_RTC_API_UL(1)

/* RBA_REG_RTC_API_RTCC_DIV512EN (RW) */
#define RBA_REG_RTC_API_RTCC_DIV512EN_POS                                  RBA_REG_RTC_API_UL(11)
#define RBA_REG_RTC_API_RTCC_DIV512EN_LEN                                  RBA_REG_RTC_API_UL(1)

/* RBA_REG_RTC_API_RTCC_CLKSEL (RW) */
#define RBA_REG_RTC_API_RTCC_CLKSEL_POS                                    RBA_REG_RTC_API_UL(12)
#define RBA_REG_RTC_API_RTCC_CLKSEL_LEN                                    RBA_REG_RTC_API_UL(2)

/* RBA_REG_RTC_API_RTCC_APIIE (RW) */
#define RBA_REG_RTC_API_RTCC_APIIE_POS                                     RBA_REG_RTC_API_UL(14)
#define RBA_REG_RTC_API_RTCC_APIIE_LEN                                     RBA_REG_RTC_API_UL(1)

/* RBA_REG_RTC_API_RTCC_APIEN (RW) */
#define RBA_REG_RTC_API_RTCC_APIEN_POS                                     RBA_REG_RTC_API_UL(15)
#define RBA_REG_RTC_API_RTCC_APIEN_LEN                                     RBA_REG_RTC_API_UL(1)

/* RBA_REG_RTC_API_RTCC_RTCVAL (RW) */
#define RBA_REG_RTC_API_RTCC_RTCVAL_POS                                    RBA_REG_RTC_API_UL(16)
#define RBA_REG_RTC_API_RTCC_RTCVAL_LEN                                    RBA_REG_RTC_API_UL(12)

/* RBA_REG_RTC_API_RTCC_ROVREN (RW) */
#define RBA_REG_RTC_API_RTCC_ROVREN_POS                                    RBA_REG_RTC_API_UL(28)
#define RBA_REG_RTC_API_RTCC_ROVREN_LEN                                    RBA_REG_RTC_API_UL(1)

/* RBA_REG_RTC_API_RTCC_FRZEN (RW) */
#define RBA_REG_RTC_API_RTCC_FRZEN_POS                                     RBA_REG_RTC_API_UL(29)
#define RBA_REG_RTC_API_RTCC_FRZEN_LEN                                     RBA_REG_RTC_API_UL(1)

/* RBA_REG_RTC_API_RTCC_RTCIE (RW) */
#define RBA_REG_RTC_API_RTCC_RTCIE_POS                                     RBA_REG_RTC_API_UL(30)
#define RBA_REG_RTC_API_RTCC_RTCIE_LEN                                     RBA_REG_RTC_API_UL(1)

/* RBA_REG_RTC_API_RTCC_CNTEN (RW) */
#define RBA_REG_RTC_API_RTCC_CNTEN_POS                                     RBA_REG_RTC_API_UL(31)
#define RBA_REG_RTC_API_RTCC_CNTEN_LEN                                     RBA_REG_RTC_API_UL(1)

/* RBA_REG_RTC_API_RTCS_ROVRF (RW) */
#define RBA_REG_RTC_API_RTCS_ROVRF_POS                                     RBA_REG_RTC_API_UL(10)
#define RBA_REG_RTC_API_RTCS_ROVRF_LEN                                     RBA_REG_RTC_API_UL(1)

/* RBA_REG_RTC_API_RTCS_APIF (RW) */
#define RBA_REG_RTC_API_RTCS_APIF_POS                                      RBA_REG_RTC_API_UL(13)
#define RBA_REG_RTC_API_RTCS_APIF_LEN                                      RBA_REG_RTC_API_UL(1)

/* RBA_REG_RTC_API_RTCS_RTCF (RW) */
#define RBA_REG_RTC_API_RTCS_RTCF_POS                                      RBA_REG_RTC_API_UL(29)
#define RBA_REG_RTC_API_RTCS_RTCF_LEN                                      RBA_REG_RTC_API_UL(1)

/* RBA_REG_RTC_API_RTCCNT_RTCCNT (RO) */
#define RBA_REG_RTC_API_RTCCNT_RTCCNT_POS                                  RBA_REG_RTC_API_UL(0)
#define RBA_REG_RTC_API_RTCCNT_RTCCNT_LEN                                  RBA_REG_RTC_API_UL(32)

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
