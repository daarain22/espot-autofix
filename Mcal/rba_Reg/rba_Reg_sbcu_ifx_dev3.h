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

#ifndef RBA_SBCU_IFX_DEV3_H
#define RBA_SBCU_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_SBCU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module SBCU on TC27xA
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
    volatile uint32 PRIOH;                                           //[0xF0030014] : Arbiter Priority Register
    volatile uint32 PRIOL;                                           //[0xF0030018] : Arbiter Priority Register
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

/* RBA_REG_SBCU_ID_MODREV (r) */
#define RBA_REG_SBCU_ID_MODREV_POS                                         RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_ID_MODREV_LEN                                         RBA_REG_SBCU_UL(8)

/* RBA_REG_SBCU_ID_MODNUMBER (r) */
#define RBA_REG_SBCU_ID_MODNUMBER_POS                                      RBA_REG_SBCU_UL(8)
#define RBA_REG_SBCU_ID_MODNUMBER_LEN                                      RBA_REG_SBCU_UL(8)

/* RBA_REG_SBCU_CON_TOUT (rw) */
#define RBA_REG_SBCU_CON_TOUT_POS                                          RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_CON_TOUT_LEN                                          RBA_REG_SBCU_UL(16)

/* RBA_REG_SBCU_CON_DBG (rw) */
#define RBA_REG_SBCU_CON_DBG_POS                                           RBA_REG_SBCU_UL(16)
#define RBA_REG_SBCU_CON_DBG_LEN                                           RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_CON_SPC (rw) */
#define RBA_REG_SBCU_CON_SPC_POS                                           RBA_REG_SBCU_UL(24)
#define RBA_REG_SBCU_CON_SPC_LEN                                           RBA_REG_SBCU_UL(8)

/* RBA_REG_SBCU_PRIOH_CPU0 (rw) */
#define RBA_REG_SBCU_PRIOH_CPU0_POS                                        RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_PRIOH_CPU0_LEN                                        RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_PRIOH_CPU1 (rw) */
#define RBA_REG_SBCU_PRIOH_CPU1_POS                                        RBA_REG_SBCU_UL(4)
#define RBA_REG_SBCU_PRIOH_CPU1_LEN                                        RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_PRIOH_SFI (rw) */
#define RBA_REG_SBCU_PRIOH_SFI_POS                                         RBA_REG_SBCU_UL(8)
#define RBA_REG_SBCU_PRIOH_SFI_LEN                                         RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_PRIOH_HSMRMI (rw) */
#define RBA_REG_SBCU_PRIOH_HSMRMI_POS                                      RBA_REG_SBCU_UL(16)
#define RBA_REG_SBCU_PRIOH_HSMRMI_LEN                                      RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_PRIOH_HSMCMI (rw) */
#define RBA_REG_SBCU_PRIOH_HSMCMI_POS                                      RBA_REG_SBCU_UL(20)
#define RBA_REG_SBCU_PRIOH_HSMCMI_LEN                                      RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_PRIOH_SDMAL (rw) */
#define RBA_REG_SBCU_PRIOH_SDMAL_POS                                       RBA_REG_SBCU_UL(28)
#define RBA_REG_SBCU_PRIOH_SDMAL_LEN                                       RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_PRIOH_ONES (r) */
#define RBA_REG_SBCU_PRIOH_ONES_POS                                        RBA_REG_SBCU_UL(24)
#define RBA_REG_SBCU_PRIOH_ONES_LEN                                        RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_PRIOL_SDMAH (rw) */
#define RBA_REG_SBCU_PRIOL_SDMAH_POS                                       RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_PRIOL_SDMAH_LEN                                       RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_PRIOL_ETH (rw) */
#define RBA_REG_SBCU_PRIOL_ETH_POS                                         RBA_REG_SBCU_UL(8)
#define RBA_REG_SBCU_PRIOL_ETH_LEN                                         RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_PRIOL_DMA (rw) */
#define RBA_REG_SBCU_PRIOL_DMA_POS                                         RBA_REG_SBCU_UL(16)
#define RBA_REG_SBCU_PRIOL_DMA_LEN                                         RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_PRIOL_SDMAM (rw) */
#define RBA_REG_SBCU_PRIOL_SDMAM_POS                                       RBA_REG_SBCU_UL(20)
#define RBA_REG_SBCU_PRIOL_SDMAM_LEN                                       RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_PRIOL_ONES (r) */
#define RBA_REG_SBCU_PRIOL_ONES_POS                                        RBA_REG_SBCU_UL(24)
#define RBA_REG_SBCU_PRIOL_ONES_LEN                                        RBA_REG_SBCU_UL(8)

/* RBA_REG_SBCU_ECON_ERRCNT (rwh) */
#define RBA_REG_SBCU_ECON_ERRCNT_POS                                       RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_ECON_ERRCNT_LEN                                       RBA_REG_SBCU_UL(14)

/* RBA_REG_SBCU_ECON_TOUT (rwh) */
#define RBA_REG_SBCU_ECON_TOUT_POS                                         RBA_REG_SBCU_UL(14)
#define RBA_REG_SBCU_ECON_TOUT_LEN                                         RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ECON_RDY (rwh) */
#define RBA_REG_SBCU_ECON_RDY_POS                                          RBA_REG_SBCU_UL(15)
#define RBA_REG_SBCU_ECON_RDY_LEN                                          RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ECON_ABT (rwh) */
#define RBA_REG_SBCU_ECON_ABT_POS                                          RBA_REG_SBCU_UL(16)
#define RBA_REG_SBCU_ECON_ABT_LEN                                          RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ECON_ACK (rwh) */
#define RBA_REG_SBCU_ECON_ACK_POS                                          RBA_REG_SBCU_UL(17)
#define RBA_REG_SBCU_ECON_ACK_LEN                                          RBA_REG_SBCU_UL(2)

/* RBA_REG_SBCU_ECON_SVM (rwh) */
#define RBA_REG_SBCU_ECON_SVM_POS                                          RBA_REG_SBCU_UL(19)
#define RBA_REG_SBCU_ECON_SVM_LEN                                          RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ECON_WRN (rwh) */
#define RBA_REG_SBCU_ECON_WRN_POS                                          RBA_REG_SBCU_UL(20)
#define RBA_REG_SBCU_ECON_WRN_LEN                                          RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ECON_RDN (rwh) */
#define RBA_REG_SBCU_ECON_RDN_POS                                          RBA_REG_SBCU_UL(21)
#define RBA_REG_SBCU_ECON_RDN_LEN                                          RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ECON_TAG (rwh) */
#define RBA_REG_SBCU_ECON_TAG_POS                                          RBA_REG_SBCU_UL(22)
#define RBA_REG_SBCU_ECON_TAG_LEN                                          RBA_REG_SBCU_UL(6)

/* RBA_REG_SBCU_ECON_OPC (rwh) */
#define RBA_REG_SBCU_ECON_OPC_POS                                          RBA_REG_SBCU_UL(28)
#define RBA_REG_SBCU_ECON_OPC_LEN                                          RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_EADD_FPIADR (rwh) */
#define RBA_REG_SBCU_EADD_FPIADR_POS                                       RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_EADD_FPIADR_LEN                                       RBA_REG_SBCU_UL(32)

/* RBA_REG_SBCU_EDAT_FPIDAT (rwh) */
#define RBA_REG_SBCU_EDAT_FPIDAT_POS                                       RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_EDAT_FPIDAT_LEN                                       RBA_REG_SBCU_UL(32)

/* RBA_REG_SBCU_DBCNTL_EO (r) */
#define RBA_REG_SBCU_DBCNTL_EO_POS                                         RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_DBCNTL_EO_LEN                                         RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBCNTL_OA (r) */
#define RBA_REG_SBCU_DBCNTL_OA_POS                                         RBA_REG_SBCU_UL(1)
#define RBA_REG_SBCU_DBCNTL_OA_LEN                                         RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBCNTL_RA (w) */
#define RBA_REG_SBCU_DBCNTL_RA_POS                                         RBA_REG_SBCU_UL(4)
#define RBA_REG_SBCU_DBCNTL_RA_LEN                                         RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBCNTL_CONCOM0 (rw) */
#define RBA_REG_SBCU_DBCNTL_CONCOM0_POS                                    RBA_REG_SBCU_UL(12)
#define RBA_REG_SBCU_DBCNTL_CONCOM0_LEN                                    RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBCNTL_CONCOM1 (rw) */
#define RBA_REG_SBCU_DBCNTL_CONCOM1_POS                                    RBA_REG_SBCU_UL(13)
#define RBA_REG_SBCU_DBCNTL_CONCOM1_LEN                                    RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBCNTL_CONCOM2 (rw) */
#define RBA_REG_SBCU_DBCNTL_CONCOM2_POS                                    RBA_REG_SBCU_UL(14)
#define RBA_REG_SBCU_DBCNTL_CONCOM2_LEN                                    RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBCNTL_ONG (rw) */
#define RBA_REG_SBCU_DBCNTL_ONG_POS                                        RBA_REG_SBCU_UL(16)
#define RBA_REG_SBCU_DBCNTL_ONG_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBCNTL_ONA1 (rw) */
#define RBA_REG_SBCU_DBCNTL_ONA1_POS                                       RBA_REG_SBCU_UL(20)
#define RBA_REG_SBCU_DBCNTL_ONA1_LEN                                       RBA_REG_SBCU_UL(2)

/* RBA_REG_SBCU_DBCNTL_ONA2 (rw) */
#define RBA_REG_SBCU_DBCNTL_ONA2_POS                                       RBA_REG_SBCU_UL(24)
#define RBA_REG_SBCU_DBCNTL_ONA2_LEN                                       RBA_REG_SBCU_UL(2)

/* RBA_REG_SBCU_DBCNTL_ONBOS0 (rw) */
#define RBA_REG_SBCU_DBCNTL_ONBOS0_POS                                     RBA_REG_SBCU_UL(28)
#define RBA_REG_SBCU_DBCNTL_ONBOS0_LEN                                     RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBCNTL_ONBOS1 (rw) */
#define RBA_REG_SBCU_DBCNTL_ONBOS1_POS                                     RBA_REG_SBCU_UL(29)
#define RBA_REG_SBCU_DBCNTL_ONBOS1_LEN                                     RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBCNTL_ONBOS2 (rw) */
#define RBA_REG_SBCU_DBCNTL_ONBOS2_POS                                     RBA_REG_SBCU_UL(30)
#define RBA_REG_SBCU_DBCNTL_ONBOS2_LEN                                     RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBCNTL_ONBOS3 (rw) */
#define RBA_REG_SBCU_DBCNTL_ONBOS3_POS                                     RBA_REG_SBCU_UL(31)
#define RBA_REG_SBCU_DBCNTL_ONBOS3_LEN                                     RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_SDMAH (rw) */
#define RBA_REG_SBCU_DBGRNT_SDMAH_POS                                      RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_DBGRNT_SDMAH_LEN                                      RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_ETH (rw) */
#define RBA_REG_SBCU_DBGRNT_ETH_POS                                        RBA_REG_SBCU_UL(2)
#define RBA_REG_SBCU_DBGRNT_ETH_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_DMA (rw) */
#define RBA_REG_SBCU_DBGRNT_DMA_POS                                        RBA_REG_SBCU_UL(4)
#define RBA_REG_SBCU_DBGRNT_DMA_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_SDMAM (rw) */
#define RBA_REG_SBCU_DBGRNT_SDMAM_POS                                      RBA_REG_SBCU_UL(5)
#define RBA_REG_SBCU_DBGRNT_SDMAM_LEN                                      RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_CPU0 (rw) */
#define RBA_REG_SBCU_DBGRNT_CPU0_POS                                       RBA_REG_SBCU_UL(8)
#define RBA_REG_SBCU_DBGRNT_CPU0_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_CPU1 (rw) */
#define RBA_REG_SBCU_DBGRNT_CPU1_POS                                       RBA_REG_SBCU_UL(9)
#define RBA_REG_SBCU_DBGRNT_CPU1_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_SFI (rw) */
#define RBA_REG_SBCU_DBGRNT_SFI_POS                                        RBA_REG_SBCU_UL(10)
#define RBA_REG_SBCU_DBGRNT_SFI_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_HSMRMI (rw) */
#define RBA_REG_SBCU_DBGRNT_HSMRMI_POS                                     RBA_REG_SBCU_UL(12)
#define RBA_REG_SBCU_DBGRNT_HSMRMI_LEN                                     RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_HSMCMI (rw) */
#define RBA_REG_SBCU_DBGRNT_HSMCMI_POS                                     RBA_REG_SBCU_UL(13)
#define RBA_REG_SBCU_DBGRNT_HSMCMI_LEN                                     RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_SDMAL (rw) */
#define RBA_REG_SBCU_DBGRNT_SDMAL_POS                                      RBA_REG_SBCU_UL(15)
#define RBA_REG_SBCU_DBGRNT_SDMAL_LEN                                      RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGRNT_ONE (rw) */
#define RBA_REG_SBCU_DBGRNT_ONE_POS                                        RBA_REG_SBCU_UL(14)
#define RBA_REG_SBCU_DBGRNT_ONE_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBADR1_ADR1 (rw) */
#define RBA_REG_SBCU_DBADR1_ADR1_POS                                       RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_DBADR1_ADR1_LEN                                       RBA_REG_SBCU_UL(32)

/* RBA_REG_SBCU_DBADR2_ADR2 (rw) */
#define RBA_REG_SBCU_DBADR2_ADR2_POS                                       RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_DBADR2_ADR2_LEN                                       RBA_REG_SBCU_UL(32)

/* RBA_REG_SBCU_DBBOS_OPC (rw) */
#define RBA_REG_SBCU_DBBOS_OPC_POS                                         RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_DBBOS_OPC_LEN                                         RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_DBBOS_SVM (rw) */
#define RBA_REG_SBCU_DBBOS_SVM_POS                                         RBA_REG_SBCU_UL(4)
#define RBA_REG_SBCU_DBBOS_SVM_LEN                                         RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBBOS_WR (rw) */
#define RBA_REG_SBCU_DBBOS_WR_POS                                          RBA_REG_SBCU_UL(8)
#define RBA_REG_SBCU_DBBOS_WR_LEN                                          RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBBOS_RD (rw) */
#define RBA_REG_SBCU_DBBOS_RD_POS                                          RBA_REG_SBCU_UL(12)
#define RBA_REG_SBCU_DBBOS_RD_LEN                                          RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_SDMAH (rw) */
#define RBA_REG_SBCU_DBGNTT_SDMAH_POS                                      RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_DBGNTT_SDMAH_LEN                                      RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_ETH (rw) */
#define RBA_REG_SBCU_DBGNTT_ETH_POS                                        RBA_REG_SBCU_UL(2)
#define RBA_REG_SBCU_DBGNTT_ETH_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_DMA (rw) */
#define RBA_REG_SBCU_DBGNTT_DMA_POS                                        RBA_REG_SBCU_UL(4)
#define RBA_REG_SBCU_DBGNTT_DMA_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_SDMAM (rw) */
#define RBA_REG_SBCU_DBGNTT_SDMAM_POS                                      RBA_REG_SBCU_UL(5)
#define RBA_REG_SBCU_DBGNTT_SDMAM_LEN                                      RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_CPU0 (rw) */
#define RBA_REG_SBCU_DBGNTT_CPU0_POS                                       RBA_REG_SBCU_UL(8)
#define RBA_REG_SBCU_DBGNTT_CPU0_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_CPU1 (rw) */
#define RBA_REG_SBCU_DBGNTT_CPU1_POS                                       RBA_REG_SBCU_UL(9)
#define RBA_REG_SBCU_DBGNTT_CPU1_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_SFI (rw) */
#define RBA_REG_SBCU_DBGNTT_SFI_POS                                        RBA_REG_SBCU_UL(10)
#define RBA_REG_SBCU_DBGNTT_SFI_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_HSMRMI (rw) */
#define RBA_REG_SBCU_DBGNTT_HSMRMI_POS                                     RBA_REG_SBCU_UL(12)
#define RBA_REG_SBCU_DBGNTT_HSMRMI_LEN                                     RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_HSMCMI (rw) */
#define RBA_REG_SBCU_DBGNTT_HSMCMI_POS                                     RBA_REG_SBCU_UL(13)
#define RBA_REG_SBCU_DBGNTT_HSMCMI_LEN                                     RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_SDMAL (rw) */
#define RBA_REG_SBCU_DBGNTT_SDMAL_POS                                      RBA_REG_SBCU_UL(15)
#define RBA_REG_SBCU_DBGNTT_SDMAL_LEN                                      RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBGNTT_DMACHNR (rw) */
#define RBA_REG_SBCU_DBGNTT_DMACHNR_POS                                    RBA_REG_SBCU_UL(24)
#define RBA_REG_SBCU_DBGNTT_DMACHNR_LEN                                    RBA_REG_SBCU_UL(8)

/* RBA_REG_SBCU_DBGNTT_SDMACHNR (rw) */
#define RBA_REG_SBCU_DBGNTT_SDMACHNR_POS                                   RBA_REG_SBCU_UL(16)
#define RBA_REG_SBCU_DBGNTT_SDMACHNR_LEN                                   RBA_REG_SBCU_UL(8)

/* RBA_REG_SBCU_DBGNTT_ONE (rw) */
#define RBA_REG_SBCU_DBGNTT_ONE_POS                                        RBA_REG_SBCU_UL(14)
#define RBA_REG_SBCU_DBGNTT_ONE_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBADRT_FPIADR (rh) */
#define RBA_REG_SBCU_DBADRT_FPIADR_POS                                     RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_DBADRT_FPIADR_LEN                                     RBA_REG_SBCU_UL(32)

/* RBA_REG_SBCU_DBBOST_FPIOPC (rh) */
#define RBA_REG_SBCU_DBBOST_FPIOPC_POS                                     RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_DBBOST_FPIOPC_LEN                                     RBA_REG_SBCU_UL(4)

/* RBA_REG_SBCU_DBBOST_FPISVM (rh) */
#define RBA_REG_SBCU_DBBOST_FPISVM_POS                                     RBA_REG_SBCU_UL(4)
#define RBA_REG_SBCU_DBBOST_FPISVM_LEN                                     RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBBOST_FPIACK (rh) */
#define RBA_REG_SBCU_DBBOST_FPIACK_POS                                     RBA_REG_SBCU_UL(5)
#define RBA_REG_SBCU_DBBOST_FPIACK_LEN                                     RBA_REG_SBCU_UL(2)

/* RBA_REG_SBCU_DBBOST_FPIRDY (rh) */
#define RBA_REG_SBCU_DBBOST_FPIRDY_POS                                     RBA_REG_SBCU_UL(7)
#define RBA_REG_SBCU_DBBOST_FPIRDY_LEN                                     RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBBOST_FPIWR (rh) */
#define RBA_REG_SBCU_DBBOST_FPIWR_POS                                      RBA_REG_SBCU_UL(8)
#define RBA_REG_SBCU_DBBOST_FPIWR_LEN                                      RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBBOST_FPIRST (rh) */
#define RBA_REG_SBCU_DBBOST_FPIRST_POS                                     RBA_REG_SBCU_UL(9)
#define RBA_REG_SBCU_DBBOST_FPIRST_LEN                                     RBA_REG_SBCU_UL(2)

/* RBA_REG_SBCU_DBBOST_FPIOPS (rh) */
#define RBA_REG_SBCU_DBBOST_FPIOPS_POS                                     RBA_REG_SBCU_UL(11)
#define RBA_REG_SBCU_DBBOST_FPIOPS_LEN                                     RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBBOST_FPIRD (rh) */
#define RBA_REG_SBCU_DBBOST_FPIRD_POS                                      RBA_REG_SBCU_UL(12)
#define RBA_REG_SBCU_DBBOST_FPIRD_LEN                                      RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBBOST_FPIABORT (rh) */
#define RBA_REG_SBCU_DBBOST_FPIABORT_POS                                   RBA_REG_SBCU_UL(13)
#define RBA_REG_SBCU_DBBOST_FPIABORT_LEN                                   RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBBOST_FPITOUT (rh) */
#define RBA_REG_SBCU_DBBOST_FPITOUT_POS                                    RBA_REG_SBCU_UL(14)
#define RBA_REG_SBCU_DBBOST_FPITOUT_LEN                                    RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_DBBOST_FPITAG (rh) */
#define RBA_REG_SBCU_DBBOST_FPITAG_POS                                     RBA_REG_SBCU_UL(16)
#define RBA_REG_SBCU_DBBOST_FPITAG_LEN                                     RBA_REG_SBCU_UL(6)

/* RBA_REG_SBCU_DBDAT_FPIDATA (rh) */
#define RBA_REG_SBCU_DBDAT_FPIDATA_POS                                     RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_DBDAT_FPIDATA_LEN                                     RBA_REG_SBCU_UL(32)

/* RBA_REG_SBCU_ACCEN0_EN0 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN0_POS                                        RBA_REG_SBCU_UL(0)
#define RBA_REG_SBCU_ACCEN0_EN0_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN1 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN1_POS                                        RBA_REG_SBCU_UL(1)
#define RBA_REG_SBCU_ACCEN0_EN1_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN2 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN2_POS                                        RBA_REG_SBCU_UL(2)
#define RBA_REG_SBCU_ACCEN0_EN2_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN3 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN3_POS                                        RBA_REG_SBCU_UL(3)
#define RBA_REG_SBCU_ACCEN0_EN3_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN4 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN4_POS                                        RBA_REG_SBCU_UL(4)
#define RBA_REG_SBCU_ACCEN0_EN4_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN5 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN5_POS                                        RBA_REG_SBCU_UL(5)
#define RBA_REG_SBCU_ACCEN0_EN5_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN6 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN6_POS                                        RBA_REG_SBCU_UL(6)
#define RBA_REG_SBCU_ACCEN0_EN6_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN7 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN7_POS                                        RBA_REG_SBCU_UL(7)
#define RBA_REG_SBCU_ACCEN0_EN7_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN8 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN8_POS                                        RBA_REG_SBCU_UL(8)
#define RBA_REG_SBCU_ACCEN0_EN8_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN9 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN9_POS                                        RBA_REG_SBCU_UL(9)
#define RBA_REG_SBCU_ACCEN0_EN9_LEN                                        RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN10 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN10_POS                                       RBA_REG_SBCU_UL(10)
#define RBA_REG_SBCU_ACCEN0_EN10_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN11 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN11_POS                                       RBA_REG_SBCU_UL(11)
#define RBA_REG_SBCU_ACCEN0_EN11_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN12 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN12_POS                                       RBA_REG_SBCU_UL(12)
#define RBA_REG_SBCU_ACCEN0_EN12_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN13 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN13_POS                                       RBA_REG_SBCU_UL(13)
#define RBA_REG_SBCU_ACCEN0_EN13_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN14 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN14_POS                                       RBA_REG_SBCU_UL(14)
#define RBA_REG_SBCU_ACCEN0_EN14_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN15 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN15_POS                                       RBA_REG_SBCU_UL(15)
#define RBA_REG_SBCU_ACCEN0_EN15_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN16 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN16_POS                                       RBA_REG_SBCU_UL(16)
#define RBA_REG_SBCU_ACCEN0_EN16_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN17 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN17_POS                                       RBA_REG_SBCU_UL(17)
#define RBA_REG_SBCU_ACCEN0_EN17_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN18 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN18_POS                                       RBA_REG_SBCU_UL(18)
#define RBA_REG_SBCU_ACCEN0_EN18_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN19 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN19_POS                                       RBA_REG_SBCU_UL(19)
#define RBA_REG_SBCU_ACCEN0_EN19_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN20 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN20_POS                                       RBA_REG_SBCU_UL(20)
#define RBA_REG_SBCU_ACCEN0_EN20_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN21 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN21_POS                                       RBA_REG_SBCU_UL(21)
#define RBA_REG_SBCU_ACCEN0_EN21_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN22 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN22_POS                                       RBA_REG_SBCU_UL(22)
#define RBA_REG_SBCU_ACCEN0_EN22_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN23 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN23_POS                                       RBA_REG_SBCU_UL(23)
#define RBA_REG_SBCU_ACCEN0_EN23_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN24 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN24_POS                                       RBA_REG_SBCU_UL(24)
#define RBA_REG_SBCU_ACCEN0_EN24_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN25 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN25_POS                                       RBA_REG_SBCU_UL(25)
#define RBA_REG_SBCU_ACCEN0_EN25_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN26 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN26_POS                                       RBA_REG_SBCU_UL(26)
#define RBA_REG_SBCU_ACCEN0_EN26_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN27 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN27_POS                                       RBA_REG_SBCU_UL(27)
#define RBA_REG_SBCU_ACCEN0_EN27_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN28 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN28_POS                                       RBA_REG_SBCU_UL(28)
#define RBA_REG_SBCU_ACCEN0_EN28_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN29 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN29_POS                                       RBA_REG_SBCU_UL(29)
#define RBA_REG_SBCU_ACCEN0_EN29_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN30 (rw) */
#define RBA_REG_SBCU_ACCEN0_EN30_POS                                       RBA_REG_SBCU_UL(30)
#define RBA_REG_SBCU_ACCEN0_EN30_LEN                                       RBA_REG_SBCU_UL(1)

/* RBA_REG_SBCU_ACCEN0_EN31 (rw) */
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
