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

#ifndef RBA_SIPI_ST_DEV3PLUS_C1_H
#define RBA_SIPI_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_SIPI_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module SIPI on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CCR0;                                            //[0xFBFD0000] : SIPI Channel Control Register 0
    volatile uint32 CSR0;                                            //[0xFBFD0004] : SIPI Channel Status Register 0
    volatile uint32 RESERVED0[1];                                    //[0xFBFD0008...0xFBFD000B] : reserved space
    volatile uint32 CIR0;                                            //[0xFBFD000C] : SIPI Channel Interrupt Register 0
    volatile uint32 CTOR0;                                           //[0xFBFD0010] : SIPI Channel Timeout Register 0
    volatile uint32 CCRC0;                                           //[0xFBFD0014] : SIPI Channel CRC Register 0
    volatile uint32 CAR0;                                            //[0xFBFD0018] : SIPI Channel Address Register 0
    volatile uint32 CDR0;                                            //[0xFBFD001C] : SIPI Channel Data Register 0
    volatile uint32 CCR1;                                            //[0xFBFD0020] : SIPI Channel Control Register 1
    volatile uint32 CSR1;                                            //[0xFBFD0024] : SIPI Channel Status Register 1
    volatile uint32 RESERVED1[1];                                    //[0xFBFD0028...0xFBFD002B] : reserved space
    volatile uint32 CIR1;                                            //[0xFBFD002C] : SIPI Channel Interrupt Register 1
    volatile uint32 CTOR1;                                           //[0xFBFD0030] : SIPI Channel Timeout Register 1
    volatile uint32 CCRC1;                                           //[0xFBFD0034] : SIPI Channel CRC Register 1
    volatile uint32 CAR1;                                            //[0xFBFD0038] : SIPI Channel Address Register 1
    volatile uint32 CDR1;                                            //[0xFBFD003C] : SIPI Channel Data Register 1
    volatile uint32 CCR2;                                            //[0xFBFD0040] : SIPI Channel Control Register 2
    volatile uint32 CSR2;                                            //[0xFBFD0044] : SIPI Channel Status Register 2
    volatile uint32 RESERVED2[1];                                    //[0xFBFD0048...0xFBFD004B] : reserved space
    volatile uint32 CIR2;                                            //[0xFBFD004C] : SIPI Channel Interrupt Register 2
    volatile uint32 CTOR2;                                           //[0xFBFD0050] : SIPI Channel Timeout Register 2
    volatile uint32 CCRC2;                                           //[0xFBFD0054] : SIPI Channel CRC Register 2
    volatile uint32 CAR2;                                            //[0xFBFD0058] : SIPI Channel Address Register 2
    volatile uint32 CDR2[8];                                         //[0xFBFD005C...0xFBFD0078] : SIPI Channel Data Register 2
    volatile uint32 CCR3;                                            //[0xFBFD007C] : SIPI Channel Control Register 3
    volatile uint32 CSR3;                                            //[0xFBFD0080] : SIPI Channel Status Register 3
    volatile uint32 RESERVED3[1];                                    //[0xFBFD0084...0xFBFD0087] : reserved space
    volatile uint32 CIR3;                                            //[0xFBFD0088] : SIPI Channel Interrupt Register 3
    volatile uint32 CTOR3;                                           //[0xFBFD008C] : SIPI Channel Timeout Register 3
    volatile uint32 CCRC3;                                           //[0xFBFD0090] : SIPI Channel CRC Register 3
    volatile uint32 CAR3;                                            //[0xFBFD0094] : SIPI Channel Address Register 3
    volatile uint32 CDR3;                                            //[0xFBFD0098] : SIPI Channel Data Register 3
    volatile uint32 MCR;                                             //[0xFBFD009C] : SIPI Module Configuration Register
    volatile uint32 SR;                                              //[0xFBFD00A0] : SIPI Status Register
    volatile uint32 MAXCR;                                           //[0xFBFD00A4] : SIPI Max Count Register
    volatile uint32 ARR;                                             //[0xFBFD00A8] : SIPI Address Reload Register
    volatile uint32 ACR;                                             //[0xFBFD00AC] : SIPI Address Count Register
    volatile uint32 ERR;                                             //[0xFBFD00B0] : SIPI Error Register
} rba_Reg_SIPI_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_SIPI_tst SIPI0           RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SIPI_tst SIPI1           RBA_REG_ATTR_MEM_BSS_SECTION;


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

/* RBA_REG_SIPI_CCR0_DEN (RW) */
#define RBA_REG_SIPI_CCR0_DEN_POS                                          RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_CCR0_DEN_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CCR0_WRT (RW) */
#define RBA_REG_SIPI_CCR0_WRT_POS                                          RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_CCR0_WRT_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CCR0_RRT (RW) */
#define RBA_REG_SIPI_CCR0_RRT_POS                                          RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_CCR0_RRT_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CCR0_IDT (RW) */
#define RBA_REG_SIPI_CCR0_IDT_POS                                          RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_CCR0_IDT_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CCR0_ST (RW) */
#define RBA_REG_SIPI_CCR0_ST_POS                                           RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_CCR0_ST_LEN                                           RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CCR0_CHEN (RW) */
#define RBA_REG_SIPI_CCR0_CHEN_POS                                         RBA_REG_SIPI_UL(5)
#define RBA_REG_SIPI_CCR0_CHEN_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CCR0_WL (RW) */
#define RBA_REG_SIPI_CCR0_WL_POS                                           RBA_REG_SIPI_UL(6)
#define RBA_REG_SIPI_CCR0_WL_LEN                                           RBA_REG_SIPI_UL(2)

/* RBA_REG_SIPI_CCR0_TC (RW) */
#define RBA_REG_SIPI_CCR0_TC_POS                                           RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_CCR0_TC_LEN                                           RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CSR0_CB (RO) */
#define RBA_REG_SIPI_CSR0_CB_POS                                           RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_CSR0_CB_LEN                                           RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CSR0_ACKR (W1C) */
#define RBA_REG_SIPI_CSR0_ACKR_POS                                         RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_CSR0_ACKR_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CSR0_TID (W1C) */
#define RBA_REG_SIPI_CSR0_TID_POS                                          RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_CSR0_TID_LEN                                          RBA_REG_SIPI_UL(3)

/* RBA_REG_SIPI_CSR0_RAR (W1C) */
#define RBA_REG_SIPI_CSR0_RAR_POS                                          RBA_REG_SIPI_UL(7)
#define RBA_REG_SIPI_CSR0_RAR_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CIR0_ACKIE (RW) */
#define RBA_REG_SIPI_CIR0_ACKIE_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_CIR0_ACKIE_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CIR0_TIDIE (RW) */
#define RBA_REG_SIPI_CIR0_TIDIE_POS                                        RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_CIR0_TIDIE_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CIR0_TOIE (RW) */
#define RBA_REG_SIPI_CIR0_TOIE_POS                                         RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_CIR0_TOIE_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CIR0_TCIE (RW) */
#define RBA_REG_SIPI_CIR0_TCIE_POS                                         RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_CIR0_TCIE_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CIR0_RAIE (RW) */
#define RBA_REG_SIPI_CIR0_RAIE_POS                                         RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_CIR0_RAIE_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CIR0_WAIE (RW) */
#define RBA_REG_SIPI_CIR0_WAIE_POS                                         RBA_REG_SIPI_UL(5)
#define RBA_REG_SIPI_CIR0_WAIE_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CTOR0_TOR (RW) */
#define RBA_REG_SIPI_CTOR0_TOR_POS                                         RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_CTOR0_TOR_LEN                                         RBA_REG_SIPI_UL(8)

/* RBA_REG_SIPI_CCRC0_CRCT (RO) */
#define RBA_REG_SIPI_CCRC0_CRCT_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_CCRC0_CRCT_LEN                                        RBA_REG_SIPI_UL(16)

/* RBA_REG_SIPI_CCRC0_CRCI (RO) */
#define RBA_REG_SIPI_CCRC0_CRCI_POS                                        RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_CCRC0_CRCI_LEN                                        RBA_REG_SIPI_UL(16)

/* RBA_REG_SIPI_CAR0_CAR (RW) */
#define RBA_REG_SIPI_CAR0_CAR_POS                                          RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_CAR0_CAR_LEN                                          RBA_REG_SIPI_UL(32)

/* RBA_REG_SIPI_CDR0_CDR (RW) */
#define RBA_REG_SIPI_CDR0_CDR_POS                                          RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_CDR0_CDR_LEN                                          RBA_REG_SIPI_UL(32)

/* RBA_REG_SIPI_CCR1_DEN (RW) */
#define RBA_REG_SIPI_CCR1_DEN_POS                                          RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_CCR1_DEN_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CCR1_WRT (RW) */
#define RBA_REG_SIPI_CCR1_WRT_POS                                          RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_CCR1_WRT_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CCR1_RRT (RW) */
#define RBA_REG_SIPI_CCR1_RRT_POS                                          RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_CCR1_RRT_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CCR1_IDT (RW) */
#define RBA_REG_SIPI_CCR1_IDT_POS                                          RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_CCR1_IDT_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CCR1_ST (RW) */
#define RBA_REG_SIPI_CCR1_ST_POS                                           RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_CCR1_ST_LEN                                           RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CCR1_CHEN (RW) */
#define RBA_REG_SIPI_CCR1_CHEN_POS                                         RBA_REG_SIPI_UL(5)
#define RBA_REG_SIPI_CCR1_CHEN_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CCR1_WL (RW) */
#define RBA_REG_SIPI_CCR1_WL_POS                                           RBA_REG_SIPI_UL(6)
#define RBA_REG_SIPI_CCR1_WL_LEN                                           RBA_REG_SIPI_UL(2)

/* RBA_REG_SIPI_CCR1_TC (RW) */
#define RBA_REG_SIPI_CCR1_TC_POS                                           RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_CCR1_TC_LEN                                           RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CSR1_CB (RO) */
#define RBA_REG_SIPI_CSR1_CB_POS                                           RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_CSR1_CB_LEN                                           RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CSR1_ACKR (W1C) */
#define RBA_REG_SIPI_CSR1_ACKR_POS                                         RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_CSR1_ACKR_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CSR1_TID (W1C) */
#define RBA_REG_SIPI_CSR1_TID_POS                                          RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_CSR1_TID_LEN                                          RBA_REG_SIPI_UL(3)

/* RBA_REG_SIPI_CSR1_RAR (W1C) */
#define RBA_REG_SIPI_CSR1_RAR_POS                                          RBA_REG_SIPI_UL(7)
#define RBA_REG_SIPI_CSR1_RAR_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CIR1_ACKIE (RW) */
#define RBA_REG_SIPI_CIR1_ACKIE_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_CIR1_ACKIE_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CIR1_TIDIE (RW) */
#define RBA_REG_SIPI_CIR1_TIDIE_POS                                        RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_CIR1_TIDIE_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CIR1_TOIE (RW) */
#define RBA_REG_SIPI_CIR1_TOIE_POS                                         RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_CIR1_TOIE_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CIR1_TCIE (RW) */
#define RBA_REG_SIPI_CIR1_TCIE_POS                                         RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_CIR1_TCIE_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CIR1_RAIE (RW) */
#define RBA_REG_SIPI_CIR1_RAIE_POS                                         RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_CIR1_RAIE_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CIR1_WAIE (RW) */
#define RBA_REG_SIPI_CIR1_WAIE_POS                                         RBA_REG_SIPI_UL(5)
#define RBA_REG_SIPI_CIR1_WAIE_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CTOR1_TOR (RW) */
#define RBA_REG_SIPI_CTOR1_TOR_POS                                         RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_CTOR1_TOR_LEN                                         RBA_REG_SIPI_UL(8)

/* RBA_REG_SIPI_CCRC1_CRCT (RO) */
#define RBA_REG_SIPI_CCRC1_CRCT_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_CCRC1_CRCT_LEN                                        RBA_REG_SIPI_UL(16)

/* RBA_REG_SIPI_CCRC1_CRCI (RO) */
#define RBA_REG_SIPI_CCRC1_CRCI_POS                                        RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_CCRC1_CRCI_LEN                                        RBA_REG_SIPI_UL(16)

/* RBA_REG_SIPI_CAR1_CAR (RW) */
#define RBA_REG_SIPI_CAR1_CAR_POS                                          RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_CAR1_CAR_LEN                                          RBA_REG_SIPI_UL(32)

/* RBA_REG_SIPI_CDR1_CDR (RW) */
#define RBA_REG_SIPI_CDR1_CDR_POS                                          RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_CDR1_CDR_LEN                                          RBA_REG_SIPI_UL(32)

/* RBA_REG_SIPI_CCR2_DEN (RW) */
#define RBA_REG_SIPI_CCR2_DEN_POS                                          RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_CCR2_DEN_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CCR2_WRT (RW) */
#define RBA_REG_SIPI_CCR2_WRT_POS                                          RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_CCR2_WRT_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CCR2_RRT (RW) */
#define RBA_REG_SIPI_CCR2_RRT_POS                                          RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_CCR2_RRT_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CCR2_IDT (RW) */
#define RBA_REG_SIPI_CCR2_IDT_POS                                          RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_CCR2_IDT_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CCR2_ST (RW) */
#define RBA_REG_SIPI_CCR2_ST_POS                                           RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_CCR2_ST_LEN                                           RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CCR2_CHEN (RW) */
#define RBA_REG_SIPI_CCR2_CHEN_POS                                         RBA_REG_SIPI_UL(5)
#define RBA_REG_SIPI_CCR2_CHEN_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CCR2_WL (RW) */
#define RBA_REG_SIPI_CCR2_WL_POS                                           RBA_REG_SIPI_UL(6)
#define RBA_REG_SIPI_CCR2_WL_LEN                                           RBA_REG_SIPI_UL(2)

/* RBA_REG_SIPI_CCR2_TC (RW) */
#define RBA_REG_SIPI_CCR2_TC_POS                                           RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_CCR2_TC_LEN                                           RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CSR2_CB (RO) */
#define RBA_REG_SIPI_CSR2_CB_POS                                           RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_CSR2_CB_LEN                                           RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CSR2_ACKR (W1C) */
#define RBA_REG_SIPI_CSR2_ACKR_POS                                         RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_CSR2_ACKR_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CSR2_TID (W1C) */
#define RBA_REG_SIPI_CSR2_TID_POS                                          RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_CSR2_TID_LEN                                          RBA_REG_SIPI_UL(3)

/* RBA_REG_SIPI_CSR2_RAR (W1C) */
#define RBA_REG_SIPI_CSR2_RAR_POS                                          RBA_REG_SIPI_UL(7)
#define RBA_REG_SIPI_CSR2_RAR_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CIR2_ACKIE (RW) */
#define RBA_REG_SIPI_CIR2_ACKIE_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_CIR2_ACKIE_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CIR2_TIDIE (RW) */
#define RBA_REG_SIPI_CIR2_TIDIE_POS                                        RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_CIR2_TIDIE_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CIR2_TOIE (RW) */
#define RBA_REG_SIPI_CIR2_TOIE_POS                                         RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_CIR2_TOIE_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CIR2_TCIE (RW) */
#define RBA_REG_SIPI_CIR2_TCIE_POS                                         RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_CIR2_TCIE_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CIR2_RAIE (RW) */
#define RBA_REG_SIPI_CIR2_RAIE_POS                                         RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_CIR2_RAIE_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CIR2_WAIE (RW) */
#define RBA_REG_SIPI_CIR2_WAIE_POS                                         RBA_REG_SIPI_UL(5)
#define RBA_REG_SIPI_CIR2_WAIE_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CTOR2_TOR (RW) */
#define RBA_REG_SIPI_CTOR2_TOR_POS                                         RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_CTOR2_TOR_LEN                                         RBA_REG_SIPI_UL(8)

/* RBA_REG_SIPI_CCRC2_CRCT (RO) */
#define RBA_REG_SIPI_CCRC2_CRCT_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_CCRC2_CRCT_LEN                                        RBA_REG_SIPI_UL(16)

/* RBA_REG_SIPI_CCRC2_CRCI (RO) */
#define RBA_REG_SIPI_CCRC2_CRCI_POS                                        RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_CCRC2_CRCI_LEN                                        RBA_REG_SIPI_UL(16)

/* RBA_REG_SIPI_CAR2_CAR (RW) */
#define RBA_REG_SIPI_CAR2_CAR_POS                                          RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_CAR2_CAR_LEN                                          RBA_REG_SIPI_UL(32)

/* RBA_REG_SIPI_CDR2x_CDR2 (RW) */
#define RBA_REG_SIPI_CDR2x_CDR2_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_CDR2x_CDR2_LEN                                        RBA_REG_SIPI_UL(32)

/* RBA_REG_SIPI_CCR3_DEN (RW) */
#define RBA_REG_SIPI_CCR3_DEN_POS                                          RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_CCR3_DEN_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CCR3_WRT (RW) */
#define RBA_REG_SIPI_CCR3_WRT_POS                                          RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_CCR3_WRT_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CCR3_RRT (RW) */
#define RBA_REG_SIPI_CCR3_RRT_POS                                          RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_CCR3_RRT_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CCR3_IDT (RW) */
#define RBA_REG_SIPI_CCR3_IDT_POS                                          RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_CCR3_IDT_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CCR3_ST (RW) */
#define RBA_REG_SIPI_CCR3_ST_POS                                           RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_CCR3_ST_LEN                                           RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CCR3_CHEN (RW) */
#define RBA_REG_SIPI_CCR3_CHEN_POS                                         RBA_REG_SIPI_UL(5)
#define RBA_REG_SIPI_CCR3_CHEN_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CCR3_WL (RW) */
#define RBA_REG_SIPI_CCR3_WL_POS                                           RBA_REG_SIPI_UL(6)
#define RBA_REG_SIPI_CCR3_WL_LEN                                           RBA_REG_SIPI_UL(2)

/* RBA_REG_SIPI_CCR3_TC (RW) */
#define RBA_REG_SIPI_CCR3_TC_POS                                           RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_CCR3_TC_LEN                                           RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CSR3_CB (RO) */
#define RBA_REG_SIPI_CSR3_CB_POS                                           RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_CSR3_CB_LEN                                           RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CSR3_ACKR (RO) */
#define RBA_REG_SIPI_CSR3_ACKR_POS                                         RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_CSR3_ACKR_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CSR3_TID (RO) */
#define RBA_REG_SIPI_CSR3_TID_POS                                          RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_CSR3_TID_LEN                                          RBA_REG_SIPI_UL(3)

/* RBA_REG_SIPI_CSR3_RAR (RO) */
#define RBA_REG_SIPI_CSR3_RAR_POS                                          RBA_REG_SIPI_UL(7)
#define RBA_REG_SIPI_CSR3_RAR_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CIR3_ACKIE (RW) */
#define RBA_REG_SIPI_CIR3_ACKIE_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_CIR3_ACKIE_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CIR3_TIDIE (RW) */
#define RBA_REG_SIPI_CIR3_TIDIE_POS                                        RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_CIR3_TIDIE_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CIR3_TOIE (RW) */
#define RBA_REG_SIPI_CIR3_TOIE_POS                                         RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_CIR3_TOIE_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CIR3_TCIE (RW) */
#define RBA_REG_SIPI_CIR3_TCIE_POS                                         RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_CIR3_TCIE_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CIR3_RAIE (RW) */
#define RBA_REG_SIPI_CIR3_RAIE_POS                                         RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_CIR3_RAIE_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CIR3_WAIE (RW) */
#define RBA_REG_SIPI_CIR3_WAIE_POS                                         RBA_REG_SIPI_UL(5)
#define RBA_REG_SIPI_CIR3_WAIE_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_CTOR3_TOR (RW) */
#define RBA_REG_SIPI_CTOR3_TOR_POS                                         RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_CTOR3_TOR_LEN                                         RBA_REG_SIPI_UL(8)

/* RBA_REG_SIPI_CCRC3_CRCT (RO) */
#define RBA_REG_SIPI_CCRC3_CRCT_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_CCRC3_CRCT_LEN                                        RBA_REG_SIPI_UL(16)

/* RBA_REG_SIPI_CCRC3_CRCI (RO) */
#define RBA_REG_SIPI_CCRC3_CRCI_POS                                        RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_CCRC3_CRCI_LEN                                        RBA_REG_SIPI_UL(16)

/* RBA_REG_SIPI_CAR3_CAR (RW) */
#define RBA_REG_SIPI_CAR3_CAR_POS                                          RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_CAR3_CAR_LEN                                          RBA_REG_SIPI_UL(32)

/* RBA_REG_SIPI_CDR3_CDR3 (RW) */
#define RBA_REG_SIPI_CDR3_CDR3_POS                                         RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_CDR3_CDR3_LEN                                         RBA_REG_SIPI_UL(32)

/* RBA_REG_SIPI_MCR_SR (RW) */
#define RBA_REG_SIPI_MCR_SR_POS                                            RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_MCR_SR_LEN                                            RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_MCR_MOEN (RW) */
#define RBA_REG_SIPI_MCR_MOEN_POS                                          RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_MCR_MOEN_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_MCR_INIT (RW) */
#define RBA_REG_SIPI_MCR_INIT_POS                                          RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_MCR_INIT_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_MCR_TEN (RW) */
#define RBA_REG_SIPI_MCR_TEN_POS                                           RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_MCR_TEN_LEN                                           RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_MCR_CHNSB (RW) */
#define RBA_REG_SIPI_MCR_CHNSB_POS                                         RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_MCR_CHNSB_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_MCR_MCRIE (RW) */
#define RBA_REG_SIPI_MCR_MCRIE_POS                                         RBA_REG_SIPI_UL(9)
#define RBA_REG_SIPI_MCR_MCRIE_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_MCR_CRCIE (RW) */
#define RBA_REG_SIPI_MCR_CRCIE_POS                                         RBA_REG_SIPI_UL(10)
#define RBA_REG_SIPI_MCR_CRCIE_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_MCR_AID (RW) */
#define RBA_REG_SIPI_MCR_AID_POS                                           RBA_REG_SIPI_UL(14)
#define RBA_REG_SIPI_MCR_AID_LEN                                           RBA_REG_SIPI_UL(2)

/* RBA_REG_SIPI_MCR_PRSCLR (RW) */
#define RBA_REG_SIPI_MCR_PRSCLR_POS                                        RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_MCR_PRSCLR_LEN                                        RBA_REG_SIPI_UL(11)

/* RBA_REG_SIPI_MCR_HALT (RW) */
#define RBA_REG_SIPI_MCR_HALT_POS                                          RBA_REG_SIPI_UL(29)
#define RBA_REG_SIPI_MCR_HALT_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_MCR_FRZ (RW) */
#define RBA_REG_SIPI_MCR_FRZ_POS                                           RBA_REG_SIPI_UL(31)
#define RBA_REG_SIPI_MCR_FRZ_LEN                                           RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_SR_STATE (RO) */
#define RBA_REG_SIPI_SR_STATE_POS                                          RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_SR_STATE_LEN                                          RBA_REG_SIPI_UL(4)

/* RBA_REG_SIPI_SR_TE (W1C) */
#define RBA_REG_SIPI_SR_TE_POS                                             RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_SR_TE_LEN                                             RBA_REG_SIPI_UL(4)

/* RBA_REG_SIPI_SR_MCR (W1C) */
#define RBA_REG_SIPI_SR_MCR_POS                                            RBA_REG_SIPI_UL(9)
#define RBA_REG_SIPI_SR_MCR_LEN                                            RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_SR_GCRCE (W1C) */
#define RBA_REG_SIPI_SR_GCRCE_POS                                          RBA_REG_SIPI_UL(10)
#define RBA_REG_SIPI_SR_GCRCE_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_SR_LPMACK (RO) */
#define RBA_REG_SIPI_SR_LPMACK_POS                                         RBA_REG_SIPI_UL(30)
#define RBA_REG_SIPI_SR_LPMACK_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_SR_FRZACK (RO) */
#define RBA_REG_SIPI_SR_FRZACK_POS                                         RBA_REG_SIPI_UL(31)
#define RBA_REG_SIPI_SR_FRZACK_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_MAXCR_MXCNT (RW) */
#define RBA_REG_SIPI_MAXCR_MXCNT_POS                                       RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_MAXCR_MXCNT_LEN                                       RBA_REG_SIPI_UL(30)

/* RBA_REG_SIPI_ARR_ADRLD (RW) */
#define RBA_REG_SIPI_ARR_ADRLD_POS                                         RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_ARR_ADRLD_LEN                                         RBA_REG_SIPI_UL(30)

/* RBA_REG_SIPI_ACR_ADCNT (RO) */
#define RBA_REG_SIPI_ACR_ADCNT_POS                                         RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_ACR_ADCNT_LEN                                         RBA_REG_SIPI_UL(30)

/* RBA_REG_SIPI_ERR_ACKE0 (W1C) */
#define RBA_REG_SIPI_ERR_ACKE0_POS                                         RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_ERR_ACKE0_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_ERR_TIDE0 (W1C) */
#define RBA_REG_SIPI_ERR_TIDE0_POS                                         RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_ERR_TIDE0_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_ERR_TOE0 (W1C) */
#define RBA_REG_SIPI_ERR_TOE0_POS                                          RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_ERR_TOE0_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_ERR_ACKE1 (W1C) */
#define RBA_REG_SIPI_ERR_ACKE1_POS                                         RBA_REG_SIPI_UL(8)
#define RBA_REG_SIPI_ERR_ACKE1_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_ERR_TIDE1 (W1C) */
#define RBA_REG_SIPI_ERR_TIDE1_POS                                         RBA_REG_SIPI_UL(9)
#define RBA_REG_SIPI_ERR_TIDE1_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_ERR_TOE1 (W1C) */
#define RBA_REG_SIPI_ERR_TOE1_POS                                          RBA_REG_SIPI_UL(10)
#define RBA_REG_SIPI_ERR_TOE1_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_ERR_ACKE2 (W1C) */
#define RBA_REG_SIPI_ERR_ACKE2_POS                                         RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_ERR_ACKE2_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_ERR_TIDE2 (W1C) */
#define RBA_REG_SIPI_ERR_TIDE2_POS                                         RBA_REG_SIPI_UL(17)
#define RBA_REG_SIPI_ERR_TIDE2_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_ERR_TOE2 (W1C) */
#define RBA_REG_SIPI_ERR_TOE2_POS                                          RBA_REG_SIPI_UL(18)
#define RBA_REG_SIPI_ERR_TOE2_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_ERR_ACKE3 (W1C) */
#define RBA_REG_SIPI_ERR_ACKE3_POS                                         RBA_REG_SIPI_UL(24)
#define RBA_REG_SIPI_ERR_ACKE3_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_ERR_TIDE3 (W1C) */
#define RBA_REG_SIPI_ERR_TIDE3_POS                                         RBA_REG_SIPI_UL(25)
#define RBA_REG_SIPI_ERR_TIDE3_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_ERR_TOE3 (W1C) */
#define RBA_REG_SIPI_ERR_TOE3_POS                                          RBA_REG_SIPI_UL(26)
#define RBA_REG_SIPI_ERR_TOE3_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR0_DEN (RW) */
#define RBA_REG_SIPI_0_CCR0_DEN_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_CCR0_DEN_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR0_WRT (RW) */
#define RBA_REG_SIPI_0_CCR0_WRT_POS                                        RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_0_CCR0_WRT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR0_RRT (RW) */
#define RBA_REG_SIPI_0_CCR0_RRT_POS                                        RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_0_CCR0_RRT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR0_IDT (RW) */
#define RBA_REG_SIPI_0_CCR0_IDT_POS                                        RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_0_CCR0_IDT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR0_ST (RW) */
#define RBA_REG_SIPI_0_CCR0_ST_POS                                         RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_0_CCR0_ST_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR0_CHEN (RW) */
#define RBA_REG_SIPI_0_CCR0_CHEN_POS                                       RBA_REG_SIPI_UL(5)
#define RBA_REG_SIPI_0_CCR0_CHEN_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR0_WL (RW) */
#define RBA_REG_SIPI_0_CCR0_WL_POS                                         RBA_REG_SIPI_UL(6)
#define RBA_REG_SIPI_0_CCR0_WL_LEN                                         RBA_REG_SIPI_UL(2)

/* RBA_REG_SIPI_0_CCR0_TC (RW) */
#define RBA_REG_SIPI_0_CCR0_TC_POS                                         RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_0_CCR0_TC_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CSR0_CB (RO) */
#define RBA_REG_SIPI_0_CSR0_CB_POS                                         RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_0_CSR0_CB_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CSR0_ACKR (W1C) */
#define RBA_REG_SIPI_0_CSR0_ACKR_POS                                       RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_0_CSR0_ACKR_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CSR0_TID (W1C) */
#define RBA_REG_SIPI_0_CSR0_TID_POS                                        RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_0_CSR0_TID_LEN                                        RBA_REG_SIPI_UL(3)

/* RBA_REG_SIPI_0_CSR0_RAR (W1C) */
#define RBA_REG_SIPI_0_CSR0_RAR_POS                                        RBA_REG_SIPI_UL(7)
#define RBA_REG_SIPI_0_CSR0_RAR_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CIR0_ACKIE (RW) */
#define RBA_REG_SIPI_0_CIR0_ACKIE_POS                                      RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_CIR0_ACKIE_LEN                                      RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CIR0_TIDIE (RW) */
#define RBA_REG_SIPI_0_CIR0_TIDIE_POS                                      RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_0_CIR0_TIDIE_LEN                                      RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CIR0_TOIE (RW) */
#define RBA_REG_SIPI_0_CIR0_TOIE_POS                                       RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_0_CIR0_TOIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CIR0_TCIE (RW) */
#define RBA_REG_SIPI_0_CIR0_TCIE_POS                                       RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_0_CIR0_TCIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CIR0_RAIE (RW) */
#define RBA_REG_SIPI_0_CIR0_RAIE_POS                                       RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_0_CIR0_RAIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CIR0_WAIE (RW) */
#define RBA_REG_SIPI_0_CIR0_WAIE_POS                                       RBA_REG_SIPI_UL(5)
#define RBA_REG_SIPI_0_CIR0_WAIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CTOR0_TOR (RW) */
#define RBA_REG_SIPI_0_CTOR0_TOR_POS                                       RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_CTOR0_TOR_LEN                                       RBA_REG_SIPI_UL(8)

/* RBA_REG_SIPI_0_CCRC0_CRCT (RO) */
#define RBA_REG_SIPI_0_CCRC0_CRCT_POS                                      RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_CCRC0_CRCT_LEN                                      RBA_REG_SIPI_UL(16)

/* RBA_REG_SIPI_0_CCRC0_CRCI (RO) */
#define RBA_REG_SIPI_0_CCRC0_CRCI_POS                                      RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_0_CCRC0_CRCI_LEN                                      RBA_REG_SIPI_UL(16)

/* RBA_REG_SIPI_0_CAR0_CAR (RW) */
#define RBA_REG_SIPI_0_CAR0_CAR_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_CAR0_CAR_LEN                                        RBA_REG_SIPI_UL(32)

/* RBA_REG_SIPI_0_CDR0_CDR (RW) */
#define RBA_REG_SIPI_0_CDR0_CDR_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_CDR0_CDR_LEN                                        RBA_REG_SIPI_UL(32)

/* RBA_REG_SIPI_0_CCR1_DEN (RW) */
#define RBA_REG_SIPI_0_CCR1_DEN_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_CCR1_DEN_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR1_WRT (RW) */
#define RBA_REG_SIPI_0_CCR1_WRT_POS                                        RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_0_CCR1_WRT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR1_RRT (RW) */
#define RBA_REG_SIPI_0_CCR1_RRT_POS                                        RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_0_CCR1_RRT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR1_IDT (RW) */
#define RBA_REG_SIPI_0_CCR1_IDT_POS                                        RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_0_CCR1_IDT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR1_ST (RW) */
#define RBA_REG_SIPI_0_CCR1_ST_POS                                         RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_0_CCR1_ST_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR1_CHEN (RW) */
#define RBA_REG_SIPI_0_CCR1_CHEN_POS                                       RBA_REG_SIPI_UL(5)
#define RBA_REG_SIPI_0_CCR1_CHEN_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR1_WL (RW) */
#define RBA_REG_SIPI_0_CCR1_WL_POS                                         RBA_REG_SIPI_UL(6)
#define RBA_REG_SIPI_0_CCR1_WL_LEN                                         RBA_REG_SIPI_UL(2)

/* RBA_REG_SIPI_0_CCR1_TC (RW) */
#define RBA_REG_SIPI_0_CCR1_TC_POS                                         RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_0_CCR1_TC_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CSR1_CB (RO) */
#define RBA_REG_SIPI_0_CSR1_CB_POS                                         RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_0_CSR1_CB_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CSR1_ACKR (W1C) */
#define RBA_REG_SIPI_0_CSR1_ACKR_POS                                       RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_0_CSR1_ACKR_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CSR1_TID (W1C) */
#define RBA_REG_SIPI_0_CSR1_TID_POS                                        RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_0_CSR1_TID_LEN                                        RBA_REG_SIPI_UL(3)

/* RBA_REG_SIPI_0_CSR1_RAR (W1C) */
#define RBA_REG_SIPI_0_CSR1_RAR_POS                                        RBA_REG_SIPI_UL(7)
#define RBA_REG_SIPI_0_CSR1_RAR_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CIR1_ACKIE (RW) */
#define RBA_REG_SIPI_0_CIR1_ACKIE_POS                                      RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_CIR1_ACKIE_LEN                                      RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CIR1_TIDIE (RW) */
#define RBA_REG_SIPI_0_CIR1_TIDIE_POS                                      RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_0_CIR1_TIDIE_LEN                                      RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CIR1_TOIE (RW) */
#define RBA_REG_SIPI_0_CIR1_TOIE_POS                                       RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_0_CIR1_TOIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CIR1_TCIE (RW) */
#define RBA_REG_SIPI_0_CIR1_TCIE_POS                                       RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_0_CIR1_TCIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CIR1_RAIE (RW) */
#define RBA_REG_SIPI_0_CIR1_RAIE_POS                                       RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_0_CIR1_RAIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CIR1_WAIE (RW) */
#define RBA_REG_SIPI_0_CIR1_WAIE_POS                                       RBA_REG_SIPI_UL(5)
#define RBA_REG_SIPI_0_CIR1_WAIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CTOR1_TOR (RW) */
#define RBA_REG_SIPI_0_CTOR1_TOR_POS                                       RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_CTOR1_TOR_LEN                                       RBA_REG_SIPI_UL(8)

/* RBA_REG_SIPI_0_CCRC1_CRCT (RO) */
#define RBA_REG_SIPI_0_CCRC1_CRCT_POS                                      RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_CCRC1_CRCT_LEN                                      RBA_REG_SIPI_UL(16)

/* RBA_REG_SIPI_0_CCRC1_CRCI (RO) */
#define RBA_REG_SIPI_0_CCRC1_CRCI_POS                                      RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_0_CCRC1_CRCI_LEN                                      RBA_REG_SIPI_UL(16)

/* RBA_REG_SIPI_0_CAR1_CAR (RW) */
#define RBA_REG_SIPI_0_CAR1_CAR_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_CAR1_CAR_LEN                                        RBA_REG_SIPI_UL(32)

/* RBA_REG_SIPI_0_CDR1_CDR (RW) */
#define RBA_REG_SIPI_0_CDR1_CDR_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_CDR1_CDR_LEN                                        RBA_REG_SIPI_UL(32)

/* RBA_REG_SIPI_0_CCR2_DEN (RW) */
#define RBA_REG_SIPI_0_CCR2_DEN_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_CCR2_DEN_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR2_WRT (RW) */
#define RBA_REG_SIPI_0_CCR2_WRT_POS                                        RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_0_CCR2_WRT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR2_RRT (RW) */
#define RBA_REG_SIPI_0_CCR2_RRT_POS                                        RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_0_CCR2_RRT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR2_IDT (RW) */
#define RBA_REG_SIPI_0_CCR2_IDT_POS                                        RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_0_CCR2_IDT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR2_ST (RW) */
#define RBA_REG_SIPI_0_CCR2_ST_POS                                         RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_0_CCR2_ST_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR2_CHEN (RW) */
#define RBA_REG_SIPI_0_CCR2_CHEN_POS                                       RBA_REG_SIPI_UL(5)
#define RBA_REG_SIPI_0_CCR2_CHEN_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR2_WL (RW) */
#define RBA_REG_SIPI_0_CCR2_WL_POS                                         RBA_REG_SIPI_UL(6)
#define RBA_REG_SIPI_0_CCR2_WL_LEN                                         RBA_REG_SIPI_UL(2)

/* RBA_REG_SIPI_0_CCR2_TC (RW) */
#define RBA_REG_SIPI_0_CCR2_TC_POS                                         RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_0_CCR2_TC_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CSR2_CB (RO) */
#define RBA_REG_SIPI_0_CSR2_CB_POS                                         RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_0_CSR2_CB_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CSR2_ACKR (W1C) */
#define RBA_REG_SIPI_0_CSR2_ACKR_POS                                       RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_0_CSR2_ACKR_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CSR2_TID (W1C) */
#define RBA_REG_SIPI_0_CSR2_TID_POS                                        RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_0_CSR2_TID_LEN                                        RBA_REG_SIPI_UL(3)

/* RBA_REG_SIPI_0_CSR2_RAR (W1C) */
#define RBA_REG_SIPI_0_CSR2_RAR_POS                                        RBA_REG_SIPI_UL(7)
#define RBA_REG_SIPI_0_CSR2_RAR_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CIR2_ACKIE (RW) */
#define RBA_REG_SIPI_0_CIR2_ACKIE_POS                                      RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_CIR2_ACKIE_LEN                                      RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CIR2_TIDIE (RW) */
#define RBA_REG_SIPI_0_CIR2_TIDIE_POS                                      RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_0_CIR2_TIDIE_LEN                                      RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CIR2_TOIE (RW) */
#define RBA_REG_SIPI_0_CIR2_TOIE_POS                                       RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_0_CIR2_TOIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CIR2_TCIE (RW) */
#define RBA_REG_SIPI_0_CIR2_TCIE_POS                                       RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_0_CIR2_TCIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CIR2_RAIE (RW) */
#define RBA_REG_SIPI_0_CIR2_RAIE_POS                                       RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_0_CIR2_RAIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CIR2_WAIE (RW) */
#define RBA_REG_SIPI_0_CIR2_WAIE_POS                                       RBA_REG_SIPI_UL(5)
#define RBA_REG_SIPI_0_CIR2_WAIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CTOR2_TOR (RW) */
#define RBA_REG_SIPI_0_CTOR2_TOR_POS                                       RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_CTOR2_TOR_LEN                                       RBA_REG_SIPI_UL(8)

/* RBA_REG_SIPI_0_CCRC2_CRCT (RO) */
#define RBA_REG_SIPI_0_CCRC2_CRCT_POS                                      RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_CCRC2_CRCT_LEN                                      RBA_REG_SIPI_UL(16)

/* RBA_REG_SIPI_0_CCRC2_CRCI (RO) */
#define RBA_REG_SIPI_0_CCRC2_CRCI_POS                                      RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_0_CCRC2_CRCI_LEN                                      RBA_REG_SIPI_UL(16)

/* RBA_REG_SIPI_0_CAR2_CAR (RW) */
#define RBA_REG_SIPI_0_CAR2_CAR_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_CAR2_CAR_LEN                                        RBA_REG_SIPI_UL(32)

/* RBA_REG_SIPI_0_CDR2x_CDR2 (RW) */
#define RBA_REG_SIPI_0_CDR2x_CDR2_POS                                      RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_CDR2x_CDR2_LEN                                      RBA_REG_SIPI_UL(32)

/* RBA_REG_SIPI_0_CCR3_DEN (RW) */
#define RBA_REG_SIPI_0_CCR3_DEN_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_CCR3_DEN_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR3_WRT (RW) */
#define RBA_REG_SIPI_0_CCR3_WRT_POS                                        RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_0_CCR3_WRT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR3_RRT (RW) */
#define RBA_REG_SIPI_0_CCR3_RRT_POS                                        RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_0_CCR3_RRT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR3_IDT (RW) */
#define RBA_REG_SIPI_0_CCR3_IDT_POS                                        RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_0_CCR3_IDT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR3_ST (RW) */
#define RBA_REG_SIPI_0_CCR3_ST_POS                                         RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_0_CCR3_ST_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR3_CHEN (RW) */
#define RBA_REG_SIPI_0_CCR3_CHEN_POS                                       RBA_REG_SIPI_UL(5)
#define RBA_REG_SIPI_0_CCR3_CHEN_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CCR3_WL (RW) */
#define RBA_REG_SIPI_0_CCR3_WL_POS                                         RBA_REG_SIPI_UL(6)
#define RBA_REG_SIPI_0_CCR3_WL_LEN                                         RBA_REG_SIPI_UL(2)

/* RBA_REG_SIPI_0_CCR3_TC (RW) */
#define RBA_REG_SIPI_0_CCR3_TC_POS                                         RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_0_CCR3_TC_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CSR3_CB (RO) */
#define RBA_REG_SIPI_0_CSR3_CB_POS                                         RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_0_CSR3_CB_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CSR3_ACKR (RO) */
#define RBA_REG_SIPI_0_CSR3_ACKR_POS                                       RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_0_CSR3_ACKR_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CSR3_TID (RO) */
#define RBA_REG_SIPI_0_CSR3_TID_POS                                        RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_0_CSR3_TID_LEN                                        RBA_REG_SIPI_UL(3)

/* RBA_REG_SIPI_0_CSR3_RAR (RO) */
#define RBA_REG_SIPI_0_CSR3_RAR_POS                                        RBA_REG_SIPI_UL(7)
#define RBA_REG_SIPI_0_CSR3_RAR_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CIR3_ACKIE (RW) */
#define RBA_REG_SIPI_0_CIR3_ACKIE_POS                                      RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_CIR3_ACKIE_LEN                                      RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CIR3_TIDIE (RW) */
#define RBA_REG_SIPI_0_CIR3_TIDIE_POS                                      RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_0_CIR3_TIDIE_LEN                                      RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CIR3_TOIE (RW) */
#define RBA_REG_SIPI_0_CIR3_TOIE_POS                                       RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_0_CIR3_TOIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CIR3_TCIE (RW) */
#define RBA_REG_SIPI_0_CIR3_TCIE_POS                                       RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_0_CIR3_TCIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CIR3_RAIE (RW) */
#define RBA_REG_SIPI_0_CIR3_RAIE_POS                                       RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_0_CIR3_RAIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CIR3_WAIE (RW) */
#define RBA_REG_SIPI_0_CIR3_WAIE_POS                                       RBA_REG_SIPI_UL(5)
#define RBA_REG_SIPI_0_CIR3_WAIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_CTOR3_TOR (RW) */
#define RBA_REG_SIPI_0_CTOR3_TOR_POS                                       RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_CTOR3_TOR_LEN                                       RBA_REG_SIPI_UL(8)

/* RBA_REG_SIPI_0_CCRC3_CRCT (RO) */
#define RBA_REG_SIPI_0_CCRC3_CRCT_POS                                      RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_CCRC3_CRCT_LEN                                      RBA_REG_SIPI_UL(16)

/* RBA_REG_SIPI_0_CCRC3_CRCI (RO) */
#define RBA_REG_SIPI_0_CCRC3_CRCI_POS                                      RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_0_CCRC3_CRCI_LEN                                      RBA_REG_SIPI_UL(16)

/* RBA_REG_SIPI_0_CAR3_CAR (RW) */
#define RBA_REG_SIPI_0_CAR3_CAR_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_CAR3_CAR_LEN                                        RBA_REG_SIPI_UL(32)

/* RBA_REG_SIPI_0_CDR3_CDR (RW) */
#define RBA_REG_SIPI_0_CDR3_CDR_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_CDR3_CDR_LEN                                        RBA_REG_SIPI_UL(32)

/* RBA_REG_SIPI_0_MCR_SR (RW) */
#define RBA_REG_SIPI_0_MCR_SR_POS                                          RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_MCR_SR_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_MCR_MOEN (RW) */
#define RBA_REG_SIPI_0_MCR_MOEN_POS                                        RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_0_MCR_MOEN_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_MCR_INIT (RW) */
#define RBA_REG_SIPI_0_MCR_INIT_POS                                        RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_0_MCR_INIT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_MCR_TEN (RW) */
#define RBA_REG_SIPI_0_MCR_TEN_POS                                         RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_0_MCR_TEN_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_MCR_CHNSB (RW) */
#define RBA_REG_SIPI_0_MCR_CHNSB_POS                                       RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_0_MCR_CHNSB_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_MCR_MCRIE (RW) */
#define RBA_REG_SIPI_0_MCR_MCRIE_POS                                       RBA_REG_SIPI_UL(9)
#define RBA_REG_SIPI_0_MCR_MCRIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_MCR_CRCIE (RW) */
#define RBA_REG_SIPI_0_MCR_CRCIE_POS                                       RBA_REG_SIPI_UL(10)
#define RBA_REG_SIPI_0_MCR_CRCIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_MCR_AID (RW) */
#define RBA_REG_SIPI_0_MCR_AID_POS                                         RBA_REG_SIPI_UL(14)
#define RBA_REG_SIPI_0_MCR_AID_LEN                                         RBA_REG_SIPI_UL(2)

/* RBA_REG_SIPI_0_MCR_PRSCLR (RW) */
#define RBA_REG_SIPI_0_MCR_PRSCLR_POS                                      RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_0_MCR_PRSCLR_LEN                                      RBA_REG_SIPI_UL(11)

/* RBA_REG_SIPI_0_MCR_HALT (RW) */
#define RBA_REG_SIPI_0_MCR_HALT_POS                                        RBA_REG_SIPI_UL(29)
#define RBA_REG_SIPI_0_MCR_HALT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_MCR_FRZ (RW) */
#define RBA_REG_SIPI_0_MCR_FRZ_POS                                         RBA_REG_SIPI_UL(31)
#define RBA_REG_SIPI_0_MCR_FRZ_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_SR_STATE (RO) */
#define RBA_REG_SIPI_0_SR_STATE_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_SR_STATE_LEN                                        RBA_REG_SIPI_UL(4)

/* RBA_REG_SIPI_0_SR_TE (W1C) */
#define RBA_REG_SIPI_0_SR_TE_POS                                           RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_0_SR_TE_LEN                                           RBA_REG_SIPI_UL(4)

/* RBA_REG_SIPI_0_SR_MCR (W1C) */
#define RBA_REG_SIPI_0_SR_MCR_POS                                          RBA_REG_SIPI_UL(9)
#define RBA_REG_SIPI_0_SR_MCR_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_SR_GCRCE (W1C) */
#define RBA_REG_SIPI_0_SR_GCRCE_POS                                        RBA_REG_SIPI_UL(10)
#define RBA_REG_SIPI_0_SR_GCRCE_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_SR_LPMACK (RO) */
#define RBA_REG_SIPI_0_SR_LPMACK_POS                                       RBA_REG_SIPI_UL(30)
#define RBA_REG_SIPI_0_SR_LPMACK_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_SR_FRZACK (RO) */
#define RBA_REG_SIPI_0_SR_FRZACK_POS                                       RBA_REG_SIPI_UL(31)
#define RBA_REG_SIPI_0_SR_FRZACK_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_MAXCR_MXCNT (RW) */
#define RBA_REG_SIPI_0_MAXCR_MXCNT_POS                                     RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_0_MAXCR_MXCNT_LEN                                     RBA_REG_SIPI_UL(30)

/* RBA_REG_SIPI_0_ARR_ADRLD (RW) */
#define RBA_REG_SIPI_0_ARR_ADRLD_POS                                       RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_0_ARR_ADRLD_LEN                                       RBA_REG_SIPI_UL(30)

/* RBA_REG_SIPI_0_ACR_ADCNT (RO) */
#define RBA_REG_SIPI_0_ACR_ADCNT_POS                                       RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_0_ACR_ADCNT_LEN                                       RBA_REG_SIPI_UL(30)

/* RBA_REG_SIPI_0_ERR_ACKE0 (W1C) */
#define RBA_REG_SIPI_0_ERR_ACKE0_POS                                       RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_0_ERR_ACKE0_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_ERR_TIDE0 (W1C) */
#define RBA_REG_SIPI_0_ERR_TIDE0_POS                                       RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_0_ERR_TIDE0_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_ERR_TOE0 (W1C) */
#define RBA_REG_SIPI_0_ERR_TOE0_POS                                        RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_0_ERR_TOE0_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_ERR_ACKE1 (W1C) */
#define RBA_REG_SIPI_0_ERR_ACKE1_POS                                       RBA_REG_SIPI_UL(8)
#define RBA_REG_SIPI_0_ERR_ACKE1_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_ERR_TIDE1 (W1C) */
#define RBA_REG_SIPI_0_ERR_TIDE1_POS                                       RBA_REG_SIPI_UL(9)
#define RBA_REG_SIPI_0_ERR_TIDE1_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_ERR_TOE1 (W1C) */
#define RBA_REG_SIPI_0_ERR_TOE1_POS                                        RBA_REG_SIPI_UL(10)
#define RBA_REG_SIPI_0_ERR_TOE1_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_ERR_ACKE2 (W1C) */
#define RBA_REG_SIPI_0_ERR_ACKE2_POS                                       RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_0_ERR_ACKE2_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_ERR_TIDE2 (W1C) */
#define RBA_REG_SIPI_0_ERR_TIDE2_POS                                       RBA_REG_SIPI_UL(17)
#define RBA_REG_SIPI_0_ERR_TIDE2_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_ERR_TOE2 (W1C) */
#define RBA_REG_SIPI_0_ERR_TOE2_POS                                        RBA_REG_SIPI_UL(18)
#define RBA_REG_SIPI_0_ERR_TOE2_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_ERR_ACKE3 (W1C) */
#define RBA_REG_SIPI_0_ERR_ACKE3_POS                                       RBA_REG_SIPI_UL(24)
#define RBA_REG_SIPI_0_ERR_ACKE3_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_ERR_TIDE3 (W1C) */
#define RBA_REG_SIPI_0_ERR_TIDE3_POS                                       RBA_REG_SIPI_UL(25)
#define RBA_REG_SIPI_0_ERR_TIDE3_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_0_ERR_TOE3 (W1C) */
#define RBA_REG_SIPI_0_ERR_TOE3_POS                                        RBA_REG_SIPI_UL(26)
#define RBA_REG_SIPI_0_ERR_TOE3_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR0_DEN (RW) */
#define RBA_REG_SIPI_1_CCR0_DEN_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_CCR0_DEN_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR0_WRT (RW) */
#define RBA_REG_SIPI_1_CCR0_WRT_POS                                        RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_1_CCR0_WRT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR0_RRT (RW) */
#define RBA_REG_SIPI_1_CCR0_RRT_POS                                        RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_1_CCR0_RRT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR0_IDT (RW) */
#define RBA_REG_SIPI_1_CCR0_IDT_POS                                        RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_1_CCR0_IDT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR0_ST (RW) */
#define RBA_REG_SIPI_1_CCR0_ST_POS                                         RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_1_CCR0_ST_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR0_CHEN (RW) */
#define RBA_REG_SIPI_1_CCR0_CHEN_POS                                       RBA_REG_SIPI_UL(5)
#define RBA_REG_SIPI_1_CCR0_CHEN_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR0_WL (RW) */
#define RBA_REG_SIPI_1_CCR0_WL_POS                                         RBA_REG_SIPI_UL(6)
#define RBA_REG_SIPI_1_CCR0_WL_LEN                                         RBA_REG_SIPI_UL(2)

/* RBA_REG_SIPI_1_CCR0_TC (RW) */
#define RBA_REG_SIPI_1_CCR0_TC_POS                                         RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_1_CCR0_TC_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CSR0_CB (RO) */
#define RBA_REG_SIPI_1_CSR0_CB_POS                                         RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_1_CSR0_CB_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CSR0_ACKR (W1C) */
#define RBA_REG_SIPI_1_CSR0_ACKR_POS                                       RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_1_CSR0_ACKR_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CSR0_TID (W1C) */
#define RBA_REG_SIPI_1_CSR0_TID_POS                                        RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_1_CSR0_TID_LEN                                        RBA_REG_SIPI_UL(3)

/* RBA_REG_SIPI_1_CSR0_RAR (W1C) */
#define RBA_REG_SIPI_1_CSR0_RAR_POS                                        RBA_REG_SIPI_UL(7)
#define RBA_REG_SIPI_1_CSR0_RAR_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CIR0_ACKIE (RW) */
#define RBA_REG_SIPI_1_CIR0_ACKIE_POS                                      RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_CIR0_ACKIE_LEN                                      RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CIR0_TIDIE (RW) */
#define RBA_REG_SIPI_1_CIR0_TIDIE_POS                                      RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_1_CIR0_TIDIE_LEN                                      RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CIR0_TOIE (RW) */
#define RBA_REG_SIPI_1_CIR0_TOIE_POS                                       RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_1_CIR0_TOIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CIR0_TCIE (RW) */
#define RBA_REG_SIPI_1_CIR0_TCIE_POS                                       RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_1_CIR0_TCIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CIR0_RAIE (RW) */
#define RBA_REG_SIPI_1_CIR0_RAIE_POS                                       RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_1_CIR0_RAIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CIR0_WAIE (RW) */
#define RBA_REG_SIPI_1_CIR0_WAIE_POS                                       RBA_REG_SIPI_UL(5)
#define RBA_REG_SIPI_1_CIR0_WAIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CTOR0_TOR (RW) */
#define RBA_REG_SIPI_1_CTOR0_TOR_POS                                       RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_CTOR0_TOR_LEN                                       RBA_REG_SIPI_UL(8)

/* RBA_REG_SIPI_1_CCRC0_CRCT (RO) */
#define RBA_REG_SIPI_1_CCRC0_CRCT_POS                                      RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_CCRC0_CRCT_LEN                                      RBA_REG_SIPI_UL(16)

/* RBA_REG_SIPI_1_CCRC0_CRCI (RO) */
#define RBA_REG_SIPI_1_CCRC0_CRCI_POS                                      RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_1_CCRC0_CRCI_LEN                                      RBA_REG_SIPI_UL(16)

/* RBA_REG_SIPI_1_CAR0_CAR (RW) */
#define RBA_REG_SIPI_1_CAR0_CAR_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_CAR0_CAR_LEN                                        RBA_REG_SIPI_UL(32)

/* RBA_REG_SIPI_1_CDR0_CDR (RW) */
#define RBA_REG_SIPI_1_CDR0_CDR_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_CDR0_CDR_LEN                                        RBA_REG_SIPI_UL(32)

/* RBA_REG_SIPI_1_CCR1_DEN (RW) */
#define RBA_REG_SIPI_1_CCR1_DEN_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_CCR1_DEN_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR1_WRT (RW) */
#define RBA_REG_SIPI_1_CCR1_WRT_POS                                        RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_1_CCR1_WRT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR1_RRT (RW) */
#define RBA_REG_SIPI_1_CCR1_RRT_POS                                        RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_1_CCR1_RRT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR1_IDT (RW) */
#define RBA_REG_SIPI_1_CCR1_IDT_POS                                        RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_1_CCR1_IDT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR1_ST (RW) */
#define RBA_REG_SIPI_1_CCR1_ST_POS                                         RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_1_CCR1_ST_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR1_CHEN (RW) */
#define RBA_REG_SIPI_1_CCR1_CHEN_POS                                       RBA_REG_SIPI_UL(5)
#define RBA_REG_SIPI_1_CCR1_CHEN_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR1_WL (RW) */
#define RBA_REG_SIPI_1_CCR1_WL_POS                                         RBA_REG_SIPI_UL(6)
#define RBA_REG_SIPI_1_CCR1_WL_LEN                                         RBA_REG_SIPI_UL(2)

/* RBA_REG_SIPI_1_CCR1_TC (RW) */
#define RBA_REG_SIPI_1_CCR1_TC_POS                                         RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_1_CCR1_TC_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CSR1_CB (RO) */
#define RBA_REG_SIPI_1_CSR1_CB_POS                                         RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_1_CSR1_CB_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CSR1_ACKR (W1C) */
#define RBA_REG_SIPI_1_CSR1_ACKR_POS                                       RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_1_CSR1_ACKR_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CSR1_TID (W1C) */
#define RBA_REG_SIPI_1_CSR1_TID_POS                                        RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_1_CSR1_TID_LEN                                        RBA_REG_SIPI_UL(3)

/* RBA_REG_SIPI_1_CSR1_RAR (W1C) */
#define RBA_REG_SIPI_1_CSR1_RAR_POS                                        RBA_REG_SIPI_UL(7)
#define RBA_REG_SIPI_1_CSR1_RAR_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CIR1_ACKIE (RW) */
#define RBA_REG_SIPI_1_CIR1_ACKIE_POS                                      RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_CIR1_ACKIE_LEN                                      RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CIR1_TIDIE (RW) */
#define RBA_REG_SIPI_1_CIR1_TIDIE_POS                                      RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_1_CIR1_TIDIE_LEN                                      RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CIR1_TOIE (RW) */
#define RBA_REG_SIPI_1_CIR1_TOIE_POS                                       RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_1_CIR1_TOIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CIR1_TCIE (RW) */
#define RBA_REG_SIPI_1_CIR1_TCIE_POS                                       RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_1_CIR1_TCIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CIR1_RAIE (RW) */
#define RBA_REG_SIPI_1_CIR1_RAIE_POS                                       RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_1_CIR1_RAIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CIR1_WAIE (RW) */
#define RBA_REG_SIPI_1_CIR1_WAIE_POS                                       RBA_REG_SIPI_UL(5)
#define RBA_REG_SIPI_1_CIR1_WAIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CTOR1_TOR (RW) */
#define RBA_REG_SIPI_1_CTOR1_TOR_POS                                       RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_CTOR1_TOR_LEN                                       RBA_REG_SIPI_UL(8)

/* RBA_REG_SIPI_1_CCRC1_CRCT (RO) */
#define RBA_REG_SIPI_1_CCRC1_CRCT_POS                                      RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_CCRC1_CRCT_LEN                                      RBA_REG_SIPI_UL(16)

/* RBA_REG_SIPI_1_CCRC1_CRCI (RO) */
#define RBA_REG_SIPI_1_CCRC1_CRCI_POS                                      RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_1_CCRC1_CRCI_LEN                                      RBA_REG_SIPI_UL(16)

/* RBA_REG_SIPI_1_CAR1_CAR (RW) */
#define RBA_REG_SIPI_1_CAR1_CAR_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_CAR1_CAR_LEN                                        RBA_REG_SIPI_UL(32)

/* RBA_REG_SIPI_1_CDR1_CDR (RW) */
#define RBA_REG_SIPI_1_CDR1_CDR_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_CDR1_CDR_LEN                                        RBA_REG_SIPI_UL(32)

/* RBA_REG_SIPI_1_CCR2_DEN (RW) */
#define RBA_REG_SIPI_1_CCR2_DEN_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_CCR2_DEN_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR2_WRT (RW) */
#define RBA_REG_SIPI_1_CCR2_WRT_POS                                        RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_1_CCR2_WRT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR2_RRT (RW) */
#define RBA_REG_SIPI_1_CCR2_RRT_POS                                        RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_1_CCR2_RRT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR2_IDT (RW) */
#define RBA_REG_SIPI_1_CCR2_IDT_POS                                        RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_1_CCR2_IDT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR2_ST (RW) */
#define RBA_REG_SIPI_1_CCR2_ST_POS                                         RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_1_CCR2_ST_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR2_CHEN (RW) */
#define RBA_REG_SIPI_1_CCR2_CHEN_POS                                       RBA_REG_SIPI_UL(5)
#define RBA_REG_SIPI_1_CCR2_CHEN_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR2_WL (RW) */
#define RBA_REG_SIPI_1_CCR2_WL_POS                                         RBA_REG_SIPI_UL(6)
#define RBA_REG_SIPI_1_CCR2_WL_LEN                                         RBA_REG_SIPI_UL(2)

/* RBA_REG_SIPI_1_CCR2_TC (RW) */
#define RBA_REG_SIPI_1_CCR2_TC_POS                                         RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_1_CCR2_TC_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CSR2_CB (RO) */
#define RBA_REG_SIPI_1_CSR2_CB_POS                                         RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_1_CSR2_CB_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CSR2_ACKR (W1C) */
#define RBA_REG_SIPI_1_CSR2_ACKR_POS                                       RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_1_CSR2_ACKR_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CSR2_TID (W1C) */
#define RBA_REG_SIPI_1_CSR2_TID_POS                                        RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_1_CSR2_TID_LEN                                        RBA_REG_SIPI_UL(3)

/* RBA_REG_SIPI_1_CSR2_RAR (W1C) */
#define RBA_REG_SIPI_1_CSR2_RAR_POS                                        RBA_REG_SIPI_UL(7)
#define RBA_REG_SIPI_1_CSR2_RAR_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CIR2_ACKIE (RW) */
#define RBA_REG_SIPI_1_CIR2_ACKIE_POS                                      RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_CIR2_ACKIE_LEN                                      RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CIR2_TIDIE (RW) */
#define RBA_REG_SIPI_1_CIR2_TIDIE_POS                                      RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_1_CIR2_TIDIE_LEN                                      RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CIR2_TOIE (RW) */
#define RBA_REG_SIPI_1_CIR2_TOIE_POS                                       RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_1_CIR2_TOIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CIR2_TCIE (RW) */
#define RBA_REG_SIPI_1_CIR2_TCIE_POS                                       RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_1_CIR2_TCIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CIR2_RAIE (RW) */
#define RBA_REG_SIPI_1_CIR2_RAIE_POS                                       RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_1_CIR2_RAIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CIR2_WAIE (RW) */
#define RBA_REG_SIPI_1_CIR2_WAIE_POS                                       RBA_REG_SIPI_UL(5)
#define RBA_REG_SIPI_1_CIR2_WAIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CTOR2_TOR (RW) */
#define RBA_REG_SIPI_1_CTOR2_TOR_POS                                       RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_CTOR2_TOR_LEN                                       RBA_REG_SIPI_UL(8)

/* RBA_REG_SIPI_1_CCRC2_CRCT (RO) */
#define RBA_REG_SIPI_1_CCRC2_CRCT_POS                                      RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_CCRC2_CRCT_LEN                                      RBA_REG_SIPI_UL(16)

/* RBA_REG_SIPI_1_CCRC2_CRCI (RO) */
#define RBA_REG_SIPI_1_CCRC2_CRCI_POS                                      RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_1_CCRC2_CRCI_LEN                                      RBA_REG_SIPI_UL(16)

/* RBA_REG_SIPI_1_CAR2_CAR (RW) */
#define RBA_REG_SIPI_1_CAR2_CAR_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_CAR2_CAR_LEN                                        RBA_REG_SIPI_UL(32)

/* RBA_REG_SIPI_1_CDR2x_CDR2 (RW) */
#define RBA_REG_SIPI_1_CDR2x_CDR2_POS                                      RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_CDR2x_CDR2_LEN                                      RBA_REG_SIPI_UL(32)

/* RBA_REG_SIPI_1_CCR3_DEN (RW) */
#define RBA_REG_SIPI_1_CCR3_DEN_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_CCR3_DEN_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR3_WRT (RW) */
#define RBA_REG_SIPI_1_CCR3_WRT_POS                                        RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_1_CCR3_WRT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR3_RRT (RW) */
#define RBA_REG_SIPI_1_CCR3_RRT_POS                                        RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_1_CCR3_RRT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR3_IDT (RW) */
#define RBA_REG_SIPI_1_CCR3_IDT_POS                                        RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_1_CCR3_IDT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR3_ST (RW) */
#define RBA_REG_SIPI_1_CCR3_ST_POS                                         RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_1_CCR3_ST_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR3_CHEN (RW) */
#define RBA_REG_SIPI_1_CCR3_CHEN_POS                                       RBA_REG_SIPI_UL(5)
#define RBA_REG_SIPI_1_CCR3_CHEN_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CCR3_WL (RW) */
#define RBA_REG_SIPI_1_CCR3_WL_POS                                         RBA_REG_SIPI_UL(6)
#define RBA_REG_SIPI_1_CCR3_WL_LEN                                         RBA_REG_SIPI_UL(2)

/* RBA_REG_SIPI_1_CCR3_TC (RW) */
#define RBA_REG_SIPI_1_CCR3_TC_POS                                         RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_1_CCR3_TC_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CSR3_CB (RO) */
#define RBA_REG_SIPI_1_CSR3_CB_POS                                         RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_1_CSR3_CB_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CSR3_ACKR (RO) */
#define RBA_REG_SIPI_1_CSR3_ACKR_POS                                       RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_1_CSR3_ACKR_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CSR3_TID (RO) */
#define RBA_REG_SIPI_1_CSR3_TID_POS                                        RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_1_CSR3_TID_LEN                                        RBA_REG_SIPI_UL(3)

/* RBA_REG_SIPI_1_CSR3_RAR (RO) */
#define RBA_REG_SIPI_1_CSR3_RAR_POS                                        RBA_REG_SIPI_UL(7)
#define RBA_REG_SIPI_1_CSR3_RAR_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CIR3_ACKIE (RW) */
#define RBA_REG_SIPI_1_CIR3_ACKIE_POS                                      RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_CIR3_ACKIE_LEN                                      RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CIR3_TIDIE (RW) */
#define RBA_REG_SIPI_1_CIR3_TIDIE_POS                                      RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_1_CIR3_TIDIE_LEN                                      RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CIR3_TOIE (RW) */
#define RBA_REG_SIPI_1_CIR3_TOIE_POS                                       RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_1_CIR3_TOIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CIR3_TCIE (RW) */
#define RBA_REG_SIPI_1_CIR3_TCIE_POS                                       RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_1_CIR3_TCIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CIR3_RAIE (RW) */
#define RBA_REG_SIPI_1_CIR3_RAIE_POS                                       RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_1_CIR3_RAIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CIR3_WAIE (RW) */
#define RBA_REG_SIPI_1_CIR3_WAIE_POS                                       RBA_REG_SIPI_UL(5)
#define RBA_REG_SIPI_1_CIR3_WAIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_CTOR3_TOR (RW) */
#define RBA_REG_SIPI_1_CTOR3_TOR_POS                                       RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_CTOR3_TOR_LEN                                       RBA_REG_SIPI_UL(8)

/* RBA_REG_SIPI_1_CCRC3_CRCT (RO) */
#define RBA_REG_SIPI_1_CCRC3_CRCT_POS                                      RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_CCRC3_CRCT_LEN                                      RBA_REG_SIPI_UL(16)

/* RBA_REG_SIPI_1_CCRC3_CRCI (RO) */
#define RBA_REG_SIPI_1_CCRC3_CRCI_POS                                      RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_1_CCRC3_CRCI_LEN                                      RBA_REG_SIPI_UL(16)

/* RBA_REG_SIPI_1_CAR3_CAR (RW) */
#define RBA_REG_SIPI_1_CAR3_CAR_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_CAR3_CAR_LEN                                        RBA_REG_SIPI_UL(32)

/* RBA_REG_SIPI_1_CDR3_CDR (RW) */
#define RBA_REG_SIPI_1_CDR3_CDR_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_CDR3_CDR_LEN                                        RBA_REG_SIPI_UL(32)

/* RBA_REG_SIPI_1_MCR_SR (RW) */
#define RBA_REG_SIPI_1_MCR_SR_POS                                          RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_MCR_SR_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_MCR_MOEN (RW) */
#define RBA_REG_SIPI_1_MCR_MOEN_POS                                        RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_1_MCR_MOEN_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_MCR_INIT (RW) */
#define RBA_REG_SIPI_1_MCR_INIT_POS                                        RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_1_MCR_INIT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_MCR_TEN (RW) */
#define RBA_REG_SIPI_1_MCR_TEN_POS                                         RBA_REG_SIPI_UL(3)
#define RBA_REG_SIPI_1_MCR_TEN_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_MCR_CHNSB (RW) */
#define RBA_REG_SIPI_1_MCR_CHNSB_POS                                       RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_1_MCR_CHNSB_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_MCR_MCRIE (RW) */
#define RBA_REG_SIPI_1_MCR_MCRIE_POS                                       RBA_REG_SIPI_UL(9)
#define RBA_REG_SIPI_1_MCR_MCRIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_MCR_CRCIE (RW) */
#define RBA_REG_SIPI_1_MCR_CRCIE_POS                                       RBA_REG_SIPI_UL(10)
#define RBA_REG_SIPI_1_MCR_CRCIE_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_MCR_AID (RW) */
#define RBA_REG_SIPI_1_MCR_AID_POS                                         RBA_REG_SIPI_UL(14)
#define RBA_REG_SIPI_1_MCR_AID_LEN                                         RBA_REG_SIPI_UL(2)

/* RBA_REG_SIPI_1_MCR_PRSCLR (RW) */
#define RBA_REG_SIPI_1_MCR_PRSCLR_POS                                      RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_1_MCR_PRSCLR_LEN                                      RBA_REG_SIPI_UL(11)

/* RBA_REG_SIPI_1_MCR_HALT (RW) */
#define RBA_REG_SIPI_1_MCR_HALT_POS                                        RBA_REG_SIPI_UL(29)
#define RBA_REG_SIPI_1_MCR_HALT_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_MCR_FRZ (RW) */
#define RBA_REG_SIPI_1_MCR_FRZ_POS                                         RBA_REG_SIPI_UL(31)
#define RBA_REG_SIPI_1_MCR_FRZ_LEN                                         RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_SR_STATE (RO) */
#define RBA_REG_SIPI_1_SR_STATE_POS                                        RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_SR_STATE_LEN                                        RBA_REG_SIPI_UL(4)

/* RBA_REG_SIPI_1_SR_TE (W1C) */
#define RBA_REG_SIPI_1_SR_TE_POS                                           RBA_REG_SIPI_UL(4)
#define RBA_REG_SIPI_1_SR_TE_LEN                                           RBA_REG_SIPI_UL(4)

/* RBA_REG_SIPI_1_SR_MCR (W1C) */
#define RBA_REG_SIPI_1_SR_MCR_POS                                          RBA_REG_SIPI_UL(9)
#define RBA_REG_SIPI_1_SR_MCR_LEN                                          RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_SR_GCRCE (W1C) */
#define RBA_REG_SIPI_1_SR_GCRCE_POS                                        RBA_REG_SIPI_UL(10)
#define RBA_REG_SIPI_1_SR_GCRCE_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_SR_LPMACK (RO) */
#define RBA_REG_SIPI_1_SR_LPMACK_POS                                       RBA_REG_SIPI_UL(30)
#define RBA_REG_SIPI_1_SR_LPMACK_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_SR_FRZACK (RO) */
#define RBA_REG_SIPI_1_SR_FRZACK_POS                                       RBA_REG_SIPI_UL(31)
#define RBA_REG_SIPI_1_SR_FRZACK_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_MAXCR_MXCNT (RW) */
#define RBA_REG_SIPI_1_MAXCR_MXCNT_POS                                     RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_1_MAXCR_MXCNT_LEN                                     RBA_REG_SIPI_UL(30)

/* RBA_REG_SIPI_1_ARR_ADRLD (RW) */
#define RBA_REG_SIPI_1_ARR_ADRLD_POS                                       RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_1_ARR_ADRLD_LEN                                       RBA_REG_SIPI_UL(30)

/* RBA_REG_SIPI_1_ACR_ADCNT (RO) */
#define RBA_REG_SIPI_1_ACR_ADCNT_POS                                       RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_1_ACR_ADCNT_LEN                                       RBA_REG_SIPI_UL(30)

/* RBA_REG_SIPI_1_ERR_ACKE0 (W1C) */
#define RBA_REG_SIPI_1_ERR_ACKE0_POS                                       RBA_REG_SIPI_UL(0)
#define RBA_REG_SIPI_1_ERR_ACKE0_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_ERR_TIDE0 (W1C) */
#define RBA_REG_SIPI_1_ERR_TIDE0_POS                                       RBA_REG_SIPI_UL(1)
#define RBA_REG_SIPI_1_ERR_TIDE0_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_ERR_TOE0 (W1C) */
#define RBA_REG_SIPI_1_ERR_TOE0_POS                                        RBA_REG_SIPI_UL(2)
#define RBA_REG_SIPI_1_ERR_TOE0_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_ERR_ACKE1 (W1C) */
#define RBA_REG_SIPI_1_ERR_ACKE1_POS                                       RBA_REG_SIPI_UL(8)
#define RBA_REG_SIPI_1_ERR_ACKE1_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_ERR_TIDE1 (W1C) */
#define RBA_REG_SIPI_1_ERR_TIDE1_POS                                       RBA_REG_SIPI_UL(9)
#define RBA_REG_SIPI_1_ERR_TIDE1_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_ERR_TOE1 (W1C) */
#define RBA_REG_SIPI_1_ERR_TOE1_POS                                        RBA_REG_SIPI_UL(10)
#define RBA_REG_SIPI_1_ERR_TOE1_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_ERR_ACKE2 (W1C) */
#define RBA_REG_SIPI_1_ERR_ACKE2_POS                                       RBA_REG_SIPI_UL(16)
#define RBA_REG_SIPI_1_ERR_ACKE2_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_ERR_TIDE2 (W1C) */
#define RBA_REG_SIPI_1_ERR_TIDE2_POS                                       RBA_REG_SIPI_UL(17)
#define RBA_REG_SIPI_1_ERR_TIDE2_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_ERR_TOE2 (W1C) */
#define RBA_REG_SIPI_1_ERR_TOE2_POS                                        RBA_REG_SIPI_UL(18)
#define RBA_REG_SIPI_1_ERR_TOE2_LEN                                        RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_ERR_ACKE3 (W1C) */
#define RBA_REG_SIPI_1_ERR_ACKE3_POS                                       RBA_REG_SIPI_UL(24)
#define RBA_REG_SIPI_1_ERR_ACKE3_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_ERR_TIDE3 (W1C) */
#define RBA_REG_SIPI_1_ERR_TIDE3_POS                                       RBA_REG_SIPI_UL(25)
#define RBA_REG_SIPI_1_ERR_TIDE3_LEN                                       RBA_REG_SIPI_UL(1)

/* RBA_REG_SIPI_1_ERR_TOE3 (W1C) */
#define RBA_REG_SIPI_1_ERR_TOE3_POS                                        RBA_REG_SIPI_UL(26)
#define RBA_REG_SIPI_1_ERR_TOE3_LEN                                        RBA_REG_SIPI_UL(1)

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
