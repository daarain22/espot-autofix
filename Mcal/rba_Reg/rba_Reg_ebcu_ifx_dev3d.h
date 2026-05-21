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

 #ifndef RBA_EBCU_IFX_DEV3D_H
 #define RBA_EBCU_IFX_DEV3D_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_EBCU_UL(x) x##UL

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module EBCU on TC29/7/6/4/3xED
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
    volatile uint32 RESERVED2[51];                                   //[0xF00E012C...0xF00E01F7] : reserved space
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

/* RBA_REG_EBCU_CON_TOUT (RW) */
#define RBA_REG_EBCU_CON_TOUT_POS                                          RBA_REG_EBCU_UL(0)
#define RBA_REG_EBCU_CON_TOUT_LEN                                          RBA_REG_EBCU_UL(16)

/* RBA_REG_EBCU_CON_DBG (RW) */
#define RBA_REG_EBCU_CON_DBG_POS                                           RBA_REG_EBCU_UL(16)
#define RBA_REG_EBCU_CON_DBG_LEN                                           RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_CON_SPC (RW) */
#define RBA_REG_EBCU_CON_SPC_POS                                           RBA_REG_EBCU_UL(24)
#define RBA_REG_EBCU_CON_SPC_LEN                                           RBA_REG_EBCU_UL(8)

/* RBA_REG_EBCU_PRIOH_MASTER8 (RW) */
#define RBA_REG_EBCU_PRIOH_MASTER8_POS                                     RBA_REG_EBCU_UL(0)
#define RBA_REG_EBCU_PRIOH_MASTER8_LEN                                     RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOH_MASTER9 (RW) */
#define RBA_REG_EBCU_PRIOH_MASTER9_POS                                     RBA_REG_EBCU_UL(4)
#define RBA_REG_EBCU_PRIOH_MASTER9_LEN                                     RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOH_MASTER10 (RW) */
#define RBA_REG_EBCU_PRIOH_MASTER10_POS                                    RBA_REG_EBCU_UL(8)
#define RBA_REG_EBCU_PRIOH_MASTER10_LEN                                    RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOH_MASTER11 (RW) */
#define RBA_REG_EBCU_PRIOH_MASTER11_POS                                    RBA_REG_EBCU_UL(12)
#define RBA_REG_EBCU_PRIOH_MASTER11_LEN                                    RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOH_MASTER12 (RW) */
#define RBA_REG_EBCU_PRIOH_MASTER12_POS                                    RBA_REG_EBCU_UL(16)
#define RBA_REG_EBCU_PRIOH_MASTER12_LEN                                    RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOH_MASTER13 (RW) */
#define RBA_REG_EBCU_PRIOH_MASTER13_POS                                    RBA_REG_EBCU_UL(20)
#define RBA_REG_EBCU_PRIOH_MASTER13_LEN                                    RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOH_MASTER14 (RW) */
#define RBA_REG_EBCU_PRIOH_MASTER14_POS                                    RBA_REG_EBCU_UL(24)
#define RBA_REG_EBCU_PRIOH_MASTER14_LEN                                    RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOH_MASTER15 (RW) */
#define RBA_REG_EBCU_PRIOH_MASTER15_POS                                    RBA_REG_EBCU_UL(28)
#define RBA_REG_EBCU_PRIOH_MASTER15_LEN                                    RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOL_MASTER0 (RW) */
#define RBA_REG_EBCU_PRIOL_MASTER0_POS                                     RBA_REG_EBCU_UL(0)
#define RBA_REG_EBCU_PRIOL_MASTER0_LEN                                     RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOL_MASTER1 (RW) */
#define RBA_REG_EBCU_PRIOL_MASTER1_POS                                     RBA_REG_EBCU_UL(4)
#define RBA_REG_EBCU_PRIOL_MASTER1_LEN                                     RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOL_MASTER2 (RW) */
#define RBA_REG_EBCU_PRIOL_MASTER2_POS                                     RBA_REG_EBCU_UL(8)
#define RBA_REG_EBCU_PRIOL_MASTER2_LEN                                     RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOL_MASTER3 (RW) */
#define RBA_REG_EBCU_PRIOL_MASTER3_POS                                     RBA_REG_EBCU_UL(12)
#define RBA_REG_EBCU_PRIOL_MASTER3_LEN                                     RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOL_MASTER4 (RW) */
#define RBA_REG_EBCU_PRIOL_MASTER4_POS                                     RBA_REG_EBCU_UL(16)
#define RBA_REG_EBCU_PRIOL_MASTER4_LEN                                     RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOL_MASTER5 (RW) */
#define RBA_REG_EBCU_PRIOL_MASTER5_POS                                     RBA_REG_EBCU_UL(20)
#define RBA_REG_EBCU_PRIOL_MASTER5_LEN                                     RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOL_MASTER6 (RW) */
#define RBA_REG_EBCU_PRIOL_MASTER6_POS                                     RBA_REG_EBCU_UL(24)
#define RBA_REG_EBCU_PRIOL_MASTER6_LEN                                     RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_PRIOL_MASTER7 (RW) */
#define RBA_REG_EBCU_PRIOL_MASTER7_POS                                     RBA_REG_EBCU_UL(28)
#define RBA_REG_EBCU_PRIOL_MASTER7_LEN                                     RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_ECON_ERRCNT (RWH) */
#define RBA_REG_EBCU_ECON_ERRCNT_POS                                       RBA_REG_EBCU_UL(0)
#define RBA_REG_EBCU_ECON_ERRCNT_LEN                                       RBA_REG_EBCU_UL(14)

/* RBA_REG_EBCU_ECON_TOUT (RWH) */
#define RBA_REG_EBCU_ECON_TOUT_POS                                         RBA_REG_EBCU_UL(14)
#define RBA_REG_EBCU_ECON_TOUT_LEN                                         RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ECON_RDY (RWH) */
#define RBA_REG_EBCU_ECON_RDY_POS                                          RBA_REG_EBCU_UL(15)
#define RBA_REG_EBCU_ECON_RDY_LEN                                          RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ECON_ABT (RWH) */
#define RBA_REG_EBCU_ECON_ABT_POS                                          RBA_REG_EBCU_UL(16)
#define RBA_REG_EBCU_ECON_ABT_LEN                                          RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ECON_ACK (RWH) */
#define RBA_REG_EBCU_ECON_ACK_POS                                          RBA_REG_EBCU_UL(17)
#define RBA_REG_EBCU_ECON_ACK_LEN                                          RBA_REG_EBCU_UL(2)

/* RBA_REG_EBCU_ECON_SVM (RWH) */
#define RBA_REG_EBCU_ECON_SVM_POS                                          RBA_REG_EBCU_UL(19)
#define RBA_REG_EBCU_ECON_SVM_LEN                                          RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ECON_WRN (RWH) */
#define RBA_REG_EBCU_ECON_WRN_POS                                          RBA_REG_EBCU_UL(20)
#define RBA_REG_EBCU_ECON_WRN_LEN                                          RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ECON_RDN (RWH) */
#define RBA_REG_EBCU_ECON_RDN_POS                                          RBA_REG_EBCU_UL(21)
#define RBA_REG_EBCU_ECON_RDN_LEN                                          RBA_REG_EBCU_UL(1)

/* RBA_REG_EBCU_ECON_TAG (RWH) */
#define RBA_REG_EBCU_ECON_TAG_POS                                          RBA_REG_EBCU_UL(22)
#define RBA_REG_EBCU_ECON_TAG_LEN                                          RBA_REG_EBCU_UL(6)

/* RBA_REG_EBCU_ECON_OPC (RWH) */
#define RBA_REG_EBCU_ECON_OPC_POS                                          RBA_REG_EBCU_UL(28)
#define RBA_REG_EBCU_ECON_OPC_LEN                                          RBA_REG_EBCU_UL(4)

/* RBA_REG_EBCU_EADD_FPIADR (RWH) */
#define RBA_REG_EBCU_EADD_FPIADR_POS                                       RBA_REG_EBCU_UL(0)
#define RBA_REG_EBCU_EADD_FPIADR_LEN                                       RBA_REG_EBCU_UL(32)

/* RBA_REG_EBCU_EDAT_FPIDAT (RWH) */
#define RBA_REG_EBCU_EDAT_FPIDAT_POS                                       RBA_REG_EBCU_UL(0)
#define RBA_REG_EBCU_EDAT_FPIDAT_LEN                                       RBA_REG_EBCU_UL(32)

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
