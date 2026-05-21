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

#ifndef RBA_EBCU_IFX_DEV3_H
#define RBA_EBCU_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_EBCU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module EBCU on TC27xA
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 ID;                                              //[0xF00E0108] : Module Identification Register
    volatile uint32 RESERVED0[1];                                    //[0xF00E010C...0xF00E010F] : reserved space
    volatile uint32 CON;                                             //[0xF00E0110] : EBCU Control Register
    volatile uint32 PRIOH;                                           //[0xF00E0114] : Arbiter Priority Register
    volatile uint32 PRIOL;                                           //[0xF00E0118] : Arbiter Priority Register
    volatile uint32 RESERVED1[1];                                    //[0xF00E011C...0xF00E011F] : reserved space
    volatile uint32 ECON;                                            //[0xF00E0120] : Error Control Capture Register
    volatile uint32 EADD;                                            //[0xF00E0124] : Error Address Capture Register
    volatile uint32 EDAT;                                            //[0xF00E0128] : Error Data Capture Register
    volatile uint32 RESERVED2[1];                                    //[0xF00E012C...0xF00E012F] : reserved space
    volatile uint32 DBCNTL;                                          //[0xF00E0130] : Debug Control Register
    volatile uint32 DBGRNT;                                          //[0xF00E0134] : Debug Grant Mask Register
    volatile uint32 DBADR1;                                          //[0xF00E0138] : Debug Address 1 Register
    volatile uint32 DBADR2;                                          //[0xF00E013C] : Debug Address 2 Register
    volatile uint32 DBBOS;                                           //[0xF00E0140] : Debug Bus Operation Signals Register
    volatile uint32 DBGNTT;                                          //[0xF00E0144] : Debug Trapped Master Register
    volatile uint32 DBADRT;                                          //[0xF00E0148] : Debug Trapped Address Register
    volatile uint32 DBBOST;                                          //[0xF00E014C] : Debug Trapped Bus Operation Signals Register
    volatile uint32 DBDAT;                                           //[0xF00E0150] : Debug Data Status Register
    volatile uint32 RESERVED3[41];                                   //[0xF00E0154...0xF00E01F7] : reserved space
    volatile uint32 ACCEN1;                                          //[0xF00E01F8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF00E01FC] : Access Enable Register 0
} rba_Reg_EBCU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_EBCU_tst EBCU            RBA_REG_ATTR_MEM_BSS_SECTION;

/*
 ***************************************************************************************************
 * Definitions of bits and bitfields.
 * Each bit(field) is defined by its position and length.
 *
 * Example:
 *                       /- length -\
 *           0000 0000 00xx xxxx xxxx 0000 0000 0000
 *           |                      ^              |
 *      Bit 31                      |              Bit 0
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

/* RBA_REG_EBCU_ID_MODREV (r) */
#define RBA_REG_EBCU_ID_MODREV_POS                                         RBA_REG_EBCU_UL(0)
#define RBA_REG_EBCU_ID_MODREV_LEN                                         RBA_REG_EBCU_UL(8)

/* RBA_REG_EBCU_ID_MODNUMBER (r) */
#define RBA_REG_EBCU_ID_MODNUMBER_POS                                      RBA_REG_EBCU_UL(8)
#define RBA_REG_EBCU_ID_MODNUMBER_LEN                                      RBA_REG_EBCU_UL(8)

/* RBA_REG_EBCU_CON_TOUT (rw) */
#define RBA_REG_EBCU_CON_TOUT_POS                                          RBA_REG_EBCU_UL(0)
#define RBA_REG_EBCU_CON_TOUT_LEN                                          RBA_REG_EBCU_UL(16)

/* RBA_REG_EBCU_CON_DBG (rw) */
#define RBA_REG_EBCU_CON_DBG_POS                                           RBA_REG_EBCU_UL(16)
#define RBA_REG_EBCU_CON_DBG_LEN                                           RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_CON_SPC (rw) */
#define RBA_REG_EBCU_CON_SPC_POS                                           RBA_REG_EBCU_UL(24)
#define RBA_REG_EBCU_CON_SPC_LEN                                           RBA_REG_EBCU_UL(8)

/* RBA_REG_EBCU_PRIOH_MASTER8 (rw) */
#define RBA_REG_EBCU_PRIOH_MASTER8_POS                                     RBA_REG_EBCU_UL(0)
#define RBA_REG_EBCU_PRIOH_MASTER8_LEN                                     RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOH_MASTER9 (rw) */
#define RBA_REG_EBCU_PRIOH_MASTER9_POS                                     RBA_REG_EBCU_UL(4)
#define RBA_REG_EBCU_PRIOH_MASTER9_LEN                                     RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOH_MASTER10 (rw) */
#define RBA_REG_EBCU_PRIOH_MASTER10_POS                                    RBA_REG_EBCU_UL(8)
#define RBA_REG_EBCU_PRIOH_MASTER10_LEN                                    RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOH_MASTER11 (rw) */
#define RBA_REG_EBCU_PRIOH_MASTER11_POS                                    RBA_REG_EBCU_UL(12)
#define RBA_REG_EBCU_PRIOH_MASTER11_LEN                                    RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOH_MASTER12 (rw) */
#define RBA_REG_EBCU_PRIOH_MASTER12_POS                                    RBA_REG_EBCU_UL(16)
#define RBA_REG_EBCU_PRIOH_MASTER12_LEN                                    RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOH_MASTER13 (rw) */
#define RBA_REG_EBCU_PRIOH_MASTER13_POS                                    RBA_REG_EBCU_UL(20)
#define RBA_REG_EBCU_PRIOH_MASTER13_LEN                                    RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOH_MASTER14 (rw) */
#define RBA_REG_EBCU_PRIOH_MASTER14_POS                                    RBA_REG_EBCU_UL(24)
#define RBA_REG_EBCU_PRIOH_MASTER14_LEN                                    RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOH_MASTER15 (rw) */
#define RBA_REG_EBCU_PRIOH_MASTER15_POS                                    RBA_REG_EBCU_UL(28)
#define RBA_REG_EBCU_PRIOH_MASTER15_LEN                                    RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOL_MASTER0 (rw) */
#define RBA_REG_EBCU_PRIOL_MASTER0_POS                                     RBA_REG_EBCU_UL(0)
#define RBA_REG_EBCU_PRIOL_MASTER0_LEN                                     RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOL_MASTER1 (rw) */
#define RBA_REG_EBCU_PRIOL_MASTER1_POS                                     RBA_REG_EBCU_UL(4)
#define RBA_REG_EBCU_PRIOL_MASTER1_LEN                                     RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOL_MASTER2 (rw) */
#define RBA_REG_EBCU_PRIOL_MASTER2_POS                                     RBA_REG_EBCU_UL(8)
#define RBA_REG_EBCU_PRIOL_MASTER2_LEN                                     RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOL_MASTER3 (rw) */
#define RBA_REG_EBCU_PRIOL_MASTER3_POS                                     RBA_REG_EBCU_UL(12)
#define RBA_REG_EBCU_PRIOL_MASTER3_LEN                                     RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOL_MASTER4 (rw) */
#define RBA_REG_EBCU_PRIOL_MASTER4_POS                                     RBA_REG_EBCU_UL(16)
#define RBA_REG_EBCU_PRIOL_MASTER4_LEN                                     RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOL_MASTER5 (rw) */
#define RBA_REG_EBCU_PRIOL_MASTER5_POS                                     RBA_REG_EBCU_UL(20)
#define RBA_REG_EBCU_PRIOL_MASTER5_LEN                                     RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOL_MASTER6 (rw) */
#define RBA_REG_EBCU_PRIOL_MASTER6_POS                                     RBA_REG_EBCU_UL(24)
#define RBA_REG_EBCU_PRIOL_MASTER6_LEN                                     RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOL_MASTER7 (rw) */
#define RBA_REG_EBCU_PRIOL_MASTER7_POS                                     RBA_REG_EBCU_UL(28)
#define RBA_REG_EBCU_PRIOL_MASTER7_LEN                                     RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_ECON_ERRCNT (rwh) */
#define RBA_REG_EBCU_ECON_ERRCNT_POS                                       RBA_REG_EBCU_UL(0)
#define RBA_REG_EBCU_ECON_ERRCNT_LEN                                       RBA_REG_EBCU_UL(14)

/* RBA_REG_EBCU_ECON_TOUT (rwh) */
#define RBA_REG_EBCU_ECON_TOUT_POS                                         RBA_REG_EBCU_UL(14)
#define RBA_REG_EBCU_ECON_TOUT_LEN                                         RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ECON_RDY (rwh) */
#define RBA_REG_EBCU_ECON_RDY_POS                                          RBA_REG_EBCU_UL(15)
#define RBA_REG_EBCU_ECON_RDY_LEN                                          RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ECON_ABT (rwh) */
#define RBA_REG_EBCU_ECON_ABT_POS                                          RBA_REG_EBCU_UL(16)
#define RBA_REG_EBCU_ECON_ABT_LEN                                          RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ECON_ACK (rwh) */
#define RBA_REG_EBCU_ECON_ACK_POS                                          RBA_REG_EBCU_UL(17)
#define RBA_REG_EBCU_ECON_ACK_LEN                                          RBA_REG_EBCU_UL(2)

/* RBA_REG_EBCU_ECON_SVM (rwh) */
#define RBA_REG_EBCU_ECON_SVM_POS                                          RBA_REG_EBCU_UL(19)
#define RBA_REG_EBCU_ECON_SVM_LEN                                          RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ECON_WRN (rwh) */
#define RBA_REG_EBCU_ECON_WRN_POS                                          RBA_REG_EBCU_UL(20)
#define RBA_REG_EBCU_ECON_WRN_LEN                                          RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ECON_RDN (rwh) */
#define RBA_REG_EBCU_ECON_RDN_POS                                          RBA_REG_EBCU_UL(21)
#define RBA_REG_EBCU_ECON_RDN_LEN                                          RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ECON_TAG (rwh) */
#define RBA_REG_EBCU_ECON_TAG_POS                                          RBA_REG_EBCU_UL(22)
#define RBA_REG_EBCU_ECON_TAG_LEN                                          RBA_REG_EBCU_UL(6)

/* RBA_REG_EBCU_ECON_OPC (rwh) */
#define RBA_REG_EBCU_ECON_OPC_POS                                          RBA_REG_EBCU_UL(28)
#define RBA_REG_EBCU_ECON_OPC_LEN                                          RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_EADD_FPIADR (rwh) */
#define RBA_REG_EBCU_EADD_FPIADR_POS                                       RBA_REG_EBCU_UL(0)
#define RBA_REG_EBCU_EADD_FPIADR_LEN                                       RBA_REG_EBCU_UL(32)

/* RBA_REG_EBCU_EDAT_FPIDAT (rwh) */
#define RBA_REG_EBCU_EDAT_FPIDAT_POS                                       RBA_REG_EBCU_UL(0)
#define RBA_REG_EBCU_EDAT_FPIDAT_LEN                                       RBA_REG_EBCU_UL(32)

/* RBA_REG_EBCU_DBCNTL_EO (r) */
#define RBA_REG_EBCU_DBCNTL_EO_POS                                         RBA_REG_EBCU_UL(0)
#define RBA_REG_EBCU_DBCNTL_EO_LEN                                         RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBCNTL_OA (r) */
#define RBA_REG_EBCU_DBCNTL_OA_POS                                         RBA_REG_EBCU_UL(1)
#define RBA_REG_EBCU_DBCNTL_OA_LEN                                         RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBCNTL_RA (w) */
#define RBA_REG_EBCU_DBCNTL_RA_POS                                         RBA_REG_EBCU_UL(4)
#define RBA_REG_EBCU_DBCNTL_RA_LEN                                         RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBCNTL_CONCOM0 (rw) */
#define RBA_REG_EBCU_DBCNTL_CONCOM0_POS                                    RBA_REG_EBCU_UL(12)
#define RBA_REG_EBCU_DBCNTL_CONCOM0_LEN                                    RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBCNTL_CONCOM1 (rw) */
#define RBA_REG_EBCU_DBCNTL_CONCOM1_POS                                    RBA_REG_EBCU_UL(13)
#define RBA_REG_EBCU_DBCNTL_CONCOM1_LEN                                    RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBCNTL_CONCOM2 (rw) */
#define RBA_REG_EBCU_DBCNTL_CONCOM2_POS                                    RBA_REG_EBCU_UL(14)
#define RBA_REG_EBCU_DBCNTL_CONCOM2_LEN                                    RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBCNTL_ONG (rw) */
#define RBA_REG_EBCU_DBCNTL_ONG_POS                                        RBA_REG_EBCU_UL(16)
#define RBA_REG_EBCU_DBCNTL_ONG_LEN                                        RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBCNTL_ONA1 (rw) */
#define RBA_REG_EBCU_DBCNTL_ONA1_POS                                       RBA_REG_EBCU_UL(20)
#define RBA_REG_EBCU_DBCNTL_ONA1_LEN                                       RBA_REG_EBCU_UL(2)

/* RBA_REG_EBCU_DBCNTL_ONA2 (rw) */
#define RBA_REG_EBCU_DBCNTL_ONA2_POS                                       RBA_REG_EBCU_UL(24)
#define RBA_REG_EBCU_DBCNTL_ONA2_LEN                                       RBA_REG_EBCU_UL(2)

/* RBA_REG_EBCU_DBCNTL_ONBOS0 (rw) */
#define RBA_REG_EBCU_DBCNTL_ONBOS0_POS                                     RBA_REG_EBCU_UL(28)
#define RBA_REG_EBCU_DBCNTL_ONBOS0_LEN                                     RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBCNTL_ONBOS1 (rw) */
#define RBA_REG_EBCU_DBCNTL_ONBOS1_POS                                     RBA_REG_EBCU_UL(29)
#define RBA_REG_EBCU_DBCNTL_ONBOS1_LEN                                     RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBCNTL_ONBOS2 (rw) */
#define RBA_REG_EBCU_DBCNTL_ONBOS2_POS                                     RBA_REG_EBCU_UL(30)
#define RBA_REG_EBCU_DBCNTL_ONBOS2_LEN                                     RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBCNTL_ONBOS3 (rw) */
#define RBA_REG_EBCU_DBCNTL_ONBOS3_POS                                     RBA_REG_EBCU_UL(31)
#define RBA_REG_EBCU_DBCNTL_ONBOS3_LEN                                     RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGRNT_FPIGNT0 (rw) */
#define RBA_REG_EBCU_DBGRNT_FPIGNT0_POS                                    RBA_REG_EBCU_UL(0)
#define RBA_REG_EBCU_DBGRNT_FPIGNT0_LEN                                    RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGRNT_FPIGNT1 (rw) */
#define RBA_REG_EBCU_DBGRNT_FPIGNT1_POS                                    RBA_REG_EBCU_UL(1)
#define RBA_REG_EBCU_DBGRNT_FPIGNT1_LEN                                    RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGRNT_FPIGNT2 (rw) */
#define RBA_REG_EBCU_DBGRNT_FPIGNT2_POS                                    RBA_REG_EBCU_UL(2)
#define RBA_REG_EBCU_DBGRNT_FPIGNT2_LEN                                    RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGRNT_FPIGNT3 (rw) */
#define RBA_REG_EBCU_DBGRNT_FPIGNT3_POS                                    RBA_REG_EBCU_UL(3)
#define RBA_REG_EBCU_DBGRNT_FPIGNT3_LEN                                    RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGRNT_FPIGNT4 (rw) */
#define RBA_REG_EBCU_DBGRNT_FPIGNT4_POS                                    RBA_REG_EBCU_UL(4)
#define RBA_REG_EBCU_DBGRNT_FPIGNT4_LEN                                    RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGRNT_FPIGNT5 (rw) */
#define RBA_REG_EBCU_DBGRNT_FPIGNT5_POS                                    RBA_REG_EBCU_UL(5)
#define RBA_REG_EBCU_DBGRNT_FPIGNT5_LEN                                    RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGRNT_FPIGNT6 (rw) */
#define RBA_REG_EBCU_DBGRNT_FPIGNT6_POS                                    RBA_REG_EBCU_UL(6)
#define RBA_REG_EBCU_DBGRNT_FPIGNT6_LEN                                    RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGRNT_FPIGNT7 (rw) */
#define RBA_REG_EBCU_DBGRNT_FPIGNT7_POS                                    RBA_REG_EBCU_UL(7)
#define RBA_REG_EBCU_DBGRNT_FPIGNT7_LEN                                    RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGRNT_FPIGNT8 (rw) */
#define RBA_REG_EBCU_DBGRNT_FPIGNT8_POS                                    RBA_REG_EBCU_UL(8)
#define RBA_REG_EBCU_DBGRNT_FPIGNT8_LEN                                    RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGRNT_FPIGNT9 (rw) */
#define RBA_REG_EBCU_DBGRNT_FPIGNT9_POS                                    RBA_REG_EBCU_UL(9)
#define RBA_REG_EBCU_DBGRNT_FPIGNT9_LEN                                    RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGRNT_FPIGNT10 (rw) */
#define RBA_REG_EBCU_DBGRNT_FPIGNT10_POS                                   RBA_REG_EBCU_UL(10)
#define RBA_REG_EBCU_DBGRNT_FPIGNT10_LEN                                   RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGRNT_FPIGNT11 (rw) */
#define RBA_REG_EBCU_DBGRNT_FPIGNT11_POS                                   RBA_REG_EBCU_UL(11)
#define RBA_REG_EBCU_DBGRNT_FPIGNT11_LEN                                   RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGRNT_FPIGNT12 (rw) */
#define RBA_REG_EBCU_DBGRNT_FPIGNT12_POS                                   RBA_REG_EBCU_UL(12)
#define RBA_REG_EBCU_DBGRNT_FPIGNT12_LEN                                   RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGRNT_FPIGNT13 (rw) */
#define RBA_REG_EBCU_DBGRNT_FPIGNT13_POS                                   RBA_REG_EBCU_UL(13)
#define RBA_REG_EBCU_DBGRNT_FPIGNT13_LEN                                   RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGRNT_FPIGNT14 (rw) */
#define RBA_REG_EBCU_DBGRNT_FPIGNT14_POS                                   RBA_REG_EBCU_UL(14)
#define RBA_REG_EBCU_DBGRNT_FPIGNT14_LEN                                   RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGRNT_FPIGNT15 (rw) */
#define RBA_REG_EBCU_DBGRNT_FPIGNT15_POS                                   RBA_REG_EBCU_UL(15)
#define RBA_REG_EBCU_DBGRNT_FPIGNT15_LEN                                   RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBADR1_ADR1 (rw) */
#define RBA_REG_EBCU_DBADR1_ADR1_POS                                       RBA_REG_EBCU_UL(0)
#define RBA_REG_EBCU_DBADR1_ADR1_LEN                                       RBA_REG_EBCU_UL(32)

/* RBA_REG_EBCU_DBADR2_ADR2 (rw) */
#define RBA_REG_EBCU_DBADR2_ADR2_POS                                       RBA_REG_EBCU_UL(0)
#define RBA_REG_EBCU_DBADR2_ADR2_LEN                                       RBA_REG_EBCU_UL(32)

/* RBA_REG_EBCU_DBBOS_OPC (rw) */
#define RBA_REG_EBCU_DBBOS_OPC_POS                                         RBA_REG_EBCU_UL(0)
#define RBA_REG_EBCU_DBBOS_OPC_LEN                                         RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_DBBOS_SVM (rw) */
#define RBA_REG_EBCU_DBBOS_SVM_POS                                         RBA_REG_EBCU_UL(4)
#define RBA_REG_EBCU_DBBOS_SVM_LEN                                         RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBBOS_WR (rw) */
#define RBA_REG_EBCU_DBBOS_WR_POS                                          RBA_REG_EBCU_UL(8)
#define RBA_REG_EBCU_DBBOS_WR_LEN                                          RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBBOS_RD (rw) */
#define RBA_REG_EBCU_DBBOS_RD_POS                                          RBA_REG_EBCU_UL(12)
#define RBA_REG_EBCU_DBBOS_RD_LEN                                          RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGNTT_FPIGNT0 (rw) */
#define RBA_REG_EBCU_DBGNTT_FPIGNT0_POS                                    RBA_REG_EBCU_UL(0)
#define RBA_REG_EBCU_DBGNTT_FPIGNT0_LEN                                    RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGNTT_FPIGNT1 (rw) */
#define RBA_REG_EBCU_DBGNTT_FPIGNT1_POS                                    RBA_REG_EBCU_UL(1)
#define RBA_REG_EBCU_DBGNTT_FPIGNT1_LEN                                    RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGNTT_FPIGNT2 (rw) */
#define RBA_REG_EBCU_DBGNTT_FPIGNT2_POS                                    RBA_REG_EBCU_UL(2)
#define RBA_REG_EBCU_DBGNTT_FPIGNT2_LEN                                    RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGNTT_FPIGNT3 (rw) */
#define RBA_REG_EBCU_DBGNTT_FPIGNT3_POS                                    RBA_REG_EBCU_UL(3)
#define RBA_REG_EBCU_DBGNTT_FPIGNT3_LEN                                    RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGNTT_FPIGNT4 (rw) */
#define RBA_REG_EBCU_DBGNTT_FPIGNT4_POS                                    RBA_REG_EBCU_UL(4)
#define RBA_REG_EBCU_DBGNTT_FPIGNT4_LEN                                    RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGNTT_FPIGNT5 (rw) */
#define RBA_REG_EBCU_DBGNTT_FPIGNT5_POS                                    RBA_REG_EBCU_UL(5)
#define RBA_REG_EBCU_DBGNTT_FPIGNT5_LEN                                    RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGNTT_FPIGNT6 (rw) */
#define RBA_REG_EBCU_DBGNTT_FPIGNT6_POS                                    RBA_REG_EBCU_UL(6)
#define RBA_REG_EBCU_DBGNTT_FPIGNT6_LEN                                    RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGNTT_FPIGNT7 (rw) */
#define RBA_REG_EBCU_DBGNTT_FPIGNT7_POS                                    RBA_REG_EBCU_UL(7)
#define RBA_REG_EBCU_DBGNTT_FPIGNT7_LEN                                    RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGNTT_FPIGNT8 (rw) */
#define RBA_REG_EBCU_DBGNTT_FPIGNT8_POS                                    RBA_REG_EBCU_UL(8)
#define RBA_REG_EBCU_DBGNTT_FPIGNT8_LEN                                    RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGNTT_FPIGNT9 (rw) */
#define RBA_REG_EBCU_DBGNTT_FPIGNT9_POS                                    RBA_REG_EBCU_UL(9)
#define RBA_REG_EBCU_DBGNTT_FPIGNT9_LEN                                    RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGNTT_FPIGNT10 (rw) */
#define RBA_REG_EBCU_DBGNTT_FPIGNT10_POS                                   RBA_REG_EBCU_UL(10)
#define RBA_REG_EBCU_DBGNTT_FPIGNT10_LEN                                   RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGNTT_FPIGNT11 (rw) */
#define RBA_REG_EBCU_DBGNTT_FPIGNT11_POS                                   RBA_REG_EBCU_UL(11)
#define RBA_REG_EBCU_DBGNTT_FPIGNT11_LEN                                   RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGNTT_FPIGNT12 (rw) */
#define RBA_REG_EBCU_DBGNTT_FPIGNT12_POS                                   RBA_REG_EBCU_UL(12)
#define RBA_REG_EBCU_DBGNTT_FPIGNT12_LEN                                   RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGNTT_FPIGNT13 (rw) */
#define RBA_REG_EBCU_DBGNTT_FPIGNT13_POS                                   RBA_REG_EBCU_UL(13)
#define RBA_REG_EBCU_DBGNTT_FPIGNT13_LEN                                   RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGNTT_FPIGNT14 (rw) */
#define RBA_REG_EBCU_DBGNTT_FPIGNT14_POS                                   RBA_REG_EBCU_UL(14)
#define RBA_REG_EBCU_DBGNTT_FPIGNT14_LEN                                   RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBGNTT_FPIGNT15 (rw) */
#define RBA_REG_EBCU_DBGNTT_FPIGNT15_POS                                   RBA_REG_EBCU_UL(15)
#define RBA_REG_EBCU_DBGNTT_FPIGNT15_LEN                                   RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBADRT_FPIADR (rh) */
#define RBA_REG_EBCU_DBADRT_FPIADR_POS                                     RBA_REG_EBCU_UL(0)
#define RBA_REG_EBCU_DBADRT_FPIADR_LEN                                     RBA_REG_EBCU_UL(32)

/* RBA_REG_EBCU_DBBOST_FPIOPC (rh) */
#define RBA_REG_EBCU_DBBOST_FPIOPC_POS                                     RBA_REG_EBCU_UL(0)
#define RBA_REG_EBCU_DBBOST_FPIOPC_LEN                                     RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_DBBOST_FPISVM (rh) */
#define RBA_REG_EBCU_DBBOST_FPISVM_POS                                     RBA_REG_EBCU_UL(4)
#define RBA_REG_EBCU_DBBOST_FPISVM_LEN                                     RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBBOST_FPIACK (rh) */
#define RBA_REG_EBCU_DBBOST_FPIACK_POS                                     RBA_REG_EBCU_UL(5)
#define RBA_REG_EBCU_DBBOST_FPIACK_LEN                                     RBA_REG_EBCU_UL(2)

/* RBA_REG_EBCU_DBBOST_FPIRDY (rh) */
#define RBA_REG_EBCU_DBBOST_FPIRDY_POS                                     RBA_REG_EBCU_UL(7)
#define RBA_REG_EBCU_DBBOST_FPIRDY_LEN                                     RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBBOST_FPIWR (rh) */
#define RBA_REG_EBCU_DBBOST_FPIWR_POS                                      RBA_REG_EBCU_UL(8)
#define RBA_REG_EBCU_DBBOST_FPIWR_LEN                                      RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBBOST_FPIRST (rh) */
#define RBA_REG_EBCU_DBBOST_FPIRST_POS                                     RBA_REG_EBCU_UL(9)
#define RBA_REG_EBCU_DBBOST_FPIRST_LEN                                     RBA_REG_EBCU_UL(2)

/* RBA_REG_EBCU_DBBOST_FPIOPS (rh) */
#define RBA_REG_EBCU_DBBOST_FPIOPS_POS                                     RBA_REG_EBCU_UL(11)
#define RBA_REG_EBCU_DBBOST_FPIOPS_LEN                                     RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBBOST_FPIRD (rh) */
#define RBA_REG_EBCU_DBBOST_FPIRD_POS                                      RBA_REG_EBCU_UL(12)
#define RBA_REG_EBCU_DBBOST_FPIRD_LEN                                      RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBBOST_FPIABORT (rh) */
#define RBA_REG_EBCU_DBBOST_FPIABORT_POS                                   RBA_REG_EBCU_UL(13)
#define RBA_REG_EBCU_DBBOST_FPIABORT_LEN                                   RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBBOST_FPITOUT (rh) */
#define RBA_REG_EBCU_DBBOST_FPITOUT_POS                                    RBA_REG_EBCU_UL(14)
#define RBA_REG_EBCU_DBBOST_FPITOUT_LEN                                    RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_DBBOST_FPITAG (rh) */
#define RBA_REG_EBCU_DBBOST_FPITAG_POS                                     RBA_REG_EBCU_UL(16)
#define RBA_REG_EBCU_DBBOST_FPITAG_LEN                                     RBA_REG_EBCU_UL(6)

/* RBA_REG_EBCU_DBDAT_FPIDATA (rh) */
#define RBA_REG_EBCU_DBDAT_FPIDATA_POS                                     RBA_REG_EBCU_UL(0)
#define RBA_REG_EBCU_DBDAT_FPIDATA_LEN                                     RBA_REG_EBCU_UL(32)

/* RBA_REG_EBCU_ACCEN1_EN32 (r) */
#define RBA_REG_EBCU_ACCEN1_EN32_POS                                       RBA_REG_EBCU_UL(0)
#define RBA_REG_EBCU_ACCEN1_EN32_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN33 (r) */
#define RBA_REG_EBCU_ACCEN1_EN33_POS                                       RBA_REG_EBCU_UL(1)
#define RBA_REG_EBCU_ACCEN1_EN33_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN34 (r) */
#define RBA_REG_EBCU_ACCEN1_EN34_POS                                       RBA_REG_EBCU_UL(2)
#define RBA_REG_EBCU_ACCEN1_EN34_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN35 (r) */
#define RBA_REG_EBCU_ACCEN1_EN35_POS                                       RBA_REG_EBCU_UL(3)
#define RBA_REG_EBCU_ACCEN1_EN35_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN36 (r) */
#define RBA_REG_EBCU_ACCEN1_EN36_POS                                       RBA_REG_EBCU_UL(4)
#define RBA_REG_EBCU_ACCEN1_EN36_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN37 (r) */
#define RBA_REG_EBCU_ACCEN1_EN37_POS                                       RBA_REG_EBCU_UL(5)
#define RBA_REG_EBCU_ACCEN1_EN37_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN38 (r) */
#define RBA_REG_EBCU_ACCEN1_EN38_POS                                       RBA_REG_EBCU_UL(6)
#define RBA_REG_EBCU_ACCEN1_EN38_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN39 (r) */
#define RBA_REG_EBCU_ACCEN1_EN39_POS                                       RBA_REG_EBCU_UL(7)
#define RBA_REG_EBCU_ACCEN1_EN39_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN40 (r) */
#define RBA_REG_EBCU_ACCEN1_EN40_POS                                       RBA_REG_EBCU_UL(8)
#define RBA_REG_EBCU_ACCEN1_EN40_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN41 (r) */
#define RBA_REG_EBCU_ACCEN1_EN41_POS                                       RBA_REG_EBCU_UL(9)
#define RBA_REG_EBCU_ACCEN1_EN41_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN42 (r) */
#define RBA_REG_EBCU_ACCEN1_EN42_POS                                       RBA_REG_EBCU_UL(10)
#define RBA_REG_EBCU_ACCEN1_EN42_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN43 (r) */
#define RBA_REG_EBCU_ACCEN1_EN43_POS                                       RBA_REG_EBCU_UL(11)
#define RBA_REG_EBCU_ACCEN1_EN43_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN44 (r) */
#define RBA_REG_EBCU_ACCEN1_EN44_POS                                       RBA_REG_EBCU_UL(12)
#define RBA_REG_EBCU_ACCEN1_EN44_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN45 (r) */
#define RBA_REG_EBCU_ACCEN1_EN45_POS                                       RBA_REG_EBCU_UL(13)
#define RBA_REG_EBCU_ACCEN1_EN45_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN46 (r) */
#define RBA_REG_EBCU_ACCEN1_EN46_POS                                       RBA_REG_EBCU_UL(14)
#define RBA_REG_EBCU_ACCEN1_EN46_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN47 (r) */
#define RBA_REG_EBCU_ACCEN1_EN47_POS                                       RBA_REG_EBCU_UL(15)
#define RBA_REG_EBCU_ACCEN1_EN47_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN48 (r) */
#define RBA_REG_EBCU_ACCEN1_EN48_POS                                       RBA_REG_EBCU_UL(16)
#define RBA_REG_EBCU_ACCEN1_EN48_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN49 (r) */
#define RBA_REG_EBCU_ACCEN1_EN49_POS                                       RBA_REG_EBCU_UL(17)
#define RBA_REG_EBCU_ACCEN1_EN49_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN50 (r) */
#define RBA_REG_EBCU_ACCEN1_EN50_POS                                       RBA_REG_EBCU_UL(18)
#define RBA_REG_EBCU_ACCEN1_EN50_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN51 (r) */
#define RBA_REG_EBCU_ACCEN1_EN51_POS                                       RBA_REG_EBCU_UL(19)
#define RBA_REG_EBCU_ACCEN1_EN51_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN52 (r) */
#define RBA_REG_EBCU_ACCEN1_EN52_POS                                       RBA_REG_EBCU_UL(20)
#define RBA_REG_EBCU_ACCEN1_EN52_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN53 (r) */
#define RBA_REG_EBCU_ACCEN1_EN53_POS                                       RBA_REG_EBCU_UL(21)
#define RBA_REG_EBCU_ACCEN1_EN53_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN54 (r) */
#define RBA_REG_EBCU_ACCEN1_EN54_POS                                       RBA_REG_EBCU_UL(22)
#define RBA_REG_EBCU_ACCEN1_EN54_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN55 (r) */
#define RBA_REG_EBCU_ACCEN1_EN55_POS                                       RBA_REG_EBCU_UL(23)
#define RBA_REG_EBCU_ACCEN1_EN55_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN56 (r) */
#define RBA_REG_EBCU_ACCEN1_EN56_POS                                       RBA_REG_EBCU_UL(24)
#define RBA_REG_EBCU_ACCEN1_EN56_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN57 (r) */
#define RBA_REG_EBCU_ACCEN1_EN57_POS                                       RBA_REG_EBCU_UL(25)
#define RBA_REG_EBCU_ACCEN1_EN57_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN58 (r) */
#define RBA_REG_EBCU_ACCEN1_EN58_POS                                       RBA_REG_EBCU_UL(26)
#define RBA_REG_EBCU_ACCEN1_EN58_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN59 (r) */
#define RBA_REG_EBCU_ACCEN1_EN59_POS                                       RBA_REG_EBCU_UL(27)
#define RBA_REG_EBCU_ACCEN1_EN59_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN60 (r) */
#define RBA_REG_EBCU_ACCEN1_EN60_POS                                       RBA_REG_EBCU_UL(28)
#define RBA_REG_EBCU_ACCEN1_EN60_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN61 (r) */
#define RBA_REG_EBCU_ACCEN1_EN61_POS                                       RBA_REG_EBCU_UL(29)
#define RBA_REG_EBCU_ACCEN1_EN61_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN62 (r) */
#define RBA_REG_EBCU_ACCEN1_EN62_POS                                       RBA_REG_EBCU_UL(30)
#define RBA_REG_EBCU_ACCEN1_EN62_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN1_EN63 (r) */
#define RBA_REG_EBCU_ACCEN1_EN63_POS                                       RBA_REG_EBCU_UL(31)
#define RBA_REG_EBCU_ACCEN1_EN63_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN0 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN0_POS                                        RBA_REG_EBCU_UL(0)
#define RBA_REG_EBCU_ACCEN0_EN0_LEN                                        RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN1 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN1_POS                                        RBA_REG_EBCU_UL(1)
#define RBA_REG_EBCU_ACCEN0_EN1_LEN                                        RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN2 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN2_POS                                        RBA_REG_EBCU_UL(2)
#define RBA_REG_EBCU_ACCEN0_EN2_LEN                                        RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN3 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN3_POS                                        RBA_REG_EBCU_UL(3)
#define RBA_REG_EBCU_ACCEN0_EN3_LEN                                        RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN4 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN4_POS                                        RBA_REG_EBCU_UL(4)
#define RBA_REG_EBCU_ACCEN0_EN4_LEN                                        RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN5 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN5_POS                                        RBA_REG_EBCU_UL(5)
#define RBA_REG_EBCU_ACCEN0_EN5_LEN                                        RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN6 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN6_POS                                        RBA_REG_EBCU_UL(6)
#define RBA_REG_EBCU_ACCEN0_EN6_LEN                                        RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN7 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN7_POS                                        RBA_REG_EBCU_UL(7)
#define RBA_REG_EBCU_ACCEN0_EN7_LEN                                        RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN8 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN8_POS                                        RBA_REG_EBCU_UL(8)
#define RBA_REG_EBCU_ACCEN0_EN8_LEN                                        RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN9 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN9_POS                                        RBA_REG_EBCU_UL(9)
#define RBA_REG_EBCU_ACCEN0_EN9_LEN                                        RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN10 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN10_POS                                       RBA_REG_EBCU_UL(10)
#define RBA_REG_EBCU_ACCEN0_EN10_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN11 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN11_POS                                       RBA_REG_EBCU_UL(11)
#define RBA_REG_EBCU_ACCEN0_EN11_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN12 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN12_POS                                       RBA_REG_EBCU_UL(12)
#define RBA_REG_EBCU_ACCEN0_EN12_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN13 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN13_POS                                       RBA_REG_EBCU_UL(13)
#define RBA_REG_EBCU_ACCEN0_EN13_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN14 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN14_POS                                       RBA_REG_EBCU_UL(14)
#define RBA_REG_EBCU_ACCEN0_EN14_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN15 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN15_POS                                       RBA_REG_EBCU_UL(15)
#define RBA_REG_EBCU_ACCEN0_EN15_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN16 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN16_POS                                       RBA_REG_EBCU_UL(16)
#define RBA_REG_EBCU_ACCEN0_EN16_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN17 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN17_POS                                       RBA_REG_EBCU_UL(17)
#define RBA_REG_EBCU_ACCEN0_EN17_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN18 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN18_POS                                       RBA_REG_EBCU_UL(18)
#define RBA_REG_EBCU_ACCEN0_EN18_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN19 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN19_POS                                       RBA_REG_EBCU_UL(19)
#define RBA_REG_EBCU_ACCEN0_EN19_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN20 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN20_POS                                       RBA_REG_EBCU_UL(20)
#define RBA_REG_EBCU_ACCEN0_EN20_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN21 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN21_POS                                       RBA_REG_EBCU_UL(21)
#define RBA_REG_EBCU_ACCEN0_EN21_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN22 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN22_POS                                       RBA_REG_EBCU_UL(22)
#define RBA_REG_EBCU_ACCEN0_EN22_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN23 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN23_POS                                       RBA_REG_EBCU_UL(23)
#define RBA_REG_EBCU_ACCEN0_EN23_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN24 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN24_POS                                       RBA_REG_EBCU_UL(24)
#define RBA_REG_EBCU_ACCEN0_EN24_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN25 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN25_POS                                       RBA_REG_EBCU_UL(25)
#define RBA_REG_EBCU_ACCEN0_EN25_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN26 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN26_POS                                       RBA_REG_EBCU_UL(26)
#define RBA_REG_EBCU_ACCEN0_EN26_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN27 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN27_POS                                       RBA_REG_EBCU_UL(27)
#define RBA_REG_EBCU_ACCEN0_EN27_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN28 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN28_POS                                       RBA_REG_EBCU_UL(28)
#define RBA_REG_EBCU_ACCEN0_EN28_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN29 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN29_POS                                       RBA_REG_EBCU_UL(29)
#define RBA_REG_EBCU_ACCEN0_EN29_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN30 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN30_POS                                       RBA_REG_EBCU_UL(30)
#define RBA_REG_EBCU_ACCEN0_EN30_LEN                                       RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ACCEN0_EN31 (rw) */
#define RBA_REG_EBCU_ACCEN0_EN31_POS                                       RBA_REG_EBCU_UL(31)
#define RBA_REG_EBCU_ACCEN0_EN31_LEN                                       RBA_REG_EBCU_UL(1)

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
