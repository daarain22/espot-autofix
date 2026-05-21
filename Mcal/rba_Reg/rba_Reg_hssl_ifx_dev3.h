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

#ifndef RBA_HSSL_IFX_DEV3_H
#define RBA_HSSL_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_HSSL_UL(x) x##UL

typedef struct
{
    volatile uint32 IWD;
    volatile uint32 ICON;
    volatile uint32 IRWA;
    volatile uint32 IRD;
} rba_Reg_HSSL_Ini_RdWdCt_tst;
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module HSSL on TC27xA
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 CLC;                                             //[0xF0080000] : Clock Control Register
    volatile uint32 RESERVED0[1];                                    //[0xF0080004...0xF0080007] : reserved space
    volatile uint32 ID;                                              //[0xF0080008] : Module Identification Register
    volatile uint32 CRC;                                             //[0xF008000C] : CRC Control Register
    volatile uint32 CFG;                                             //[0xF0080010] : Configuration Register
    volatile uint32 QFLAGS;                                          //[0xF0080014] : Request Flags Register
    volatile uint32 MFLAGS;                                          //[0xF0080018] : Miscellaneous Flags Register
    volatile uint32 MFLAGSSET;                                       //[0xF008001C] : Miscellaneous Flags Set Register
    volatile uint32 MFLAGSCL;                                        //[0xF0080020] : Miscellaneous Flags Clear Register
    volatile uint32 MFLAGSEN;                                        //[0xF0080024] : Flags Enable Register
    volatile uint32 SFSFLAGS;                                        //[0xF0080028] : Stream FIFOs Status Flags Register
    volatile uint32 RESERVED1[1];                                    //[0xF008002C...0xF008002F] : reserved space
    rba_Reg_HSSL_Ini_RdWdCt_tst    WDRD[4];
    volatile uint32 TCD0;                                            //[0xF0080070] : Target Current Data Register 0
    volatile uint32 TCA0;                                            //[0xF0080074] : Target Current Address Register 0
    volatile uint32 TCD1;                                            //[0xF0080078] : Target Current Data Register 1
    volatile uint32 TCA1;                                            //[0xF008007C] : Target Current Address Register 1
    volatile uint32 TCD2;                                            //[0xF0080080] : Target Current Data Register 2
    volatile uint32 TCA2;                                            //[0xF0080084] : Target Current Address Register 2
    volatile uint32 TCD3;                                            //[0xF0080088] : Target Current Data Register 3
    volatile uint32 TCA3;                                            //[0xF008008C] : Target Current Address Register 3
    volatile uint32 TSTAT;                                           //[0xF0080090] : Target Status Register
    volatile uint32 TIDADD;                                          //[0xF0080094] : Target ID Address Register
    volatile uint32 RESERVED2[2];                                    //[0xF0080098...0xF008009F] : reserved space
    volatile uint32 ISSA[2];                                         //[0xF00800A0...0xF00800A4] : Initiator Stream Start Address Register
    volatile uint32 ISCA;                                            //[0xF00800A8] : Initiator Stream Current Address Register
    volatile uint32 ISFC;                                            //[0xF00800AC] : Initiator Stream Frame Count Register
    volatile uint32 TSSA[2];                                         //[0xF00800B0...0xF00800B4] : Target Stream Start Address Register 0
    volatile uint32 TSCA;                                            //[0xF00800B8] : Target Stream Current Address Register
    volatile uint32 TSFC;                                            //[0xF00800BC] : Target Stream Frame Count Register
    volatile uint32 RESERVED3[10];                                   //[0xF00800C0...0xF00800E7] : reserved space
    volatile uint32 OCS;                                             //[0xF00800E8] : OCDS Control and Status
    volatile uint32 KRSTCLR;                                         //[0xF00800EC] : Kernel Reset Status Clear Register
    volatile uint32 KRST1;                                           //[0xF00800F0] : Kernel Reset Register 1
    volatile uint32 KRST0;                                           //[0xF00800F4] : Kernel Reset Register 0
    volatile uint32 ACCEN1;                                          //[0xF00800F8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF00800FC] : Access Enable Register 0
} rba_Reg_HSSL_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_HSSL_tst HSSL            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_HSSL_CLC_DISR (rw) */
#define RBA_REG_HSSL_CLC_DISR_POS                                          RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_CLC_DISR_LEN                                          RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_CLC_DISS (rh) */
#define RBA_REG_HSSL_CLC_DISS_POS                                          RBA_REG_HSSL_UL(1)
#define RBA_REG_HSSL_CLC_DISS_LEN                                          RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_CLC_EDIS (rw) */
#define RBA_REG_HSSL_CLC_EDIS_POS                                          RBA_REG_HSSL_UL(3)
#define RBA_REG_HSSL_CLC_EDIS_LEN                                          RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ID_MODREV (r) */
#define RBA_REG_HSSL_ID_MODREV_POS                                         RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_ID_MODREV_LEN                                         RBA_REG_HSSL_UL(8)

/* RBA_REG_HSSL_ID_MODTYPE (r) */
#define RBA_REG_HSSL_ID_MODTYPE_POS                                        RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_ID_MODTYPE_LEN                                        RBA_REG_HSSL_UL(8)

/* RBA_REG_HSSL_ID_MODNUMBER (r) */
#define RBA_REG_HSSL_ID_MODNUMBER_POS                                      RBA_REG_HSSL_UL(16)
#define RBA_REG_HSSL_ID_MODNUMBER_LEN                                      RBA_REG_HSSL_UL(16)

/* RBA_REG_HSSL_CRC_XORMASK (rw) */
#define RBA_REG_HSSL_CRC_XORMASK_POS                                       RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_CRC_XORMASK_LEN                                       RBA_REG_HSSL_UL(16)

/* RBA_REG_HSSL_CRC_XEN (rw) */
#define RBA_REG_HSSL_CRC_XEN_POS                                           RBA_REG_HSSL_UL(16)
#define RBA_REG_HSSL_CRC_XEN_LEN                                           RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_CFG_PREDIV (rw) */
#define RBA_REG_HSSL_CFG_PREDIV_POS                                        RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_CFG_PREDIV_LEN                                        RBA_REG_HSSL_UL(14)

/* RBA_REG_HSSL_CFG_SMT (rw) */
#define RBA_REG_HSSL_CFG_SMT_POS                                           RBA_REG_HSSL_UL(16)
#define RBA_REG_HSSL_CFG_SMT_LEN                                           RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_CFG_SMR (rw) */
#define RBA_REG_HSSL_CFG_SMR_POS                                           RBA_REG_HSSL_UL(17)
#define RBA_REG_HSSL_CFG_SMR_LEN                                           RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_CFG_SCM (rw) */
#define RBA_REG_HSSL_CFG_SCM_POS                                           RBA_REG_HSSL_UL(18)
#define RBA_REG_HSSL_CFG_SCM_LEN                                           RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_CFG_CCC (rw) */
#define RBA_REG_HSSL_CFG_CCC_POS                                           RBA_REG_HSSL_UL(19)
#define RBA_REG_HSSL_CFG_CCC_LEN                                           RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_QFLAGS_I (rh) */
#define RBA_REG_HSSL_QFLAGS_I_POS                                          RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_QFLAGS_I_LEN                                          RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_QFLAGS_T (rh) */
#define RBA_REG_HSSL_QFLAGS_T_POS                                          RBA_REG_HSSL_UL(4)
#define RBA_REG_HSSL_QFLAGS_T_LEN                                          RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_QFLAGS_R (rh) */
#define RBA_REG_HSSL_QFLAGS_R_POS                                          RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_QFLAGS_R_LEN                                          RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_QFLAGS_E0 (rh) */
#define RBA_REG_HSSL_QFLAGS_E0_POS                                         RBA_REG_HSSL_UL(16)
#define RBA_REG_HSSL_QFLAGS_E0_LEN                                         RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_QFLAGS_E1 (rh) */
#define RBA_REG_HSSL_QFLAGS_E1_POS                                         RBA_REG_HSSL_UL(18)
#define RBA_REG_HSSL_QFLAGS_E1_LEN                                         RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_QFLAGS_E2 (rh) */
#define RBA_REG_HSSL_QFLAGS_E2_POS                                         RBA_REG_HSSL_UL(20)
#define RBA_REG_HSSL_QFLAGS_E2_LEN                                         RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_QFLAGS_E3 (rh) */
#define RBA_REG_HSSL_QFLAGS_E3_POS                                         RBA_REG_HSSL_UL(22)
#define RBA_REG_HSSL_QFLAGS_E3_LEN                                         RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_QFLAGS_IS (rh) */
#define RBA_REG_HSSL_QFLAGS_IS_POS                                         RBA_REG_HSSL_UL(28)
#define RBA_REG_HSSL_QFLAGS_IS_LEN                                         RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_QFLAGS_RS (rh) */
#define RBA_REG_HSSL_QFLAGS_RS_POS                                         RBA_REG_HSSL_UL(29)
#define RBA_REG_HSSL_QFLAGS_RS_LEN                                         RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_QFLAGS_TS (rh) */
#define RBA_REG_HSSL_QFLAGS_TS_POS                                         RBA_REG_HSSL_UL(30)
#define RBA_REG_HSSL_QFLAGS_TS_LEN                                         RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_QFLAGS_ES (rh) */
#define RBA_REG_HSSL_QFLAGS_ES_POS                                         RBA_REG_HSSL_UL(31)
#define RBA_REG_HSSL_QFLAGS_ES_LEN                                         RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGS_NACK (rh) */
#define RBA_REG_HSSL_MFLAGS_NACK_POS                                       RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_MFLAGS_NACK_LEN                                       RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGS_TTE (rh) */
#define RBA_REG_HSSL_MFLAGS_TTE_POS                                        RBA_REG_HSSL_UL(4)
#define RBA_REG_HSSL_MFLAGS_TTE_LEN                                        RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGS_TIMEOUT (rh) */
#define RBA_REG_HSSL_MFLAGS_TIMEOUT_POS                                    RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_MFLAGS_TIMEOUT_LEN                                    RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGS_UNEXPECTED (rh) */
#define RBA_REG_HSSL_MFLAGS_UNEXPECTED_POS                                 RBA_REG_HSSL_UL(12)
#define RBA_REG_HSSL_MFLAGS_UNEXPECTED_LEN                                 RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGS_TMB (rh) */
#define RBA_REG_HSSL_MFLAGS_TMB_POS                                        RBA_REG_HSSL_UL(18)
#define RBA_REG_HSSL_MFLAGS_TMB_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGS_IMB (rh) */
#define RBA_REG_HSSL_MFLAGS_IMB_POS                                        RBA_REG_HSSL_UL(19)
#define RBA_REG_HSSL_MFLAGS_IMB_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGS_ISB (rh) */
#define RBA_REG_HSSL_MFLAGS_ISB_POS                                        RBA_REG_HSSL_UL(20)
#define RBA_REG_HSSL_MFLAGS_ISB_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGS_MAV (rh) */
#define RBA_REG_HSSL_MFLAGS_MAV_POS                                        RBA_REG_HSSL_UL(21)
#define RBA_REG_HSSL_MFLAGS_MAV_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGS_SRIE (rh) */
#define RBA_REG_HSSL_MFLAGS_SRIE_POS                                       RBA_REG_HSSL_UL(22)
#define RBA_REG_HSSL_MFLAGS_SRIE_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGS_PIE1 (rh) */
#define RBA_REG_HSSL_MFLAGS_PIE1_POS                                       RBA_REG_HSSL_UL(23)
#define RBA_REG_HSSL_MFLAGS_PIE1_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGS_PIE2 (rh) */
#define RBA_REG_HSSL_MFLAGS_PIE2_POS                                       RBA_REG_HSSL_UL(24)
#define RBA_REG_HSSL_MFLAGS_PIE2_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGS_CRCE (rh) */
#define RBA_REG_HSSL_MFLAGS_CRCE_POS                                       RBA_REG_HSSL_UL(25)
#define RBA_REG_HSSL_MFLAGS_CRCE_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGS_TSE (rh) */
#define RBA_REG_HSSL_MFLAGS_TSE_POS                                        RBA_REG_HSSL_UL(28)
#define RBA_REG_HSSL_MFLAGS_TSE_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGS_TEI (rh) */
#define RBA_REG_HSSL_MFLAGS_TEI_POS                                        RBA_REG_HSSL_UL(29)
#define RBA_REG_HSSL_MFLAGS_TEI_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGS_TEO (rh) */
#define RBA_REG_HSSL_MFLAGS_TEO_POS                                        RBA_REG_HSSL_UL(30)
#define RBA_REG_HSSL_MFLAGS_TEO_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGS_INI (rh) */
#define RBA_REG_HSSL_MFLAGS_INI_POS                                        RBA_REG_HSSL_UL(31)
#define RBA_REG_HSSL_MFLAGS_INI_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSSET_NACKS (w) */
#define RBA_REG_HSSL_MFLAGSSET_NACKS_POS                                   RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_MFLAGSSET_NACKS_LEN                                   RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGSSET_TTES (w) */
#define RBA_REG_HSSL_MFLAGSSET_TTES_POS                                    RBA_REG_HSSL_UL(4)
#define RBA_REG_HSSL_MFLAGSSET_TTES_LEN                                    RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGSSET_TIMEOUTS (w) */
#define RBA_REG_HSSL_MFLAGSSET_TIMEOUTS_POS                                RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_MFLAGSSET_TIMEOUTS_LEN                                RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGSSET_UNEXPECTEDS (w) */
#define RBA_REG_HSSL_MFLAGSSET_UNEXPECTEDS_POS                             RBA_REG_HSSL_UL(12)
#define RBA_REG_HSSL_MFLAGSSET_UNEXPECTEDS_LEN                             RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGSSET_TMBS (w) */
#define RBA_REG_HSSL_MFLAGSSET_TMBS_POS                                    RBA_REG_HSSL_UL(18)
#define RBA_REG_HSSL_MFLAGSSET_TMBS_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSSET_IMBS (w) */
#define RBA_REG_HSSL_MFLAGSSET_IMBS_POS                                    RBA_REG_HSSL_UL(19)
#define RBA_REG_HSSL_MFLAGSSET_IMBS_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSSET_ISBS (w) */
#define RBA_REG_HSSL_MFLAGSSET_ISBS_POS                                    RBA_REG_HSSL_UL(20)
#define RBA_REG_HSSL_MFLAGSSET_ISBS_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSSET_MAVS (w) */
#define RBA_REG_HSSL_MFLAGSSET_MAVS_POS                                    RBA_REG_HSSL_UL(21)
#define RBA_REG_HSSL_MFLAGSSET_MAVS_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSSET_SRIES (w) */
#define RBA_REG_HSSL_MFLAGSSET_SRIES_POS                                   RBA_REG_HSSL_UL(22)
#define RBA_REG_HSSL_MFLAGSSET_SRIES_LEN                                   RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSSET_PIE1S (w) */
#define RBA_REG_HSSL_MFLAGSSET_PIE1S_POS                                   RBA_REG_HSSL_UL(23)
#define RBA_REG_HSSL_MFLAGSSET_PIE1S_LEN                                   RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSSET_PIE2S (w) */
#define RBA_REG_HSSL_MFLAGSSET_PIE2S_POS                                   RBA_REG_HSSL_UL(24)
#define RBA_REG_HSSL_MFLAGSSET_PIE2S_LEN                                   RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSSET_CRCES (w) */
#define RBA_REG_HSSL_MFLAGSSET_CRCES_POS                                   RBA_REG_HSSL_UL(25)
#define RBA_REG_HSSL_MFLAGSSET_CRCES_LEN                                   RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSSET_TSES (w) */
#define RBA_REG_HSSL_MFLAGSSET_TSES_POS                                    RBA_REG_HSSL_UL(28)
#define RBA_REG_HSSL_MFLAGSSET_TSES_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSSET_TEOS (w) */
#define RBA_REG_HSSL_MFLAGSSET_TEOS_POS                                    RBA_REG_HSSL_UL(30)
#define RBA_REG_HSSL_MFLAGSSET_TEOS_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSSET_INIS (w) */
#define RBA_REG_HSSL_MFLAGSSET_INIS_POS                                    RBA_REG_HSSL_UL(31)
#define RBA_REG_HSSL_MFLAGSSET_INIS_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSCL_NACKC (w) */
#define RBA_REG_HSSL_MFLAGSCL_NACKC_POS                                    RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_MFLAGSCL_NACKC_LEN                                    RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGSCL_TTEC (w) */
#define RBA_REG_HSSL_MFLAGSCL_TTEC_POS                                     RBA_REG_HSSL_UL(4)
#define RBA_REG_HSSL_MFLAGSCL_TTEC_LEN                                     RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGSCL_UNEXPECTEDC (w) */
#define RBA_REG_HSSL_MFLAGSCL_UNEXPECTEDC_POS                              RBA_REG_HSSL_UL(12)
#define RBA_REG_HSSL_MFLAGSCL_UNEXPECTEDC_LEN                              RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGSCL_TIMEOUTC (w) */
#define RBA_REG_HSSL_MFLAGSCL_TIMEOUTC_POS                                 RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_MFLAGSCL_TIMEOUTC_LEN                                 RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGSCL_TMBC (w) */
#define RBA_REG_HSSL_MFLAGSCL_TMBC_POS                                     RBA_REG_HSSL_UL(18)
#define RBA_REG_HSSL_MFLAGSCL_TMBC_LEN                                     RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSCL_IMBC (w) */
#define RBA_REG_HSSL_MFLAGSCL_IMBC_POS                                     RBA_REG_HSSL_UL(19)
#define RBA_REG_HSSL_MFLAGSCL_IMBC_LEN                                     RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSCL_ISBC (w) */
#define RBA_REG_HSSL_MFLAGSCL_ISBC_POS                                     RBA_REG_HSSL_UL(20)
#define RBA_REG_HSSL_MFLAGSCL_ISBC_LEN                                     RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSCL_MAVC (w) */
#define RBA_REG_HSSL_MFLAGSCL_MAVC_POS                                     RBA_REG_HSSL_UL(21)
#define RBA_REG_HSSL_MFLAGSCL_MAVC_LEN                                     RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSCL_SRIEC (w) */
#define RBA_REG_HSSL_MFLAGSCL_SRIEC_POS                                    RBA_REG_HSSL_UL(22)
#define RBA_REG_HSSL_MFLAGSCL_SRIEC_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSCL_PIE1C (w) */
#define RBA_REG_HSSL_MFLAGSCL_PIE1C_POS                                    RBA_REG_HSSL_UL(23)
#define RBA_REG_HSSL_MFLAGSCL_PIE1C_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSCL_PIE2C (w) */
#define RBA_REG_HSSL_MFLAGSCL_PIE2C_POS                                    RBA_REG_HSSL_UL(24)
#define RBA_REG_HSSL_MFLAGSCL_PIE2C_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSCL_CRCEC (w) */
#define RBA_REG_HSSL_MFLAGSCL_CRCEC_POS                                    RBA_REG_HSSL_UL(25)
#define RBA_REG_HSSL_MFLAGSCL_CRCEC_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSCL_TSEC (w) */
#define RBA_REG_HSSL_MFLAGSCL_TSEC_POS                                     RBA_REG_HSSL_UL(28)
#define RBA_REG_HSSL_MFLAGSCL_TSEC_LEN                                     RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSCL_TEOC (w) */
#define RBA_REG_HSSL_MFLAGSCL_TEOC_POS                                     RBA_REG_HSSL_UL(30)
#define RBA_REG_HSSL_MFLAGSCL_TEOC_LEN                                     RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSCL_INIC (w) */
#define RBA_REG_HSSL_MFLAGSCL_INIC_POS                                     RBA_REG_HSSL_UL(31)
#define RBA_REG_HSSL_MFLAGSCL_INIC_LEN                                     RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSEN_NACKEN (rw) */
#define RBA_REG_HSSL_MFLAGSEN_NACKEN_POS                                   RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_MFLAGSEN_NACKEN_LEN                                   RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGSEN_TTEEN (rw) */
#define RBA_REG_HSSL_MFLAGSEN_TTEEN_POS                                    RBA_REG_HSSL_UL(4)
#define RBA_REG_HSSL_MFLAGSEN_TTEEN_LEN                                    RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGSEN_TIMEOUTEN (rw) */
#define RBA_REG_HSSL_MFLAGSEN_TIMEOUTEN_POS                                RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_MFLAGSEN_TIMEOUTEN_LEN                                RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGSEN_UNEXPECTEDEN (rw) */
#define RBA_REG_HSSL_MFLAGSEN_UNEXPECTEDEN_POS                             RBA_REG_HSSL_UL(12)
#define RBA_REG_HSSL_MFLAGSEN_UNEXPECTEDEN_LEN                             RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGSEN_MAVEN (rw) */
#define RBA_REG_HSSL_MFLAGSEN_MAVEN_POS                                    RBA_REG_HSSL_UL(21)
#define RBA_REG_HSSL_MFLAGSEN_MAVEN_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSEN_SRIEEN (rw) */
#define RBA_REG_HSSL_MFLAGSEN_SRIEEN_POS                                   RBA_REG_HSSL_UL(22)
#define RBA_REG_HSSL_MFLAGSEN_SRIEEN_LEN                                   RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSEN_PIE1EN (rw) */
#define RBA_REG_HSSL_MFLAGSEN_PIE1EN_POS                                   RBA_REG_HSSL_UL(23)
#define RBA_REG_HSSL_MFLAGSEN_PIE1EN_LEN                                   RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSEN_PIE2EN (rw) */
#define RBA_REG_HSSL_MFLAGSEN_PIE2EN_POS                                   RBA_REG_HSSL_UL(24)
#define RBA_REG_HSSL_MFLAGSEN_PIE2EN_LEN                                   RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSEN_CRCEEN (rw) */
#define RBA_REG_HSSL_MFLAGSEN_CRCEEN_POS                                   RBA_REG_HSSL_UL(25)
#define RBA_REG_HSSL_MFLAGSEN_CRCEEN_LEN                                   RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSEN_TEIEN (rw) */
#define RBA_REG_HSSL_MFLAGSEN_TEIEN_POS                                    RBA_REG_HSSL_UL(29)
#define RBA_REG_HSSL_MFLAGSEN_TEIEN_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_SFSFLAGS_RXFL (rh) */
#define RBA_REG_HSSL_SFSFLAGS_RXFL_POS                                     RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_SFSFLAGS_RXFL_LEN                                     RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_SFSFLAGS_TXFL (rh) */
#define RBA_REG_HSSL_SFSFLAGS_TXFL_POS                                     RBA_REG_HSSL_UL(2)
#define RBA_REG_HSSL_SFSFLAGS_TXFL_LEN                                     RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_SFSFLAGS_EXFL (rh) */
#define RBA_REG_HSSL_SFSFLAGS_EXFL_POS                                     RBA_REG_HSSL_UL(4)
#define RBA_REG_HSSL_SFSFLAGS_EXFL_LEN                                     RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_SFSFLAGS_ISF (rh) */
#define RBA_REG_HSSL_SFSFLAGS_ISF_POS                                      RBA_REG_HSSL_UL(15)
#define RBA_REG_HSSL_SFSFLAGS_ISF_LEN                                      RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_IWDx_DATA (rw) */
#define RBA_REG_HSSL_IWDx_DATA_POS                                         RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_IWDx_DATA_LEN                                         RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_ICONx_IDQ (w) */
#define RBA_REG_HSSL_ICONx_IDQ_POS                                         RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_ICONx_IDQ_LEN                                         RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ICONx_TQ (w) */
#define RBA_REG_HSSL_ICONx_TQ_POS                                          RBA_REG_HSSL_UL(1)
#define RBA_REG_HSSL_ICONx_TQ_LEN                                          RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ICONx_LETT (rh) */
#define RBA_REG_HSSL_ICONx_LETT_POS                                        RBA_REG_HSSL_UL(2)
#define RBA_REG_HSSL_ICONx_LETT_LEN                                        RBA_REG_HSSL_UL(3)

/* RBA_REG_HSSL_ICONx_CETT (rh) */
#define RBA_REG_HSSL_ICONx_CETT_POS                                        RBA_REG_HSSL_UL(5)
#define RBA_REG_HSSL_ICONx_CETT_LEN                                        RBA_REG_HSSL_UL(3)

/* RBA_REG_HSSL_ICONx_TOCV (rh) */
#define RBA_REG_HSSL_ICONx_TOCV_POS                                        RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_ICONx_TOCV_LEN                                        RBA_REG_HSSL_UL(8)

/* RBA_REG_HSSL_ICONx_DATLEN (rw) */
#define RBA_REG_HSSL_ICONx_DATLEN_POS                                      RBA_REG_HSSL_UL(16)
#define RBA_REG_HSSL_ICONx_DATLEN_LEN                                      RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_ICONx_BSY (rh) */
#define RBA_REG_HSSL_ICONx_BSY_POS                                         RBA_REG_HSSL_UL(20)
#define RBA_REG_HSSL_ICONx_BSY_LEN                                         RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ICONx_RWT (rw) */
#define RBA_REG_HSSL_ICONx_RWT_POS                                         RBA_REG_HSSL_UL(18)
#define RBA_REG_HSSL_ICONx_RWT_LEN                                         RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_ICONx_ITTAG (rh) */
#define RBA_REG_HSSL_ICONx_ITTAG_POS                                       RBA_REG_HSSL_UL(21)
#define RBA_REG_HSSL_ICONx_ITTAG_LEN                                       RBA_REG_HSSL_UL(3)

/* RBA_REG_HSSL_ICONx_TOREL (rw) */
#define RBA_REG_HSSL_ICONx_TOREL_POS                                       RBA_REG_HSSL_UL(24)
#define RBA_REG_HSSL_ICONx_TOREL_LEN                                       RBA_REG_HSSL_UL(8)

/* RBA_REG_HSSL_IRWAx_ADDRESS (rw) */
#define RBA_REG_HSSL_IRWAx_ADDRESS_POS                                     RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_IRWAx_ADDRESS_LEN                                     RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_IRDx_DATA (rh) */
#define RBA_REG_HSSL_IRDx_DATA_POS                                         RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_IRDx_DATA_LEN                                         RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_TCD0_D (rh) */
#define RBA_REG_HSSL_TCD0_D_POS                                            RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_TCD0_D_LEN                                            RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_TCA0_A (rh) */
#define RBA_REG_HSSL_TCA0_A_POS                                            RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_TCA0_A_LEN                                            RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_TCD1_D (rh) */
#define RBA_REG_HSSL_TCD1_D_POS                                            RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_TCD1_D_LEN                                            RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_TCA1_A (rh) */
#define RBA_REG_HSSL_TCA1_A_POS                                            RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_TCA1_A_LEN                                            RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_TCD2_D (rh) */
#define RBA_REG_HSSL_TCD2_D_POS                                            RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_TCD2_D_LEN                                            RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_TCA2_A (rh) */
#define RBA_REG_HSSL_TCA2_A_POS                                            RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_TCA2_A_LEN                                            RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_TCD3_D (rh) */
#define RBA_REG_HSSL_TCD3_D_POS                                            RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_TCD3_D_LEN                                            RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_TCA3_A (rh) */
#define RBA_REG_HSSL_TCA3_A_POS                                            RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_TCA3_A_LEN                                            RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_TSTAT_LASTCC0 (rh) */
#define RBA_REG_HSSL_TSTAT_LASTCC0_POS                                     RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_TSTAT_LASTCC0_LEN                                     RBA_REG_HSSL_UL(5)

/* RBA_REG_HSSL_TSTAT_LASTCC1 (rh) */
#define RBA_REG_HSSL_TSTAT_LASTCC1_POS                                     RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_TSTAT_LASTCC1_LEN                                     RBA_REG_HSSL_UL(5)

/* RBA_REG_HSSL_TSTAT_LASTCC2 (rh) */
#define RBA_REG_HSSL_TSTAT_LASTCC2_POS                                     RBA_REG_HSSL_UL(16)
#define RBA_REG_HSSL_TSTAT_LASTCC2_LEN                                     RBA_REG_HSSL_UL(5)

/* RBA_REG_HSSL_TSTAT_LASTCC3 (rh) */
#define RBA_REG_HSSL_TSTAT_LASTCC3_POS                                     RBA_REG_HSSL_UL(24)
#define RBA_REG_HSSL_TSTAT_LASTCC3_LEN                                     RBA_REG_HSSL_UL(5)

/* RBA_REG_HSSL_TSTAT_LASTTT0 (rh) */
#define RBA_REG_HSSL_TSTAT_LASTTT0_POS                                     RBA_REG_HSSL_UL(5)
#define RBA_REG_HSSL_TSTAT_LASTTT0_LEN                                     RBA_REG_HSSL_UL(3)

/* RBA_REG_HSSL_TSTAT_LASTTT1 (rh) */
#define RBA_REG_HSSL_TSTAT_LASTTT1_POS                                     RBA_REG_HSSL_UL(13)
#define RBA_REG_HSSL_TSTAT_LASTTT1_LEN                                     RBA_REG_HSSL_UL(3)

/* RBA_REG_HSSL_TSTAT_LASTTT2 (rh) */
#define RBA_REG_HSSL_TSTAT_LASTTT2_POS                                     RBA_REG_HSSL_UL(21)
#define RBA_REG_HSSL_TSTAT_LASTTT2_LEN                                     RBA_REG_HSSL_UL(3)

/* RBA_REG_HSSL_TSTAT_LASTTT3 (rh) */
#define RBA_REG_HSSL_TSTAT_LASTTT3_POS                                     RBA_REG_HSSL_UL(29)
#define RBA_REG_HSSL_TSTAT_LASTTT3_LEN                                     RBA_REG_HSSL_UL(3)

/* RBA_REG_HSSL_TIDADD_A (rw) */
#define RBA_REG_HSSL_TIDADD_A_POS                                          RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_TIDADD_A_LEN                                          RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_ISSAx_START (rw) */
#define RBA_REG_HSSL_ISSAx_START_POS                                       RBA_REG_HSSL_UL(5)
#define RBA_REG_HSSL_ISSAx_START_LEN                                       RBA_REG_HSSL_UL(27)

/* RBA_REG_HSSL_ISCA_CURR (rh) */
#define RBA_REG_HSSL_ISCA_CURR_POS                                         RBA_REG_HSSL_UL(5)
#define RBA_REG_HSSL_ISCA_CURR_LEN                                         RBA_REG_HSSL_UL(27)

/* RBA_REG_HSSL_ISFC_RELCOUNT (rw) */
#define RBA_REG_HSSL_ISFC_RELCOUNT_POS                                     RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_ISFC_RELCOUNT_LEN                                     RBA_REG_HSSL_UL(16)

/* RBA_REG_HSSL_ISFC_CURCOUNT (rh) */
#define RBA_REG_HSSL_ISFC_CURCOUNT_POS                                     RBA_REG_HSSL_UL(16)
#define RBA_REG_HSSL_ISFC_CURCOUNT_LEN                                     RBA_REG_HSSL_UL(16)

/* RBA_REG_HSSL_TSSAx_ADDR (rw) */
#define RBA_REG_HSSL_TSSAx_ADDR_POS                                        RBA_REG_HSSL_UL(5)
#define RBA_REG_HSSL_TSSAx_ADDR_LEN                                        RBA_REG_HSSL_UL(27)

/* RBA_REG_HSSL_TSCA_CURR (rh) */
#define RBA_REG_HSSL_TSCA_CURR_POS                                         RBA_REG_HSSL_UL(5)
#define RBA_REG_HSSL_TSCA_CURR_LEN                                         RBA_REG_HSSL_UL(27)

/* RBA_REG_HSSL_TSFC_RELCOUNT (rw) */
#define RBA_REG_HSSL_TSFC_RELCOUNT_POS                                     RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_TSFC_RELCOUNT_LEN                                     RBA_REG_HSSL_UL(16)

/* RBA_REG_HSSL_TSFC_CURCOUNT (rh) */
#define RBA_REG_HSSL_TSFC_CURCOUNT_POS                                     RBA_REG_HSSL_UL(16)
#define RBA_REG_HSSL_TSFC_CURCOUNT_LEN                                     RBA_REG_HSSL_UL(16)

/* RBA_REG_HSSL_OCS_TGS (rw) */
#define RBA_REG_HSSL_OCS_TGS_POS                                           RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_OCS_TGS_LEN                                           RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_OCS_TGB (rw) */
#define RBA_REG_HSSL_OCS_TGB_POS                                           RBA_REG_HSSL_UL(2)
#define RBA_REG_HSSL_OCS_TGB_LEN                                           RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_OCS_TG_P (w) */
#define RBA_REG_HSSL_OCS_TG_P_POS                                          RBA_REG_HSSL_UL(3)
#define RBA_REG_HSSL_OCS_TG_P_LEN                                          RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_OCS_SUS (rw) */
#define RBA_REG_HSSL_OCS_SUS_POS                                           RBA_REG_HSSL_UL(24)
#define RBA_REG_HSSL_OCS_SUS_LEN                                           RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_OCS_SUS_P (w) */
#define RBA_REG_HSSL_OCS_SUS_P_POS                                         RBA_REG_HSSL_UL(28)
#define RBA_REG_HSSL_OCS_SUS_P_LEN                                         RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_OCS_SUSSTA (rh) */
#define RBA_REG_HSSL_OCS_SUSSTA_POS                                        RBA_REG_HSSL_UL(29)
#define RBA_REG_HSSL_OCS_SUSSTA_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_KRSTCLR_CLR (w) */
#define RBA_REG_HSSL_KRSTCLR_CLR_POS                                       RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_KRSTCLR_CLR_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_KRST1_RST (rwh) */
#define RBA_REG_HSSL_KRST1_RST_POS                                         RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_KRST1_RST_LEN                                         RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_KRST0_RST (rwh) */
#define RBA_REG_HSSL_KRST0_RST_POS                                         RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_KRST0_RST_LEN                                         RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_KRST0_RSTSTAT (rh) */
#define RBA_REG_HSSL_KRST0_RSTSTAT_POS                                     RBA_REG_HSSL_UL(1)
#define RBA_REG_HSSL_KRST0_RSTSTAT_LEN                                     RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN0 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN0_POS                                        RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_ACCEN0_EN0_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN1 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN1_POS                                        RBA_REG_HSSL_UL(1)
#define RBA_REG_HSSL_ACCEN0_EN1_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN2 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN2_POS                                        RBA_REG_HSSL_UL(2)
#define RBA_REG_HSSL_ACCEN0_EN2_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN3 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN3_POS                                        RBA_REG_HSSL_UL(3)
#define RBA_REG_HSSL_ACCEN0_EN3_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN4 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN4_POS                                        RBA_REG_HSSL_UL(4)
#define RBA_REG_HSSL_ACCEN0_EN4_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN5 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN5_POS                                        RBA_REG_HSSL_UL(5)
#define RBA_REG_HSSL_ACCEN0_EN5_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN6 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN6_POS                                        RBA_REG_HSSL_UL(6)
#define RBA_REG_HSSL_ACCEN0_EN6_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN7 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN7_POS                                        RBA_REG_HSSL_UL(7)
#define RBA_REG_HSSL_ACCEN0_EN7_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN8 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN8_POS                                        RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_ACCEN0_EN8_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN9 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN9_POS                                        RBA_REG_HSSL_UL(9)
#define RBA_REG_HSSL_ACCEN0_EN9_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN10 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN10_POS                                       RBA_REG_HSSL_UL(10)
#define RBA_REG_HSSL_ACCEN0_EN10_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN11 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN11_POS                                       RBA_REG_HSSL_UL(11)
#define RBA_REG_HSSL_ACCEN0_EN11_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN12 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN12_POS                                       RBA_REG_HSSL_UL(12)
#define RBA_REG_HSSL_ACCEN0_EN12_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN13 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN13_POS                                       RBA_REG_HSSL_UL(13)
#define RBA_REG_HSSL_ACCEN0_EN13_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN14 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN14_POS                                       RBA_REG_HSSL_UL(14)
#define RBA_REG_HSSL_ACCEN0_EN14_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN15 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN15_POS                                       RBA_REG_HSSL_UL(15)
#define RBA_REG_HSSL_ACCEN0_EN15_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN16 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN16_POS                                       RBA_REG_HSSL_UL(16)
#define RBA_REG_HSSL_ACCEN0_EN16_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN17 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN17_POS                                       RBA_REG_HSSL_UL(17)
#define RBA_REG_HSSL_ACCEN0_EN17_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN18 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN18_POS                                       RBA_REG_HSSL_UL(18)
#define RBA_REG_HSSL_ACCEN0_EN18_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN19 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN19_POS                                       RBA_REG_HSSL_UL(19)
#define RBA_REG_HSSL_ACCEN0_EN19_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN20 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN20_POS                                       RBA_REG_HSSL_UL(20)
#define RBA_REG_HSSL_ACCEN0_EN20_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN21 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN21_POS                                       RBA_REG_HSSL_UL(21)
#define RBA_REG_HSSL_ACCEN0_EN21_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN22 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN22_POS                                       RBA_REG_HSSL_UL(22)
#define RBA_REG_HSSL_ACCEN0_EN22_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN23 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN23_POS                                       RBA_REG_HSSL_UL(23)
#define RBA_REG_HSSL_ACCEN0_EN23_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN24 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN24_POS                                       RBA_REG_HSSL_UL(24)
#define RBA_REG_HSSL_ACCEN0_EN24_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN25 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN25_POS                                       RBA_REG_HSSL_UL(25)
#define RBA_REG_HSSL_ACCEN0_EN25_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN26 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN26_POS                                       RBA_REG_HSSL_UL(26)
#define RBA_REG_HSSL_ACCEN0_EN26_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN27 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN27_POS                                       RBA_REG_HSSL_UL(27)
#define RBA_REG_HSSL_ACCEN0_EN27_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN28 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN28_POS                                       RBA_REG_HSSL_UL(28)
#define RBA_REG_HSSL_ACCEN0_EN28_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN29 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN29_POS                                       RBA_REG_HSSL_UL(29)
#define RBA_REG_HSSL_ACCEN0_EN29_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN30 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN30_POS                                       RBA_REG_HSSL_UL(30)
#define RBA_REG_HSSL_ACCEN0_EN30_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN31 (rw) */
#define RBA_REG_HSSL_ACCEN0_EN31_POS                                       RBA_REG_HSSL_UL(31)
#define RBA_REG_HSSL_ACCEN0_EN31_LEN                                       RBA_REG_HSSL_UL(1)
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
