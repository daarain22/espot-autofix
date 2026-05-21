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

 #ifndef RBA_SBCU_IFX_DEV3D_H
 #define RBA_SBCU_IFX_DEV3D_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_SBCU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module SBCU on TC27x-D-C
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 ID;                                              //[0xF0030008] : Module Identification Register
    volatile uint32 RESERVED0[1];                                    //[0xF003000C...0xF003000F] : reserved space
    volatile uint32 CON;                                             //[0xF0030010] : SBCU Control Register
    volatile uint32 PRIOH;                                           //[0xF0030014] : Arbiter Priority Register High
    volatile uint32 PRIOL;                                           //[0xF0030018] : Arbiter Priority Register Low
    volatile uint32 RESERVED1[1];                                    //[0xF003001C...0xF003001F] : reserved space
    volatile uint32 ECON;                                            //[0xF0030020] : SBCU Error Control Capture Register
    volatile uint32 EADD;                                            //[0xF0030024] : SBCU Error Address Capture Register
    volatile uint32 EDAT;                                            //[0xF0030028] : SBCU Error Data Capture Register
    volatile uint32 RESERVED2[1];                                    //[0xF003002C...0xF003002F] : reserved space
    volatile uint32 DBCNTL;                                          //[0xF0030030] : SBCU Debug Control Register
    volatile uint32 DBGRNT;                                          //[0xF0030034] : SBCU Debug Grant Mask Register
    volatile uint32 DBADR1;                                          //[0xF0030038] : SBCU Debug Address 1 Register
    volatile uint32 DBADR2;                                          //[0xF003003C] : SBCU Debug Address 2 Register
    volatile uint32 DBBOS;                                           //[0xF0030040] : SBCU Debug Bus Operation Signals Register
    volatile uint32 DBGNTT;                                          //[0xF0030044] : SBCU Debug Trapped Master Register
    volatile uint32 DBADRT;                                          //[0xF0030048] : SBCU Debug Trapped Address Register
    volatile uint32 DBBOST;                                          //[0xF003004C] : SBCU Debug Trapped Bus Operation Signals Register
    volatile uint32 DBDAT;                                           //[0xF0030050] : SBCU Debug Data Status Register
    volatile uint32 RESERVED3[41];                                   //[0xF0030054...0xF00300F7] : reserved space
    volatile uint32 ACCEN1;                                          //[0xF00300F8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF00300FC] : Access Enable Register 0
} rba_Reg_SBCU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_SBCU_tst SBCU            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_SBCU_ID_MOD_REV (R) */
#define RBA_REG_SBCU_ID_MODREV_POS                                         RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_ID_MODREV_LEN                                         RBA_REG_SBCU_UL(8)

/* RBA_REG_SBCU_ID_MOD_NUMBER (R) */
#define RBA_REG_SBCU_ID_MODNUMBER_POS                                      RBA_REG_SBCU_UL(8)
#define RBA_REG_SBCU_ID_MODNUMBER_LEN                                      RBA_REG_SBCU_UL(8)

/* RBA_REG_SBCU_CON_TOUT (RW) */
#define RBA_REG_SBCU_CON_TOUT_POS                                          RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_CON_TOUT_LEN                                          RBA_REG_SBCU_UL(16)

/* RBA_REG_SBCU_CON_DBG (RW) */
#define RBA_REG_SBCU_CON_DBG_POS                                           RBA_REG_SBCU_UL(16)
#define RBA_REG_SBCU_CON_DBG_LEN                                           RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_CON_ONE (R) */
#define RBA_REG_SBCU_CON_ONE_POS                                           RBA_REG_SBCU_UL(19)
#define RBA_REG_SBCU_CON_ONE_LEN                                           RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_CON_SPC (RW) */
#define RBA_REG_SBCU_CON_SPC_POS                                           RBA_REG_SBCU_UL(24)
#define RBA_REG_SBCU_CON_SPC_LEN                                           RBA_REG_SBCU_UL(8)

/* RBA_REG_SBCU_PRIOH_CPU1 (RW) */
#define RBA_REG_SBCU_PRIOH_CPU1_POS                                        RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_PRIOH_CPU1_LEN                                        RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_PRIOH_CPU2 (RW) */
#define RBA_REG_SBCU_PRIOH_CPU2_POS                                        RBA_REG_SBCU_UL(4)
#define RBA_REG_SBCU_PRIOH_CPU2_LEN                                        RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_PRIOH_HSMRMI (RW) */
#define RBA_REG_SBCU_PRIOH_HSMRMI_POS                                      RBA_REG_SBCU_UL(16)
#define RBA_REG_SBCU_PRIOH_HSMRMI_LEN                                      RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_PRIOH_HSMCMI (RW) */
#define RBA_REG_SBCU_PRIOH_HSMCMI_POS                                      RBA_REG_SBCU_UL(20)
#define RBA_REG_SBCU_PRIOH_HSMCMI_LEN                                      RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_PRIOH_DMAL (RW) */
#define RBA_REG_SBCU_PRIOH_DMAL_POS                                        RBA_REG_SBCU_UL(28)
#define RBA_REG_SBCU_PRIOH_DMAL_LEN                                        RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_PRIOL_DMAH (RW) */
#define RBA_REG_SBCU_PRIOL_DMAH_POS                                        RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_PRIOL_DMAH_LEN                                        RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_PRIOL_ETH (RW) */
#define RBA_REG_SBCU_PRIOL_ETH_POS                                         RBA_REG_SBCU_UL(8)
#define RBA_REG_SBCU_PRIOL_ETH_LEN                                         RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_PRIOL_HSSL (RW) */
#define RBA_REG_SBCU_PRIOL_HSSL_POS                                        RBA_REG_SBCU_UL(12)
#define RBA_REG_SBCU_PRIOL_HSSL_LEN                                        RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_PRIOL_DMAM (RW) */
#define RBA_REG_SBCU_PRIOL_DMAM_POS                                        RBA_REG_SBCU_UL(20)
#define RBA_REG_SBCU_PRIOL_DMAM_LEN                                        RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_PRIOL_CPU0 (RW) */
#define RBA_REG_SBCU_PRIOL_CPU0_POS                                        RBA_REG_SBCU_UL(28)
#define RBA_REG_SBCU_PRIOL_CPU0_LEN                                        RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_ECON_ERRCNT (RWH) */
#define RBA_REG_SBCU_ECON_ERRCNT_POS                                       RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_ECON_ERRCNT_LEN                                       RBA_REG_SBCU_UL(14)

/* RBA_REG_SBCU_ECON_TOUT (RWH) */
#define RBA_REG_SBCU_ECON_TOUT_POS                                         RBA_REG_SBCU_UL(14)
#define RBA_REG_SBCU_ECON_TOUT_LEN                                         RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ECON_RDY (RWH) */
#define RBA_REG_SBCU_ECON_RDY_POS                                          RBA_REG_SBCU_UL(15)
#define RBA_REG_SBCU_ECON_RDY_LEN                                          RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ECON_ABT (RWH) */
#define RBA_REG_SBCU_ECON_ABT_POS                                          RBA_REG_SBCU_UL(16)
#define RBA_REG_SBCU_ECON_ABT_LEN                                          RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ECON_ACK (RWH) */
#define RBA_REG_SBCU_ECON_ACK_POS                                          RBA_REG_SBCU_UL(17)
#define RBA_REG_SBCU_ECON_ACK_LEN                                          RBA_REG_SBCU_UL(2)

/* RBA_REG_SBCU_ECON_SVM (RWH) */
#define RBA_REG_SBCU_ECON_SVM_POS                                          RBA_REG_SBCU_UL(19)
#define RBA_REG_SBCU_ECON_SVM_LEN                                          RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ECON_WRN (RWH) */
#define RBA_REG_SBCU_ECON_WRN_POS                                          RBA_REG_SBCU_UL(20)
#define RBA_REG_SBCU_ECON_WRN_LEN                                          RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ECON_RDN (RWH) */
#define RBA_REG_SBCU_ECON_RDN_POS                                          RBA_REG_SBCU_UL(21)
#define RBA_REG_SBCU_ECON_RDN_LEN                                          RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ECON_TAG (RWH) */
#define RBA_REG_SBCU_ECON_TAG_POS                                          RBA_REG_SBCU_UL(22)
#define RBA_REG_SBCU_ECON_TAG_LEN                                          RBA_REG_SBCU_UL(6)

/* RBA_REG_SBCU_ECON_OPC (RWH) */
#define RBA_REG_SBCU_ECON_OPC_POS                                          RBA_REG_SBCU_UL(28)
#define RBA_REG_SBCU_ECON_OPC_LEN                                          RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_EADD_FPIADR (RWH) */
#define RBA_REG_SBCU_EADD_FPIADR_POS                                       RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_EADD_FPIADR_LEN                                       RBA_REG_SBCU_UL(32)

/* RBA_REG_SBCU_EDAT_FPIDAT (RWH) */
#define RBA_REG_SBCU_EDAT_FPIDAT_POS                                       RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_EDAT_FPIDAT_LEN                                       RBA_REG_SBCU_UL(32)

/* RBA_REG_SBCU_DBCNTL_EO (R) */
#define RBA_REG_SBCU_DBCNTL_EO_POS                                         RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_DBCNTL_EO_LEN                                         RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBCNTL_OA (R) */
#define RBA_REG_SBCU_DBCNTL_OA_POS                                         RBA_REG_SBCU_UL(1)
#define RBA_REG_SBCU_DBCNTL_OA_LEN                                         RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBCNTL_RA (W) */
#define RBA_REG_SBCU_DBCNTL_RA_POS                                         RBA_REG_SBCU_UL(4)
#define RBA_REG_SBCU_DBCNTL_RA_LEN                                         RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBCNTL_CONCOM0 (RW) */
#define RBA_REG_SBCU_DBCNTL_CONCOM0_POS                                    RBA_REG_SBCU_UL(12)
#define RBA_REG_SBCU_DBCNTL_CONCOM0_LEN                                    RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBCNTL_CONCOM1 (RW) */
#define RBA_REG_SBCU_DBCNTL_CONCOM1_POS                                    RBA_REG_SBCU_UL(13)
#define RBA_REG_SBCU_DBCNTL_CONCOM1_LEN                                    RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBCNTL_CONCOM2 (RW) */
#define RBA_REG_SBCU_DBCNTL_CONCOM2_POS                                    RBA_REG_SBCU_UL(14)
#define RBA_REG_SBCU_DBCNTL_CONCOM2_LEN                                    RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBCNTL_ONG (RW) */
#define RBA_REG_SBCU_DBCNTL_ONG_POS                                        RBA_REG_SBCU_UL(16)
#define RBA_REG_SBCU_DBCNTL_ONG_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBCNTL_ONA1 (RW) */
#define RBA_REG_SBCU_DBCNTL_ONA1_POS                                       RBA_REG_SBCU_UL(20)
#define RBA_REG_SBCU_DBCNTL_ONA1_LEN                                       RBA_REG_SBCU_UL(2)

/* RBA_REG_SBCU_DBCNTL_ONA2 (RW) */
#define RBA_REG_SBCU_DBCNTL_ONA2_POS                                       RBA_REG_SBCU_UL(24)
#define RBA_REG_SBCU_DBCNTL_ONA2_LEN                                       RBA_REG_SBCU_UL(2)

/* RBA_REG_SBCU_DBCNTL_ONBOS0 (RW) */
#define RBA_REG_SBCU_DBCNTL_ONBOS0_POS                                     RBA_REG_SBCU_UL(28)
#define RBA_REG_SBCU_DBCNTL_ONBOS0_LEN                                     RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBCNTL_ONBOS1 (RW) */
#define RBA_REG_SBCU_DBCNTL_ONBOS1_POS                                     RBA_REG_SBCU_UL(29)
#define RBA_REG_SBCU_DBCNTL_ONBOS1_LEN                                     RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBCNTL_ONBOS2 (RW) */
#define RBA_REG_SBCU_DBCNTL_ONBOS2_POS                                     RBA_REG_SBCU_UL(30)
#define RBA_REG_SBCU_DBCNTL_ONBOS2_LEN                                     RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBCNTL_ONBOS3 (RW) */
#define RBA_REG_SBCU_DBCNTL_ONBOS3_POS                                     RBA_REG_SBCU_UL(31)
#define RBA_REG_SBCU_DBCNTL_ONBOS3_LEN                                     RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_DMAH (RW) */
#define RBA_REG_SBCU_DBGRNT_DMAH_POS                                       RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_DBGRNT_DMAH_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_ONE0 (RW) */
#define RBA_REG_SBCU_DBGRNT_ONE0_POS                                       RBA_REG_SBCU_UL(1)
#define RBA_REG_SBCU_DBGRNT_ONE0_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_ETH (RW) */
#define RBA_REG_SBCU_DBGRNT_ETH_POS                                        RBA_REG_SBCU_UL(2)
#define RBA_REG_SBCU_DBGRNT_ETH_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_HSSL (RW) */
#define RBA_REG_SBCU_DBGRNT_HSSL_POS                                       RBA_REG_SBCU_UL(3)
#define RBA_REG_SBCU_DBGRNT_HSSL_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_ONE1 (RW) */
#define RBA_REG_SBCU_DBGRNT_ONE1_POS                                       RBA_REG_SBCU_UL(4)
#define RBA_REG_SBCU_DBGRNT_ONE1_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_DMAM (RW) */
#define RBA_REG_SBCU_DBGRNT_DMAM_POS                                       RBA_REG_SBCU_UL(5)
#define RBA_REG_SBCU_DBGRNT_DMAM_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_ONE2 (RW) */
#define RBA_REG_SBCU_DBGRNT_ONE2_POS                                       RBA_REG_SBCU_UL(6)
#define RBA_REG_SBCU_DBGRNT_ONE2_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_CPU0 (RW) */
#define RBA_REG_SBCU_DBGRNT_CPU0_POS                                       RBA_REG_SBCU_UL(7)
#define RBA_REG_SBCU_DBGRNT_CPU0_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_CPU1 (RW) */
#define RBA_REG_SBCU_DBGRNT_CPU1_POS                                       RBA_REG_SBCU_UL(8)
#define RBA_REG_SBCU_DBGRNT_CPU1_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_CPU2 (RW) */
#define RBA_REG_SBCU_DBGRNT_CPU2_POS                                       RBA_REG_SBCU_UL(9)
#define RBA_REG_SBCU_DBGRNT_CPU2_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_ONE3 (RW) */
#define RBA_REG_SBCU_DBGRNT_ONE3_POS                                       RBA_REG_SBCU_UL(10)
#define RBA_REG_SBCU_DBGRNT_ONE3_LEN                                       RBA_REG_SBCU_UL(2)

/* RBA_REG_SBCU_DBGRNT_HSMRMI (RW) */
#define RBA_REG_SBCU_DBGRNT_HSMRMI_POS                                     RBA_REG_SBCU_UL(12)
#define RBA_REG_SBCU_DBGRNT_HSMRMI_LEN                                     RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_HSMCMI (RW) */
#define RBA_REG_SBCU_DBGRNT_HSMCMI_POS                                     RBA_REG_SBCU_UL(13)
#define RBA_REG_SBCU_DBGRNT_HSMCMI_LEN                                     RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_ONE4 (RW) */
#define RBA_REG_SBCU_DBGRNT_ONE4_POS                                       RBA_REG_SBCU_UL(14)
#define RBA_REG_SBCU_DBGRNT_ONE4_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_DMAL (RW) */
#define RBA_REG_SBCU_DBGRNT_DMAL_POS                                       RBA_REG_SBCU_UL(15)
#define RBA_REG_SBCU_DBGRNT_DMAL_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBADR1_ADR1 (RW) */
#define RBA_REG_SBCU_DBADR1_ADR1_POS                                       RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_DBADR1_ADR1_LEN                                       RBA_REG_SBCU_UL(32)

/* RBA_REG_SBCU_DBADR2_ADR2 (RW) */
#define RBA_REG_SBCU_DBADR2_ADR2_POS                                       RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_DBADR2_ADR2_LEN                                       RBA_REG_SBCU_UL(32)

/* RBA_REG_SBCU_DBBOS_OPC (RW) */
#define RBA_REG_SBCU_DBBOS_OPC_POS                                         RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_DBBOS_OPC_LEN                                         RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_DBBOS_SVM (RW) */
#define RBA_REG_SBCU_DBBOS_SVM_POS                                         RBA_REG_SBCU_UL(4)
#define RBA_REG_SBCU_DBBOS_SVM_LEN                                         RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBBOS_WR (RW) */
#define RBA_REG_SBCU_DBBOS_WR_POS                                          RBA_REG_SBCU_UL(8)
#define RBA_REG_SBCU_DBBOS_WR_LEN                                          RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBBOS_RD (RW) */
#define RBA_REG_SBCU_DBBOS_RD_POS                                          RBA_REG_SBCU_UL(12)
#define RBA_REG_SBCU_DBBOS_RD_LEN                                          RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_DMAH (RW) */
#define RBA_REG_SBCU_DBGNTT_DMAH_POS                                       RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_DBGNTT_DMAH_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_ONE0 (RW) */
#define RBA_REG_SBCU_DBGNTT_ONE0_POS                                       RBA_REG_SBCU_UL(1)
#define RBA_REG_SBCU_DBGNTT_ONE0_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_ETH (RW) */
#define RBA_REG_SBCU_DBGNTT_ETH_POS                                        RBA_REG_SBCU_UL(2)
#define RBA_REG_SBCU_DBGNTT_ETH_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_HSSL (RW) */
#define RBA_REG_SBCU_DBGNTT_HSSL_POS                                       RBA_REG_SBCU_UL(3)
#define RBA_REG_SBCU_DBGNTT_HSSL_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_ONE1 (RW) */
#define RBA_REG_SBCU_DBGNTT_ONE1_POS                                       RBA_REG_SBCU_UL(4)
#define RBA_REG_SBCU_DBGNTT_ONE1_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_DMAM (RW) */
#define RBA_REG_SBCU_DBGNTT_DMAM_POS                                       RBA_REG_SBCU_UL(5)
#define RBA_REG_SBCU_DBGNTT_DMAM_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_ONE2 (RW) */
#define RBA_REG_SBCU_DBGNTT_ONE2_POS                                       RBA_REG_SBCU_UL(6)
#define RBA_REG_SBCU_DBGNTT_ONE2_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_CPU0 (RW) */
#define RBA_REG_SBCU_DBGNTT_CPU0_POS                                       RBA_REG_SBCU_UL(7)
#define RBA_REG_SBCU_DBGNTT_CPU0_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_CPU1 (RW) */
#define RBA_REG_SBCU_DBGNTT_CPU1_POS                                       RBA_REG_SBCU_UL(8)
#define RBA_REG_SBCU_DBGNTT_CPU1_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_CPU2 (RW) */
#define RBA_REG_SBCU_DBGNTT_CPU2_POS                                       RBA_REG_SBCU_UL(9)
#define RBA_REG_SBCU_DBGNTT_CPU2_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_ONE3 (RW) */
#define RBA_REG_SBCU_DBGNTT_ONE3_POS                                       RBA_REG_SBCU_UL(10)
#define RBA_REG_SBCU_DBGNTT_ONE3_LEN                                       RBA_REG_SBCU_UL(2)

/* RBA_REG_SBCU_DBGNTT_HSMRMI (RW) */
#define RBA_REG_SBCU_DBGNTT_HSMRMI_POS                                     RBA_REG_SBCU_UL(12)
#define RBA_REG_SBCU_DBGNTT_HSMRMI_LEN                                     RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_HSMCMI (RW) */
#define RBA_REG_SBCU_DBGNTT_HSMCMI_POS                                     RBA_REG_SBCU_UL(13)
#define RBA_REG_SBCU_DBGNTT_HSMCMI_LEN                                     RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_ONE4 (RW) */
#define RBA_REG_SBCU_DBGNTT_ONE4_POS                                       RBA_REG_SBCU_UL(14)
#define RBA_REG_SBCU_DBGNTT_ONE4_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_DMAL (RW) */
#define RBA_REG_SBCU_DBGNTT_DMAL_POS                                       RBA_REG_SBCU_UL(15)
#define RBA_REG_SBCU_DBGNTT_DMAL_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_DMACHNR (RW) */
#define RBA_REG_SBCU_DBGNTT_DMACHNR_POS                                    RBA_REG_SBCU_UL(16)
#define RBA_REG_SBCU_DBGNTT_DMACHNR_LEN                                    RBA_REG_SBCU_UL(8)

/* RBA_REG_SBCU_DBGNTT_ONE5 (RW) */
#define RBA_REG_SBCU_DBGNTT_ONE5_POS                                       RBA_REG_SBCU_UL(24)
#define RBA_REG_SBCU_DBGNTT_ONE5_LEN                                       RBA_REG_SBCU_UL(8)

/* RBA_REG_SBCU_DBADRT_FPIADR (RH) */
#define RBA_REG_SBCU_DBADRT_FPIADR_POS                                     RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_DBADRT_FPIADR_LEN                                     RBA_REG_SBCU_UL(32)

/* RBA_REG_SBCU_DBBOST_FPIOPC (RH) */
#define RBA_REG_SBCU_DBBOST_FPIOPC_POS                                     RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_DBBOST_FPIOPC_LEN                                     RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_DBBOST_FPISVM (RH) */
#define RBA_REG_SBCU_DBBOST_FPISVM_POS                                     RBA_REG_SBCU_UL(4)
#define RBA_REG_SBCU_DBBOST_FPISVM_LEN                                     RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBBOST_FPIACK (RH) */
#define RBA_REG_SBCU_DBBOST_FPIACK_POS                                     RBA_REG_SBCU_UL(5)
#define RBA_REG_SBCU_DBBOST_FPIACK_LEN                                     RBA_REG_SBCU_UL(2)

/* RBA_REG_SBCU_DBBOST_FPIRDY (RH) */
#define RBA_REG_SBCU_DBBOST_FPIRDY_POS                                     RBA_REG_SBCU_UL(7)
#define RBA_REG_SBCU_DBBOST_FPIRDY_LEN                                     RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBBOST_FPIWR (RH) */
#define RBA_REG_SBCU_DBBOST_FPIWR_POS                                      RBA_REG_SBCU_UL(8)
#define RBA_REG_SBCU_DBBOST_FPIWR_LEN                                      RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBBOST_FPIRST (RH) */
#define RBA_REG_SBCU_DBBOST_FPIRST_POS                                     RBA_REG_SBCU_UL(9)
#define RBA_REG_SBCU_DBBOST_FPIRST_LEN                                     RBA_REG_SBCU_UL(2)

/* RBA_REG_SBCU_DBBOST_FPIOPS (RH) */
#define RBA_REG_SBCU_DBBOST_FPIOPS_POS                                     RBA_REG_SBCU_UL(11)
#define RBA_REG_SBCU_DBBOST_FPIOPS_LEN                                     RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBBOST_FPIRD (RH) */
#define RBA_REG_SBCU_DBBOST_FPIRD_POS                                      RBA_REG_SBCU_UL(12)
#define RBA_REG_SBCU_DBBOST_FPIRD_LEN                                      RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBBOST_FPIABORT (RH) */
#define RBA_REG_SBCU_DBBOST_FPIABORT_POS                                   RBA_REG_SBCU_UL(13)
#define RBA_REG_SBCU_DBBOST_FPIABORT_LEN                                   RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBBOST_FPITOUT (RH) */
#define RBA_REG_SBCU_DBBOST_FPITOUT_POS                                    RBA_REG_SBCU_UL(14)
#define RBA_REG_SBCU_DBBOST_FPITOUT_LEN                                    RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBBOST_ENDINIT (RH) */
#define RBA_REG_SBCU_DBBOST_ENDINIT_POS                                    RBA_REG_SBCU_UL(15)
#define RBA_REG_SBCU_DBBOST_ENDINIT_LEN                                    RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBBOST_FPITAG (RH) */
#define RBA_REG_SBCU_DBBOST_FPITAG_POS                                     RBA_REG_SBCU_UL(16)
#define RBA_REG_SBCU_DBBOST_FPITAG_LEN                                     RBA_REG_SBCU_UL(6)

/* RBA_REG_SBCU_DBDAT_FPIDATA (RH) */
#define RBA_REG_SBCU_DBDAT_FPIDATA_POS                                     RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_DBDAT_FPIDATA_LEN                                     RBA_REG_SBCU_UL(32)

/* RBA_REG_SBCU_ACCEN0_EN0 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN0_POS                                        RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_ACCEN0_EN0_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN1 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN1_POS                                        RBA_REG_SBCU_UL(1)
#define RBA_REG_SBCU_ACCEN0_EN1_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN2 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN2_POS                                        RBA_REG_SBCU_UL(2)
#define RBA_REG_SBCU_ACCEN0_EN2_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN3 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN3_POS                                        RBA_REG_SBCU_UL(3)
#define RBA_REG_SBCU_ACCEN0_EN3_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN4 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN4_POS                                        RBA_REG_SBCU_UL(4)
#define RBA_REG_SBCU_ACCEN0_EN4_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN5 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN5_POS                                        RBA_REG_SBCU_UL(5)
#define RBA_REG_SBCU_ACCEN0_EN5_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN6 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN6_POS                                        RBA_REG_SBCU_UL(6)
#define RBA_REG_SBCU_ACCEN0_EN6_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN7 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN7_POS                                        RBA_REG_SBCU_UL(7)
#define RBA_REG_SBCU_ACCEN0_EN7_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN8 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN8_POS                                        RBA_REG_SBCU_UL(8)
#define RBA_REG_SBCU_ACCEN0_EN8_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN9 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN9_POS                                        RBA_REG_SBCU_UL(9)
#define RBA_REG_SBCU_ACCEN0_EN9_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN10 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN10_POS                                       RBA_REG_SBCU_UL(10)
#define RBA_REG_SBCU_ACCEN0_EN10_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN11 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN11_POS                                       RBA_REG_SBCU_UL(11)
#define RBA_REG_SBCU_ACCEN0_EN11_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN12 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN12_POS                                       RBA_REG_SBCU_UL(12)
#define RBA_REG_SBCU_ACCEN0_EN12_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN13 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN13_POS                                       RBA_REG_SBCU_UL(13)
#define RBA_REG_SBCU_ACCEN0_EN13_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN14 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN14_POS                                       RBA_REG_SBCU_UL(14)
#define RBA_REG_SBCU_ACCEN0_EN14_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN15 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN15_POS                                       RBA_REG_SBCU_UL(15)
#define RBA_REG_SBCU_ACCEN0_EN15_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN16 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN16_POS                                       RBA_REG_SBCU_UL(16)
#define RBA_REG_SBCU_ACCEN0_EN16_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN17 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN17_POS                                       RBA_REG_SBCU_UL(17)
#define RBA_REG_SBCU_ACCEN0_EN17_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN18 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN18_POS                                       RBA_REG_SBCU_UL(18)
#define RBA_REG_SBCU_ACCEN0_EN18_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN19 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN19_POS                                       RBA_REG_SBCU_UL(19)
#define RBA_REG_SBCU_ACCEN0_EN19_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN20 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN20_POS                                       RBA_REG_SBCU_UL(20)
#define RBA_REG_SBCU_ACCEN0_EN20_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN21 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN21_POS                                       RBA_REG_SBCU_UL(21)
#define RBA_REG_SBCU_ACCEN0_EN21_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN22 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN22_POS                                       RBA_REG_SBCU_UL(22)
#define RBA_REG_SBCU_ACCEN0_EN22_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN23 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN23_POS                                       RBA_REG_SBCU_UL(23)
#define RBA_REG_SBCU_ACCEN0_EN23_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN24 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN24_POS                                       RBA_REG_SBCU_UL(24)
#define RBA_REG_SBCU_ACCEN0_EN24_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN25 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN25_POS                                       RBA_REG_SBCU_UL(25)
#define RBA_REG_SBCU_ACCEN0_EN25_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN26 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN26_POS                                       RBA_REG_SBCU_UL(26)
#define RBA_REG_SBCU_ACCEN0_EN26_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN27 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN27_POS                                       RBA_REG_SBCU_UL(27)
#define RBA_REG_SBCU_ACCEN0_EN27_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN28 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN28_POS                                       RBA_REG_SBCU_UL(28)
#define RBA_REG_SBCU_ACCEN0_EN28_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN29 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN29_POS                                       RBA_REG_SBCU_UL(29)
#define RBA_REG_SBCU_ACCEN0_EN29_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN30 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN30_POS                                       RBA_REG_SBCU_UL(30)
#define RBA_REG_SBCU_ACCEN0_EN30_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN31 (RW) */
#define RBA_REG_SBCU_ACCEN0_EN31_POS                                       RBA_REG_SBCU_UL(31)
#define RBA_REG_SBCU_ACCEN0_EN31_LEN                                       RBA_REG_SBCU_UL(1)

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
