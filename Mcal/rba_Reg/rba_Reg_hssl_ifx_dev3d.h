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

 #ifndef RBA_HSSL_IFX_DEV3D_H
 #define RBA_HSSL_IFX_DEV3D_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_HSSL_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module HSSL on TC27x-D-C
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
    volatile uint32 IWD0;                                            //[0xF0080030] : Initiator Write Data Register 0
    volatile uint32 ICON0;                                           //[0xF0080034] : Initiator Control Data Register 0
    volatile uint32 IRWA0;                                           //[0xF0080038] : Initiator Read Write Address Register
    volatile uint32 IRD0;                                            //[0xF008003C] : Initiator Read Data Register
    volatile uint32 IWD1;                                            //[0xF0080040] : Initiator Write Data Register 1
    volatile uint32 ICON1;                                           //[0xF0080044] : Initiator Control Data Register 1
    volatile uint32 IRWA1;                                           //[0xF0080048] : Initiator Read Write Address Register
    volatile uint32 IRD1;                                            //[0xF008004C] : Initiator Read Data Register
    volatile uint32 IWD2;                                            //[0xF0080050] : Initiator Write Data Register 2
    volatile uint32 ICON2;                                           //[0xF0080054] : Initiator Control Data Register 2
    volatile uint32 IRWA2;                                           //[0xF0080058] : Initiator Read Write Address Register
    volatile uint32 IRD2;                                            //[0xF008005C] : Initiator Read Data Register
    volatile uint32 IWD3;                                            //[0xF0080060] : Initiator Write Data Register 3
    volatile uint32 ICON3;                                           //[0xF0080064] : Initiator Control Data Register 3
    volatile uint32 IRWA3;                                           //[0xF0080068] : Initiator Read Write Address Register
    volatile uint32 IRD3;                                            //[0xF008006C] : Initiator Read Data Register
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
    volatile uint32 AWSTART0;                                        //[0xF00800C0] : Access Window Start Register 0
    volatile uint32 AWEND0;                                          //[0xF00800C4] : Access Window End Register 0
    volatile uint32 AWSTART1;                                        //[0xF00800C8] : Access Window Start Register 1
    volatile uint32 AWEND1;                                          //[0xF00800CC] : Access Window End Register 1
    volatile uint32 AWSTART2;                                        //[0xF00800D0] : Access Window Start Register 2
    volatile uint32 AWEND2;                                          //[0xF00800D4] : Access Window End Register 2
    volatile uint32 AWSTART3;                                        //[0xF00800D8] : Access Window Start Register 3
    volatile uint32 AWEND3;                                          //[0xF00800DC] : Access Window End Register 3
    volatile uint32 AR;                                              //[0xF00800E0] : Access Rules Register
    volatile uint32 RESERVED3[1];                                    //[0xF00800E4...0xF00800E7] : reserved space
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

/* RBA_REG_HSSL_CLC_DISR (RW) */
#define RBA_REG_HSSL_CLC_DISR_POS                                          RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_CLC_DISR_LEN                                          RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_CLC_DISS (RH) */
#define RBA_REG_HSSL_CLC_DISS_POS                                          RBA_REG_HSSL_UL(1)
#define RBA_REG_HSSL_CLC_DISS_LEN                                          RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_CLC_EDIS (RW) */
#define RBA_REG_HSSL_CLC_EDIS_POS                                          RBA_REG_HSSL_UL(3)
#define RBA_REG_HSSL_CLC_EDIS_LEN                                          RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ID_MODREV (R) */
#define RBA_REG_HSSL_ID_MODREV_POS                                         RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_ID_MODREV_LEN                                         RBA_REG_HSSL_UL(8)

/* RBA_REG_HSSL_ID_MODTYPE (R) */
#define RBA_REG_HSSL_ID_MODTYPE_POS                                        RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_ID_MODTYPE_LEN                                        RBA_REG_HSSL_UL(8)

/* RBA_REG_HSSL_ID_MODNUMBER (R) */
#define RBA_REG_HSSL_ID_MODNUMBER_POS                                      RBA_REG_HSSL_UL(16)
#define RBA_REG_HSSL_ID_MODNUMBER_LEN                                      RBA_REG_HSSL_UL(16)

/* RBA_REG_HSSL_CRC_XORMASK (RW) */
#define RBA_REG_HSSL_CRC_XORMASK_POS                                       RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_CRC_XORMASK_LEN                                       RBA_REG_HSSL_UL(16)

/* RBA_REG_HSSL_CRC_XEN (RW) */
#define RBA_REG_HSSL_CRC_XEN_POS                                           RBA_REG_HSSL_UL(16)
#define RBA_REG_HSSL_CRC_XEN_LEN                                           RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_CFG_PREDIV (RW) */
#define RBA_REG_HSSL_CFG_PREDIV_POS                                        RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_CFG_PREDIV_LEN                                        RBA_REG_HSSL_UL(14)

/* RBA_REG_HSSL_CFG_SMT (RW) */
#define RBA_REG_HSSL_CFG_SMT_POS                                           RBA_REG_HSSL_UL(16)
#define RBA_REG_HSSL_CFG_SMT_LEN                                           RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_CFG_SMR (RW) */
#define RBA_REG_HSSL_CFG_SMR_POS                                           RBA_REG_HSSL_UL(17)
#define RBA_REG_HSSL_CFG_SMR_LEN                                           RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_CFG_SCM (RW) */
#define RBA_REG_HSSL_CFG_SCM_POS                                           RBA_REG_HSSL_UL(18)
#define RBA_REG_HSSL_CFG_SCM_LEN                                           RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_CFG_CCC (RW) */
#define RBA_REG_HSSL_CFG_CCC_POS                                           RBA_REG_HSSL_UL(19)
#define RBA_REG_HSSL_CFG_CCC_LEN                                           RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_QFLAGS_I (RH) */
#define RBA_REG_HSSL_QFLAGS_I_POS                                          RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_QFLAGS_I_LEN                                          RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_QFLAGS_T (RH) */
#define RBA_REG_HSSL_QFLAGS_T_POS                                          RBA_REG_HSSL_UL(4)
#define RBA_REG_HSSL_QFLAGS_T_LEN                                          RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_QFLAGS_R (RH) */
#define RBA_REG_HSSL_QFLAGS_R_POS                                          RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_QFLAGS_R_LEN                                          RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_QFLAGS_E0 (RH) */
#define RBA_REG_HSSL_QFLAGS_E0_POS                                         RBA_REG_HSSL_UL(16)
#define RBA_REG_HSSL_QFLAGS_E0_LEN                                         RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_QFLAGS_E1 (RH) */
#define RBA_REG_HSSL_QFLAGS_E1_POS                                         RBA_REG_HSSL_UL(18)
#define RBA_REG_HSSL_QFLAGS_E1_LEN                                         RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_QFLAGS_E2 (RH) */
#define RBA_REG_HSSL_QFLAGS_E2_POS                                         RBA_REG_HSSL_UL(20)
#define RBA_REG_HSSL_QFLAGS_E2_LEN                                         RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_QFLAGS_E3 (RH) */
#define RBA_REG_HSSL_QFLAGS_E3_POS                                         RBA_REG_HSSL_UL(22)
#define RBA_REG_HSSL_QFLAGS_E3_LEN                                         RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_QFLAGS_IS (RH) */
#define RBA_REG_HSSL_QFLAGS_IS_POS                                         RBA_REG_HSSL_UL(28)
#define RBA_REG_HSSL_QFLAGS_IS_LEN                                         RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_QFLAGS_RS (RH) */
#define RBA_REG_HSSL_QFLAGS_RS_POS                                         RBA_REG_HSSL_UL(29)
#define RBA_REG_HSSL_QFLAGS_RS_LEN                                         RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_QFLAGS_TS (RH) */
#define RBA_REG_HSSL_QFLAGS_TS_POS                                         RBA_REG_HSSL_UL(30)
#define RBA_REG_HSSL_QFLAGS_TS_LEN                                         RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_QFLAGS_ES (RH) */
#define RBA_REG_HSSL_QFLAGS_ES_POS                                         RBA_REG_HSSL_UL(31)
#define RBA_REG_HSSL_QFLAGS_ES_LEN                                         RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGS_NACK (RH) */
#define RBA_REG_HSSL_MFLAGS_NACK_POS                                       RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_MFLAGS_NACK_LEN                                       RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGS_TTE (RH) */
#define RBA_REG_HSSL_MFLAGS_TTE_POS                                        RBA_REG_HSSL_UL(4)
#define RBA_REG_HSSL_MFLAGS_TTE_LEN                                        RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGS_TIMEOUT (RH) */
#define RBA_REG_HSSL_MFLAGS_TIMEOUT_POS                                    RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_MFLAGS_TIMEOUT_LEN                                    RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGS_UNEXPECTED (RH) */
#define RBA_REG_HSSL_MFLAGS_UNEXPECTED_POS                                 RBA_REG_HSSL_UL(12)
#define RBA_REG_HSSL_MFLAGS_UNEXPECTED_LEN                                 RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGS_TMB (RH) */
#define RBA_REG_HSSL_MFLAGS_TMB_POS                                        RBA_REG_HSSL_UL(18)
#define RBA_REG_HSSL_MFLAGS_TMB_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGS_IMB (RH) */
#define RBA_REG_HSSL_MFLAGS_IMB_POS                                        RBA_REG_HSSL_UL(19)
#define RBA_REG_HSSL_MFLAGS_IMB_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGS_ISB (RH) */
#define RBA_REG_HSSL_MFLAGS_ISB_POS                                        RBA_REG_HSSL_UL(20)
#define RBA_REG_HSSL_MFLAGS_ISB_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGS_MAV (RH) */
#define RBA_REG_HSSL_MFLAGS_MAV_POS                                        RBA_REG_HSSL_UL(21)
#define RBA_REG_HSSL_MFLAGS_MAV_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGS_SRIE (RH) */
#define RBA_REG_HSSL_MFLAGS_SRIE_POS                                       RBA_REG_HSSL_UL(22)
#define RBA_REG_HSSL_MFLAGS_SRIE_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGS_PIE1 (RH) */
#define RBA_REG_HSSL_MFLAGS_PIE1_POS                                       RBA_REG_HSSL_UL(23)
#define RBA_REG_HSSL_MFLAGS_PIE1_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGS_PIE2 (RH) */
#define RBA_REG_HSSL_MFLAGS_PIE2_POS                                       RBA_REG_HSSL_UL(24)
#define RBA_REG_HSSL_MFLAGS_PIE2_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGS_CRCE (RH) */
#define RBA_REG_HSSL_MFLAGS_CRCE_POS                                       RBA_REG_HSSL_UL(25)
#define RBA_REG_HSSL_MFLAGS_CRCE_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGS_TSE (RH) */
#define RBA_REG_HSSL_MFLAGS_TSE_POS                                        RBA_REG_HSSL_UL(28)
#define RBA_REG_HSSL_MFLAGS_TSE_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGS_TEI (RH) */
#define RBA_REG_HSSL_MFLAGS_TEI_POS                                        RBA_REG_HSSL_UL(29)
#define RBA_REG_HSSL_MFLAGS_TEI_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGS_TEO (RH) */
#define RBA_REG_HSSL_MFLAGS_TEO_POS                                        RBA_REG_HSSL_UL(30)
#define RBA_REG_HSSL_MFLAGS_TEO_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGS_INI (RH) */
#define RBA_REG_HSSL_MFLAGS_INI_POS                                        RBA_REG_HSSL_UL(31)
#define RBA_REG_HSSL_MFLAGS_INI_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSSET_NACKS (W) */
#define RBA_REG_HSSL_MFLAGSSET_NACKS_POS                                   RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_MFLAGSSET_NACKS_LEN                                   RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGSSET_TTES (W) */
#define RBA_REG_HSSL_MFLAGSSET_TTES_POS                                    RBA_REG_HSSL_UL(4)
#define RBA_REG_HSSL_MFLAGSSET_TTES_LEN                                    RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGSSET_TIMEOUTS (W) */
#define RBA_REG_HSSL_MFLAGSSET_TIMEOUTS_POS                                RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_MFLAGSSET_TIMEOUTS_LEN                                RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGSSET_UNEXPECTEDS (W) */
#define RBA_REG_HSSL_MFLAGSSET_UNEXPECTEDS_POS                             RBA_REG_HSSL_UL(12)
#define RBA_REG_HSSL_MFLAGSSET_UNEXPECTEDS_LEN                             RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGSSET_TMBS (W) */
#define RBA_REG_HSSL_MFLAGSSET_TMBS_POS                                    RBA_REG_HSSL_UL(18)
#define RBA_REG_HSSL_MFLAGSSET_TMBS_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSSET_IMBS (W) */
#define RBA_REG_HSSL_MFLAGSSET_IMBS_POS                                    RBA_REG_HSSL_UL(19)
#define RBA_REG_HSSL_MFLAGSSET_IMBS_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSSET_ISBS (W) */
#define RBA_REG_HSSL_MFLAGSSET_ISBS_POS                                    RBA_REG_HSSL_UL(20)
#define RBA_REG_HSSL_MFLAGSSET_ISBS_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSSET_MAVS (W) */
#define RBA_REG_HSSL_MFLAGSSET_MAVS_POS                                    RBA_REG_HSSL_UL(21)
#define RBA_REG_HSSL_MFLAGSSET_MAVS_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSSET_SRIES (W) */
#define RBA_REG_HSSL_MFLAGSSET_SRIES_POS                                   RBA_REG_HSSL_UL(22)
#define RBA_REG_HSSL_MFLAGSSET_SRIES_LEN                                   RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSSET_PIE1S (W) */
#define RBA_REG_HSSL_MFLAGSSET_PIE1S_POS                                   RBA_REG_HSSL_UL(23)
#define RBA_REG_HSSL_MFLAGSSET_PIE1S_LEN                                   RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSSET_PIE2S (W) */
#define RBA_REG_HSSL_MFLAGSSET_PIE2S_POS                                   RBA_REG_HSSL_UL(24)
#define RBA_REG_HSSL_MFLAGSSET_PIE2S_LEN                                   RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSSET_CRCES (W) */
#define RBA_REG_HSSL_MFLAGSSET_CRCES_POS                                   RBA_REG_HSSL_UL(25)
#define RBA_REG_HSSL_MFLAGSSET_CRCES_LEN                                   RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSSET_TSES (W) */
#define RBA_REG_HSSL_MFLAGSSET_TSES_POS                                    RBA_REG_HSSL_UL(28)
#define RBA_REG_HSSL_MFLAGSSET_TSES_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSSET_TEOS (W) */
#define RBA_REG_HSSL_MFLAGSSET_TEOS_POS                                    RBA_REG_HSSL_UL(30)
#define RBA_REG_HSSL_MFLAGSSET_TEOS_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSSET_INIS (W) */
#define RBA_REG_HSSL_MFLAGSSET_INIS_POS                                    RBA_REG_HSSL_UL(31)
#define RBA_REG_HSSL_MFLAGSSET_INIS_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSCL_NACKC (W) */
#define RBA_REG_HSSL_MFLAGSCL_NACKC_POS                                    RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_MFLAGSCL_NACKC_LEN                                    RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGSCL_TTEC (W) */
#define RBA_REG_HSSL_MFLAGSCL_TTEC_POS                                     RBA_REG_HSSL_UL(4)
#define RBA_REG_HSSL_MFLAGSCL_TTEC_LEN                                     RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGSCL_TIMEOUTC (W) */
#define RBA_REG_HSSL_MFLAGSCL_TIMEOUTC_POS                                 RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_MFLAGSCL_TIMEOUTC_LEN                                 RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGSCL_UNEXPECTEDC (W) */
#define RBA_REG_HSSL_MFLAGSCL_UNEXPECTEDC_POS                              RBA_REG_HSSL_UL(12)
#define RBA_REG_HSSL_MFLAGSCL_UNEXPECTEDC_LEN                              RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGSCL_TMBC (W) */
#define RBA_REG_HSSL_MFLAGSCL_TMBC_POS                                     RBA_REG_HSSL_UL(18)
#define RBA_REG_HSSL_MFLAGSCL_TMBC_LEN                                     RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSCL_IMBC (W) */
#define RBA_REG_HSSL_MFLAGSCL_IMBC_POS                                     RBA_REG_HSSL_UL(19)
#define RBA_REG_HSSL_MFLAGSCL_IMBC_LEN                                     RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSCL_ISBC (W) */
#define RBA_REG_HSSL_MFLAGSCL_ISBC_POS                                     RBA_REG_HSSL_UL(20)
#define RBA_REG_HSSL_MFLAGSCL_ISBC_LEN                                     RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSCL_MAVC (W) */
#define RBA_REG_HSSL_MFLAGSCL_MAVC_POS                                     RBA_REG_HSSL_UL(21)
#define RBA_REG_HSSL_MFLAGSCL_MAVC_LEN                                     RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSCL_SRIEC (W) */
#define RBA_REG_HSSL_MFLAGSCL_SRIEC_POS                                    RBA_REG_HSSL_UL(22)
#define RBA_REG_HSSL_MFLAGSCL_SRIEC_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSCL_PIE1C (W) */
#define RBA_REG_HSSL_MFLAGSCL_PIE1C_POS                                    RBA_REG_HSSL_UL(23)
#define RBA_REG_HSSL_MFLAGSCL_PIE1C_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSCL_PIE2C (W) */
#define RBA_REG_HSSL_MFLAGSCL_PIE2C_POS                                    RBA_REG_HSSL_UL(24)
#define RBA_REG_HSSL_MFLAGSCL_PIE2C_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSCL_CRCEC (W) */
#define RBA_REG_HSSL_MFLAGSCL_CRCEC_POS                                    RBA_REG_HSSL_UL(25)
#define RBA_REG_HSSL_MFLAGSCL_CRCEC_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSCL_TSEC (W) */
#define RBA_REG_HSSL_MFLAGSCL_TSEC_POS                                     RBA_REG_HSSL_UL(28)
#define RBA_REG_HSSL_MFLAGSCL_TSEC_LEN                                     RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSCL_TEOC (W) */
#define RBA_REG_HSSL_MFLAGSCL_TEOC_POS                                     RBA_REG_HSSL_UL(30)
#define RBA_REG_HSSL_MFLAGSCL_TEOC_LEN                                     RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSCL_INIC (W) */
#define RBA_REG_HSSL_MFLAGSCL_INIC_POS                                     RBA_REG_HSSL_UL(31)
#define RBA_REG_HSSL_MFLAGSCL_INIC_LEN                                     RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSEN_NACKEN (RW) */
#define RBA_REG_HSSL_MFLAGSEN_NACKEN_POS                                   RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_MFLAGSEN_NACKEN_LEN                                   RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGSEN_TTEEN (RW) */
#define RBA_REG_HSSL_MFLAGSEN_TTEEN_POS                                    RBA_REG_HSSL_UL(4)
#define RBA_REG_HSSL_MFLAGSEN_TTEEN_LEN                                    RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGSEN_TIMEOUTEN (RW) */
#define RBA_REG_HSSL_MFLAGSEN_TIMEOUTEN_POS                                RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_MFLAGSEN_TIMEOUTEN_LEN                                RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGSEN_UNEXPECTEDEN (RW) */
#define RBA_REG_HSSL_MFLAGSEN_UNEXPECTEDEN_POS                             RBA_REG_HSSL_UL(12)
#define RBA_REG_HSSL_MFLAGSEN_UNEXPECTEDEN_LEN                             RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_MFLAGSEN_MAVEN (RW) */
#define RBA_REG_HSSL_MFLAGSEN_MAVEN_POS                                    RBA_REG_HSSL_UL(21)
#define RBA_REG_HSSL_MFLAGSEN_MAVEN_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSEN_SRIEEN (RW) */
#define RBA_REG_HSSL_MFLAGSEN_SRIEEN_POS                                   RBA_REG_HSSL_UL(22)
#define RBA_REG_HSSL_MFLAGSEN_SRIEEN_LEN                                   RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSEN_PIE1EN (RW) */
#define RBA_REG_HSSL_MFLAGSEN_PIE1EN_POS                                   RBA_REG_HSSL_UL(23)
#define RBA_REG_HSSL_MFLAGSEN_PIE1EN_LEN                                   RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSEN_PIE2EN (RW) */
#define RBA_REG_HSSL_MFLAGSEN_PIE2EN_POS                                   RBA_REG_HSSL_UL(24)
#define RBA_REG_HSSL_MFLAGSEN_PIE2EN_LEN                                   RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSEN_CRCEEN (RW) */
#define RBA_REG_HSSL_MFLAGSEN_CRCEEN_POS                                   RBA_REG_HSSL_UL(25)
#define RBA_REG_HSSL_MFLAGSEN_CRCEEN_LEN                                   RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_MFLAGSEN_TEIEN (RW) */
#define RBA_REG_HSSL_MFLAGSEN_TEIEN_POS                                    RBA_REG_HSSL_UL(29)
#define RBA_REG_HSSL_MFLAGSEN_TEIEN_LEN                                    RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_SFSFLAGS_RXFL (RH) */
#define RBA_REG_HSSL_SFSFLAGS_RXFL_POS                                     RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_SFSFLAGS_RXFL_LEN                                     RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_SFSFLAGS_TXFL (RH) */
#define RBA_REG_HSSL_SFSFLAGS_TXFL_POS                                     RBA_REG_HSSL_UL(2)
#define RBA_REG_HSSL_SFSFLAGS_TXFL_LEN                                     RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_SFSFLAGS_EXFL (RH) */
#define RBA_REG_HSSL_SFSFLAGS_EXFL_POS                                     RBA_REG_HSSL_UL(4)
#define RBA_REG_HSSL_SFSFLAGS_EXFL_LEN                                     RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_SFSFLAGS_ISF (RH) */
#define RBA_REG_HSSL_SFSFLAGS_ISF_POS                                      RBA_REG_HSSL_UL(15)
#define RBA_REG_HSSL_SFSFLAGS_ISF_LEN                                      RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_IWD0_DATA (RW) */
#define RBA_REG_HSSL_IWD0_DATA_POS                                         RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_IWD0_DATA_LEN                                         RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_ICON0_IDQ (W) */
#define RBA_REG_HSSL_ICON0_IDQ_POS                                         RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_ICON0_IDQ_LEN                                         RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ICON0_TQ (W) */
#define RBA_REG_HSSL_ICON0_TQ_POS                                          RBA_REG_HSSL_UL(1)
#define RBA_REG_HSSL_ICON0_TQ_LEN                                          RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ICON0_LETT (RH) */
#define RBA_REG_HSSL_ICON0_LETT_POS                                        RBA_REG_HSSL_UL(2)
#define RBA_REG_HSSL_ICON0_LETT_LEN                                        RBA_REG_HSSL_UL(3)

/* RBA_REG_HSSL_ICON0_CETT (RH) */
#define RBA_REG_HSSL_ICON0_CETT_POS                                        RBA_REG_HSSL_UL(5)
#define RBA_REG_HSSL_ICON0_CETT_LEN                                        RBA_REG_HSSL_UL(3)

/* RBA_REG_HSSL_ICON0_TOCV (RH) */
#define RBA_REG_HSSL_ICON0_TOCV_POS                                        RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_ICON0_TOCV_LEN                                        RBA_REG_HSSL_UL(8)

/* RBA_REG_HSSL_ICON0_DATLEN (RW) */
#define RBA_REG_HSSL_ICON0_DATLEN_POS                                      RBA_REG_HSSL_UL(16)
#define RBA_REG_HSSL_ICON0_DATLEN_LEN                                      RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_ICON0_RWT (RW) */
#define RBA_REG_HSSL_ICON0_RWT_POS                                         RBA_REG_HSSL_UL(18)
#define RBA_REG_HSSL_ICON0_RWT_LEN                                         RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_ICON0_BSY (RH) */
#define RBA_REG_HSSL_ICON0_BSY_POS                                         RBA_REG_HSSL_UL(20)
#define RBA_REG_HSSL_ICON0_BSY_LEN                                         RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ICON0_ITTAG (RH) */
#define RBA_REG_HSSL_ICON0_ITTAG_POS                                       RBA_REG_HSSL_UL(21)
#define RBA_REG_HSSL_ICON0_ITTAG_LEN                                       RBA_REG_HSSL_UL(3)

/* RBA_REG_HSSL_ICON0_TOREL (RW) */
#define RBA_REG_HSSL_ICON0_TOREL_POS                                       RBA_REG_HSSL_UL(24)
#define RBA_REG_HSSL_ICON0_TOREL_LEN                                       RBA_REG_HSSL_UL(8)

/* RBA_REG_HSSL_IRWA0_ADDRESS (RW) */
#define RBA_REG_HSSL_IRWA0_ADDRESS_POS                                     RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_IRWA0_ADDRESS_LEN                                     RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_IRD0_DATA (RH) */
#define RBA_REG_HSSL_IRD0_DATA_POS                                         RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_IRD0_DATA_LEN                                         RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_IWD1_DATA (RW) */
#define RBA_REG_HSSL_IWD1_DATA_POS                                         RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_IWD1_DATA_LEN                                         RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_ICON1_IDQ (W) */
#define RBA_REG_HSSL_ICON1_IDQ_POS                                         RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_ICON1_IDQ_LEN                                         RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ICON1_TQ (W) */
#define RBA_REG_HSSL_ICON1_TQ_POS                                          RBA_REG_HSSL_UL(1)
#define RBA_REG_HSSL_ICON1_TQ_LEN                                          RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ICON1_LETT (RH) */
#define RBA_REG_HSSL_ICON1_LETT_POS                                        RBA_REG_HSSL_UL(2)
#define RBA_REG_HSSL_ICON1_LETT_LEN                                        RBA_REG_HSSL_UL(3)

/* RBA_REG_HSSL_ICON1_CETT (RH) */
#define RBA_REG_HSSL_ICON1_CETT_POS                                        RBA_REG_HSSL_UL(5)
#define RBA_REG_HSSL_ICON1_CETT_LEN                                        RBA_REG_HSSL_UL(3)

/* RBA_REG_HSSL_ICON1_TOCV (RH) */
#define RBA_REG_HSSL_ICON1_TOCV_POS                                        RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_ICON1_TOCV_LEN                                        RBA_REG_HSSL_UL(8)

/* RBA_REG_HSSL_ICON1_DATLEN (RW) */
#define RBA_REG_HSSL_ICON1_DATLEN_POS                                      RBA_REG_HSSL_UL(16)
#define RBA_REG_HSSL_ICON1_DATLEN_LEN                                      RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_ICON1_RWT (RW) */
#define RBA_REG_HSSL_ICON1_RWT_POS                                         RBA_REG_HSSL_UL(18)
#define RBA_REG_HSSL_ICON1_RWT_LEN                                         RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_ICON1_BSY (RH) */
#define RBA_REG_HSSL_ICON1_BSY_POS                                         RBA_REG_HSSL_UL(20)
#define RBA_REG_HSSL_ICON1_BSY_LEN                                         RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ICON1_ITTAG (RH) */
#define RBA_REG_HSSL_ICON1_ITTAG_POS                                       RBA_REG_HSSL_UL(21)
#define RBA_REG_HSSL_ICON1_ITTAG_LEN                                       RBA_REG_HSSL_UL(3)

/* RBA_REG_HSSL_ICON1_TOREL (RW) */
#define RBA_REG_HSSL_ICON1_TOREL_POS                                       RBA_REG_HSSL_UL(24)
#define RBA_REG_HSSL_ICON1_TOREL_LEN                                       RBA_REG_HSSL_UL(8)

/* RBA_REG_HSSL_IRWA1_ADDRESS (RW) */
#define RBA_REG_HSSL_IRWA1_ADDRESS_POS                                     RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_IRWA1_ADDRESS_LEN                                     RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_IRD1_DATA (RH) */
#define RBA_REG_HSSL_IRD1_DATA_POS                                         RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_IRD1_DATA_LEN                                         RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_IWD2_DATA (RW) */
#define RBA_REG_HSSL_IWD2_DATA_POS                                         RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_IWD2_DATA_LEN                                         RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_ICON2_IDQ (W) */
#define RBA_REG_HSSL_ICON2_IDQ_POS                                         RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_ICON2_IDQ_LEN                                         RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ICON2_TQ (W) */
#define RBA_REG_HSSL_ICON2_TQ_POS                                          RBA_REG_HSSL_UL(1)
#define RBA_REG_HSSL_ICON2_TQ_LEN                                          RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ICON2_LETT (RH) */
#define RBA_REG_HSSL_ICON2_LETT_POS                                        RBA_REG_HSSL_UL(2)
#define RBA_REG_HSSL_ICON2_LETT_LEN                                        RBA_REG_HSSL_UL(3)

/* RBA_REG_HSSL_ICON2_CETT (RH) */
#define RBA_REG_HSSL_ICON2_CETT_POS                                        RBA_REG_HSSL_UL(5)
#define RBA_REG_HSSL_ICON2_CETT_LEN                                        RBA_REG_HSSL_UL(3)

/* RBA_REG_HSSL_ICON2_TOCV (RH) */
#define RBA_REG_HSSL_ICON2_TOCV_POS                                        RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_ICON2_TOCV_LEN                                        RBA_REG_HSSL_UL(8)

/* RBA_REG_HSSL_ICON2_DATLEN (RW) */
#define RBA_REG_HSSL_ICON2_DATLEN_POS                                      RBA_REG_HSSL_UL(16)
#define RBA_REG_HSSL_ICON2_DATLEN_LEN                                      RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_ICON2_RWT (RW) */
#define RBA_REG_HSSL_ICON2_RWT_POS                                         RBA_REG_HSSL_UL(18)
#define RBA_REG_HSSL_ICON2_RWT_LEN                                         RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_ICON2_BSY (RH) */
#define RBA_REG_HSSL_ICON2_BSY_POS                                         RBA_REG_HSSL_UL(20)
#define RBA_REG_HSSL_ICON2_BSY_LEN                                         RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ICON2_ITTAG (RH) */
#define RBA_REG_HSSL_ICON2_ITTAG_POS                                       RBA_REG_HSSL_UL(21)
#define RBA_REG_HSSL_ICON2_ITTAG_LEN                                       RBA_REG_HSSL_UL(3)

/* RBA_REG_HSSL_ICON2_TOREL (RW) */
#define RBA_REG_HSSL_ICON2_TOREL_POS                                       RBA_REG_HSSL_UL(24)
#define RBA_REG_HSSL_ICON2_TOREL_LEN                                       RBA_REG_HSSL_UL(8)

/* RBA_REG_HSSL_IRWA2_ADDRESS (RW) */
#define RBA_REG_HSSL_IRWA2_ADDRESS_POS                                     RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_IRWA2_ADDRESS_LEN                                     RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_IRD2_DATA (RH) */
#define RBA_REG_HSSL_IRD2_DATA_POS                                         RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_IRD2_DATA_LEN                                         RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_IWD3_DATA (RW) */
#define RBA_REG_HSSL_IWD3_DATA_POS                                         RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_IWD3_DATA_LEN                                         RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_ICON3_IDQ (W) */
#define RBA_REG_HSSL_ICON3_IDQ_POS                                         RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_ICON3_IDQ_LEN                                         RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ICON3_TQ (W) */
#define RBA_REG_HSSL_ICON3_TQ_POS                                          RBA_REG_HSSL_UL(1)
#define RBA_REG_HSSL_ICON3_TQ_LEN                                          RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ICON3_LETT (RH) */
#define RBA_REG_HSSL_ICON3_LETT_POS                                        RBA_REG_HSSL_UL(2)
#define RBA_REG_HSSL_ICON3_LETT_LEN                                        RBA_REG_HSSL_UL(3)

/* RBA_REG_HSSL_ICON3_CETT (RH) */
#define RBA_REG_HSSL_ICON3_CETT_POS                                        RBA_REG_HSSL_UL(5)
#define RBA_REG_HSSL_ICON3_CETT_LEN                                        RBA_REG_HSSL_UL(3)

/* RBA_REG_HSSL_ICON3_TOCV (RH) */
#define RBA_REG_HSSL_ICON3_TOCV_POS                                        RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_ICON3_TOCV_LEN                                        RBA_REG_HSSL_UL(8)

/* RBA_REG_HSSL_ICON3_DATLEN (RW) */
#define RBA_REG_HSSL_ICON3_DATLEN_POS                                      RBA_REG_HSSL_UL(16)
#define RBA_REG_HSSL_ICON3_DATLEN_LEN                                      RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_ICON3_RWT (RW) */
#define RBA_REG_HSSL_ICON3_RWT_POS                                         RBA_REG_HSSL_UL(18)
#define RBA_REG_HSSL_ICON3_RWT_LEN                                         RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_ICON3_BSY (RH) */
#define RBA_REG_HSSL_ICON3_BSY_POS                                         RBA_REG_HSSL_UL(20)
#define RBA_REG_HSSL_ICON3_BSY_LEN                                         RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ICON3_ITTAG (RH) */
#define RBA_REG_HSSL_ICON3_ITTAG_POS                                       RBA_REG_HSSL_UL(21)
#define RBA_REG_HSSL_ICON3_ITTAG_LEN                                       RBA_REG_HSSL_UL(3)

/* RBA_REG_HSSL_ICON3_TOREL (RW) */
#define RBA_REG_HSSL_ICON3_TOREL_POS                                       RBA_REG_HSSL_UL(24)
#define RBA_REG_HSSL_ICON3_TOREL_LEN                                       RBA_REG_HSSL_UL(8)

/* RBA_REG_HSSL_IRWA3_ADDRESS (RW) */
#define RBA_REG_HSSL_IRWA3_ADDRESS_POS                                     RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_IRWA3_ADDRESS_LEN                                     RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_IRD3_DATA (RH) */
#define RBA_REG_HSSL_IRD3_DATA_POS                                         RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_IRD3_DATA_LEN                                         RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_TCD0_D (RH) */
#define RBA_REG_HSSL_TCD0_D_POS                                            RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_TCD0_D_LEN                                            RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_TCA0_A (RH) */
#define RBA_REG_HSSL_TCA0_A_POS                                            RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_TCA0_A_LEN                                            RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_TCD1_D (RH) */
#define RBA_REG_HSSL_TCD1_D_POS                                            RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_TCD1_D_LEN                                            RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_TCA1_A (RH) */
#define RBA_REG_HSSL_TCA1_A_POS                                            RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_TCA1_A_LEN                                            RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_TCD2_D (RH) */
#define RBA_REG_HSSL_TCD2_D_POS                                            RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_TCD2_D_LEN                                            RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_TCA2_A (RH) */
#define RBA_REG_HSSL_TCA2_A_POS                                            RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_TCA2_A_LEN                                            RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_TCD3_D (RH) */
#define RBA_REG_HSSL_TCD3_D_POS                                            RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_TCD3_D_LEN                                            RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_TCA3_A (RH) */
#define RBA_REG_HSSL_TCA3_A_POS                                            RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_TCA3_A_LEN                                            RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_TSTAT_LASTCC0 (RH) */
#define RBA_REG_HSSL_TSTAT_LASTCC0_POS                                     RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_TSTAT_LASTCC0_LEN                                     RBA_REG_HSSL_UL(5)

/* RBA_REG_HSSL_TSTAT_LASTTT0 (RH) */
#define RBA_REG_HSSL_TSTAT_LASTTT0_POS                                     RBA_REG_HSSL_UL(5)
#define RBA_REG_HSSL_TSTAT_LASTTT0_LEN                                     RBA_REG_HSSL_UL(3)

/* RBA_REG_HSSL_TSTAT_LASTCC1 (RH) */
#define RBA_REG_HSSL_TSTAT_LASTCC1_POS                                     RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_TSTAT_LASTCC1_LEN                                     RBA_REG_HSSL_UL(5)

/* RBA_REG_HSSL_TSTAT_LASTTT1 (RH) */
#define RBA_REG_HSSL_TSTAT_LASTTT1_POS                                     RBA_REG_HSSL_UL(13)
#define RBA_REG_HSSL_TSTAT_LASTTT1_LEN                                     RBA_REG_HSSL_UL(3)

/* RBA_REG_HSSL_TSTAT_LASTCC2 (RH) */
#define RBA_REG_HSSL_TSTAT_LASTCC2_POS                                     RBA_REG_HSSL_UL(16)
#define RBA_REG_HSSL_TSTAT_LASTCC2_LEN                                     RBA_REG_HSSL_UL(5)

/* RBA_REG_HSSL_TSTAT_LASTTT2 (RH) */
#define RBA_REG_HSSL_TSTAT_LASTTT2_POS                                     RBA_REG_HSSL_UL(21)
#define RBA_REG_HSSL_TSTAT_LASTTT2_LEN                                     RBA_REG_HSSL_UL(3)

/* RBA_REG_HSSL_TSTAT_LASTCC3 (RH) */
#define RBA_REG_HSSL_TSTAT_LASTCC3_POS                                     RBA_REG_HSSL_UL(24)
#define RBA_REG_HSSL_TSTAT_LASTCC3_LEN                                     RBA_REG_HSSL_UL(5)

/* RBA_REG_HSSL_TSTAT_LASTTT3 (RH) */
#define RBA_REG_HSSL_TSTAT_LASTTT3_POS                                     RBA_REG_HSSL_UL(29)
#define RBA_REG_HSSL_TSTAT_LASTTT3_LEN                                     RBA_REG_HSSL_UL(3)

/* RBA_REG_HSSL_TIDADD_A (RW) */
#define RBA_REG_HSSL_TIDADD_A_POS                                          RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_TIDADD_A_LEN                                          RBA_REG_HSSL_UL(32)

/* RBA_REG_HSSL_ISSAx_START (RW) */
#define RBA_REG_HSSL_ISSAx_START_POS                                       RBA_REG_HSSL_UL(5)
#define RBA_REG_HSSL_ISSAx_START_LEN                                       RBA_REG_HSSL_UL(27)

/* RBA_REG_HSSL_ISCA_CURR (RH) */
#define RBA_REG_HSSL_ISCA_CURR_POS                                         RBA_REG_HSSL_UL(5)
#define RBA_REG_HSSL_ISCA_CURR_LEN                                         RBA_REG_HSSL_UL(27)

/* RBA_REG_HSSL_ISFC_RELCOUNT (RW) */
#define RBA_REG_HSSL_ISFC_RELCOUNT_POS                                     RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_ISFC_RELCOUNT_LEN                                     RBA_REG_HSSL_UL(16)

/* RBA_REG_HSSL_ISFC_CURCOUNT (RH) */
#define RBA_REG_HSSL_ISFC_CURCOUNT_POS                                     RBA_REG_HSSL_UL(16)
#define RBA_REG_HSSL_ISFC_CURCOUNT_LEN                                     RBA_REG_HSSL_UL(16)

/* RBA_REG_HSSL_TSSAx_ADDR (RW) */
#define RBA_REG_HSSL_TSSAx_ADDR_POS                                        RBA_REG_HSSL_UL(5)
#define RBA_REG_HSSL_TSSAx_ADDR_LEN                                        RBA_REG_HSSL_UL(27)

/* RBA_REG_HSSL_TSCA_CURR (RH) */
#define RBA_REG_HSSL_TSCA_CURR_POS                                         RBA_REG_HSSL_UL(5)
#define RBA_REG_HSSL_TSCA_CURR_LEN                                         RBA_REG_HSSL_UL(27)

/* RBA_REG_HSSL_TSFC_RELCOUNT (RW) */
#define RBA_REG_HSSL_TSFC_RELCOUNT_POS                                     RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_TSFC_RELCOUNT_LEN                                     RBA_REG_HSSL_UL(16)

/* RBA_REG_HSSL_TSFC_CURCOUNT (RH) */
#define RBA_REG_HSSL_TSFC_CURCOUNT_POS                                     RBA_REG_HSSL_UL(16)
#define RBA_REG_HSSL_TSFC_CURCOUNT_LEN                                     RBA_REG_HSSL_UL(16)

/* RBA_REG_HSSL_AWSTART0_AWS (RW) */
#define RBA_REG_HSSL_AWSTART0_AWS_POS                                      RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_AWSTART0_AWS_LEN                                      RBA_REG_HSSL_UL(24)

/* RBA_REG_HSSL_AWEND0_AWE (RW) */
#define RBA_REG_HSSL_AWEND0_AWE_POS                                        RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_AWEND0_AWE_LEN                                        RBA_REG_HSSL_UL(24)

/* RBA_REG_HSSL_AWSTART1_AWS (RW) */
#define RBA_REG_HSSL_AWSTART1_AWS_POS                                      RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_AWSTART1_AWS_LEN                                      RBA_REG_HSSL_UL(24)

/* RBA_REG_HSSL_AWEND1_AWE (RW) */
#define RBA_REG_HSSL_AWEND1_AWE_POS                                        RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_AWEND1_AWE_LEN                                        RBA_REG_HSSL_UL(24)

/* RBA_REG_HSSL_AWSTART2_AWS (RW) */
#define RBA_REG_HSSL_AWSTART2_AWS_POS                                      RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_AWSTART2_AWS_LEN                                      RBA_REG_HSSL_UL(24)

/* RBA_REG_HSSL_AWEND2_AWE (RW) */
#define RBA_REG_HSSL_AWEND2_AWE_POS                                        RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_AWEND2_AWE_LEN                                        RBA_REG_HSSL_UL(24)

/* RBA_REG_HSSL_AWSTART3_AWS (RW) */
#define RBA_REG_HSSL_AWSTART3_AWS_POS                                      RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_AWSTART3_AWS_LEN                                      RBA_REG_HSSL_UL(24)

/* RBA_REG_HSSL_AWEND3_AWE (RW) */
#define RBA_REG_HSSL_AWEND3_AWE_POS                                        RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_AWEND3_AWE_LEN                                        RBA_REG_HSSL_UL(24)

/* RBA_REG_HSSL_AR_ARW0 (RW) */
#define RBA_REG_HSSL_AR_ARW0_POS                                           RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_AR_ARW0_LEN                                           RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_AR_ARW1 (RW) */
#define RBA_REG_HSSL_AR_ARW1_POS                                           RBA_REG_HSSL_UL(2)
#define RBA_REG_HSSL_AR_ARW1_LEN                                           RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_AR_ARW2 (RW) */
#define RBA_REG_HSSL_AR_ARW2_POS                                           RBA_REG_HSSL_UL(4)
#define RBA_REG_HSSL_AR_ARW2_LEN                                           RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_AR_ARW3 (RW) */
#define RBA_REG_HSSL_AR_ARW3_POS                                           RBA_REG_HSSL_UL(6)
#define RBA_REG_HSSL_AR_ARW3_LEN                                           RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_AR_MAVCH (RH) */
#define RBA_REG_HSSL_AR_MAVCH_POS                                          RBA_REG_HSSL_UL(16)
#define RBA_REG_HSSL_AR_MAVCH_LEN                                          RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_OCS_TGS (RW) */
#define RBA_REG_HSSL_OCS_TGS_POS                                           RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_OCS_TGS_LEN                                           RBA_REG_HSSL_UL(2)

/* RBA_REG_HSSL_OCS_TGB (RW) */
#define RBA_REG_HSSL_OCS_TGB_POS                                           RBA_REG_HSSL_UL(2)
#define RBA_REG_HSSL_OCS_TGB_LEN                                           RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_OCS_TG_P (W) */
#define RBA_REG_HSSL_OCS_TG_P_POS                                          RBA_REG_HSSL_UL(3)
#define RBA_REG_HSSL_OCS_TG_P_LEN                                          RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_OCS_SUS (RW) */
#define RBA_REG_HSSL_OCS_SUS_POS                                           RBA_REG_HSSL_UL(24)
#define RBA_REG_HSSL_OCS_SUS_LEN                                           RBA_REG_HSSL_UL(4)

/* RBA_REG_HSSL_OCS_SUS_P (W) */
#define RBA_REG_HSSL_OCS_SUS_P_POS                                         RBA_REG_HSSL_UL(28)
#define RBA_REG_HSSL_OCS_SUS_P_LEN                                         RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_OCS_SUSSTA (RH) */
#define RBA_REG_HSSL_OCS_SUSSTA_POS                                        RBA_REG_HSSL_UL(29)
#define RBA_REG_HSSL_OCS_SUSSTA_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_KRSTCLR_CLR (W) */
#define RBA_REG_HSSL_KRSTCLR_CLR_POS                                       RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_KRSTCLR_CLR_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_KRST1_RST (RWH) */
#define RBA_REG_HSSL_KRST1_RST_POS                                         RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_KRST1_RST_LEN                                         RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_KRST0_RST (RWH) */
#define RBA_REG_HSSL_KRST0_RST_POS                                         RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_KRST0_RST_LEN                                         RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_KRST0_RSTSTAT (RH) */
#define RBA_REG_HSSL_KRST0_RSTSTAT_POS                                     RBA_REG_HSSL_UL(1)
#define RBA_REG_HSSL_KRST0_RSTSTAT_LEN                                     RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN0 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN0_POS                                        RBA_REG_HSSL_UL(0)
#define RBA_REG_HSSL_ACCEN0_EN0_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN1 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN1_POS                                        RBA_REG_HSSL_UL(1)
#define RBA_REG_HSSL_ACCEN0_EN1_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN2 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN2_POS                                        RBA_REG_HSSL_UL(2)
#define RBA_REG_HSSL_ACCEN0_EN2_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN3 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN3_POS                                        RBA_REG_HSSL_UL(3)
#define RBA_REG_HSSL_ACCEN0_EN3_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN4 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN4_POS                                        RBA_REG_HSSL_UL(4)
#define RBA_REG_HSSL_ACCEN0_EN4_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN5 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN5_POS                                        RBA_REG_HSSL_UL(5)
#define RBA_REG_HSSL_ACCEN0_EN5_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN6 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN6_POS                                        RBA_REG_HSSL_UL(6)
#define RBA_REG_HSSL_ACCEN0_EN6_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN7 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN7_POS                                        RBA_REG_HSSL_UL(7)
#define RBA_REG_HSSL_ACCEN0_EN7_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN8 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN8_POS                                        RBA_REG_HSSL_UL(8)
#define RBA_REG_HSSL_ACCEN0_EN8_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN9 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN9_POS                                        RBA_REG_HSSL_UL(9)
#define RBA_REG_HSSL_ACCEN0_EN9_LEN                                        RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN10 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN10_POS                                       RBA_REG_HSSL_UL(10)
#define RBA_REG_HSSL_ACCEN0_EN10_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN11 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN11_POS                                       RBA_REG_HSSL_UL(11)
#define RBA_REG_HSSL_ACCEN0_EN11_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN12 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN12_POS                                       RBA_REG_HSSL_UL(12)
#define RBA_REG_HSSL_ACCEN0_EN12_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN13 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN13_POS                                       RBA_REG_HSSL_UL(13)
#define RBA_REG_HSSL_ACCEN0_EN13_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN14 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN14_POS                                       RBA_REG_HSSL_UL(14)
#define RBA_REG_HSSL_ACCEN0_EN14_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN15 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN15_POS                                       RBA_REG_HSSL_UL(15)
#define RBA_REG_HSSL_ACCEN0_EN15_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN16 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN16_POS                                       RBA_REG_HSSL_UL(16)
#define RBA_REG_HSSL_ACCEN0_EN16_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN17 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN17_POS                                       RBA_REG_HSSL_UL(17)
#define RBA_REG_HSSL_ACCEN0_EN17_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN18 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN18_POS                                       RBA_REG_HSSL_UL(18)
#define RBA_REG_HSSL_ACCEN0_EN18_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN19 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN19_POS                                       RBA_REG_HSSL_UL(19)
#define RBA_REG_HSSL_ACCEN0_EN19_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN20 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN20_POS                                       RBA_REG_HSSL_UL(20)
#define RBA_REG_HSSL_ACCEN0_EN20_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN21 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN21_POS                                       RBA_REG_HSSL_UL(21)
#define RBA_REG_HSSL_ACCEN0_EN21_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN22 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN22_POS                                       RBA_REG_HSSL_UL(22)
#define RBA_REG_HSSL_ACCEN0_EN22_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN23 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN23_POS                                       RBA_REG_HSSL_UL(23)
#define RBA_REG_HSSL_ACCEN0_EN23_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN24 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN24_POS                                       RBA_REG_HSSL_UL(24)
#define RBA_REG_HSSL_ACCEN0_EN24_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN25 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN25_POS                                       RBA_REG_HSSL_UL(25)
#define RBA_REG_HSSL_ACCEN0_EN25_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN26 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN26_POS                                       RBA_REG_HSSL_UL(26)
#define RBA_REG_HSSL_ACCEN0_EN26_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN27 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN27_POS                                       RBA_REG_HSSL_UL(27)
#define RBA_REG_HSSL_ACCEN0_EN27_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN28 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN28_POS                                       RBA_REG_HSSL_UL(28)
#define RBA_REG_HSSL_ACCEN0_EN28_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN29 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN29_POS                                       RBA_REG_HSSL_UL(29)
#define RBA_REG_HSSL_ACCEN0_EN29_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN30 (RW) */
#define RBA_REG_HSSL_ACCEN0_EN30_POS                                       RBA_REG_HSSL_UL(30)
#define RBA_REG_HSSL_ACCEN0_EN30_LEN                                       RBA_REG_HSSL_UL(1)

/* RBA_REG_HSSL_ACCEN0_EN31 (RW) */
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
