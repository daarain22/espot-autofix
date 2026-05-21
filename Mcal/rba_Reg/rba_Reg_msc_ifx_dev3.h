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

#ifndef RBA_MSC_IFX_DEV3_H
#define RBA_MSC_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/*ul suffix in C context */
#define RBA_REG_MSC_UL(x) x##UL

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module MSC on IFX_DEV3
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CLC;                                             // [0xF0002600] : Clock Control Register
    volatile uint32 RESERVED0[1];                                    // [0xF0002604...0xF0002607] : reserved space
    volatile uint32 ID;                                              // [0xF0002608] : Module Identification Register
    volatile uint32 FDR;                                             // [0xF000260C] : Fractional Divider Register
    volatile uint32 USR;                                             // [0xF0002610] : Upstream Status Register
    volatile uint32 DSC;                                             // [0xF0002614] : Downstream Control Register
    volatile uint32 DSS;                                             // [0xF0002618] : Downstream Status Register
    volatile uint32 DD;                                              // [0xF000261C] : Downstream Data Register
    volatile uint32 DC;                                              // [0xF0002620] : Downstream Command Register
    volatile uint32 DSDSL;                                           // [0xF0002624] : Downstream Select Data Source Low Register
    volatile uint32 DSDSH;                                           // [0xF0002628] : Downstream Select Data Source High Register
    volatile uint32 ESR;                                             // [0xF000262C] : Emergency Stop Register
    volatile uint32 UD[4];                                           // [0xF0002630...0xF000263F] : Upstream Data Register
    volatile uint32 ICR;                                             // [0xF0002640] : Interrupt Control Register
    volatile uint32 ISR;                                             // [0xF0002644] : Interrupt Status Register
    volatile uint32 ISC;                                             // [0xF0002648] : Interrupt Set Clear Register
    volatile uint32 OCR;                                             // [0xF000264C] : Output Control Register
    volatile uint32 RESERVED1[2];                                    // [0xF0002650...0xF0002657] : reserved space
    volatile uint32 DSCE;                                            // [0xF0002658] : Downstream Control Enhanced Register 1
    volatile uint32 USCE;                                            // [0xF000265C] : Upstream Control Enhanced Register 1
    volatile uint32 RESERVED2[34];                                   // [0xF0002660...0xF00026E7] : reserved space
    volatile uint32 OCS;                                             // [0xF00026E8] : OCDS Control and Status
    volatile uint32 KRSTCLR;                                         // [0xF00026EC] : Kernel Reset Status Clear Register
    volatile uint32 KRST1;                                           // [0xF00026F0] : Kernel Reset Register 1
    volatile uint32 KRST0;                                           // [0xF00026F4] : Kernel Reset Register 0
    volatile uint32 ACCEN1;                                          // [0xF00026F8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          // [0xF00026FC] : Access Enable Register 0
} rba_Reg_MSC_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_MSC_tst MSC0             RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_MSC_tst MSC1             RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_MSC_tst MSC[2]           RBA_REG_ATTR_MEM_ZBSS_SECTION;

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

/* RBA_REG_MSC_CLC_DISR (rw) */
#define RBA_REG_MSC_CLC_DISR_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_CLC_DISR_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_CLC_DISS (rh) */
#define RBA_REG_MSC_CLC_DISS_POS                                           RBA_REG_MSC_UL(1)
#define RBA_REG_MSC_CLC_DISS_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_CLC_EDIS (rw) */
#define RBA_REG_MSC_CLC_EDIS_POS                                           RBA_REG_MSC_UL(3)
#define RBA_REG_MSC_CLC_EDIS_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ID_MODREV (r) */
#define RBA_REG_MSC_ID_MODREV_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_ID_MODREV_LEN                                          RBA_REG_MSC_UL(8)

/* RBA_REG_MSC_ID_MODTYPE (r) */
#define RBA_REG_MSC_ID_MODTYPE_POS                                         RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_ID_MODTYPE_LEN                                         RBA_REG_MSC_UL(8)

/* RBA_REG_MSC_ID_MODNUM (r) */
#define RBA_REG_MSC_ID_MODNUMBER_POS                                       RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_ID_MODNUMBER_LEN                                       RBA_REG_MSC_UL(16)

/* RBA_REG_MSC_FDR_STEP (rw) */
#define RBA_REG_MSC_FDR_STEP_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_FDR_STEP_LEN                                           RBA_REG_MSC_UL(10)

/* RBA_REG_MSC_FDR_SM (rw) */
#define RBA_REG_MSC_FDR_SM_POS                                             RBA_REG_MSC_UL(11)
#define RBA_REG_MSC_FDR_SM_LEN                                             RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_FDR_SC (rw) */
#define RBA_REG_MSC_FDR_SC_POS                                             RBA_REG_MSC_UL(12)
#define RBA_REG_MSC_FDR_SC_LEN                                             RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_FDR_DM (rw) */
#define RBA_REG_MSC_FDR_DM_POS                                             RBA_REG_MSC_UL(14)
#define RBA_REG_MSC_FDR_DM_LEN                                             RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_FDR_RESULT (rh) */
#define RBA_REG_MSC_FDR_RESULT_POS                                         RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_FDR_RESULT_LEN                                         RBA_REG_MSC_UL(10)

/* RBA_REG_MSC_FDR_SUSACK (rh) */
#define RBA_REG_MSC_FDR_SUSACK_POS                                         RBA_REG_MSC_UL(28)
#define RBA_REG_MSC_FDR_SUSACK_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_FDR_SUSREQ (rh) */
#define RBA_REG_MSC_FDR_SUSREQ_POS                                         RBA_REG_MSC_UL(29)
#define RBA_REG_MSC_FDR_SUSREQ_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_FDR_ENHW (rw) */
#define RBA_REG_MSC_FDR_ENHW_POS                                           RBA_REG_MSC_UL(30)
#define RBA_REG_MSC_FDR_ENHW_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_FDR_DISCLK (rwh) */
#define RBA_REG_MSC_FDR_DISCLK_POS                                         RBA_REG_MSC_UL(31)
#define RBA_REG_MSC_FDR_DISCLK_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_USR_UFT (rw) */
#define RBA_REG_MSC_USR_UFT_POS                                            RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_USR_UFT_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_USR_URR (rw) */
#define RBA_REG_MSC_USR_URR_POS                                            RBA_REG_MSC_UL(1)
#define RBA_REG_MSC_USR_URR_LEN                                            RBA_REG_MSC_UL(3)

/* RBA_REG_MSC_USR_PCTR (rw) */
#define RBA_REG_MSC_USR_PCTR_POS                                           RBA_REG_MSC_UL(4)
#define RBA_REG_MSC_USR_PCTR_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_USR_SRDC (rw) */
#define RBA_REG_MSC_USR_SRDC_POS                                           RBA_REG_MSC_UL(5)
#define RBA_REG_MSC_USR_SRDC_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_USR_UC (rh) */
#define RBA_REG_MSC_USR_UC_POS                                             RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_USR_UC_LEN                                             RBA_REG_MSC_UL(5)

/* RBA_REG_MSC_DSC_TM (rw) */
#define RBA_REG_MSC_DSC_TM_POS                                             RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_DSC_TM_LEN                                             RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DSC_CP (rh) */
#define RBA_REG_MSC_DSC_CP_POS                                             RBA_REG_MSC_UL(1)
#define RBA_REG_MSC_DSC_CP_LEN                                             RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DSC_DP (rh) */
#define RBA_REG_MSC_DSC_DP_POS                                             RBA_REG_MSC_UL(2)
#define RBA_REG_MSC_DSC_DP_LEN                                             RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DSC_NDBL (rw) */
#define RBA_REG_MSC_DSC_NDBL_POS                                           RBA_REG_MSC_UL(3)
#define RBA_REG_MSC_DSC_NDBL_LEN                                           RBA_REG_MSC_UL(5)

/* RBA_REG_MSC_DSC_NDBH (rw) */
#define RBA_REG_MSC_DSC_NDBH_POS                                           RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_DSC_NDBH_LEN                                           RBA_REG_MSC_UL(5)

/* RBA_REG_MSC_DSC_ENSELL (rw) */
#define RBA_REG_MSC_DSC_ENSELL_POS                                         RBA_REG_MSC_UL(13)
#define RBA_REG_MSC_DSC_ENSELL_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DSC_ENSELH (rw) */
#define RBA_REG_MSC_DSC_ENSELH_POS                                         RBA_REG_MSC_UL(14)
#define RBA_REG_MSC_DSC_ENSELH_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DSC_DSDIS (rh) */
#define RBA_REG_MSC_DSC_DSDIS_POS                                          RBA_REG_MSC_UL(15)
#define RBA_REG_MSC_DSC_DSDIS_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DSC_NBC (rw) */
#define RBA_REG_MSC_DSC_NBC_POS                                            RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_DSC_NBC_LEN                                            RBA_REG_MSC_UL(6)

/* RBA_REG_MSC_DSC_PPD (rw) */
#define RBA_REG_MSC_DSC_PPD_POS                                            RBA_REG_MSC_UL(24)
#define RBA_REG_MSC_DSC_PPD_LEN                                            RBA_REG_MSC_UL(5)

/* RBA_REG_MSC_DSS_PFC (rh) */
#define RBA_REG_MSC_DSS_PFC_POS                                            RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_DSS_PFC_LEN                                            RBA_REG_MSC_UL(4)

/* RBA_REG_MSC_DSS_NPTF (rw) */
#define RBA_REG_MSC_DSS_NPTF_POS                                           RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_DSS_NPTF_LEN                                           RBA_REG_MSC_UL(4)

/* RBA_REG_MSC_DSS_DC (rh) */
#define RBA_REG_MSC_DSS_DC_POS                                             RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_DSS_DC_LEN                                             RBA_REG_MSC_UL(7)

/* RBA_REG_MSC_DSS_DFA (rh) */
#define RBA_REG_MSC_DSS_DFA_POS                                            RBA_REG_MSC_UL(24)
#define RBA_REG_MSC_DSS_DFA_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DSS_CFA (rh) */
#define RBA_REG_MSC_DSS_CFA_POS                                            RBA_REG_MSC_UL(25)
#define RBA_REG_MSC_DSS_CFA_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DD_DDL (rw) */
#define RBA_REG_MSC_DD_DDL_POS                                             RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_DD_DDL_LEN                                             RBA_REG_MSC_UL(16)

/* RBA_REG_MSC_DD_DDH (rw) */
#define RBA_REG_MSC_DD_DDH_POS                                             RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_DD_DDH_LEN                                             RBA_REG_MSC_UL(16)

/* RBA_REG_MSC_DC_DCL (rw) */
#define RBA_REG_MSC_DC_DCL_POS                                             RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_DC_DCL_LEN                                             RBA_REG_MSC_UL(16)

/* RBA_REG_MSC_DC_DCH (rw) */
#define RBA_REG_MSC_DC_DCH_POS                                             RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_DC_DCH_LEN                                             RBA_REG_MSC_UL(16)

/* RBA_REG_MSC_DSDSL_SL0 (rw) */
#define RBA_REG_MSC_DSDSL_SL0_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_DSDSL_SL0_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL1 (rw) */
#define RBA_REG_MSC_DSDSL_SL1_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC_DSDSL_SL1_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL2 (rw) */
#define RBA_REG_MSC_DSDSL_SL2_POS                                          RBA_REG_MSC_UL(4)
#define RBA_REG_MSC_DSDSL_SL2_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL3 (rw) */
#define RBA_REG_MSC_DSDSL_SL3_POS                                          RBA_REG_MSC_UL(6)
#define RBA_REG_MSC_DSDSL_SL3_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL4 (rw) */
#define RBA_REG_MSC_DSDSL_SL4_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_DSDSL_SL4_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL5 (rw) */
#define RBA_REG_MSC_DSDSL_SL5_POS                                          RBA_REG_MSC_UL(10)
#define RBA_REG_MSC_DSDSL_SL5_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL6 (rw) */
#define RBA_REG_MSC_DSDSL_SL6_POS                                          RBA_REG_MSC_UL(12)
#define RBA_REG_MSC_DSDSL_SL6_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL7 (rw) */
#define RBA_REG_MSC_DSDSL_SL7_POS                                          RBA_REG_MSC_UL(14)
#define RBA_REG_MSC_DSDSL_SL7_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL8 (rw) */
#define RBA_REG_MSC_DSDSL_SL8_POS                                          RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_DSDSL_SL8_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL9 (rw) */
#define RBA_REG_MSC_DSDSL_SL9_POS                                          RBA_REG_MSC_UL(18)
#define RBA_REG_MSC_DSDSL_SL9_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL10 (rw) */
#define RBA_REG_MSC_DSDSL_SL10_POS                                         RBA_REG_MSC_UL(20)
#define RBA_REG_MSC_DSDSL_SL10_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL11 (rw) */
#define RBA_REG_MSC_DSDSL_SL11_POS                                         RBA_REG_MSC_UL(22)
#define RBA_REG_MSC_DSDSL_SL11_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL12 (rw) */
#define RBA_REG_MSC_DSDSL_SL12_POS                                         RBA_REG_MSC_UL(24)
#define RBA_REG_MSC_DSDSL_SL12_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL13 (rw) */
#define RBA_REG_MSC_DSDSL_SL13_POS                                         RBA_REG_MSC_UL(26)
#define RBA_REG_MSC_DSDSL_SL13_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL14 (rw) */
#define RBA_REG_MSC_DSDSL_SL14_POS                                         RBA_REG_MSC_UL(28)
#define RBA_REG_MSC_DSDSL_SL14_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL15 (rw) */
#define RBA_REG_MSC_DSDSL_SL15_POS                                         RBA_REG_MSC_UL(30)
#define RBA_REG_MSC_DSDSL_SL15_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH0 (rw) */
#define RBA_REG_MSC_DSDSH_SH0_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_DSDSH_SH0_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH1 (rw) */
#define RBA_REG_MSC_DSDSH_SH1_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC_DSDSH_SH1_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH2 (rw) */
#define RBA_REG_MSC_DSDSH_SH2_POS                                          RBA_REG_MSC_UL(4)
#define RBA_REG_MSC_DSDSH_SH2_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH3 (rw) */
#define RBA_REG_MSC_DSDSH_SH3_POS                                          RBA_REG_MSC_UL(6)
#define RBA_REG_MSC_DSDSH_SH3_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH4 (rw) */
#define RBA_REG_MSC_DSDSH_SH4_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_DSDSH_SH4_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH5 (rw) */
#define RBA_REG_MSC_DSDSH_SH5_POS                                          RBA_REG_MSC_UL(10)
#define RBA_REG_MSC_DSDSH_SH5_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH6 (rw) */
#define RBA_REG_MSC_DSDSH_SH6_POS                                          RBA_REG_MSC_UL(12)
#define RBA_REG_MSC_DSDSH_SH6_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH7 (rw) */
#define RBA_REG_MSC_DSDSH_SH7_POS                                          RBA_REG_MSC_UL(14)
#define RBA_REG_MSC_DSDSH_SH7_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH8 (rw) */
#define RBA_REG_MSC_DSDSH_SH8_POS                                          RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_DSDSH_SH8_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH9 (rw) */
#define RBA_REG_MSC_DSDSH_SH9_POS                                          RBA_REG_MSC_UL(18)
#define RBA_REG_MSC_DSDSH_SH9_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH10 (rw) */
#define RBA_REG_MSC_DSDSH_SH10_POS                                         RBA_REG_MSC_UL(20)
#define RBA_REG_MSC_DSDSH_SH10_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH11 (rw) */
#define RBA_REG_MSC_DSDSH_SH11_POS                                         RBA_REG_MSC_UL(22)
#define RBA_REG_MSC_DSDSH_SH11_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH12 (rw) */
#define RBA_REG_MSC_DSDSH_SH12_POS                                         RBA_REG_MSC_UL(24)
#define RBA_REG_MSC_DSDSH_SH12_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH13 (rw) */
#define RBA_REG_MSC_DSDSH_SH13_POS                                         RBA_REG_MSC_UL(26)
#define RBA_REG_MSC_DSDSH_SH13_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH14 (rw) */
#define RBA_REG_MSC_DSDSH_SH14_POS                                         RBA_REG_MSC_UL(28)
#define RBA_REG_MSC_DSDSH_SH14_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH15 (rw) */
#define RBA_REG_MSC_DSDSH_SH15_POS                                         RBA_REG_MSC_UL(30)
#define RBA_REG_MSC_DSDSH_SH15_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_ESR_ENL0 (rw) */
#define RBA_REG_MSC_ESR_ENL0_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_ESR_ENL0_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL1 (rw) */
#define RBA_REG_MSC_ESR_ENL1_POS                                           RBA_REG_MSC_UL(1)
#define RBA_REG_MSC_ESR_ENL1_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL2 (rw) */
#define RBA_REG_MSC_ESR_ENL2_POS                                           RBA_REG_MSC_UL(2)
#define RBA_REG_MSC_ESR_ENL2_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL3 (rw) */
#define RBA_REG_MSC_ESR_ENL3_POS                                           RBA_REG_MSC_UL(3)
#define RBA_REG_MSC_ESR_ENL3_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL4 (rw) */
#define RBA_REG_MSC_ESR_ENL4_POS                                           RBA_REG_MSC_UL(4)
#define RBA_REG_MSC_ESR_ENL4_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL5 (rw) */
#define RBA_REG_MSC_ESR_ENL5_POS                                           RBA_REG_MSC_UL(5)
#define RBA_REG_MSC_ESR_ENL5_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL6 (rw) */
#define RBA_REG_MSC_ESR_ENL6_POS                                           RBA_REG_MSC_UL(6)
#define RBA_REG_MSC_ESR_ENL6_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL7 (rw) */
#define RBA_REG_MSC_ESR_ENL7_POS                                           RBA_REG_MSC_UL(7)
#define RBA_REG_MSC_ESR_ENL7_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL8 (rw) */
#define RBA_REG_MSC_ESR_ENL8_POS                                           RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_ESR_ENL8_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL9 (rw) */
#define RBA_REG_MSC_ESR_ENL9_POS                                           RBA_REG_MSC_UL(9)
#define RBA_REG_MSC_ESR_ENL9_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL10 (rw) */
#define RBA_REG_MSC_ESR_ENL10_POS                                          RBA_REG_MSC_UL(10)
#define RBA_REG_MSC_ESR_ENL10_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL11 (rw) */
#define RBA_REG_MSC_ESR_ENL11_POS                                          RBA_REG_MSC_UL(11)
#define RBA_REG_MSC_ESR_ENL11_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL12 (rw) */
#define RBA_REG_MSC_ESR_ENL12_POS                                          RBA_REG_MSC_UL(12)
#define RBA_REG_MSC_ESR_ENL12_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL13 (rw) */
#define RBA_REG_MSC_ESR_ENL13_POS                                          RBA_REG_MSC_UL(13)
#define RBA_REG_MSC_ESR_ENL13_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL14 (rw) */
#define RBA_REG_MSC_ESR_ENL14_POS                                          RBA_REG_MSC_UL(14)
#define RBA_REG_MSC_ESR_ENL14_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL15 (rw) */
#define RBA_REG_MSC_ESR_ENL15_POS                                          RBA_REG_MSC_UL(15)
#define RBA_REG_MSC_ESR_ENL15_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH0 (rw) */
#define RBA_REG_MSC_ESR_ENH0_POS                                           RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_ESR_ENH0_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH1 (rw) */
#define RBA_REG_MSC_ESR_ENH1_POS                                           RBA_REG_MSC_UL(17)
#define RBA_REG_MSC_ESR_ENH1_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH2 (rw) */
#define RBA_REG_MSC_ESR_ENH2_POS                                           RBA_REG_MSC_UL(18)
#define RBA_REG_MSC_ESR_ENH2_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH3 (rw) */
#define RBA_REG_MSC_ESR_ENH3_POS                                           RBA_REG_MSC_UL(19)
#define RBA_REG_MSC_ESR_ENH3_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH4 (rw) */
#define RBA_REG_MSC_ESR_ENH4_POS                                           RBA_REG_MSC_UL(20)
#define RBA_REG_MSC_ESR_ENH4_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH5 (rw) */
#define RBA_REG_MSC_ESR_ENH5_POS                                           RBA_REG_MSC_UL(21)
#define RBA_REG_MSC_ESR_ENH5_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH6 (rw) */
#define RBA_REG_MSC_ESR_ENH6_POS                                           RBA_REG_MSC_UL(22)
#define RBA_REG_MSC_ESR_ENH6_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH7 (rw) */
#define RBA_REG_MSC_ESR_ENH7_POS                                           RBA_REG_MSC_UL(23)
#define RBA_REG_MSC_ESR_ENH7_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH8 (rw) */
#define RBA_REG_MSC_ESR_ENH8_POS                                           RBA_REG_MSC_UL(24)
#define RBA_REG_MSC_ESR_ENH8_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH9 (rw) */
#define RBA_REG_MSC_ESR_ENH9_POS                                           RBA_REG_MSC_UL(25)
#define RBA_REG_MSC_ESR_ENH9_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH10 (rw) */
#define RBA_REG_MSC_ESR_ENH10_POS                                          RBA_REG_MSC_UL(26)
#define RBA_REG_MSC_ESR_ENH10_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH11 (rw) */
#define RBA_REG_MSC_ESR_ENH11_POS                                          RBA_REG_MSC_UL(27)
#define RBA_REG_MSC_ESR_ENH11_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH12 (rw) */
#define RBA_REG_MSC_ESR_ENH12_POS                                          RBA_REG_MSC_UL(28)
#define RBA_REG_MSC_ESR_ENH12_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH13 (rw) */
#define RBA_REG_MSC_ESR_ENH13_POS                                          RBA_REG_MSC_UL(29)
#define RBA_REG_MSC_ESR_ENH13_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH14 (rw) */
#define RBA_REG_MSC_ESR_ENH14_POS                                          RBA_REG_MSC_UL(30)
#define RBA_REG_MSC_ESR_ENH14_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH15 (rw) */
#define RBA_REG_MSC_ESR_ENH15_POS                                          RBA_REG_MSC_UL(31)
#define RBA_REG_MSC_ESR_ENH15_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_UDx_DATA (rh) */
#define RBA_REG_MSC_UDx_DATA_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_UDx_DATA_LEN                                           RBA_REG_MSC_UL(8)

/* RBA_REG_MSC_UDx_V (rh) */
#define RBA_REG_MSC_UDx_V_POS                                              RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_UDx_V_LEN                                              RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_UDx_P (rh) */
#define RBA_REG_MSC_UDx_P_POS                                              RBA_REG_MSC_UL(17)
#define RBA_REG_MSC_UDx_P_LEN                                              RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_UDx_C (w) */
#define RBA_REG_MSC_UDx_C_POS                                              RBA_REG_MSC_UL(18)
#define RBA_REG_MSC_UDx_C_LEN                                              RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_UDx_LABF (rh) */
#define RBA_REG_MSC_UDx_LABF_POS                                           RBA_REG_MSC_UL(19)
#define RBA_REG_MSC_UDx_LABF_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_UDx_IPF (rh) */
#define RBA_REG_MSC_UDx_IPF_POS                                            RBA_REG_MSC_UL(21)
#define RBA_REG_MSC_UDx_IPF_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_UDx_PERR (rh) */
#define RBA_REG_MSC_UDx_PERR_POS                                           RBA_REG_MSC_UL(22)
#define RBA_REG_MSC_UDx_PERR_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ICR_EDIP (rw) */
#define RBA_REG_MSC_ICR_EDIP_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_ICR_EDIP_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_ICR_EDIE (rw) */
#define RBA_REG_MSC_ICR_EDIE_POS                                           RBA_REG_MSC_UL(2)
#define RBA_REG_MSC_ICR_EDIE_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_ICR_ECIP (rw) */
#define RBA_REG_MSC_ICR_ECIP_POS                                           RBA_REG_MSC_UL(4)
#define RBA_REG_MSC_ICR_ECIP_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_ICR_ECIE (rw) */
#define RBA_REG_MSC_ICR_ECIE_POS                                           RBA_REG_MSC_UL(7)
#define RBA_REG_MSC_ICR_ECIE_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ICR_TFIP (rw) */
#define RBA_REG_MSC_ICR_TFIP_POS                                           RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_ICR_TFIP_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_ICR_TFIE (rw) */
#define RBA_REG_MSC_ICR_TFIE_POS                                           RBA_REG_MSC_UL(11)
#define RBA_REG_MSC_ICR_TFIE_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ICR_RDIP (rw) */
#define RBA_REG_MSC_ICR_RDIP_POS                                           RBA_REG_MSC_UL(12)
#define RBA_REG_MSC_ICR_RDIP_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_ICR_RDIE (rw) */
#define RBA_REG_MSC_ICR_RDIE_POS                                           RBA_REG_MSC_UL(14)
#define RBA_REG_MSC_ICR_RDIE_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_ISR_DEDI (rh) */
#define RBA_REG_MSC_ISR_DEDI_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_ISR_DEDI_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISR_DECI (rh) */
#define RBA_REG_MSC_ISR_DECI_POS                                           RBA_REG_MSC_UL(1)
#define RBA_REG_MSC_ISR_DECI_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISR_DTFI (rh) */
#define RBA_REG_MSC_ISR_DTFI_POS                                           RBA_REG_MSC_UL(2)
#define RBA_REG_MSC_ISR_DTFI_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISR_URDI (rh) */
#define RBA_REG_MSC_ISR_URDI_POS                                           RBA_REG_MSC_UL(3)
#define RBA_REG_MSC_ISR_URDI_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_CDEDI (w) */
#define RBA_REG_MSC_ISC_CDEDI_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_ISC_CDEDI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_CDECI (w) */
#define RBA_REG_MSC_ISC_CDECI_POS                                          RBA_REG_MSC_UL(1)
#define RBA_REG_MSC_ISC_CDECI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_CDTFI (w) */
#define RBA_REG_MSC_ISC_CDTFI_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC_ISC_CDTFI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_CURDI (w) */
#define RBA_REG_MSC_ISC_CURDI_POS                                          RBA_REG_MSC_UL(3)
#define RBA_REG_MSC_ISC_CURDI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_CDP (w) */
#define RBA_REG_MSC_ISC_CDP_POS                                            RBA_REG_MSC_UL(4)
#define RBA_REG_MSC_ISC_CDP_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_CCP (w) */
#define RBA_REG_MSC_ISC_CCP_POS                                            RBA_REG_MSC_UL(5)
#define RBA_REG_MSC_ISC_CCP_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_CDDIS (w) */
#define RBA_REG_MSC_ISC_CDDIS_POS                                          RBA_REG_MSC_UL(6)
#define RBA_REG_MSC_ISC_CDDIS_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_SDEDI (w) */
#define RBA_REG_MSC_ISC_SDEDI_POS                                          RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_ISC_SDEDI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_SDECI (w) */
#define RBA_REG_MSC_ISC_SDECI_POS                                          RBA_REG_MSC_UL(17)
#define RBA_REG_MSC_ISC_SDECI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_SDTFI (w) */
#define RBA_REG_MSC_ISC_SDTFI_POS                                          RBA_REG_MSC_UL(18)
#define RBA_REG_MSC_ISC_SDTFI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_SURDI (w) */
#define RBA_REG_MSC_ISC_SURDI_POS                                          RBA_REG_MSC_UL(19)
#define RBA_REG_MSC_ISC_SURDI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_SDP (w) */
#define RBA_REG_MSC_ISC_SDP_POS                                            RBA_REG_MSC_UL(20)
#define RBA_REG_MSC_ISC_SDP_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_SCP (w) */
#define RBA_REG_MSC_ISC_SCP_POS                                            RBA_REG_MSC_UL(21)
#define RBA_REG_MSC_ISC_SCP_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_SDDIS (w) */
#define RBA_REG_MSC_ISC_SDDIS_POS                                          RBA_REG_MSC_UL(22)
#define RBA_REG_MSC_ISC_SDDIS_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_OCR_CLP (rw) */
#define RBA_REG_MSC_OCR_CLP_POS                                            RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_OCR_CLP_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_OCR_SLP (rw) */
#define RBA_REG_MSC_OCR_SLP_POS                                            RBA_REG_MSC_UL(1)
#define RBA_REG_MSC_OCR_SLP_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_OCR_CSLP (rw) */
#define RBA_REG_MSC_OCR_CSLP_POS                                           RBA_REG_MSC_UL(2)
#define RBA_REG_MSC_OCR_CSLP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_OCR_ILP (rw) */
#define RBA_REG_MSC_OCR_ILP_POS                                            RBA_REG_MSC_UL(3)
#define RBA_REG_MSC_OCR_ILP_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_OCR_CLKCTRL (rw) */
#define RBA_REG_MSC_OCR_CLKCTRL_POS                                        RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_OCR_CLKCTRL_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_OCR_CSL (rw) */
#define RBA_REG_MSC_OCR_CSL_POS                                            RBA_REG_MSC_UL(9)
#define RBA_REG_MSC_OCR_CSL_LEN                                            RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_OCR_CSH (rw) */
#define RBA_REG_MSC_OCR_CSH_POS                                            RBA_REG_MSC_UL(11)
#define RBA_REG_MSC_OCR_CSH_LEN                                            RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_OCR_CSC (rw) */
#define RBA_REG_MSC_OCR_CSC_POS                                            RBA_REG_MSC_UL(13)
#define RBA_REG_MSC_OCR_CSC_LEN                                            RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_OCR_SDISEL (rw) */
#define RBA_REG_MSC_OCR_SDISEL_POS                                         RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_OCR_SDISEL_LEN                                         RBA_REG_MSC_UL(3)

/* RBA_REG_MSC_DSCE_CCF (rh) */
#define RBA_REG_MSC_DSCE_CCF_POS                                           RBA_REG_MSC_UL(15)
#define RBA_REG_MSC_DSCE_CCF_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DSCE_INJENP0 (rw) */
#define RBA_REG_MSC_DSCE_INJENP0_POS                                       RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_DSCE_INJENP0_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DSCE_INJPOSP0 (rw) */
#define RBA_REG_MSC_DSCE_INJPOSP0_POS                                      RBA_REG_MSC_UL(17)
#define RBA_REG_MSC_DSCE_INJPOSP0_LEN                                      RBA_REG_MSC_UL(5)

/* RBA_REG_MSC_DSCE_INJENP1 (rw) */
#define RBA_REG_MSC_DSCE_INJENP1_POS                                       RBA_REG_MSC_UL(24)
#define RBA_REG_MSC_DSCE_INJENP1_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DSCE_INJPOSP1 (rw) */
#define RBA_REG_MSC_DSCE_INJPOSP1_POS                                      RBA_REG_MSC_UL(25)
#define RBA_REG_MSC_DSCE_INJPOSP1_LEN                                      RBA_REG_MSC_UL(5)

/* RBA_REG_MSC_DSCE_CDCM (rw) */
#define RBA_REG_MSC_DSCE_CDCM_POS                                          RBA_REG_MSC_UL(31)
#define RBA_REG_MSC_DSCE_CDCM_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_USCE_USTOPRE (rw) */
#define RBA_REG_MSC_USCE_USTOPRE_POS                                       RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_USCE_USTOPRE_LEN                                       RBA_REG_MSC_UL(4)

/* RBA_REG_MSC_USCE_USTOVAL (rw) */
#define RBA_REG_MSC_USCE_USTOVAL_POS                                       RBA_REG_MSC_UL(4)
#define RBA_REG_MSC_USCE_USTOVAL_LEN                                       RBA_REG_MSC_UL(4)

/* RBA_REG_MSC_USCE_USTOEN (rw) */
#define RBA_REG_MSC_USCE_USTOEN_POS                                        RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_USCE_USTOEN_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_USCE_USTF (rh) */
#define RBA_REG_MSC_USCE_USTF_POS                                          RBA_REG_MSC_UL(9)
#define RBA_REG_MSC_USCE_USTF_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_USCE_USTC (w) */
#define RBA_REG_MSC_USCE_USTC_POS                                          RBA_REG_MSC_UL(10)
#define RBA_REG_MSC_USCE_USTC_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_USCE_USTS (w) */
#define RBA_REG_MSC_USCE_USTS_POS                                          RBA_REG_MSC_UL(11)
#define RBA_REG_MSC_USCE_USTS_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_USCE_USTOIP (rw) */
#define RBA_REG_MSC_USCE_USTOIP_POS                                        RBA_REG_MSC_UL(14)
#define RBA_REG_MSC_USCE_USTOIP_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_OCS_TGS (rw) */
#define RBA_REG_MSC_OCS_TGS_POS                                            RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_OCS_TGS_LEN                                            RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_OCS_TGB (rw) */
#define RBA_REG_MSC_OCS_TGB_POS                                            RBA_REG_MSC_UL(2)
#define RBA_REG_MSC_OCS_TGB_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_OCS_TG_P (w) */
#define RBA_REG_MSC_OCS_TG_P_POS                                           RBA_REG_MSC_UL(3)
#define RBA_REG_MSC_OCS_TG_P_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_OCS_SUS (rw) */
#define RBA_REG_MSC_OCS_SUS_POS                                            RBA_REG_MSC_UL(24)
#define RBA_REG_MSC_OCS_SUS_LEN                                            RBA_REG_MSC_UL(4)

/* RBA_REG_MSC_OCS_SUS_P (w) */
#define RBA_REG_MSC_OCS_SUS_P_POS                                          RBA_REG_MSC_UL(28)
#define RBA_REG_MSC_OCS_SUS_P_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_OCS_SUSSTA (rh) */
#define RBA_REG_MSC_OCS_SUSSTA_POS                                         RBA_REG_MSC_UL(29)
#define RBA_REG_MSC_OCS_SUSSTA_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_KRSTCLR_CLR (w) */
#define RBA_REG_MSC_KRSTCLR_CLR_POS                                        RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_KRSTCLR_CLR_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_KRST1_RST (rwh) */
#define RBA_REG_MSC_KRST1_RST_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_KRST1_RST_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_KRST0_RST (rwh) */
#define RBA_REG_MSC_KRST0_RST_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_KRST0_RST_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_KRST0_RSTSTAT (rh) */
#define RBA_REG_MSC_KRST0_RSTSTAT_POS                                      RBA_REG_MSC_UL(1)
#define RBA_REG_MSC_KRST0_RSTSTAT_LEN                                      RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN0 (rw) */
#define RBA_REG_MSC_ACCEN0_EN0_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_ACCEN0_EN0_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN1 (rw) */
#define RBA_REG_MSC_ACCEN0_EN1_POS                                         RBA_REG_MSC_UL(1)
#define RBA_REG_MSC_ACCEN0_EN1_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN2 (rw) */
#define RBA_REG_MSC_ACCEN0_EN2_POS                                         RBA_REG_MSC_UL(2)
#define RBA_REG_MSC_ACCEN0_EN2_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN3 (rw) */
#define RBA_REG_MSC_ACCEN0_EN3_POS                                         RBA_REG_MSC_UL(3)
#define RBA_REG_MSC_ACCEN0_EN3_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN4 (rw) */
#define RBA_REG_MSC_ACCEN0_EN4_POS                                         RBA_REG_MSC_UL(4)
#define RBA_REG_MSC_ACCEN0_EN4_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN5 (rw) */
#define RBA_REG_MSC_ACCEN0_EN5_POS                                         RBA_REG_MSC_UL(5)
#define RBA_REG_MSC_ACCEN0_EN5_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN6 (rw) */
#define RBA_REG_MSC_ACCEN0_EN6_POS                                         RBA_REG_MSC_UL(6)
#define RBA_REG_MSC_ACCEN0_EN6_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN7 (rw) */
#define RBA_REG_MSC_ACCEN0_EN7_POS                                         RBA_REG_MSC_UL(7)
#define RBA_REG_MSC_ACCEN0_EN7_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN8 (rw) */
#define RBA_REG_MSC_ACCEN0_EN8_POS                                         RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_ACCEN0_EN8_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN9 (rw) */
#define RBA_REG_MSC_ACCEN0_EN9_POS                                         RBA_REG_MSC_UL(9)
#define RBA_REG_MSC_ACCEN0_EN9_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN10 (rw) */
#define RBA_REG_MSC_ACCEN0_EN10_POS                                        RBA_REG_MSC_UL(10)
#define RBA_REG_MSC_ACCEN0_EN10_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN11 (rw) */
#define RBA_REG_MSC_ACCEN0_EN11_POS                                        RBA_REG_MSC_UL(11)
#define RBA_REG_MSC_ACCEN0_EN11_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN12 (rw) */
#define RBA_REG_MSC_ACCEN0_EN12_POS                                        RBA_REG_MSC_UL(12)
#define RBA_REG_MSC_ACCEN0_EN12_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN13 (rw) */
#define RBA_REG_MSC_ACCEN0_EN13_POS                                        RBA_REG_MSC_UL(13)
#define RBA_REG_MSC_ACCEN0_EN13_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN14 (rw) */
#define RBA_REG_MSC_ACCEN0_EN14_POS                                        RBA_REG_MSC_UL(14)
#define RBA_REG_MSC_ACCEN0_EN14_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN15 (rw) */
#define RBA_REG_MSC_ACCEN0_EN15_POS                                        RBA_REG_MSC_UL(15)
#define RBA_REG_MSC_ACCEN0_EN15_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN16 (rw) */
#define RBA_REG_MSC_ACCEN0_EN16_POS                                        RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_ACCEN0_EN16_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN17 (rw) */
#define RBA_REG_MSC_ACCEN0_EN17_POS                                        RBA_REG_MSC_UL(17)
#define RBA_REG_MSC_ACCEN0_EN17_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN18 (rw) */
#define RBA_REG_MSC_ACCEN0_EN18_POS                                        RBA_REG_MSC_UL(18)
#define RBA_REG_MSC_ACCEN0_EN18_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN19 (rw) */
#define RBA_REG_MSC_ACCEN0_EN19_POS                                        RBA_REG_MSC_UL(19)
#define RBA_REG_MSC_ACCEN0_EN19_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN20 (rw) */
#define RBA_REG_MSC_ACCEN0_EN20_POS                                        RBA_REG_MSC_UL(20)
#define RBA_REG_MSC_ACCEN0_EN20_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN21 (rw) */
#define RBA_REG_MSC_ACCEN0_EN21_POS                                        RBA_REG_MSC_UL(21)
#define RBA_REG_MSC_ACCEN0_EN21_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN22 (rw) */
#define RBA_REG_MSC_ACCEN0_EN22_POS                                        RBA_REG_MSC_UL(22)
#define RBA_REG_MSC_ACCEN0_EN22_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN23 (rw) */
#define RBA_REG_MSC_ACCEN0_EN23_POS                                        RBA_REG_MSC_UL(23)
#define RBA_REG_MSC_ACCEN0_EN23_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN24 (rw) */
#define RBA_REG_MSC_ACCEN0_EN24_POS                                        RBA_REG_MSC_UL(24)
#define RBA_REG_MSC_ACCEN0_EN24_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN25 (rw) */
#define RBA_REG_MSC_ACCEN0_EN25_POS                                        RBA_REG_MSC_UL(25)
#define RBA_REG_MSC_ACCEN0_EN25_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN26 (rw) */
#define RBA_REG_MSC_ACCEN0_EN26_POS                                        RBA_REG_MSC_UL(26)
#define RBA_REG_MSC_ACCEN0_EN26_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN27 (rw) */
#define RBA_REG_MSC_ACCEN0_EN27_POS                                        RBA_REG_MSC_UL(27)
#define RBA_REG_MSC_ACCEN0_EN27_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN28 (rw) */
#define RBA_REG_MSC_ACCEN0_EN28_POS                                        RBA_REG_MSC_UL(28)
#define RBA_REG_MSC_ACCEN0_EN28_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN29 (rw) */
#define RBA_REG_MSC_ACCEN0_EN29_POS                                        RBA_REG_MSC_UL(29)
#define RBA_REG_MSC_ACCEN0_EN29_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN30 (rw) */
#define RBA_REG_MSC_ACCEN0_EN30_POS                                        RBA_REG_MSC_UL(30)
#define RBA_REG_MSC_ACCEN0_EN30_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN31 (rw) */
#define RBA_REG_MSC_ACCEN0_EN31_POS                                        RBA_REG_MSC_UL(31)
#define RBA_REG_MSC_ACCEN0_EN31_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_CLC_DISR (rw) */
#define RBA_REG_MSC0_CLC_DISR_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_CLC_DISR_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_CLC_DISS (rh) */
#define RBA_REG_MSC0_CLC_DISS_POS                                          RBA_REG_MSC_UL(1)
#define RBA_REG_MSC0_CLC_DISS_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_CLC_EDIS (rw) */
#define RBA_REG_MSC0_CLC_EDIS_POS                                          RBA_REG_MSC_UL(3)
#define RBA_REG_MSC0_CLC_EDIS_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ID_MODREV (r) */
#define RBA_REG_MSC0_ID_MODREV_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_ID_MODREV_LEN                                         RBA_REG_MSC_UL(8)

/* RBA_REG_MSC0_ID_MODTYPE (r) */
#define RBA_REG_MSC0_ID_MODTYPE_POS                                        RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_ID_MODTYPE_LEN                                        RBA_REG_MSC_UL(8)

/* RBA_REG_MSC0_ID_MODNUM (r) */
#define RBA_REG_MSC0_ID_MODNUMBER_POS                                      RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_ID_MODNUMBER_LEN                                      RBA_REG_MSC_UL(16)

/* RBA_REG_MSC0_FDR_STEP (rw) */
#define RBA_REG_MSC0_FDR_STEP_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_FDR_STEP_LEN                                          RBA_REG_MSC_UL(10)

/* RBA_REG_MSC0_FDR_SM (rw) */
#define RBA_REG_MSC0_FDR_SM_POS                                            RBA_REG_MSC_UL(11)
#define RBA_REG_MSC0_FDR_SM_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_FDR_SC (rw) */
#define RBA_REG_MSC0_FDR_SC_POS                                            RBA_REG_MSC_UL(12)
#define RBA_REG_MSC0_FDR_SC_LEN                                            RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_FDR_DM (rw) */
#define RBA_REG_MSC0_FDR_DM_POS                                            RBA_REG_MSC_UL(14)
#define RBA_REG_MSC0_FDR_DM_LEN                                            RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_FDR_RESULT (rh) */
#define RBA_REG_MSC0_FDR_RESULT_POS                                        RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_FDR_RESULT_LEN                                        RBA_REG_MSC_UL(10)

/* RBA_REG_MSC0_FDR_SUSACK (rh) */
#define RBA_REG_MSC0_FDR_SUSACK_POS                                        RBA_REG_MSC_UL(28)
#define RBA_REG_MSC0_FDR_SUSACK_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_FDR_SUSREQ (rh) */
#define RBA_REG_MSC0_FDR_SUSREQ_POS                                        RBA_REG_MSC_UL(29)
#define RBA_REG_MSC0_FDR_SUSREQ_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_FDR_ENHW (rw) */
#define RBA_REG_MSC0_FDR_ENHW_POS                                          RBA_REG_MSC_UL(30)
#define RBA_REG_MSC0_FDR_ENHW_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_FDR_DISCLK (rwh) */
#define RBA_REG_MSC0_FDR_DISCLK_POS                                        RBA_REG_MSC_UL(31)
#define RBA_REG_MSC0_FDR_DISCLK_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_USR_UFT (rw) */
#define RBA_REG_MSC0_USR_UFT_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_USR_UFT_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_USR_URR (rw) */
#define RBA_REG_MSC0_USR_URR_POS                                           RBA_REG_MSC_UL(1)
#define RBA_REG_MSC0_USR_URR_LEN                                           RBA_REG_MSC_UL(3)

/* RBA_REG_MSC0_USR_PCTR (rw) */
#define RBA_REG_MSC0_USR_PCTR_POS                                          RBA_REG_MSC_UL(4)
#define RBA_REG_MSC0_USR_PCTR_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_USR_SRDC (rw) */
#define RBA_REG_MSC0_USR_SRDC_POS                                          RBA_REG_MSC_UL(5)
#define RBA_REG_MSC0_USR_SRDC_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_USR_UC (rh) */
#define RBA_REG_MSC0_USR_UC_POS                                            RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_USR_UC_LEN                                            RBA_REG_MSC_UL(5)

/* RBA_REG_MSC0_DSC_TM (rw) */
#define RBA_REG_MSC0_DSC_TM_POS                                            RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_DSC_TM_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DSC_CP (rh) */
#define RBA_REG_MSC0_DSC_CP_POS                                            RBA_REG_MSC_UL(1)
#define RBA_REG_MSC0_DSC_CP_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DSC_DP (rh) */
#define RBA_REG_MSC0_DSC_DP_POS                                            RBA_REG_MSC_UL(2)
#define RBA_REG_MSC0_DSC_DP_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DSC_NDBL (rw) */
#define RBA_REG_MSC0_DSC_NDBL_POS                                          RBA_REG_MSC_UL(3)
#define RBA_REG_MSC0_DSC_NDBL_LEN                                          RBA_REG_MSC_UL(5)

/* RBA_REG_MSC0_DSC_NDBH (rw) */
#define RBA_REG_MSC0_DSC_NDBH_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_DSC_NDBH_LEN                                          RBA_REG_MSC_UL(5)

/* RBA_REG_MSC0_DSC_ENSELL (rw) */
#define RBA_REG_MSC0_DSC_ENSELL_POS                                        RBA_REG_MSC_UL(13)
#define RBA_REG_MSC0_DSC_ENSELL_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DSC_ENSELH (rw) */
#define RBA_REG_MSC0_DSC_ENSELH_POS                                        RBA_REG_MSC_UL(14)
#define RBA_REG_MSC0_DSC_ENSELH_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DSC_DSDIS (rh) */
#define RBA_REG_MSC0_DSC_DSDIS_POS                                         RBA_REG_MSC_UL(15)
#define RBA_REG_MSC0_DSC_DSDIS_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DSC_NBC (rw) */
#define RBA_REG_MSC0_DSC_NBC_POS                                           RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_DSC_NBC_LEN                                           RBA_REG_MSC_UL(6)

/* RBA_REG_MSC0_DSC_PPD (rw) */
#define RBA_REG_MSC0_DSC_PPD_POS                                           RBA_REG_MSC_UL(24)
#define RBA_REG_MSC0_DSC_PPD_LEN                                           RBA_REG_MSC_UL(5)

/* RBA_REG_MSC0_DSS_PFC (rh) */
#define RBA_REG_MSC0_DSS_PFC_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_DSS_PFC_LEN                                           RBA_REG_MSC_UL(4)

/* RBA_REG_MSC0_DSS_NPTF (rw) */
#define RBA_REG_MSC0_DSS_NPTF_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_DSS_NPTF_LEN                                          RBA_REG_MSC_UL(4)

/* RBA_REG_MSC0_DSS_DC (rh) */
#define RBA_REG_MSC0_DSS_DC_POS                                            RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_DSS_DC_LEN                                            RBA_REG_MSC_UL(7)

/* RBA_REG_MSC0_DSS_DFA (rh) */
#define RBA_REG_MSC0_DSS_DFA_POS                                           RBA_REG_MSC_UL(24)
#define RBA_REG_MSC0_DSS_DFA_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DSS_CFA (rh) */
#define RBA_REG_MSC0_DSS_CFA_POS                                           RBA_REG_MSC_UL(25)
#define RBA_REG_MSC0_DSS_CFA_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DD_DDL (rw) */
#define RBA_REG_MSC0_DD_DDL_POS                                            RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_DD_DDL_LEN                                            RBA_REG_MSC_UL(16)

/* RBA_REG_MSC0_DD_DDH (rw) */
#define RBA_REG_MSC0_DD_DDH_POS                                            RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_DD_DDH_LEN                                            RBA_REG_MSC_UL(16)

/* RBA_REG_MSC0_DC_DCL (rw) */
#define RBA_REG_MSC0_DC_DCL_POS                                            RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_DC_DCL_LEN                                            RBA_REG_MSC_UL(16)

/* RBA_REG_MSC0_DC_DCH (rw) */
#define RBA_REG_MSC0_DC_DCH_POS                                            RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_DC_DCH_LEN                                            RBA_REG_MSC_UL(16)

/* RBA_REG_MSC0_DSDSL_SL0 (rw) */
#define RBA_REG_MSC0_DSDSL_SL0_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_DSDSL_SL0_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL1 (rw) */
#define RBA_REG_MSC0_DSDSL_SL1_POS                                         RBA_REG_MSC_UL(2)
#define RBA_REG_MSC0_DSDSL_SL1_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL2 (rw) */
#define RBA_REG_MSC0_DSDSL_SL2_POS                                         RBA_REG_MSC_UL(4)
#define RBA_REG_MSC0_DSDSL_SL2_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL3 (rw) */
#define RBA_REG_MSC0_DSDSL_SL3_POS                                         RBA_REG_MSC_UL(6)
#define RBA_REG_MSC0_DSDSL_SL3_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL4 (rw) */
#define RBA_REG_MSC0_DSDSL_SL4_POS                                         RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_DSDSL_SL4_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL5 (rw) */
#define RBA_REG_MSC0_DSDSL_SL5_POS                                         RBA_REG_MSC_UL(10)
#define RBA_REG_MSC0_DSDSL_SL5_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL6 (rw) */
#define RBA_REG_MSC0_DSDSL_SL6_POS                                         RBA_REG_MSC_UL(12)
#define RBA_REG_MSC0_DSDSL_SL6_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL7 (rw) */
#define RBA_REG_MSC0_DSDSL_SL7_POS                                         RBA_REG_MSC_UL(14)
#define RBA_REG_MSC0_DSDSL_SL7_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL8 (rw) */
#define RBA_REG_MSC0_DSDSL_SL8_POS                                         RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_DSDSL_SL8_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL9 (rw) */
#define RBA_REG_MSC0_DSDSL_SL9_POS                                         RBA_REG_MSC_UL(18)
#define RBA_REG_MSC0_DSDSL_SL9_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL10 (rw) */
#define RBA_REG_MSC0_DSDSL_SL10_POS                                        RBA_REG_MSC_UL(20)
#define RBA_REG_MSC0_DSDSL_SL10_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL11 (rw) */
#define RBA_REG_MSC0_DSDSL_SL11_POS                                        RBA_REG_MSC_UL(22)
#define RBA_REG_MSC0_DSDSL_SL11_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL12 (rw) */
#define RBA_REG_MSC0_DSDSL_SL12_POS                                        RBA_REG_MSC_UL(24)
#define RBA_REG_MSC0_DSDSL_SL12_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL13 (rw) */
#define RBA_REG_MSC0_DSDSL_SL13_POS                                        RBA_REG_MSC_UL(26)
#define RBA_REG_MSC0_DSDSL_SL13_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL14 (rw) */
#define RBA_REG_MSC0_DSDSL_SL14_POS                                        RBA_REG_MSC_UL(28)
#define RBA_REG_MSC0_DSDSL_SL14_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL15 (rw) */
#define RBA_REG_MSC0_DSDSL_SL15_POS                                        RBA_REG_MSC_UL(30)
#define RBA_REG_MSC0_DSDSL_SL15_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH0 (rw) */
#define RBA_REG_MSC0_DSDSH_SH0_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_DSDSH_SH0_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH1 (rw) */
#define RBA_REG_MSC0_DSDSH_SH1_POS                                         RBA_REG_MSC_UL(2)
#define RBA_REG_MSC0_DSDSH_SH1_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH2 (rw) */
#define RBA_REG_MSC0_DSDSH_SH2_POS                                         RBA_REG_MSC_UL(4)
#define RBA_REG_MSC0_DSDSH_SH2_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH3 (rw) */
#define RBA_REG_MSC0_DSDSH_SH3_POS                                         RBA_REG_MSC_UL(6)
#define RBA_REG_MSC0_DSDSH_SH3_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH4 (rw) */
#define RBA_REG_MSC0_DSDSH_SH4_POS                                         RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_DSDSH_SH4_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH5 (rw) */
#define RBA_REG_MSC0_DSDSH_SH5_POS                                         RBA_REG_MSC_UL(10)
#define RBA_REG_MSC0_DSDSH_SH5_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH6 (rw) */
#define RBA_REG_MSC0_DSDSH_SH6_POS                                         RBA_REG_MSC_UL(12)
#define RBA_REG_MSC0_DSDSH_SH6_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH7 (rw) */
#define RBA_REG_MSC0_DSDSH_SH7_POS                                         RBA_REG_MSC_UL(14)
#define RBA_REG_MSC0_DSDSH_SH7_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH8 (rw) */
#define RBA_REG_MSC0_DSDSH_SH8_POS                                         RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_DSDSH_SH8_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH9 (rw) */
#define RBA_REG_MSC0_DSDSH_SH9_POS                                         RBA_REG_MSC_UL(18)
#define RBA_REG_MSC0_DSDSH_SH9_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH10 (rw) */
#define RBA_REG_MSC0_DSDSH_SH10_POS                                        RBA_REG_MSC_UL(20)
#define RBA_REG_MSC0_DSDSH_SH10_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH11 (rw) */
#define RBA_REG_MSC0_DSDSH_SH11_POS                                        RBA_REG_MSC_UL(22)
#define RBA_REG_MSC0_DSDSH_SH11_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH12 (rw) */
#define RBA_REG_MSC0_DSDSH_SH12_POS                                        RBA_REG_MSC_UL(24)
#define RBA_REG_MSC0_DSDSH_SH12_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH13 (rw) */
#define RBA_REG_MSC0_DSDSH_SH13_POS                                        RBA_REG_MSC_UL(26)
#define RBA_REG_MSC0_DSDSH_SH13_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH14 (rw) */
#define RBA_REG_MSC0_DSDSH_SH14_POS                                        RBA_REG_MSC_UL(28)
#define RBA_REG_MSC0_DSDSH_SH14_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH15 (rw) */
#define RBA_REG_MSC0_DSDSH_SH15_POS                                        RBA_REG_MSC_UL(30)
#define RBA_REG_MSC0_DSDSH_SH15_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_ESR_ENL0 (rw) */
#define RBA_REG_MSC0_ESR_ENL0_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_ESR_ENL0_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL1 (rw) */
#define RBA_REG_MSC0_ESR_ENL1_POS                                          RBA_REG_MSC_UL(1)
#define RBA_REG_MSC0_ESR_ENL1_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL2 (rw) */
#define RBA_REG_MSC0_ESR_ENL2_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC0_ESR_ENL2_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL3 (rw) */
#define RBA_REG_MSC0_ESR_ENL3_POS                                          RBA_REG_MSC_UL(3)
#define RBA_REG_MSC0_ESR_ENL3_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL4 (rw) */
#define RBA_REG_MSC0_ESR_ENL4_POS                                          RBA_REG_MSC_UL(4)
#define RBA_REG_MSC0_ESR_ENL4_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL5 (rw) */
#define RBA_REG_MSC0_ESR_ENL5_POS                                          RBA_REG_MSC_UL(5)
#define RBA_REG_MSC0_ESR_ENL5_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL6 (rw) */
#define RBA_REG_MSC0_ESR_ENL6_POS                                          RBA_REG_MSC_UL(6)
#define RBA_REG_MSC0_ESR_ENL6_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL7 (rw) */
#define RBA_REG_MSC0_ESR_ENL7_POS                                          RBA_REG_MSC_UL(7)
#define RBA_REG_MSC0_ESR_ENL7_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL8 (rw) */
#define RBA_REG_MSC0_ESR_ENL8_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_ESR_ENL8_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL9 (rw) */
#define RBA_REG_MSC0_ESR_ENL9_POS                                          RBA_REG_MSC_UL(9)
#define RBA_REG_MSC0_ESR_ENL9_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL10 (rw) */
#define RBA_REG_MSC0_ESR_ENL10_POS                                         RBA_REG_MSC_UL(10)
#define RBA_REG_MSC0_ESR_ENL10_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL11 (rw) */
#define RBA_REG_MSC0_ESR_ENL11_POS                                         RBA_REG_MSC_UL(11)
#define RBA_REG_MSC0_ESR_ENL11_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL12 (rw) */
#define RBA_REG_MSC0_ESR_ENL12_POS                                         RBA_REG_MSC_UL(12)
#define RBA_REG_MSC0_ESR_ENL12_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL13 (rw) */
#define RBA_REG_MSC0_ESR_ENL13_POS                                         RBA_REG_MSC_UL(13)
#define RBA_REG_MSC0_ESR_ENL13_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL14 (rw) */
#define RBA_REG_MSC0_ESR_ENL14_POS                                         RBA_REG_MSC_UL(14)
#define RBA_REG_MSC0_ESR_ENL14_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL15 (rw) */
#define RBA_REG_MSC0_ESR_ENL15_POS                                         RBA_REG_MSC_UL(15)
#define RBA_REG_MSC0_ESR_ENL15_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH0 (rw) */
#define RBA_REG_MSC0_ESR_ENH0_POS                                          RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_ESR_ENH0_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH1 (rw) */
#define RBA_REG_MSC0_ESR_ENH1_POS                                          RBA_REG_MSC_UL(17)
#define RBA_REG_MSC0_ESR_ENH1_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH2 (rw) */
#define RBA_REG_MSC0_ESR_ENH2_POS                                          RBA_REG_MSC_UL(18)
#define RBA_REG_MSC0_ESR_ENH2_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH3 (rw) */
#define RBA_REG_MSC0_ESR_ENH3_POS                                          RBA_REG_MSC_UL(19)
#define RBA_REG_MSC0_ESR_ENH3_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH4 (rw) */
#define RBA_REG_MSC0_ESR_ENH4_POS                                          RBA_REG_MSC_UL(20)
#define RBA_REG_MSC0_ESR_ENH4_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH5 (rw) */
#define RBA_REG_MSC0_ESR_ENH5_POS                                          RBA_REG_MSC_UL(21)
#define RBA_REG_MSC0_ESR_ENH5_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH6 (rw) */
#define RBA_REG_MSC0_ESR_ENH6_POS                                          RBA_REG_MSC_UL(22)
#define RBA_REG_MSC0_ESR_ENH6_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH7 (rw) */
#define RBA_REG_MSC0_ESR_ENH7_POS                                          RBA_REG_MSC_UL(23)
#define RBA_REG_MSC0_ESR_ENH7_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH8 (rw) */
#define RBA_REG_MSC0_ESR_ENH8_POS                                          RBA_REG_MSC_UL(24)
#define RBA_REG_MSC0_ESR_ENH8_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH9 (rw) */
#define RBA_REG_MSC0_ESR_ENH9_POS                                          RBA_REG_MSC_UL(25)
#define RBA_REG_MSC0_ESR_ENH9_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH10 (rw) */
#define RBA_REG_MSC0_ESR_ENH10_POS                                         RBA_REG_MSC_UL(26)
#define RBA_REG_MSC0_ESR_ENH10_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH11 (rw) */
#define RBA_REG_MSC0_ESR_ENH11_POS                                         RBA_REG_MSC_UL(27)
#define RBA_REG_MSC0_ESR_ENH11_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH12 (rw) */
#define RBA_REG_MSC0_ESR_ENH12_POS                                         RBA_REG_MSC_UL(28)
#define RBA_REG_MSC0_ESR_ENH12_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH13 (rw) */
#define RBA_REG_MSC0_ESR_ENH13_POS                                         RBA_REG_MSC_UL(29)
#define RBA_REG_MSC0_ESR_ENH13_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH14 (rw) */
#define RBA_REG_MSC0_ESR_ENH14_POS                                         RBA_REG_MSC_UL(30)
#define RBA_REG_MSC0_ESR_ENH14_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH15 (rw) */
#define RBA_REG_MSC0_ESR_ENH15_POS                                         RBA_REG_MSC_UL(31)
#define RBA_REG_MSC0_ESR_ENH15_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_UDx_DATA (rh) */
#define RBA_REG_MSC0_UDx_DATA_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_UDx_DATA_LEN                                          RBA_REG_MSC_UL(8)

/* RBA_REG_MSC0_UDx_V (rh) */
#define RBA_REG_MSC0_UDx_V_POS                                             RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_UDx_V_LEN                                             RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_UDx_P (rh) */
#define RBA_REG_MSC0_UDx_P_POS                                             RBA_REG_MSC_UL(17)
#define RBA_REG_MSC0_UDx_P_LEN                                             RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_UDx_C (w) */
#define RBA_REG_MSC0_UDx_C_POS                                             RBA_REG_MSC_UL(18)
#define RBA_REG_MSC0_UDx_C_LEN                                             RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_UDx_LABF (rh) */
#define RBA_REG_MSC0_UDx_LABF_POS                                          RBA_REG_MSC_UL(19)
#define RBA_REG_MSC0_UDx_LABF_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_UDx_IPF (rh) */
#define RBA_REG_MSC0_UDx_IPF_POS                                           RBA_REG_MSC_UL(21)
#define RBA_REG_MSC0_UDx_IPF_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_UDx_PERR (rh) */
#define RBA_REG_MSC0_UDx_PERR_POS                                          RBA_REG_MSC_UL(22)
#define RBA_REG_MSC0_UDx_PERR_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ICR_EDIP (rw) */
#define RBA_REG_MSC0_ICR_EDIP_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_ICR_EDIP_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_ICR_EDIE (rw) */
#define RBA_REG_MSC0_ICR_EDIE_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC0_ICR_EDIE_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_ICR_ECIP (rw) */
#define RBA_REG_MSC0_ICR_ECIP_POS                                          RBA_REG_MSC_UL(4)
#define RBA_REG_MSC0_ICR_ECIP_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_ICR_ECIE (rw) */
#define RBA_REG_MSC0_ICR_ECIE_POS                                          RBA_REG_MSC_UL(7)
#define RBA_REG_MSC0_ICR_ECIE_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ICR_TFIP (rw) */
#define RBA_REG_MSC0_ICR_TFIP_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_ICR_TFIP_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_ICR_TFIE (rw) */
#define RBA_REG_MSC0_ICR_TFIE_POS                                          RBA_REG_MSC_UL(11)
#define RBA_REG_MSC0_ICR_TFIE_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ICR_RDIP (rw) */
#define RBA_REG_MSC0_ICR_RDIP_POS                                          RBA_REG_MSC_UL(12)
#define RBA_REG_MSC0_ICR_RDIP_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_ICR_RDIE (rw) */
#define RBA_REG_MSC0_ICR_RDIE_POS                                          RBA_REG_MSC_UL(14)
#define RBA_REG_MSC0_ICR_RDIE_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_ISR_DEDI (rh) */
#define RBA_REG_MSC0_ISR_DEDI_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_ISR_DEDI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISR_DECI (rh) */
#define RBA_REG_MSC0_ISR_DECI_POS                                          RBA_REG_MSC_UL(1)
#define RBA_REG_MSC0_ISR_DECI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISR_DTFI (rh) */
#define RBA_REG_MSC0_ISR_DTFI_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC0_ISR_DTFI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISR_URDI (rh) */
#define RBA_REG_MSC0_ISR_URDI_POS                                          RBA_REG_MSC_UL(3)
#define RBA_REG_MSC0_ISR_URDI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_CDEDI (w) */
#define RBA_REG_MSC0_ISC_CDEDI_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_ISC_CDEDI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_CDECI (w) */
#define RBA_REG_MSC0_ISC_CDECI_POS                                         RBA_REG_MSC_UL(1)
#define RBA_REG_MSC0_ISC_CDECI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_CDTFI (w) */
#define RBA_REG_MSC0_ISC_CDTFI_POS                                         RBA_REG_MSC_UL(2)
#define RBA_REG_MSC0_ISC_CDTFI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_CURDI (w) */
#define RBA_REG_MSC0_ISC_CURDI_POS                                         RBA_REG_MSC_UL(3)
#define RBA_REG_MSC0_ISC_CURDI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_CDP (w) */
#define RBA_REG_MSC0_ISC_CDP_POS                                           RBA_REG_MSC_UL(4)
#define RBA_REG_MSC0_ISC_CDP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_CCP (w) */
#define RBA_REG_MSC0_ISC_CCP_POS                                           RBA_REG_MSC_UL(5)
#define RBA_REG_MSC0_ISC_CCP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_CDDIS (w) */
#define RBA_REG_MSC0_ISC_CDDIS_POS                                         RBA_REG_MSC_UL(6)
#define RBA_REG_MSC0_ISC_CDDIS_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_SDEDI (w) */
#define RBA_REG_MSC0_ISC_SDEDI_POS                                         RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_ISC_SDEDI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_SDECI (w) */
#define RBA_REG_MSC0_ISC_SDECI_POS                                         RBA_REG_MSC_UL(17)
#define RBA_REG_MSC0_ISC_SDECI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_SDTFI (w) */
#define RBA_REG_MSC0_ISC_SDTFI_POS                                         RBA_REG_MSC_UL(18)
#define RBA_REG_MSC0_ISC_SDTFI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_SURDI (w) */
#define RBA_REG_MSC0_ISC_SURDI_POS                                         RBA_REG_MSC_UL(19)
#define RBA_REG_MSC0_ISC_SURDI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_SDP (w) */
#define RBA_REG_MSC0_ISC_SDP_POS                                           RBA_REG_MSC_UL(20)
#define RBA_REG_MSC0_ISC_SDP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_SCP (w) */
#define RBA_REG_MSC0_ISC_SCP_POS                                           RBA_REG_MSC_UL(21)
#define RBA_REG_MSC0_ISC_SCP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_SDDIS (w) */
#define RBA_REG_MSC0_ISC_SDDIS_POS                                         RBA_REG_MSC_UL(22)
#define RBA_REG_MSC0_ISC_SDDIS_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_OCR_CLP (rw) */
#define RBA_REG_MSC0_OCR_CLP_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_OCR_CLP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_OCR_SLP (rw) */
#define RBA_REG_MSC0_OCR_SLP_POS                                           RBA_REG_MSC_UL(1)
#define RBA_REG_MSC0_OCR_SLP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_OCR_CSLP (rw) */
#define RBA_REG_MSC0_OCR_CSLP_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC0_OCR_CSLP_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_OCR_ILP (rw) */
#define RBA_REG_MSC0_OCR_ILP_POS                                           RBA_REG_MSC_UL(3)
#define RBA_REG_MSC0_OCR_ILP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_OCR_CLKCTRL (rw) */
#define RBA_REG_MSC0_OCR_CLKCTRL_POS                                       RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_OCR_CLKCTRL_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_OCR_CSL (rw) */
#define RBA_REG_MSC0_OCR_CSL_POS                                           RBA_REG_MSC_UL(9)
#define RBA_REG_MSC0_OCR_CSL_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_OCR_CSH (rw) */
#define RBA_REG_MSC0_OCR_CSH_POS                                           RBA_REG_MSC_UL(11)
#define RBA_REG_MSC0_OCR_CSH_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_OCR_CSC (rw) */
#define RBA_REG_MSC0_OCR_CSC_POS                                           RBA_REG_MSC_UL(13)
#define RBA_REG_MSC0_OCR_CSC_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_OCR_SDISEL (rw) */
#define RBA_REG_MSC0_OCR_SDISEL_POS                                        RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_OCR_SDISEL_LEN                                        RBA_REG_MSC_UL(3)

/* RBA_REG_MSC0_DSCE_CCF (rh) */
#define RBA_REG_MSC0_DSCE_CCF_POS                                          RBA_REG_MSC_UL(15)
#define RBA_REG_MSC0_DSCE_CCF_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DSCE_INJENP0 (rw) */
#define RBA_REG_MSC0_DSCE_INJENP0_POS                                      RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_DSCE_INJENP0_LEN                                      RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DSCE_INJPOSP0 (rw) */
#define RBA_REG_MSC0_DSCE_INJPOSP0_POS                                     RBA_REG_MSC_UL(17)
#define RBA_REG_MSC0_DSCE_INJPOSP0_LEN                                     RBA_REG_MSC_UL(5)

/* RBA_REG_MSC0_DSCE_INJENP1 (rw) */
#define RBA_REG_MSC0_DSCE_INJENP1_POS                                      RBA_REG_MSC_UL(24)
#define RBA_REG_MSC0_DSCE_INJENP1_LEN                                      RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DSCE_INJPOSP1 (rw) */
#define RBA_REG_MSC0_DSCE_INJPOSP1_POS                                     RBA_REG_MSC_UL(25)
#define RBA_REG_MSC0_DSCE_INJPOSP1_LEN                                     RBA_REG_MSC_UL(5)

/* RBA_REG_MSC0_DSCE_CDCM (rw) */
#define RBA_REG_MSC0_DSCE_CDCM_POS                                         RBA_REG_MSC_UL(31)
#define RBA_REG_MSC0_DSCE_CDCM_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_USCE_USTOPRE (rw) */
#define RBA_REG_MSC0_USCE_USTOPRE_POS                                      RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_USCE_USTOPRE_LEN                                      RBA_REG_MSC_UL(4)

/* RBA_REG_MSC0_USCE_USTOVAL (rw) */
#define RBA_REG_MSC0_USCE_USTOVAL_POS                                      RBA_REG_MSC_UL(4)
#define RBA_REG_MSC0_USCE_USTOVAL_LEN                                      RBA_REG_MSC_UL(4)

/* RBA_REG_MSC0_USCE_USTOEN (rw) */
#define RBA_REG_MSC0_USCE_USTOEN_POS                                       RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_USCE_USTOEN_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_USCE_USTF (rh) */
#define RBA_REG_MSC0_USCE_USTF_POS                                         RBA_REG_MSC_UL(9)
#define RBA_REG_MSC0_USCE_USTF_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_USCE_USTC (w) */
#define RBA_REG_MSC0_USCE_USTC_POS                                         RBA_REG_MSC_UL(10)
#define RBA_REG_MSC0_USCE_USTC_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_USCE_USTS (w) */
#define RBA_REG_MSC0_USCE_USTS_POS                                         RBA_REG_MSC_UL(11)
#define RBA_REG_MSC0_USCE_USTS_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_USCE_USTOIP (rw) */
#define RBA_REG_MSC0_USCE_USTOIP_POS                                       RBA_REG_MSC_UL(14)
#define RBA_REG_MSC0_USCE_USTOIP_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_OCS_TGS (rw) */
#define RBA_REG_MSC0_OCS_TGS_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_OCS_TGS_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_OCS_TGB (rw) */
#define RBA_REG_MSC0_OCS_TGB_POS                                           RBA_REG_MSC_UL(2)
#define RBA_REG_MSC0_OCS_TGB_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_OCS_TG_P (w) */
#define RBA_REG_MSC0_OCS_TG_P_POS                                          RBA_REG_MSC_UL(3)
#define RBA_REG_MSC0_OCS_TG_P_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_OCS_SUS (rw) */
#define RBA_REG_MSC0_OCS_SUS_POS                                           RBA_REG_MSC_UL(24)
#define RBA_REG_MSC0_OCS_SUS_LEN                                           RBA_REG_MSC_UL(4)

/* RBA_REG_MSC0_OCS_SUS_P (w) */
#define RBA_REG_MSC0_OCS_SUS_P_POS                                         RBA_REG_MSC_UL(28)
#define RBA_REG_MSC0_OCS_SUS_P_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_OCS_SUSSTA (rh) */
#define RBA_REG_MSC0_OCS_SUSSTA_POS                                        RBA_REG_MSC_UL(29)
#define RBA_REG_MSC0_OCS_SUSSTA_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_KRSTCLR_CLR (w) */
#define RBA_REG_MSC0_KRSTCLR_CLR_POS                                       RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_KRSTCLR_CLR_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_KRST1_RST (rwh) */
#define RBA_REG_MSC0_KRST1_RST_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_KRST1_RST_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_KRST0_RST (rwh) */
#define RBA_REG_MSC0_KRST0_RST_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_KRST0_RST_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_KRST0_RSTSTAT (rh) */
#define RBA_REG_MSC0_KRST0_RSTSTAT_POS                                     RBA_REG_MSC_UL(1)
#define RBA_REG_MSC0_KRST0_RSTSTAT_LEN                                     RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN0 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN0_POS                                        RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_ACCEN0_EN0_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN1 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN1_POS                                        RBA_REG_MSC_UL(1)
#define RBA_REG_MSC0_ACCEN0_EN1_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN2 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN2_POS                                        RBA_REG_MSC_UL(2)
#define RBA_REG_MSC0_ACCEN0_EN2_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN3 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN3_POS                                        RBA_REG_MSC_UL(3)
#define RBA_REG_MSC0_ACCEN0_EN3_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN4 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN4_POS                                        RBA_REG_MSC_UL(4)
#define RBA_REG_MSC0_ACCEN0_EN4_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN5 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN5_POS                                        RBA_REG_MSC_UL(5)
#define RBA_REG_MSC0_ACCEN0_EN5_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN6 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN6_POS                                        RBA_REG_MSC_UL(6)
#define RBA_REG_MSC0_ACCEN0_EN6_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN7 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN7_POS                                        RBA_REG_MSC_UL(7)
#define RBA_REG_MSC0_ACCEN0_EN7_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN8 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN8_POS                                        RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_ACCEN0_EN8_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN9 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN9_POS                                        RBA_REG_MSC_UL(9)
#define RBA_REG_MSC0_ACCEN0_EN9_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN10 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN10_POS                                       RBA_REG_MSC_UL(10)
#define RBA_REG_MSC0_ACCEN0_EN10_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN11 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN11_POS                                       RBA_REG_MSC_UL(11)
#define RBA_REG_MSC0_ACCEN0_EN11_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN12 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN12_POS                                       RBA_REG_MSC_UL(12)
#define RBA_REG_MSC0_ACCEN0_EN12_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN13 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN13_POS                                       RBA_REG_MSC_UL(13)
#define RBA_REG_MSC0_ACCEN0_EN13_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN14 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN14_POS                                       RBA_REG_MSC_UL(14)
#define RBA_REG_MSC0_ACCEN0_EN14_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN15 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN15_POS                                       RBA_REG_MSC_UL(15)
#define RBA_REG_MSC0_ACCEN0_EN15_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN16 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN16_POS                                       RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_ACCEN0_EN16_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN17 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN17_POS                                       RBA_REG_MSC_UL(17)
#define RBA_REG_MSC0_ACCEN0_EN17_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN18 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN18_POS                                       RBA_REG_MSC_UL(18)
#define RBA_REG_MSC0_ACCEN0_EN18_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN19 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN19_POS                                       RBA_REG_MSC_UL(19)
#define RBA_REG_MSC0_ACCEN0_EN19_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN20 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN20_POS                                       RBA_REG_MSC_UL(20)
#define RBA_REG_MSC0_ACCEN0_EN20_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN21 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN21_POS                                       RBA_REG_MSC_UL(21)
#define RBA_REG_MSC0_ACCEN0_EN21_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN22 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN22_POS                                       RBA_REG_MSC_UL(22)
#define RBA_REG_MSC0_ACCEN0_EN22_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN23 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN23_POS                                       RBA_REG_MSC_UL(23)
#define RBA_REG_MSC0_ACCEN0_EN23_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN24 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN24_POS                                       RBA_REG_MSC_UL(24)
#define RBA_REG_MSC0_ACCEN0_EN24_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN25 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN25_POS                                       RBA_REG_MSC_UL(25)
#define RBA_REG_MSC0_ACCEN0_EN25_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN26 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN26_POS                                       RBA_REG_MSC_UL(26)
#define RBA_REG_MSC0_ACCEN0_EN26_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN27 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN27_POS                                       RBA_REG_MSC_UL(27)
#define RBA_REG_MSC0_ACCEN0_EN27_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN28 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN28_POS                                       RBA_REG_MSC_UL(28)
#define RBA_REG_MSC0_ACCEN0_EN28_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN29 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN29_POS                                       RBA_REG_MSC_UL(29)
#define RBA_REG_MSC0_ACCEN0_EN29_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN30 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN30_POS                                       RBA_REG_MSC_UL(30)
#define RBA_REG_MSC0_ACCEN0_EN30_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN31 (rw) */
#define RBA_REG_MSC0_ACCEN0_EN31_POS                                       RBA_REG_MSC_UL(31)
#define RBA_REG_MSC0_ACCEN0_EN31_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_CLC_DISR (rw) */
#define RBA_REG_MSC1_CLC_DISR_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_CLC_DISR_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_CLC_DISS (rh) */
#define RBA_REG_MSC1_CLC_DISS_POS                                          RBA_REG_MSC_UL(1)
#define RBA_REG_MSC1_CLC_DISS_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_CLC_EDIS (rw) */
#define RBA_REG_MSC1_CLC_EDIS_POS                                          RBA_REG_MSC_UL(3)
#define RBA_REG_MSC1_CLC_EDIS_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ID_MODREV (r) */
#define RBA_REG_MSC1_ID_MODREV_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_ID_MODREV_LEN                                         RBA_REG_MSC_UL(8)

/* RBA_REG_MSC1_ID_MODTYPE (r) */
#define RBA_REG_MSC1_ID_MODTYPE_POS                                        RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_ID_MODTYPE_LEN                                        RBA_REG_MSC_UL(8)

/* RBA_REG_MSC1_ID_MODNUM (r) */
#define RBA_REG_MSC1_ID_MODNUMBER_POS                                      RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_ID_MODNUMBER_LEN                                      RBA_REG_MSC_UL(16)

/* RBA_REG_MSC1_FDR_STEP (rw) */
#define RBA_REG_MSC1_FDR_STEP_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_FDR_STEP_LEN                                          RBA_REG_MSC_UL(10)

/* RBA_REG_MSC1_FDR_SM (rw) */
#define RBA_REG_MSC1_FDR_SM_POS                                            RBA_REG_MSC_UL(11)
#define RBA_REG_MSC1_FDR_SM_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_FDR_SC (rw) */
#define RBA_REG_MSC1_FDR_SC_POS                                            RBA_REG_MSC_UL(12)
#define RBA_REG_MSC1_FDR_SC_LEN                                            RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_FDR_DM (rw) */
#define RBA_REG_MSC1_FDR_DM_POS                                            RBA_REG_MSC_UL(14)
#define RBA_REG_MSC1_FDR_DM_LEN                                            RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_FDR_RESULT (rh) */
#define RBA_REG_MSC1_FDR_RESULT_POS                                        RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_FDR_RESULT_LEN                                        RBA_REG_MSC_UL(10)

/* RBA_REG_MSC1_FDR_SUSACK (rh) */
#define RBA_REG_MSC1_FDR_SUSACK_POS                                        RBA_REG_MSC_UL(28)
#define RBA_REG_MSC1_FDR_SUSACK_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_FDR_SUSREQ (rh) */
#define RBA_REG_MSC1_FDR_SUSREQ_POS                                        RBA_REG_MSC_UL(29)
#define RBA_REG_MSC1_FDR_SUSREQ_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_FDR_ENHW (rw) */
#define RBA_REG_MSC1_FDR_ENHW_POS                                          RBA_REG_MSC_UL(30)
#define RBA_REG_MSC1_FDR_ENHW_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_FDR_DISCLK (rwh) */
#define RBA_REG_MSC1_FDR_DISCLK_POS                                        RBA_REG_MSC_UL(31)
#define RBA_REG_MSC1_FDR_DISCLK_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_USR_UFT (rw) */
#define RBA_REG_MSC1_USR_UFT_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_USR_UFT_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_USR_URR (rw) */
#define RBA_REG_MSC1_USR_URR_POS                                           RBA_REG_MSC_UL(1)
#define RBA_REG_MSC1_USR_URR_LEN                                           RBA_REG_MSC_UL(3)

/* RBA_REG_MSC1_USR_PCTR (rw) */
#define RBA_REG_MSC1_USR_PCTR_POS                                          RBA_REG_MSC_UL(4)
#define RBA_REG_MSC1_USR_PCTR_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_USR_SRDC (rw) */
#define RBA_REG_MSC1_USR_SRDC_POS                                          RBA_REG_MSC_UL(5)
#define RBA_REG_MSC1_USR_SRDC_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_USR_UC (rh) */
#define RBA_REG_MSC1_USR_UC_POS                                            RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_USR_UC_LEN                                            RBA_REG_MSC_UL(5)

/* RBA_REG_MSC1_DSC_TM (rw) */
#define RBA_REG_MSC1_DSC_TM_POS                                            RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_DSC_TM_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DSC_CP (rh) */
#define RBA_REG_MSC1_DSC_CP_POS                                            RBA_REG_MSC_UL(1)
#define RBA_REG_MSC1_DSC_CP_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DSC_DP (rh) */
#define RBA_REG_MSC1_DSC_DP_POS                                            RBA_REG_MSC_UL(2)
#define RBA_REG_MSC1_DSC_DP_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DSC_NDBL (rw) */
#define RBA_REG_MSC1_DSC_NDBL_POS                                          RBA_REG_MSC_UL(3)
#define RBA_REG_MSC1_DSC_NDBL_LEN                                          RBA_REG_MSC_UL(5)

/* RBA_REG_MSC1_DSC_NDBH (rw) */
#define RBA_REG_MSC1_DSC_NDBH_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_DSC_NDBH_LEN                                          RBA_REG_MSC_UL(5)

/* RBA_REG_MSC1_DSC_ENSELL (rw) */
#define RBA_REG_MSC1_DSC_ENSELL_POS                                        RBA_REG_MSC_UL(13)
#define RBA_REG_MSC1_DSC_ENSELL_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DSC_ENSELH (rw) */
#define RBA_REG_MSC1_DSC_ENSELH_POS                                        RBA_REG_MSC_UL(14)
#define RBA_REG_MSC1_DSC_ENSELH_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DSC_DSDIS (rh) */
#define RBA_REG_MSC1_DSC_DSDIS_POS                                         RBA_REG_MSC_UL(15)
#define RBA_REG_MSC1_DSC_DSDIS_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DSC_NBC (rw) */
#define RBA_REG_MSC1_DSC_NBC_POS                                           RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_DSC_NBC_LEN                                           RBA_REG_MSC_UL(6)

/* RBA_REG_MSC1_DSC_PPD (rw) */
#define RBA_REG_MSC1_DSC_PPD_POS                                           RBA_REG_MSC_UL(24)
#define RBA_REG_MSC1_DSC_PPD_LEN                                           RBA_REG_MSC_UL(5)

/* RBA_REG_MSC1_DSS_PFC (rh) */
#define RBA_REG_MSC1_DSS_PFC_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_DSS_PFC_LEN                                           RBA_REG_MSC_UL(4)

/* RBA_REG_MSC1_DSS_NPTF (rw) */
#define RBA_REG_MSC1_DSS_NPTF_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_DSS_NPTF_LEN                                          RBA_REG_MSC_UL(4)

/* RBA_REG_MSC1_DSS_DC (rh) */
#define RBA_REG_MSC1_DSS_DC_POS                                            RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_DSS_DC_LEN                                            RBA_REG_MSC_UL(7)

/* RBA_REG_MSC1_DSS_DFA (rh) */
#define RBA_REG_MSC1_DSS_DFA_POS                                           RBA_REG_MSC_UL(24)
#define RBA_REG_MSC1_DSS_DFA_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DSS_CFA (rh) */
#define RBA_REG_MSC1_DSS_CFA_POS                                           RBA_REG_MSC_UL(25)
#define RBA_REG_MSC1_DSS_CFA_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DD_DDL (rw) */
#define RBA_REG_MSC1_DD_DDL_POS                                            RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_DD_DDL_LEN                                            RBA_REG_MSC_UL(16)

/* RBA_REG_MSC1_DD_DDH (rw) */
#define RBA_REG_MSC1_DD_DDH_POS                                            RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_DD_DDH_LEN                                            RBA_REG_MSC_UL(16)

/* RBA_REG_MSC1_DC_DCL (rw) */
#define RBA_REG_MSC1_DC_DCL_POS                                            RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_DC_DCL_LEN                                            RBA_REG_MSC_UL(16)

/* RBA_REG_MSC1_DC_DCH (rw) */
#define RBA_REG_MSC1_DC_DCH_POS                                            RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_DC_DCH_LEN                                            RBA_REG_MSC_UL(16)

/* RBA_REG_MSC1_DSDSL_SL0 (rw) */
#define RBA_REG_MSC1_DSDSL_SL0_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_DSDSL_SL0_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL1 (rw) */
#define RBA_REG_MSC1_DSDSL_SL1_POS                                         RBA_REG_MSC_UL(2)
#define RBA_REG_MSC1_DSDSL_SL1_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL2 (rw) */
#define RBA_REG_MSC1_DSDSL_SL2_POS                                         RBA_REG_MSC_UL(4)
#define RBA_REG_MSC1_DSDSL_SL2_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL3 (rw) */
#define RBA_REG_MSC1_DSDSL_SL3_POS                                         RBA_REG_MSC_UL(6)
#define RBA_REG_MSC1_DSDSL_SL3_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL4 (rw) */
#define RBA_REG_MSC1_DSDSL_SL4_POS                                         RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_DSDSL_SL4_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL5 (rw) */
#define RBA_REG_MSC1_DSDSL_SL5_POS                                         RBA_REG_MSC_UL(10)
#define RBA_REG_MSC1_DSDSL_SL5_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL6 (rw) */
#define RBA_REG_MSC1_DSDSL_SL6_POS                                         RBA_REG_MSC_UL(12)
#define RBA_REG_MSC1_DSDSL_SL6_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL7 (rw) */
#define RBA_REG_MSC1_DSDSL_SL7_POS                                         RBA_REG_MSC_UL(14)
#define RBA_REG_MSC1_DSDSL_SL7_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL8 (rw) */
#define RBA_REG_MSC1_DSDSL_SL8_POS                                         RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_DSDSL_SL8_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL9 (rw) */
#define RBA_REG_MSC1_DSDSL_SL9_POS                                         RBA_REG_MSC_UL(18)
#define RBA_REG_MSC1_DSDSL_SL9_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL10 (rw) */
#define RBA_REG_MSC1_DSDSL_SL10_POS                                        RBA_REG_MSC_UL(20)
#define RBA_REG_MSC1_DSDSL_SL10_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL11 (rw) */
#define RBA_REG_MSC1_DSDSL_SL11_POS                                        RBA_REG_MSC_UL(22)
#define RBA_REG_MSC1_DSDSL_SL11_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL12 (rw) */
#define RBA_REG_MSC1_DSDSL_SL12_POS                                        RBA_REG_MSC_UL(24)
#define RBA_REG_MSC1_DSDSL_SL12_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL13 (rw) */
#define RBA_REG_MSC1_DSDSL_SL13_POS                                        RBA_REG_MSC_UL(26)
#define RBA_REG_MSC1_DSDSL_SL13_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL14 (rw) */
#define RBA_REG_MSC1_DSDSL_SL14_POS                                        RBA_REG_MSC_UL(28)
#define RBA_REG_MSC1_DSDSL_SL14_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL15 (rw) */
#define RBA_REG_MSC1_DSDSL_SL15_POS                                        RBA_REG_MSC_UL(30)
#define RBA_REG_MSC1_DSDSL_SL15_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH0 (rw) */
#define RBA_REG_MSC1_DSDSH_SH0_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_DSDSH_SH0_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH1 (rw) */
#define RBA_REG_MSC1_DSDSH_SH1_POS                                         RBA_REG_MSC_UL(2)
#define RBA_REG_MSC1_DSDSH_SH1_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH2 (rw) */
#define RBA_REG_MSC1_DSDSH_SH2_POS                                         RBA_REG_MSC_UL(4)
#define RBA_REG_MSC1_DSDSH_SH2_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH3 (rw) */
#define RBA_REG_MSC1_DSDSH_SH3_POS                                         RBA_REG_MSC_UL(6)
#define RBA_REG_MSC1_DSDSH_SH3_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH4 (rw) */
#define RBA_REG_MSC1_DSDSH_SH4_POS                                         RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_DSDSH_SH4_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH5 (rw) */
#define RBA_REG_MSC1_DSDSH_SH5_POS                                         RBA_REG_MSC_UL(10)
#define RBA_REG_MSC1_DSDSH_SH5_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH6 (rw) */
#define RBA_REG_MSC1_DSDSH_SH6_POS                                         RBA_REG_MSC_UL(12)
#define RBA_REG_MSC1_DSDSH_SH6_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH7 (rw) */
#define RBA_REG_MSC1_DSDSH_SH7_POS                                         RBA_REG_MSC_UL(14)
#define RBA_REG_MSC1_DSDSH_SH7_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH8 (rw) */
#define RBA_REG_MSC1_DSDSH_SH8_POS                                         RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_DSDSH_SH8_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH9 (rw) */
#define RBA_REG_MSC1_DSDSH_SH9_POS                                         RBA_REG_MSC_UL(18)
#define RBA_REG_MSC1_DSDSH_SH9_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH10 (rw) */
#define RBA_REG_MSC1_DSDSH_SH10_POS                                        RBA_REG_MSC_UL(20)
#define RBA_REG_MSC1_DSDSH_SH10_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH11 (rw) */
#define RBA_REG_MSC1_DSDSH_SH11_POS                                        RBA_REG_MSC_UL(22)
#define RBA_REG_MSC1_DSDSH_SH11_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH12 (rw) */
#define RBA_REG_MSC1_DSDSH_SH12_POS                                        RBA_REG_MSC_UL(24)
#define RBA_REG_MSC1_DSDSH_SH12_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH13 (rw) */
#define RBA_REG_MSC1_DSDSH_SH13_POS                                        RBA_REG_MSC_UL(26)
#define RBA_REG_MSC1_DSDSH_SH13_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH14 (rw) */
#define RBA_REG_MSC1_DSDSH_SH14_POS                                        RBA_REG_MSC_UL(28)
#define RBA_REG_MSC1_DSDSH_SH14_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH15 (rw) */
#define RBA_REG_MSC1_DSDSH_SH15_POS                                        RBA_REG_MSC_UL(30)
#define RBA_REG_MSC1_DSDSH_SH15_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_ESR_ENL0 (rw) */
#define RBA_REG_MSC1_ESR_ENL0_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_ESR_ENL0_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL1 (rw) */
#define RBA_REG_MSC1_ESR_ENL1_POS                                          RBA_REG_MSC_UL(1)
#define RBA_REG_MSC1_ESR_ENL1_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL2 (rw) */
#define RBA_REG_MSC1_ESR_ENL2_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC1_ESR_ENL2_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL3 (rw) */
#define RBA_REG_MSC1_ESR_ENL3_POS                                          RBA_REG_MSC_UL(3)
#define RBA_REG_MSC1_ESR_ENL3_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL4 (rw) */
#define RBA_REG_MSC1_ESR_ENL4_POS                                          RBA_REG_MSC_UL(4)
#define RBA_REG_MSC1_ESR_ENL4_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL5 (rw) */
#define RBA_REG_MSC1_ESR_ENL5_POS                                          RBA_REG_MSC_UL(5)
#define RBA_REG_MSC1_ESR_ENL5_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL6 (rw) */
#define RBA_REG_MSC1_ESR_ENL6_POS                                          RBA_REG_MSC_UL(6)
#define RBA_REG_MSC1_ESR_ENL6_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL7 (rw) */
#define RBA_REG_MSC1_ESR_ENL7_POS                                          RBA_REG_MSC_UL(7)
#define RBA_REG_MSC1_ESR_ENL7_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL8 (rw) */
#define RBA_REG_MSC1_ESR_ENL8_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_ESR_ENL8_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL9 (rw) */
#define RBA_REG_MSC1_ESR_ENL9_POS                                          RBA_REG_MSC_UL(9)
#define RBA_REG_MSC1_ESR_ENL9_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL10 (rw) */
#define RBA_REG_MSC1_ESR_ENL10_POS                                         RBA_REG_MSC_UL(10)
#define RBA_REG_MSC1_ESR_ENL10_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL11 (rw) */
#define RBA_REG_MSC1_ESR_ENL11_POS                                         RBA_REG_MSC_UL(11)
#define RBA_REG_MSC1_ESR_ENL11_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL12 (rw) */
#define RBA_REG_MSC1_ESR_ENL12_POS                                         RBA_REG_MSC_UL(12)
#define RBA_REG_MSC1_ESR_ENL12_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL13 (rw) */
#define RBA_REG_MSC1_ESR_ENL13_POS                                         RBA_REG_MSC_UL(13)
#define RBA_REG_MSC1_ESR_ENL13_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL14 (rw) */
#define RBA_REG_MSC1_ESR_ENL14_POS                                         RBA_REG_MSC_UL(14)
#define RBA_REG_MSC1_ESR_ENL14_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL15 (rw) */
#define RBA_REG_MSC1_ESR_ENL15_POS                                         RBA_REG_MSC_UL(15)
#define RBA_REG_MSC1_ESR_ENL15_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH0 (rw) */
#define RBA_REG_MSC1_ESR_ENH0_POS                                          RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_ESR_ENH0_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH1 (rw) */
#define RBA_REG_MSC1_ESR_ENH1_POS                                          RBA_REG_MSC_UL(17)
#define RBA_REG_MSC1_ESR_ENH1_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH2 (rw) */
#define RBA_REG_MSC1_ESR_ENH2_POS                                          RBA_REG_MSC_UL(18)
#define RBA_REG_MSC1_ESR_ENH2_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH3 (rw) */
#define RBA_REG_MSC1_ESR_ENH3_POS                                          RBA_REG_MSC_UL(19)
#define RBA_REG_MSC1_ESR_ENH3_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH4 (rw) */
#define RBA_REG_MSC1_ESR_ENH4_POS                                          RBA_REG_MSC_UL(20)
#define RBA_REG_MSC1_ESR_ENH4_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH5 (rw) */
#define RBA_REG_MSC1_ESR_ENH5_POS                                          RBA_REG_MSC_UL(21)
#define RBA_REG_MSC1_ESR_ENH5_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH6 (rw) */
#define RBA_REG_MSC1_ESR_ENH6_POS                                          RBA_REG_MSC_UL(22)
#define RBA_REG_MSC1_ESR_ENH6_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH7 (rw) */
#define RBA_REG_MSC1_ESR_ENH7_POS                                          RBA_REG_MSC_UL(23)
#define RBA_REG_MSC1_ESR_ENH7_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH8 (rw) */
#define RBA_REG_MSC1_ESR_ENH8_POS                                          RBA_REG_MSC_UL(24)
#define RBA_REG_MSC1_ESR_ENH8_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH9 (rw) */
#define RBA_REG_MSC1_ESR_ENH9_POS                                          RBA_REG_MSC_UL(25)
#define RBA_REG_MSC1_ESR_ENH9_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH10 (rw) */
#define RBA_REG_MSC1_ESR_ENH10_POS                                         RBA_REG_MSC_UL(26)
#define RBA_REG_MSC1_ESR_ENH10_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH11 (rw) */
#define RBA_REG_MSC1_ESR_ENH11_POS                                         RBA_REG_MSC_UL(27)
#define RBA_REG_MSC1_ESR_ENH11_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH12 (rw) */
#define RBA_REG_MSC1_ESR_ENH12_POS                                         RBA_REG_MSC_UL(28)
#define RBA_REG_MSC1_ESR_ENH12_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH13 (rw) */
#define RBA_REG_MSC1_ESR_ENH13_POS                                         RBA_REG_MSC_UL(29)
#define RBA_REG_MSC1_ESR_ENH13_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH14 (rw) */
#define RBA_REG_MSC1_ESR_ENH14_POS                                         RBA_REG_MSC_UL(30)
#define RBA_REG_MSC1_ESR_ENH14_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH15 (rw) */
#define RBA_REG_MSC1_ESR_ENH15_POS                                         RBA_REG_MSC_UL(31)
#define RBA_REG_MSC1_ESR_ENH15_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_UDx_DATA (rh) */
#define RBA_REG_MSC1_UDx_DATA_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_UDx_DATA_LEN                                          RBA_REG_MSC_UL(8)

/* RBA_REG_MSC1_UDx_V (rh) */
#define RBA_REG_MSC1_UDx_V_POS                                             RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_UDx_V_LEN                                             RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_UDx_P (rh) */
#define RBA_REG_MSC1_UDx_P_POS                                             RBA_REG_MSC_UL(17)
#define RBA_REG_MSC1_UDx_P_LEN                                             RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_UDx_C (w) */
#define RBA_REG_MSC1_UDx_C_POS                                             RBA_REG_MSC_UL(18)
#define RBA_REG_MSC1_UDx_C_LEN                                             RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_UDx_LABF (rh) */
#define RBA_REG_MSC1_UDx_LABF_POS                                          RBA_REG_MSC_UL(19)
#define RBA_REG_MSC1_UDx_LABF_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_UDx_IPF (rh) */
#define RBA_REG_MSC1_UDx_IPF_POS                                           RBA_REG_MSC_UL(21)
#define RBA_REG_MSC1_UDx_IPF_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_UDx_PERR (rh) */
#define RBA_REG_MSC1_UDx_PERR_POS                                          RBA_REG_MSC_UL(22)
#define RBA_REG_MSC1_UDx_PERR_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ICR_EDIP (rw) */
#define RBA_REG_MSC1_ICR_EDIP_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_ICR_EDIP_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_ICR_EDIE (rw) */
#define RBA_REG_MSC1_ICR_EDIE_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC1_ICR_EDIE_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_ICR_ECIP (rw) */
#define RBA_REG_MSC1_ICR_ECIP_POS                                          RBA_REG_MSC_UL(4)
#define RBA_REG_MSC1_ICR_ECIP_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_ICR_ECIE (rw) */
#define RBA_REG_MSC1_ICR_ECIE_POS                                          RBA_REG_MSC_UL(7)
#define RBA_REG_MSC1_ICR_ECIE_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ICR_TFIP (rw) */
#define RBA_REG_MSC1_ICR_TFIP_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_ICR_TFIP_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_ICR_TFIE (rw) */
#define RBA_REG_MSC1_ICR_TFIE_POS                                          RBA_REG_MSC_UL(11)
#define RBA_REG_MSC1_ICR_TFIE_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ICR_RDIP (rw) */
#define RBA_REG_MSC1_ICR_RDIP_POS                                          RBA_REG_MSC_UL(12)
#define RBA_REG_MSC1_ICR_RDIP_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_ICR_RDIE (rw) */
#define RBA_REG_MSC1_ICR_RDIE_POS                                          RBA_REG_MSC_UL(14)
#define RBA_REG_MSC1_ICR_RDIE_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_ISR_DEDI (rh) */
#define RBA_REG_MSC1_ISR_DEDI_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_ISR_DEDI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISR_DECI (rh) */
#define RBA_REG_MSC1_ISR_DECI_POS                                          RBA_REG_MSC_UL(1)
#define RBA_REG_MSC1_ISR_DECI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISR_DTFI (rh) */
#define RBA_REG_MSC1_ISR_DTFI_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC1_ISR_DTFI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISR_URDI (rh) */
#define RBA_REG_MSC1_ISR_URDI_POS                                          RBA_REG_MSC_UL(3)
#define RBA_REG_MSC1_ISR_URDI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_CDEDI (w) */
#define RBA_REG_MSC1_ISC_CDEDI_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_ISC_CDEDI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_CDECI (w) */
#define RBA_REG_MSC1_ISC_CDECI_POS                                         RBA_REG_MSC_UL(1)
#define RBA_REG_MSC1_ISC_CDECI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_CDTFI (w) */
#define RBA_REG_MSC1_ISC_CDTFI_POS                                         RBA_REG_MSC_UL(2)
#define RBA_REG_MSC1_ISC_CDTFI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_CURDI (w) */
#define RBA_REG_MSC1_ISC_CURDI_POS                                         RBA_REG_MSC_UL(3)
#define RBA_REG_MSC1_ISC_CURDI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_CDP (w) */
#define RBA_REG_MSC1_ISC_CDP_POS                                           RBA_REG_MSC_UL(4)
#define RBA_REG_MSC1_ISC_CDP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_CCP (w) */
#define RBA_REG_MSC1_ISC_CCP_POS                                           RBA_REG_MSC_UL(5)
#define RBA_REG_MSC1_ISC_CCP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_CDDIS (w) */
#define RBA_REG_MSC1_ISC_CDDIS_POS                                         RBA_REG_MSC_UL(6)
#define RBA_REG_MSC1_ISC_CDDIS_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_SDEDI (w) */
#define RBA_REG_MSC1_ISC_SDEDI_POS                                         RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_ISC_SDEDI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_SDECI (w) */
#define RBA_REG_MSC1_ISC_SDECI_POS                                         RBA_REG_MSC_UL(17)
#define RBA_REG_MSC1_ISC_SDECI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_SDTFI (w) */
#define RBA_REG_MSC1_ISC_SDTFI_POS                                         RBA_REG_MSC_UL(18)
#define RBA_REG_MSC1_ISC_SDTFI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_SURDI (w) */
#define RBA_REG_MSC1_ISC_SURDI_POS                                         RBA_REG_MSC_UL(19)
#define RBA_REG_MSC1_ISC_SURDI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_SDP (w) */
#define RBA_REG_MSC1_ISC_SDP_POS                                           RBA_REG_MSC_UL(20)
#define RBA_REG_MSC1_ISC_SDP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_SCP (w) */
#define RBA_REG_MSC1_ISC_SCP_POS                                           RBA_REG_MSC_UL(21)
#define RBA_REG_MSC1_ISC_SCP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_SDDIS (w) */
#define RBA_REG_MSC1_ISC_SDDIS_POS                                         RBA_REG_MSC_UL(22)
#define RBA_REG_MSC1_ISC_SDDIS_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_OCR_CLP (rw) */
#define RBA_REG_MSC1_OCR_CLP_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_OCR_CLP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_OCR_SLP (rw) */
#define RBA_REG_MSC1_OCR_SLP_POS                                           RBA_REG_MSC_UL(1)
#define RBA_REG_MSC1_OCR_SLP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_OCR_CSLP (rw) */
#define RBA_REG_MSC1_OCR_CSLP_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC1_OCR_CSLP_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_OCR_ILP (rw) */
#define RBA_REG_MSC1_OCR_ILP_POS                                           RBA_REG_MSC_UL(3)
#define RBA_REG_MSC1_OCR_ILP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_OCR_CLKCTRL (rw) */
#define RBA_REG_MSC1_OCR_CLKCTRL_POS                                       RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_OCR_CLKCTRL_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_OCR_CSL (rw) */
#define RBA_REG_MSC1_OCR_CSL_POS                                           RBA_REG_MSC_UL(9)
#define RBA_REG_MSC1_OCR_CSL_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_OCR_CSH (rw) */
#define RBA_REG_MSC1_OCR_CSH_POS                                           RBA_REG_MSC_UL(11)
#define RBA_REG_MSC1_OCR_CSH_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_OCR_CSC (rw) */
#define RBA_REG_MSC1_OCR_CSC_POS                                           RBA_REG_MSC_UL(13)
#define RBA_REG_MSC1_OCR_CSC_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_OCR_SDISEL (rw) */
#define RBA_REG_MSC1_OCR_SDISEL_POS                                        RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_OCR_SDISEL_LEN                                        RBA_REG_MSC_UL(3)

/* RBA_REG_MSC1_DSCE_CCF (rh) */
#define RBA_REG_MSC1_DSCE_CCF_POS                                          RBA_REG_MSC_UL(15)
#define RBA_REG_MSC1_DSCE_CCF_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DSCE_INJENP0 (rw) */
#define RBA_REG_MSC1_DSCE_INJENP0_POS                                      RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_DSCE_INJENP0_LEN                                      RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DSCE_INJPOSP0 (rw) */
#define RBA_REG_MSC1_DSCE_INJPOSP0_POS                                     RBA_REG_MSC_UL(17)
#define RBA_REG_MSC1_DSCE_INJPOSP0_LEN                                     RBA_REG_MSC_UL(5)

/* RBA_REG_MSC1_DSCE_INJENP1 (rw) */
#define RBA_REG_MSC1_DSCE_INJENP1_POS                                      RBA_REG_MSC_UL(24)
#define RBA_REG_MSC1_DSCE_INJENP1_LEN                                      RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DSCE_INJPOSP1 (rw) */
#define RBA_REG_MSC1_DSCE_INJPOSP1_POS                                     RBA_REG_MSC_UL(25)
#define RBA_REG_MSC1_DSCE_INJPOSP1_LEN                                     RBA_REG_MSC_UL(5)

/* RBA_REG_MSC1_DSCE_CDCM (rw) */
#define RBA_REG_MSC1_DSCE_CDCM_POS                                         RBA_REG_MSC_UL(31)
#define RBA_REG_MSC1_DSCE_CDCM_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_USCE_USTOPRE (rw) */
#define RBA_REG_MSC1_USCE_USTOPRE_POS                                      RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_USCE_USTOPRE_LEN                                      RBA_REG_MSC_UL(4)

/* RBA_REG_MSC1_USCE_USTOVAL (rw) */
#define RBA_REG_MSC1_USCE_USTOVAL_POS                                      RBA_REG_MSC_UL(4)
#define RBA_REG_MSC1_USCE_USTOVAL_LEN                                      RBA_REG_MSC_UL(4)

/* RBA_REG_MSC1_USCE_USTOEN (rw) */
#define RBA_REG_MSC1_USCE_USTOEN_POS                                       RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_USCE_USTOEN_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_USCE_USTF (rh) */
#define RBA_REG_MSC1_USCE_USTF_POS                                         RBA_REG_MSC_UL(9)
#define RBA_REG_MSC1_USCE_USTF_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_USCE_USTC (w) */
#define RBA_REG_MSC1_USCE_USTC_POS                                         RBA_REG_MSC_UL(10)
#define RBA_REG_MSC1_USCE_USTC_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_USCE_USTS (w) */
#define RBA_REG_MSC1_USCE_USTS_POS                                         RBA_REG_MSC_UL(11)
#define RBA_REG_MSC1_USCE_USTS_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_USCE_USTOIP (rw) */
#define RBA_REG_MSC1_USCE_USTOIP_POS                                       RBA_REG_MSC_UL(14)
#define RBA_REG_MSC1_USCE_USTOIP_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_OCS_TGS (rw) */
#define RBA_REG_MSC1_OCS_TGS_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_OCS_TGS_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_OCS_TGB (rw) */
#define RBA_REG_MSC1_OCS_TGB_POS                                           RBA_REG_MSC_UL(2)
#define RBA_REG_MSC1_OCS_TGB_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_OCS_TG_P (w) */
#define RBA_REG_MSC1_OCS_TG_P_POS                                          RBA_REG_MSC_UL(3)
#define RBA_REG_MSC1_OCS_TG_P_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_OCS_SUS (rw) */
#define RBA_REG_MSC1_OCS_SUS_POS                                           RBA_REG_MSC_UL(24)
#define RBA_REG_MSC1_OCS_SUS_LEN                                           RBA_REG_MSC_UL(4)

/* RBA_REG_MSC1_OCS_SUS_P (w) */
#define RBA_REG_MSC1_OCS_SUS_P_POS                                         RBA_REG_MSC_UL(28)
#define RBA_REG_MSC1_OCS_SUS_P_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_OCS_SUSSTA (rh) */
#define RBA_REG_MSC1_OCS_SUSSTA_POS                                        RBA_REG_MSC_UL(29)
#define RBA_REG_MSC1_OCS_SUSSTA_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_KRSTCLR_CLR (w) */
#define RBA_REG_MSC1_KRSTCLR_CLR_POS                                       RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_KRSTCLR_CLR_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_KRST1_RST (rwh) */
#define RBA_REG_MSC1_KRST1_RST_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_KRST1_RST_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_KRST0_RST (rwh) */
#define RBA_REG_MSC1_KRST0_RST_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_KRST0_RST_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_KRST0_RSTSTAT (rh) */
#define RBA_REG_MSC1_KRST0_RSTSTAT_POS                                     RBA_REG_MSC_UL(1)
#define RBA_REG_MSC1_KRST0_RSTSTAT_LEN                                     RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN0 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN0_POS                                        RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_ACCEN0_EN0_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN1 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN1_POS                                        RBA_REG_MSC_UL(1)
#define RBA_REG_MSC1_ACCEN0_EN1_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN2 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN2_POS                                        RBA_REG_MSC_UL(2)
#define RBA_REG_MSC1_ACCEN0_EN2_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN3 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN3_POS                                        RBA_REG_MSC_UL(3)
#define RBA_REG_MSC1_ACCEN0_EN3_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN4 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN4_POS                                        RBA_REG_MSC_UL(4)
#define RBA_REG_MSC1_ACCEN0_EN4_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN5 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN5_POS                                        RBA_REG_MSC_UL(5)
#define RBA_REG_MSC1_ACCEN0_EN5_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN6 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN6_POS                                        RBA_REG_MSC_UL(6)
#define RBA_REG_MSC1_ACCEN0_EN6_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN7 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN7_POS                                        RBA_REG_MSC_UL(7)
#define RBA_REG_MSC1_ACCEN0_EN7_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN8 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN8_POS                                        RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_ACCEN0_EN8_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN9 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN9_POS                                        RBA_REG_MSC_UL(9)
#define RBA_REG_MSC1_ACCEN0_EN9_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN10 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN10_POS                                       RBA_REG_MSC_UL(10)
#define RBA_REG_MSC1_ACCEN0_EN10_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN11 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN11_POS                                       RBA_REG_MSC_UL(11)
#define RBA_REG_MSC1_ACCEN0_EN11_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN12 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN12_POS                                       RBA_REG_MSC_UL(12)
#define RBA_REG_MSC1_ACCEN0_EN12_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN13 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN13_POS                                       RBA_REG_MSC_UL(13)
#define RBA_REG_MSC1_ACCEN0_EN13_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN14 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN14_POS                                       RBA_REG_MSC_UL(14)
#define RBA_REG_MSC1_ACCEN0_EN14_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN15 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN15_POS                                       RBA_REG_MSC_UL(15)
#define RBA_REG_MSC1_ACCEN0_EN15_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN16 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN16_POS                                       RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_ACCEN0_EN16_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN17 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN17_POS                                       RBA_REG_MSC_UL(17)
#define RBA_REG_MSC1_ACCEN0_EN17_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN18 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN18_POS                                       RBA_REG_MSC_UL(18)
#define RBA_REG_MSC1_ACCEN0_EN18_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN19 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN19_POS                                       RBA_REG_MSC_UL(19)
#define RBA_REG_MSC1_ACCEN0_EN19_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN20 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN20_POS                                       RBA_REG_MSC_UL(20)
#define RBA_REG_MSC1_ACCEN0_EN20_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN21 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN21_POS                                       RBA_REG_MSC_UL(21)
#define RBA_REG_MSC1_ACCEN0_EN21_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN22 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN22_POS                                       RBA_REG_MSC_UL(22)
#define RBA_REG_MSC1_ACCEN0_EN22_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN23 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN23_POS                                       RBA_REG_MSC_UL(23)
#define RBA_REG_MSC1_ACCEN0_EN23_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN24 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN24_POS                                       RBA_REG_MSC_UL(24)
#define RBA_REG_MSC1_ACCEN0_EN24_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN25 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN25_POS                                       RBA_REG_MSC_UL(25)
#define RBA_REG_MSC1_ACCEN0_EN25_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN26 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN26_POS                                       RBA_REG_MSC_UL(26)
#define RBA_REG_MSC1_ACCEN0_EN26_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN27 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN27_POS                                       RBA_REG_MSC_UL(27)
#define RBA_REG_MSC1_ACCEN0_EN27_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN28 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN28_POS                                       RBA_REG_MSC_UL(28)
#define RBA_REG_MSC1_ACCEN0_EN28_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN29 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN29_POS                                       RBA_REG_MSC_UL(29)
#define RBA_REG_MSC1_ACCEN0_EN29_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN30 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN30_POS                                       RBA_REG_MSC_UL(30)
#define RBA_REG_MSC1_ACCEN0_EN30_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN31 (rw) */
#define RBA_REG_MSC1_ACCEN0_EN31_POS                                       RBA_REG_MSC_UL(31)
#define RBA_REG_MSC1_ACCEN0_EN31_LEN                                       RBA_REG_MSC_UL(1)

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
