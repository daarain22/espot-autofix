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

#ifndef RBA_DMA_IFX_DEV3_H
#define RBA_DMA_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_DMA_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module DMA on TC27xA
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 CHSR;                                            //[0xF0014080] : DMA Channel 000 Status Register
    volatile uint32 CHCR;                                            //[0xF0014084] : DMA Channel 000 Control Register
    volatile uint32 CHICR;                                           //[0xF0014088] : DMA Channel 000 Interrupt Control Register
    volatile uint32 ADRCR;                                           //[0xF001408C] : DMA Channel 000 Address Control Register
    volatile uint32 SADR;                                            //[0xF0014090] : DMA Channel 000 Source Address Register
    volatile uint32 DADR;                                            //[0xF0014094] : DMA Channel 000 Destination Address Register
    volatile uint32 SHADR;                                           //[0xF0014098] : DMA Channel 000 Shadow Address Register
    volatile uint32 RESERVED[1];                                     //[0xF001409C...0xF001409F] : reserved space
} rba_Reg_DMA_ChanRegs_tst;

typedef struct
{
    volatile uint32 CLC;                                             //[0xF0014000] : DMA Sub-block 0 Clock Control Register
    volatile uint32 RESERVED0[1];                                    //[0xF0014004...0xF0014007] : reserved space
    volatile uint32 ID_SB0;                                          //[0xF0014008] : Module Identification Register
    volatile uint32 OTSS_SB0;                                        //[0xF001400C] : DMA OCDS Trigger Set Select
    volatile uint32 RESERVED1[4];                                    //[0xF0014010...0xF001401F] : reserved space
    volatile uint32 EER;                                             //[0xF0014020] : DMA Enable Error Register 0
    volatile uint32 ERRSR;                                           //[0xF0014024] : DMA Error Status Register 0
    volatile uint32 CLRE;                                            //[0xF0014028] : DMA Clear Error Register 0
    volatile uint32 RESERVED2[1];                                    //[0xF001402C...0xF001402F] : reserved space
    volatile uint32 MExSR;                                           //[0xF0014030] : DMA Move Engine 0 Status Register
    volatile uint32 MExR;                                            //[0xF0014034] : DMA Move Engine 0 Read Register
    volatile uint32 MExINTR;                                         //[0xF0014038] : DMA Move Engine 0 Interrupt Set Register
    volatile uint32 MExPR;                                           //[0xF001403C] : DMA Move Engine 0 Pattern Read Register
    volatile uint32 CHRSTRx0;                                        //[0xF0014040] : DMA Channel Reset Request Register 00
    volatile uint32 RESERVED3[3];                                    //[0xF0014044...0xF001405F] : reserved space
    volatile uint32 HALTREQx0;                                       //[0xF0014050] : DMA Channel Halt Request Register x0
    volatile uint32 RESERVED3a[1];                                   //[0xF0014054] : reserved space
    volatile uint32 HALTCLRx0;                                       //[0xF0014058] : DMA Channel Halt Clear Request Register x0
    volatile uint32 RESERVED3b[1];                                   //[0xF001405C...0xF001405F] : reserved space
    volatile uint32 SUSENRx0;                                        //[0xF0014060] : DMA Suspend Enable Register 00
    volatile uint32 RESERVED4[1];                                    //[0xF0014064...0xF0014067] : reserved space
    volatile uint32 SUSACRx0;                                        //[0xF0014068] : DMA Suspend Acknowledge Register 00
    volatile uint32 RESERVED5[1];                                    //[0xF001406C...0xF001406F] : reserved space
    volatile uint32 CHINTRx0;                                        //[0xF0014070] : DMA Channel Interrupt Set Register 00
    volatile uint32 RESERVED6[3];                                    //[0xF0014074...0xF001407F] : reserved space
    rba_Reg_DMA_ChanRegs_tst       CH[24];
    volatile uint32 RESERVED7[350];                                  //[0xF001437C...0xF00148F7] : reserved space
    volatile uint32 ACCENx1;                                         //[0xF00148F8] : DMA Sub-block 0 Access Enable Register 1
    volatile uint32 ACCENx0;                                         //[0xF00148FC] : DMA Sub-block 0 Access Enable Register 0
    volatile uint32 RESERVED8[448];                                  //[0xF0014900...0xF0014FFF] : reserved space
} rba_Reg_DMA_SbRegs_tst;

typedef struct
{
    rba_Reg_DMA_SbRegs_tst         SB[2];
} rba_Reg_DMA_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_DMA_tst DMA              RBA_REG_ATTR_MEM_BSS_SECTION;

/*
 ***************************************************************************************************
 * USER DEFINED DECLARATIONS START HERE! (do not remove this comment)
 ***************************************************************************************************
*/
/* Macros to access registers in structure DMA_ChanRegs_t */

/* RBA_REG_DMA_CHSR_TCOUNT (rh) */                /* RBA_REG_DMA_CHSR000_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR_TCOUNT_POS               RBA_REG_DMA_CHSR000_TCOUNT_POS
#define RBA_REG_DMA_CHSR_TCOUNT_LEN               RBA_REG_DMA_CHSR000_TCOUNT_LEN

/* RBA_REG_DMA_CHSR_LXO (rh) */                   /* RBA_REG_DMA_CHSR000_LXO (rh) */
#define RBA_REG_DMA_CHSR_LXO_POS                  RBA_REG_DMA_CHSR000_LXO_POS
#define RBA_REG_DMA_CHSR_LXO_LEN                  RBA_REG_DMA_CHSR000_LXO_LEN

/* RBA_REG_DMA_CHSR_WRPS (rh) */                  /* RBA_REG_DMA_CHSR000_WRPS (rh) */
#define RBA_REG_DMA_CHSR_WRPS_POS                 RBA_REG_DMA_CHSR000_WRPS_POS
#define RBA_REG_DMA_CHSR_WRPS_LEN                 RBA_REG_DMA_CHSR000_WRPS_LEN

/* RBA_REG_DMA_CHSR_WRPD (rh) */                  /* RBA_REG_DMA_CHSR000_WRPD (rh) */
#define RBA_REG_DMA_CHSR_WRPD_POS                 RBA_REG_DMA_CHSR000_WRPD_POS
#define RBA_REG_DMA_CHSR_WRPD_LEN                 RBA_REG_DMA_CHSR000_WRPD_LEN

/* RBA_REG_DMA_CHSR_ICH (rh) */                   /* RBA_REG_DMA_CHSR000_ICH (rh) */
#define RBA_REG_DMA_CHSR_ICH_POS                  RBA_REG_DMA_CHSR000_ICH_POS
#define RBA_REG_DMA_CHSR_ICH_LEN                  RBA_REG_DMA_CHSR000_ICH_LEN

/* RBA_REG_DMA_CHSR_IPM (rh) */                   /* RBA_REG_DMA_CHSR000_IPM (rh) */
#define RBA_REG_DMA_CHSR_IPM_POS                  RBA_REG_DMA_CHSR000_IPM_POS
#define RBA_REG_DMA_CHSR_IPM_LEN                  RBA_REG_DMA_CHSR000_IPM_LEN

/* RBA_REG_DMA_CHSR_TRL (rh) */                   /* RBA_REG_DMA_CHSR000_TRL (rh) */
#define RBA_REG_DMA_CHSR_TRL_POS                  RBA_REG_DMA_CHSR000_TRL_POS
#define RBA_REG_DMA_CHSR_TRL_LEN                  RBA_REG_DMA_CHSR000_TRL_LEN

/* RBA_REG_DMA_CHSR_CH (rh) */                    /* RBA_REG_DMA_CHSR000_CH (rh) */
#define RBA_REG_DMA_CHSR_CH_POS                   RBA_REG_DMA_CHSR000_CH_POS
#define RBA_REG_DMA_CHSR_CH_LEN                   RBA_REG_DMA_CHSR000_CH_LEN

/* RBA_REG_DMA_CHSR_HTRE (rh) */                  /* RBA_REG_DMA_CHSR000_HTRE (rh) */
#define RBA_REG_DMA_CHSR_HTRE_POS                 RBA_REG_DMA_CHSR000_HTRE_POS
#define RBA_REG_DMA_CHSR_HTRE_LEN                 RBA_REG_DMA_CHSR000_HTRE_LEN

/* RBA_REG_DMA_CHCR_TREL (rw) */                  /* RBA_REG_DMA_CHCR000_TREL (rw) */
#define RBA_REG_DMA_CHCR_TREL_POS                 RBA_REG_DMA_CHCR000_TREL_POS
#define RBA_REG_DMA_CHCR_TREL_LEN                 RBA_REG_DMA_CHCR000_TREL_LEN

/* RBA_REG_DMA_CHCR_BLKM (rw) */                  /* RBA_REG_DMA_CHCR000_BLKM (rw) */
#define RBA_REG_DMA_CHCR_BLKM_POS                 RBA_REG_DMA_CHCR000_BLKM_POS
#define RBA_REG_DMA_CHCR_BLKM_LEN                 RBA_REG_DMA_CHCR000_BLKM_LEN

/* RBA_REG_DMA_CHCR_RROAT (rw) */                 /* RBA_REG_DMA_CHCR000_RROAT (rw) */
#define RBA_REG_DMA_CHCR_RROAT_POS                RBA_REG_DMA_CHCR000_RROAT_POS
#define RBA_REG_DMA_CHCR_RROAT_LEN                RBA_REG_DMA_CHCR000_RROAT_LEN

/* RBA_REG_DMA_CHCR_CHMODE (rw) */                /* RBA_REG_DMA_CHCR000_CHMODE (rw) */
#define RBA_REG_DMA_CHCR_CHMODE_POS               RBA_REG_DMA_CHCR000_CHMODE_POS
#define RBA_REG_DMA_CHCR_CHMODE_LEN               RBA_REG_DMA_CHCR000_CHMODE_LEN

/* RBA_REG_DMA_CHCR_CHDW (rw) */                  /* RBA_REG_DMA_CHCR000_CHDW (rw) */
#define RBA_REG_DMA_CHCR_CHDW_POS                 RBA_REG_DMA_CHCR000_CHDW_POS
#define RBA_REG_DMA_CHCR_CHDW_LEN                 RBA_REG_DMA_CHCR000_CHDW_LEN

/* RBA_REG_DMA_CHCR_PATSEL (rw) */                /* RBA_REG_DMA_CHCR000_PATSEL (rw) */
#define RBA_REG_DMA_CHCR_PATSEL_POS               RBA_REG_DMA_CHCR000_PATSEL_POS
#define RBA_REG_DMA_CHCR_PATSEL_LEN               RBA_REG_DMA_CHCR000_PATSEL_LEN

/* RBA_REG_DMA_CHCR_ECH (w) */                    /* RBA_REG_DMA_CHCR000_ECH (w) */
#define RBA_REG_DMA_CHCR_ECH_POS                  RBA_REG_DMA_CHCR000_ECH_POS
#define RBA_REG_DMA_CHCR_ECH_LEN                  RBA_REG_DMA_CHCR000_ECH_LEN

/* RBA_REG_DMA_CHCR_DCH (w) */                    /* RBA_REG_DMA_CHCR000_DCH (w) */
#define RBA_REG_DMA_CHCR_DCH_POS                  RBA_REG_DMA_CHCR000_DCH_POS
#define RBA_REG_DMA_CHCR_DCH_LEN                  RBA_REG_DMA_CHCR000_DCH_LEN

/* RBA_REG_DMA_CHCR_PRSEL (rw) */                 /* RBA_REG_DMA_CHCR000_PRSEL (rw) */
#define RBA_REG_DMA_CHCR_PRSEL_POS                RBA_REG_DMA_CHCR000_PRSEL_POS
#define RBA_REG_DMA_CHCR_PRSEL_LEN                RBA_REG_DMA_CHCR000_PRSEL_LEN

/* RBA_REG_DMA_CHCR_SCH (w) */                    /* RBA_REG_DMA_CHCR000_SCH (w) */
#define RBA_REG_DMA_CHCR_SCH_POS                  RBA_REG_DMA_CHCR000_SCH_POS
#define RBA_REG_DMA_CHCR_SCH_LEN                  RBA_REG_DMA_CHCR000_SCH_LEN

/* RBA_REG_DMA_CHCR_CHPRIO (rw) */                /* RBA_REG_DMA_CHCR000_CHPRIO (rw) */
#define RBA_REG_DMA_CHCR_CHPRIO_POS               RBA_REG_DMA_CHCR000_CHPRIO_POS
#define RBA_REG_DMA_CHCR_CHPRIO_LEN               RBA_REG_DMA_CHCR000_CHPRIO_LEN

/* RBA_REG_DMA_CHCR_DMAPRIO (rw) */               /* RBA_REG_DMA_CHCR000_DMAPRIO (rw) */
#define RBA_REG_DMA_CHCR_DMAPRIO_POS              RBA_REG_DMA_CHCR000_DMAPRIO_POS
#define RBA_REG_DMA_CHCR_DMAPRIO_LEN              RBA_REG_DMA_CHCR000_DMAPRIO_LEN

/* RBA_REG_DMA_CHICR_WRPSE (rw) */                /* RBA_REG_DMA_CHICR000_WRPSE (rw) */
#define RBA_REG_DMA_CHICR_WRPSE_POS               RBA_REG_DMA_CHICR000_WRPSE_POS
#define RBA_REG_DMA_CHICR_WRPSE_LEN               RBA_REG_DMA_CHICR000_WRPSE_LEN

/* RBA_REG_DMA_CHICR_WRPDE (rw) */                /* RBA_REG_DMA_CHICR000_WRPDE (rw) */
#define RBA_REG_DMA_CHICR_WRPDE_POS               RBA_REG_DMA_CHICR000_WRPDE_POS
#define RBA_REG_DMA_CHICR_WRPDE_LEN               RBA_REG_DMA_CHICR000_WRPDE_LEN

/* RBA_REG_DMA_CHICR_INTCT (rw) */                /* RBA_REG_DMA_CHICR000_INTCT (rw) */
#define RBA_REG_DMA_CHICR_INTCT_POS               RBA_REG_DMA_CHICR000_INTCT_POS
#define RBA_REG_DMA_CHICR_INTCT_LEN               RBA_REG_DMA_CHICR000_INTCT_LEN

/* RBA_REG_DMA_CHICR_ETRL (rw) */                 /* RBA_REG_DMA_CHICR000_ETRL (rw) */
#define RBA_REG_DMA_CHICR_ETRL_POS                RBA_REG_DMA_CHICR000_ETRL_POS
#define RBA_REG_DMA_CHICR_ETRL_LEN                RBA_REG_DMA_CHICR000_ETRL_LEN

/* RBA_REG_DMA_CHICR_IRDV (rw) */                 /* RBA_REG_DMA_CHICR000_IRDV (rw) */
#define RBA_REG_DMA_CHICR_IRDV_POS                RBA_REG_DMA_CHICR000_IRDV_POS
#define RBA_REG_DMA_CHICR_IRDV_LEN                RBA_REG_DMA_CHICR000_IRDV_LEN

/* RBA_REG_DMA_CHICR_CWRP (w) */                  /* RBA_REG_DMA_CHICR000_CWRP (w) */
#define RBA_REG_DMA_CHICR_CWRP_POS                RBA_REG_DMA_CHICR000_CWRP_POS
#define RBA_REG_DMA_CHICR_CWRP_LEN                RBA_REG_DMA_CHICR000_CWRP_LEN

/* RBA_REG_DMA_CHICR000_CICH (w) */               /* RBA_REG_DMA_CHICR000_CICH (w) */
#define RBA_REG_DMA_CHICR_CICH_POS                RBA_REG_DMA_CHICR000_CICH_POS
#define RBA_REG_DMA_CHICR_CICH_LEN                RBA_REG_DMA_CHICR000_CICH_LEN

/* RBA_REG_DMA_CHICR_CTL (w) */                   /* RBA_REG_DMA_CHICR000_CTL (w) */
#define RBA_REG_DMA_CHICR_CTL_POS                 RBA_REG_DMA_CHICR000_CTL_POS
#define RBA_REG_DMA_CHICR_CTL_LEN                 RBA_REG_DMA_CHICR000_CTL_LEN

/* RBA_REG_DMA_ADRCR_SMF (rw) */                  /* RBA_REG_DMA_ADRCR000_SMF (rw) */
#define RBA_REG_DMA_ADRCR_SMF_POS                 RBA_REG_DMA_ADRCR000_SMF_POS
#define RBA_REG_DMA_ADRCR_SMF_LEN                 RBA_REG_DMA_ADRCR000_SMF_LEN

/* RBA_REG_DMA_ADRCR_INCS (rw) */                 /* RBA_REG_DMA_ADRCR000_INCS (rw) */
#define RBA_REG_DMA_ADRCR_INCS_POS                RBA_REG_DMA_ADRCR000_INCS_POS
#define RBA_REG_DMA_ADRCR_INCS_LEN                RBA_REG_DMA_ADRCR000_INCS_LEN

/* RBA_REG_DMA_ADRCR_DMF (rw) */                  /* RBA_REG_DMA_ADRCR000_DMF (rw) */
#define RBA_REG_DMA_ADRCR_DMF_POS                 RBA_REG_DMA_ADRCR000_DMF_POS
#define RBA_REG_DMA_ADRCR_DMF_LEN                 RBA_REG_DMA_ADRCR000_DMF_LEN

/* RBA_REG_DMA_ADRCR_INCD (rw) */                 /* RBA_REG_DMA_ADRCR000_INCD (rw) */
#define RBA_REG_DMA_ADRCR_INCD_POS                RBA_REG_DMA_ADRCR000_INCD_POS
#define RBA_REG_DMA_ADRCR_INCD_LEN                RBA_REG_DMA_ADRCR000_INCD_LEN

/* RBA_REG_DMA_ADRCR_CBLS (rw) */                 /* RBA_REG_DMA_ADRCR000_CBLS (rw) */
#define RBA_REG_DMA_ADRCR_CBLS_POS                RBA_REG_DMA_ADRCR000_CBLS_POS
#define RBA_REG_DMA_ADRCR_CBLS_LEN                RBA_REG_DMA_ADRCR000_CBLS_LEN

/* RBA_REG_DMA_ADRCR_CBLD (rw) */                 /* RBA_REG_DMA_ADRCR000_CBLD (rw) */
#define RBA_REG_DMA_ADRCR_CBLD_POS                RBA_REG_DMA_ADRCR000_CBLD_POS
#define RBA_REG_DMA_ADRCR_CBLD_LEN                RBA_REG_DMA_ADRCR000_CBLD_LEN

/* RBA_REG_DMA_ADRCR_SHCT (rw) */                 /* RBA_REG_DMA_ADRCR000_SHCT (rw) */
#define RBA_REG_DMA_ADRCR_SHCT_POS                RBA_REG_DMA_ADRCR000_SHCT_POS
#define RBA_REG_DMA_ADRCR_SHCT_LEN                RBA_REG_DMA_ADRCR000_SHCT_LEN

/* RBA_REG_DMA_ADRCR_SHWEN (rw) */                /* RBA_REG_DMA_ADRCR000_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR_SHWEN_POS               RBA_REG_DMA_ADRCR000_SHWEN_POS
#define RBA_REG_DMA_ADRCR_SHWEN_LEN               RBA_REG_DMA_ADRCR000_SHWEN_LEN

/* RBA_REG_DMA_SADR_SADR (rwh) */                 /* RBA_REG_DMA_SADR000_SADR (rwh) */
#define RBA_REG_DMA_SADR_SADR_POS                 RBA_REG_DMA_SADR000_SADR_POS
#define RBA_REG_DMA_SADR_SADR_LEN                 RBA_REG_DMA_SADR000_SADR_LEN

/* RBA_REG_DMA_DADR_DADR (rwh) */                 /* RBA_REG_DMA_DADR000_DADR (rwh) */
#define RBA_REG_DMA_DADR_DADR_POS                 RBA_REG_DMA_DADR000_DADR_POS
#define RBA_REG_DMA_DADR_DADR_LEN                 RBA_REG_DMA_DADR000_DADR_LEN

/* RBA_REG_DMA_SHADR_SHADR (rwh) */               /* RBA_REG_DMA_SHADR000_SHADR (rwh) */
#define RBA_REG_DMA_SHADR_SHADR_POS               RBA_REG_DMA_SHADR000_SHADR_POS
#define RBA_REG_DMA_SHADR_SHADR_LEN               RBA_REG_DMA_SHADR000_SHADR_LEN

/* end of Macros to access registers in structure DMA_ChanRegs_t */

/*
 ***************************************************************************************************
 * USER DEFINED DECLARATIONS END HERE! (do not remove this comment)
 ***************************************************************************************************
*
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

/* RBA_REG_DMA_CLC0_DISR (rw) */
#define RBA_REG_DMA_CLC0_DISR_POS                                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CLC0_DISR_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLC0_DISS (rh) */
#define RBA_REG_DMA_CLC0_DISS_POS                                          RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CLC0_DISS_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLC0_EDIS (rw) */
#define RBA_REG_DMA_CLC0_EDIS_POS                                          RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_CLC0_EDIS_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ID_MOD_REV (r) */
#define RBA_REG_DMA_ID_MODREV_POS                                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ID_MODREV_LEN                                          RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ID_MODTYPE (r) */
#define RBA_REG_DMA_ID_MODTYPE_POS                                         RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ID_MODTYPE_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ID_MODNUMBER (r) */
#define RBA_REG_DMA_ID_MODNUMBER_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ID_MODNUMBER_LEN                                       RBA_REG_DMA_UL(16)

/* RBA_REG_DMA_OTSS_TGS (rw) */
#define RBA_REG_DMA_OTSS_TGS_POS                                           RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_OTSS_TGS_LEN                                           RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_OTSS_BS (rw) */
#define RBA_REG_DMA_OTSS_BS_POS                                            RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_OTSS_BS_LEN                                            RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EER0_ESER (rw) */
#define RBA_REG_DMA_EER0_ESER_POS                                          RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_EER0_ESER_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EER0_EDER (rw) */
#define RBA_REG_DMA_EER0_EDER_POS                                          RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_EER0_EDER_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRSR0_LEC (rh) */
#define RBA_REG_DMA_ERRSR0_LEC_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ERRSR0_LEC_LEN                                         RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_ERRSR0_SER (rh) */
#define RBA_REG_DMA_ERRSR0_SER_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ERRSR0_SER_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRSR0_DER (rh) */
#define RBA_REG_DMA_ERRSR0_DER_POS                                         RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_ERRSR0_DER_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRSR0_FPIER (rh) */
#define RBA_REG_DMA_ERRSR0_FPIER_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_ERRSR0_FPIER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRSR0_SRIER (rh) */
#define RBA_REG_DMA_ERRSR0_SRIER_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_ERRSR0_SRIER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRSR0_PERER (rh) */
#define RBA_REG_DMA_ERRSR0_PERER_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_ERRSR0_PERER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLRE0_CMExSER (w) */
#define RBA_REG_DMA_CLRE0_CMExSER_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CLRE0_CMExSER_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLRE0_CMExDER (w) */
#define RBA_REG_DMA_CLRE0_CMExDER_POS                                      RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CLRE0_CMExDER_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLRE0_CFPIER (w) */
#define RBA_REG_DMA_CLRE0_CFPIER_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CLRE0_CFPIER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLRE0_CSRIER (w) */
#define RBA_REG_DMA_CLRE0_CSRIER_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CLRE0_CSRIER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLRE0_CPERER (w) */
#define RBA_REG_DMA_CLRE0_CPERER_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_CLRE0_CPERER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0SR_RS (rh) */
#define RBA_REG_DMA_ME0SR_RS_POS                                           RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME0SR_RS_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0SR_WS (rh) */
#define RBA_REG_DMA_ME0SR_WS_POS                                           RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ME0SR_WS_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0SR_CH (rh) */
#define RBA_REG_DMA_ME0SR_CH_POS                                           RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME0SR_CH_LEN                                           RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_ME0R_RD00 (rh) */
#define RBA_REG_DMA_ME0R_RD00_POS                                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME0R_RD00_LEN                                          RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME0R_RD01 (rh) */
#define RBA_REG_DMA_ME0R_RD01_POS                                          RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ME0R_RD01_LEN                                          RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME0R_RD02 (rh) */
#define RBA_REG_DMA_ME0R_RD02_POS                                          RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME0R_RD02_LEN                                          RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME0R_RD03 (rh) */
#define RBA_REG_DMA_ME0R_RD03_POS                                          RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ME0R_RD03_LEN                                          RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME0INTR_SIT (w) */
#define RBA_REG_DMA_ME0INTR_SIT_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME0INTR_SIT_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0PR_PAT00 (rw) */
#define RBA_REG_DMA_ME0PR_PAT00_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME0PR_PAT00_LEN                                        RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME0PR_PAT01 (rw) */
#define RBA_REG_DMA_ME0PR_PAT01_POS                                        RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ME0PR_PAT01_LEN                                        RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME0PR_PAT02 (rw) */
#define RBA_REG_DMA_ME0PR_PAT02_POS                                        RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME0PR_PAT02_LEN                                        RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME0PR_PAT03 (rw) */
#define RBA_REG_DMA_ME0PR_PAT03_POS                                        RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ME0PR_PAT03_LEN                                        RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_CHRSTR00_CH0 (rwh) */
#define RBA_REG_DMA_CHRSTR00_CH0_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHRSTR00_CH0_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR00_CH1 (rwh) */
#define RBA_REG_DMA_CHRSTR00_CH1_POS                                       RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHRSTR00_CH1_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR00_CH2 (rwh) */
#define RBA_REG_DMA_CHRSTR00_CH2_POS                                       RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHRSTR00_CH2_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR00_CH3 (rwh) */
#define RBA_REG_DMA_CHRSTR00_CH3_POS                                       RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_CHRSTR00_CH3_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR00_CH4 (rwh) */
#define RBA_REG_DMA_CHRSTR00_CH4_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHRSTR00_CH4_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR00_CH5 (rwh) */
#define RBA_REG_DMA_CHRSTR00_CH5_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHRSTR00_CH5_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR00_CH6 (rwh) */
#define RBA_REG_DMA_CHRSTR00_CH6_POS                                       RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_CHRSTR00_CH6_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR00_CH7 (rwh) */
#define RBA_REG_DMA_CHRSTR00_CH7_POS                                       RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_CHRSTR00_CH7_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR00_CH8 (rwh) */
#define RBA_REG_DMA_CHRSTR00_CH8_POS                                       RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_CHRSTR00_CH8_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR00_CH9 (rwh) */
#define RBA_REG_DMA_CHRSTR00_CH9_POS                                       RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_CHRSTR00_CH9_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR00_CH10 (rwh) */
#define RBA_REG_DMA_CHRSTR00_CH10_POS                                      RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_CHRSTR00_CH10_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR00_CH11 (rwh) */
#define RBA_REG_DMA_CHRSTR00_CH11_POS                                      RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_CHRSTR00_CH11_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR00_CH12 (rwh) */
#define RBA_REG_DMA_CHRSTR00_CH12_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHRSTR00_CH12_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR00_CH13 (rwh) */
#define RBA_REG_DMA_CHRSTR00_CH13_POS                                      RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_CHRSTR00_CH13_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR00_CH14 (rwh) */
#define RBA_REG_DMA_CHRSTR00_CH14_POS                                      RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHRSTR00_CH14_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR00_CH15 (rwh) */
#define RBA_REG_DMA_CHRSTR00_CH15_POS                                      RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHRSTR00_CH15_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR00_CH16 (rwh) */
#define RBA_REG_DMA_CHRSTR00_CH16_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHRSTR00_CH16_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR00_CH17 (rwh) */
#define RBA_REG_DMA_CHRSTR00_CH17_POS                                      RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHRSTR00_CH17_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR00_CH18 (rwh) */
#define RBA_REG_DMA_CHRSTR00_CH18_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHRSTR00_CH18_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR00_CH19 (rwh) */
#define RBA_REG_DMA_CHRSTR00_CH19_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHRSTR00_CH19_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR00_CH20 (rwh) */
#define RBA_REG_DMA_CHRSTR00_CH20_POS                                      RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHRSTR00_CH20_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR00_CH21 (rwh) */
#define RBA_REG_DMA_CHRSTR00_CH21_POS                                      RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHRSTR00_CH21_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR00_CH22 (rwh) */
#define RBA_REG_DMA_CHRSTR00_CH22_POS                                      RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_CHRSTR00_CH22_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR00_CH23 (rwh) */
#define RBA_REG_DMA_CHRSTR00_CH23_POS                                      RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_CHRSTR00_CH23_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR00_SUSEN0 (rw) */
#define RBA_REG_DMA_SUSENR00_SUSEN0_POS                                    RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SUSENR00_SUSEN0_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR00_SUSEN1 (rw) */
#define RBA_REG_DMA_SUSENR00_SUSEN1_POS                                    RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_SUSENR00_SUSEN1_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR00_SUSEN2 (rw) */
#define RBA_REG_DMA_SUSENR00_SUSEN2_POS                                    RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_SUSENR00_SUSEN2_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR00_SUSEN3 (rw) */
#define RBA_REG_DMA_SUSENR00_SUSEN3_POS                                    RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_SUSENR00_SUSEN3_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR00_SUSEN4 (rw) */
#define RBA_REG_DMA_SUSENR00_SUSEN4_POS                                    RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_SUSENR00_SUSEN4_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR00_SUSEN5 (rw) */
#define RBA_REG_DMA_SUSENR00_SUSEN5_POS                                    RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_SUSENR00_SUSEN5_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR00_SUSEN6 (rw) */
#define RBA_REG_DMA_SUSENR00_SUSEN6_POS                                    RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_SUSENR00_SUSEN6_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR00_SUSEN7 (rw) */
#define RBA_REG_DMA_SUSENR00_SUSEN7_POS                                    RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_SUSENR00_SUSEN7_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR00_SUSEN8 (rw) */
#define RBA_REG_DMA_SUSENR00_SUSEN8_POS                                    RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_SUSENR00_SUSEN8_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR00_SUSEN9 (rw) */
#define RBA_REG_DMA_SUSENR00_SUSEN9_POS                                    RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_SUSENR00_SUSEN9_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR00_SUSEN10 (rw) */
#define RBA_REG_DMA_SUSENR00_SUSEN10_POS                                   RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_SUSENR00_SUSEN10_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR00_SUSEN11 (rw) */
#define RBA_REG_DMA_SUSENR00_SUSEN11_POS                                   RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_SUSENR00_SUSEN11_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR00_SUSEN12 (rw) */
#define RBA_REG_DMA_SUSENR00_SUSEN12_POS                                   RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_SUSENR00_SUSEN12_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR00_SUSEN13 (rw) */
#define RBA_REG_DMA_SUSENR00_SUSEN13_POS                                   RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_SUSENR00_SUSEN13_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR00_SUSEN14 (rw) */
#define RBA_REG_DMA_SUSENR00_SUSEN14_POS                                   RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_SUSENR00_SUSEN14_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR00_SUSEN15 (rw) */
#define RBA_REG_DMA_SUSENR00_SUSEN15_POS                                   RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_SUSENR00_SUSEN15_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR00_SUSEN16 (rw) */
#define RBA_REG_DMA_SUSENR00_SUSEN16_POS                                   RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_SUSENR00_SUSEN16_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR00_SUSEN17 (rw) */
#define RBA_REG_DMA_SUSENR00_SUSEN17_POS                                   RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_SUSENR00_SUSEN17_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR00_SUSEN18 (rw) */
#define RBA_REG_DMA_SUSENR00_SUSEN18_POS                                   RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_SUSENR00_SUSEN18_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR00_SUSEN19 (rw) */
#define RBA_REG_DMA_SUSENR00_SUSEN19_POS                                   RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_SUSENR00_SUSEN19_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR00_SUSEN20 (rw) */
#define RBA_REG_DMA_SUSENR00_SUSEN20_POS                                   RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_SUSENR00_SUSEN20_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR00_SUSEN21 (rw) */
#define RBA_REG_DMA_SUSENR00_SUSEN21_POS                                   RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_SUSENR00_SUSEN21_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR00_SUSEN22 (rw) */
#define RBA_REG_DMA_SUSENR00_SUSEN22_POS                                   RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_SUSENR00_SUSEN22_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR00_SUSEN23 (rw) */
#define RBA_REG_DMA_SUSENR00_SUSEN23_POS                                   RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_SUSENR00_SUSEN23_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR00_SUSAC0 (rh) */
#define RBA_REG_DMA_SUSACR00_SUSAC0_POS                                    RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SUSACR00_SUSAC0_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR00_SUSAC1 (rh) */
#define RBA_REG_DMA_SUSACR00_SUSAC1_POS                                    RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_SUSACR00_SUSAC1_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR00_SUSAC2 (rh) */
#define RBA_REG_DMA_SUSACR00_SUSAC2_POS                                    RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_SUSACR00_SUSAC2_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR00_SUSAC3 (rh) */
#define RBA_REG_DMA_SUSACR00_SUSAC3_POS                                    RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_SUSACR00_SUSAC3_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR00_SUSAC4 (rh) */
#define RBA_REG_DMA_SUSACR00_SUSAC4_POS                                    RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_SUSACR00_SUSAC4_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR00_SUSAC5 (rh) */
#define RBA_REG_DMA_SUSACR00_SUSAC5_POS                                    RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_SUSACR00_SUSAC5_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR00_SUSAC6 (rh) */
#define RBA_REG_DMA_SUSACR00_SUSAC6_POS                                    RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_SUSACR00_SUSAC6_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR00_SUSAC7 (rh) */
#define RBA_REG_DMA_SUSACR00_SUSAC7_POS                                    RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_SUSACR00_SUSAC7_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR00_SUSAC8 (rh) */
#define RBA_REG_DMA_SUSACR00_SUSAC8_POS                                    RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_SUSACR00_SUSAC8_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR00_SUSAC9 (rh) */
#define RBA_REG_DMA_SUSACR00_SUSAC9_POS                                    RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_SUSACR00_SUSAC9_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR00_SUSAC10 (rh) */
#define RBA_REG_DMA_SUSACR00_SUSAC10_POS                                   RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_SUSACR00_SUSAC10_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR00_SUSAC11 (rh) */
#define RBA_REG_DMA_SUSACR00_SUSAC11_POS                                   RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_SUSACR00_SUSAC11_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR00_SUSAC12 (rh) */
#define RBA_REG_DMA_SUSACR00_SUSAC12_POS                                   RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_SUSACR00_SUSAC12_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR00_SUSAC13 (rh) */
#define RBA_REG_DMA_SUSACR00_SUSAC13_POS                                   RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_SUSACR00_SUSAC13_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR00_SUSAC14 (rh) */
#define RBA_REG_DMA_SUSACR00_SUSAC14_POS                                   RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_SUSACR00_SUSAC14_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR00_SUSAC15 (rh) */
#define RBA_REG_DMA_SUSACR00_SUSAC15_POS                                   RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_SUSACR00_SUSAC15_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR00_SUSAC16 (rh) */
#define RBA_REG_DMA_SUSACR00_SUSAC16_POS                                   RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_SUSACR00_SUSAC16_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR00_SUSAC17 (rh) */
#define RBA_REG_DMA_SUSACR00_SUSAC17_POS                                   RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_SUSACR00_SUSAC17_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR00_SUSAC18 (rh) */
#define RBA_REG_DMA_SUSACR00_SUSAC18_POS                                   RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_SUSACR00_SUSAC18_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR00_SUSAC19 (rh) */
#define RBA_REG_DMA_SUSACR00_SUSAC19_POS                                   RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_SUSACR00_SUSAC19_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR00_SUSAC20 (rh) */
#define RBA_REG_DMA_SUSACR00_SUSAC20_POS                                   RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_SUSACR00_SUSAC20_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR00_SUSAC21 (rh) */
#define RBA_REG_DMA_SUSACR00_SUSAC21_POS                                   RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_SUSACR00_SUSAC21_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR00_SUSAC22 (rh) */
#define RBA_REG_DMA_SUSACR00_SUSAC22_POS                                   RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_SUSACR00_SUSAC22_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR00_SUSAC23 (rh) */
#define RBA_REG_DMA_SUSACR00_SUSAC23_POS                                   RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_SUSACR00_SUSAC23_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR00_SIT0 (w) */
#define RBA_REG_DMA_CHINTR00_SIT0_POS                                      RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHINTR00_SIT0_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR00_SIT1 (w) */
#define RBA_REG_DMA_CHINTR00_SIT1_POS                                      RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHINTR00_SIT1_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR00_SIT2 (w) */
#define RBA_REG_DMA_CHINTR00_SIT2_POS                                      RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHINTR00_SIT2_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR00_SIT3 (w) */
#define RBA_REG_DMA_CHINTR00_SIT3_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_CHINTR00_SIT3_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR00_SIT4 (w) */
#define RBA_REG_DMA_CHINTR00_SIT4_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHINTR00_SIT4_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR00_SIT5 (w) */
#define RBA_REG_DMA_CHINTR00_SIT5_POS                                      RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHINTR00_SIT5_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR00_SIT6 (w) */
#define RBA_REG_DMA_CHINTR00_SIT6_POS                                      RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_CHINTR00_SIT6_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR00_SIT7 (w) */
#define RBA_REG_DMA_CHINTR00_SIT7_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_CHINTR00_SIT7_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR00_SIT8 (w) */
#define RBA_REG_DMA_CHINTR00_SIT8_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_CHINTR00_SIT8_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR00_SIT9 (w) */
#define RBA_REG_DMA_CHINTR00_SIT9_POS                                      RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_CHINTR00_SIT9_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR00_SIT10 (w) */
#define RBA_REG_DMA_CHINTR00_SIT10_POS                                     RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_CHINTR00_SIT10_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR00_SIT11 (w) */
#define RBA_REG_DMA_CHINTR00_SIT11_POS                                     RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_CHINTR00_SIT11_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR00_SIT12 (w) */
#define RBA_REG_DMA_CHINTR00_SIT12_POS                                     RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHINTR00_SIT12_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR00_SIT13 (w) */
#define RBA_REG_DMA_CHINTR00_SIT13_POS                                     RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_CHINTR00_SIT13_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR00_SIT14 (w) */
#define RBA_REG_DMA_CHINTR00_SIT14_POS                                     RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHINTR00_SIT14_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR00_SIT15 (w) */
#define RBA_REG_DMA_CHINTR00_SIT15_POS                                     RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHINTR00_SIT15_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR00_SIT16 (w) */
#define RBA_REG_DMA_CHINTR00_SIT16_POS                                     RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHINTR00_SIT16_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR00_SIT17 (w) */
#define RBA_REG_DMA_CHINTR00_SIT17_POS                                     RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHINTR00_SIT17_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR00_SIT18 (w) */
#define RBA_REG_DMA_CHINTR00_SIT18_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHINTR00_SIT18_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR00_SIT19 (w) */
#define RBA_REG_DMA_CHINTR00_SIT19_POS                                     RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHINTR00_SIT19_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR00_SIT20 (w) */
#define RBA_REG_DMA_CHINTR00_SIT20_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHINTR00_SIT20_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR00_SIT21 (w) */
#define RBA_REG_DMA_CHINTR00_SIT21_POS                                     RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHINTR00_SIT21_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR00_SIT22 (w) */
#define RBA_REG_DMA_CHINTR00_SIT22_POS                                     RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_CHINTR00_SIT22_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR00_SIT23 (w) */
#define RBA_REG_DMA_CHINTR00_SIT23_POS                                     RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_CHINTR00_SIT23_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR000_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR000_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR000_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR000_LXO (rh) */
#define RBA_REG_DMA_CHSR000_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR000_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR000_WRPS (rh) */
#define RBA_REG_DMA_CHSR000_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR000_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR000_WRPD (rh) */
#define RBA_REG_DMA_CHSR000_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR000_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR000_ICH (rh) */
#define RBA_REG_DMA_CHSR000_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR000_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR000_IPM (rh) */
#define RBA_REG_DMA_CHSR000_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR000_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR000_TRL (rh) */
#define RBA_REG_DMA_CHSR000_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR000_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR000_CH (rh) */
#define RBA_REG_DMA_CHSR000_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR000_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR000_HTRE (rh) */
#define RBA_REG_DMA_CHSR000_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR000_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR000_TREL (rw) */
#define RBA_REG_DMA_CHCR000_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR000_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR000_BLKM (rw) */
#define RBA_REG_DMA_CHCR000_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR000_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR000_RROAT (rw) */
#define RBA_REG_DMA_CHCR000_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR000_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR000_CHMODE (rw) */
#define RBA_REG_DMA_CHCR000_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR000_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR000_CHDW (rw) */
#define RBA_REG_DMA_CHCR000_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR000_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR000_PATSEL (rw) */
#define RBA_REG_DMA_CHCR000_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR000_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR000_ECH (w) */
#define RBA_REG_DMA_CHCR000_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR000_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR000_DCH (w) */
#define RBA_REG_DMA_CHCR000_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR000_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR000_PRSEL (rw) */
#define RBA_REG_DMA_CHCR000_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR000_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR000_SCH (w) */
#define RBA_REG_DMA_CHCR000_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR000_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR000_WRPSE (rw) */
#define RBA_REG_DMA_CHICR000_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR000_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR000_WRPDE (rw) */
#define RBA_REG_DMA_CHICR000_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR000_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR000_INTCT (rw) */
#define RBA_REG_DMA_CHICR000_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR000_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR000_ETRL (rw) */
#define RBA_REG_DMA_CHICR000_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR000_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR000_IRDV (rw) */
#define RBA_REG_DMA_CHICR000_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR000_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR000_CWRP (w) */
#define RBA_REG_DMA_CHICR000_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR000_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR000_CICH (w) */
#define RBA_REG_DMA_CHICR000_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR000_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR000_CTL (w) */
#define RBA_REG_DMA_CHICR000_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR000_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR000_SMF (rw) */
#define RBA_REG_DMA_ADRCR000_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR000_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR000_INCS (rw) */
#define RBA_REG_DMA_ADRCR000_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR000_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR000_DMF (rw) */
#define RBA_REG_DMA_ADRCR000_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR000_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR000_INCD (rw) */
#define RBA_REG_DMA_ADRCR000_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR000_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR000_CBLS (rw) */
#define RBA_REG_DMA_ADRCR000_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR000_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR000_CBLD (rw) */
#define RBA_REG_DMA_ADRCR000_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR000_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR000_SHCT (rw) */
#define RBA_REG_DMA_ADRCR000_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR000_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR000_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR000_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR000_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SADR000_SADR (rwh) */
#define RBA_REG_DMA_SADR000_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR000_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR000_DADR (rwh) */
#define RBA_REG_DMA_DADR000_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR000_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR000_SHADR (rwh) */
#define RBA_REG_DMA_SHADR000_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR000_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR001_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR001_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR001_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR001_LXO (rh) */
#define RBA_REG_DMA_CHSR001_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR001_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR001_WRPS (rh) */
#define RBA_REG_DMA_CHSR001_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR001_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR001_WRPD (rh) */
#define RBA_REG_DMA_CHSR001_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR001_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR001_ICH (rh) */
#define RBA_REG_DMA_CHSR001_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR001_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR001_IPM (rh) */
#define RBA_REG_DMA_CHSR001_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR001_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR001_TRL (rh) */
#define RBA_REG_DMA_CHSR001_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR001_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR001_CH (rh) */
#define RBA_REG_DMA_CHSR001_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR001_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR001_HTRE (rh) */
#define RBA_REG_DMA_CHSR001_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR001_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR001_TREL (rw) */
#define RBA_REG_DMA_CHCR001_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR001_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR001_BLKM (rw) */
#define RBA_REG_DMA_CHCR001_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR001_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR001_RROAT (rw) */
#define RBA_REG_DMA_CHCR001_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR001_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR001_CHMODE (rw) */
#define RBA_REG_DMA_CHCR001_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR001_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR001_CHDW (rw) */
#define RBA_REG_DMA_CHCR001_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR001_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR001_PATSEL (rw) */
#define RBA_REG_DMA_CHCR001_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR001_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR001_ECH (w) */
#define RBA_REG_DMA_CHCR001_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR001_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR001_DCH (w) */
#define RBA_REG_DMA_CHCR001_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR001_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR001_PRSEL (rw) */
#define RBA_REG_DMA_CHCR001_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR001_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR001_SCH (w) */
#define RBA_REG_DMA_CHCR001_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR001_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR001_WRPSE (rw) */
#define RBA_REG_DMA_CHICR001_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR001_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR001_WRPDE (rw) */
#define RBA_REG_DMA_CHICR001_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR001_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR001_INTCT (rw) */
#define RBA_REG_DMA_CHICR001_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR001_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR001_ETRL (rw) */
#define RBA_REG_DMA_CHICR001_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR001_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR001_IRDV (rw) */
#define RBA_REG_DMA_CHICR001_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR001_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR001_CWRP (w) */
#define RBA_REG_DMA_CHICR001_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR001_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR001_CICH (w) */
#define RBA_REG_DMA_CHICR001_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR001_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR001_CTL (w) */
#define RBA_REG_DMA_CHICR001_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR001_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR001_RES (r) */
#define RBA_REG_DMA_CHICR001_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR001_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR001_SMF (rw) */
#define RBA_REG_DMA_ADRCR001_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR001_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR001_INCS (rw) */
#define RBA_REG_DMA_ADRCR001_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR001_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR001_DMF (rw) */
#define RBA_REG_DMA_ADRCR001_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR001_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR001_INCD (rw) */
#define RBA_REG_DMA_ADRCR001_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR001_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR001_CBLS (rw) */
#define RBA_REG_DMA_ADRCR001_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR001_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR001_CBLD (rw) */
#define RBA_REG_DMA_ADRCR001_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR001_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR001_SHCT (rw) */
#define RBA_REG_DMA_ADRCR001_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR001_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR001_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR001_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR001_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR001_RES (r) */
#define RBA_REG_DMA_ADRCR001_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR001_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR001_SADR (rwh) */
#define RBA_REG_DMA_SADR001_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR001_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR001_DADR (rwh) */
#define RBA_REG_DMA_DADR001_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR001_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR001_SHADR (rwh) */
#define RBA_REG_DMA_SHADR001_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR001_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR002_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR002_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR002_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR002_LXO (rh) */
#define RBA_REG_DMA_CHSR002_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR002_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR002_WRPS (rh) */
#define RBA_REG_DMA_CHSR002_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR002_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR002_WRPD (rh) */
#define RBA_REG_DMA_CHSR002_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR002_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR002_ICH (rh) */
#define RBA_REG_DMA_CHSR002_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR002_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR002_IPM (rh) */
#define RBA_REG_DMA_CHSR002_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR002_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR002_TRL (rh) */
#define RBA_REG_DMA_CHSR002_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR002_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR002_CH (rh) */
#define RBA_REG_DMA_CHSR002_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR002_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR002_HTRE (rh) */
#define RBA_REG_DMA_CHSR002_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR002_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR002_RES (r) */
#define RBA_REG_DMA_CHSR002_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR002_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR002_TREL (rw) */
#define RBA_REG_DMA_CHCR002_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR002_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR002_BLKM (rw) */
#define RBA_REG_DMA_CHCR002_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR002_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR002_RROAT (rw) */
#define RBA_REG_DMA_CHCR002_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR002_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR002_CHMODE (rw) */
#define RBA_REG_DMA_CHCR002_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR002_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR002_CHDW (rw) */
#define RBA_REG_DMA_CHCR002_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR002_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR002_PATSEL (rw) */
#define RBA_REG_DMA_CHCR002_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR002_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR002_ECH (w) */
#define RBA_REG_DMA_CHCR002_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR002_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR002_DCH (w) */
#define RBA_REG_DMA_CHCR002_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR002_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR002_PRSEL (rw) */
#define RBA_REG_DMA_CHCR002_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR002_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR002_SCH (w) */
#define RBA_REG_DMA_CHCR002_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR002_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR002_RES (r) */
#define RBA_REG_DMA_CHCR002_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR002_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR002_WRPSE (rw) */
#define RBA_REG_DMA_CHICR002_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR002_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR002_WRPDE (rw) */
#define RBA_REG_DMA_CHICR002_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR002_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR002_INTCT (rw) */
#define RBA_REG_DMA_CHICR002_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR002_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR002_ETRL (rw) */
#define RBA_REG_DMA_CHICR002_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR002_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR002_IRDV (rw) */
#define RBA_REG_DMA_CHICR002_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR002_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR002_CWRP (w) */
#define RBA_REG_DMA_CHICR002_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR002_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR002_CICH (w) */
#define RBA_REG_DMA_CHICR002_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR002_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR002_CTL (w) */
#define RBA_REG_DMA_CHICR002_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR002_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR002_RES (r) */
#define RBA_REG_DMA_CHICR002_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR002_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR002_SMF (rw) */
#define RBA_REG_DMA_ADRCR002_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR002_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR002_INCS (rw) */
#define RBA_REG_DMA_ADRCR002_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR002_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR002_DMF (rw) */
#define RBA_REG_DMA_ADRCR002_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR002_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR002_INCD (rw) */
#define RBA_REG_DMA_ADRCR002_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR002_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR002_CBLS (rw) */
#define RBA_REG_DMA_ADRCR002_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR002_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR002_CBLD (rw) */
#define RBA_REG_DMA_ADRCR002_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR002_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR002_SHCT (rw) */
#define RBA_REG_DMA_ADRCR002_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR002_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR002_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR002_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR002_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR002_RES (r) */
#define RBA_REG_DMA_ADRCR002_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR002_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR002_SADR (rwh) */
#define RBA_REG_DMA_SADR002_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR002_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR002_DADR (rwh) */
#define RBA_REG_DMA_DADR002_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR002_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR002_SHADR (rwh) */
#define RBA_REG_DMA_SHADR002_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR002_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR003_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR003_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR003_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR003_LXO (rh) */
#define RBA_REG_DMA_CHSR003_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR003_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR003_WRPS (rh) */
#define RBA_REG_DMA_CHSR003_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR003_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR003_WRPD (rh) */
#define RBA_REG_DMA_CHSR003_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR003_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR003_ICH (rh) */
#define RBA_REG_DMA_CHSR003_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR003_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR003_IPM (rh) */
#define RBA_REG_DMA_CHSR003_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR003_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR003_TRL (rh) */
#define RBA_REG_DMA_CHSR003_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR003_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR003_CH (rh) */
#define RBA_REG_DMA_CHSR003_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR003_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR003_HTRE (rh) */
#define RBA_REG_DMA_CHSR003_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR003_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR003_RES (r) */
#define RBA_REG_DMA_CHSR003_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR003_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR003_TREL (rw) */
#define RBA_REG_DMA_CHCR003_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR003_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR003_BLKM (rw) */
#define RBA_REG_DMA_CHCR003_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR003_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR003_RROAT (rw) */
#define RBA_REG_DMA_CHCR003_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR003_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR003_CHMODE (rw) */
#define RBA_REG_DMA_CHCR003_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR003_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR003_CHDW (rw) */
#define RBA_REG_DMA_CHCR003_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR003_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR003_PATSEL (rw) */
#define RBA_REG_DMA_CHCR003_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR003_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR003_ECH (w) */
#define RBA_REG_DMA_CHCR003_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR003_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR003_DCH (w) */
#define RBA_REG_DMA_CHCR003_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR003_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR003_PRSEL (rw) */
#define RBA_REG_DMA_CHCR003_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR003_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR003_SCH (w) */
#define RBA_REG_DMA_CHCR003_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR003_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR003_RES (r) */
#define RBA_REG_DMA_CHCR003_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR003_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR003_WRPSE (rw) */
#define RBA_REG_DMA_CHICR003_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR003_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR003_WRPDE (rw) */
#define RBA_REG_DMA_CHICR003_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR003_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR003_INTCT (rw) */
#define RBA_REG_DMA_CHICR003_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR003_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR003_ETRL (rw) */
#define RBA_REG_DMA_CHICR003_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR003_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR003_IRDV (rw) */
#define RBA_REG_DMA_CHICR003_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR003_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR003_CWRP (w) */
#define RBA_REG_DMA_CHICR003_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR003_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR003_CICH (w) */
#define RBA_REG_DMA_CHICR003_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR003_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR003_CTL (w) */
#define RBA_REG_DMA_CHICR003_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR003_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR003_RES (r) */
#define RBA_REG_DMA_CHICR003_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR003_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR003_SMF (rw) */
#define RBA_REG_DMA_ADRCR003_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR003_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR003_INCS (rw) */
#define RBA_REG_DMA_ADRCR003_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR003_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR003_DMF (rw) */
#define RBA_REG_DMA_ADRCR003_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR003_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR003_INCD (rw) */
#define RBA_REG_DMA_ADRCR003_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR003_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR003_CBLS (rw) */
#define RBA_REG_DMA_ADRCR003_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR003_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR003_CBLD (rw) */
#define RBA_REG_DMA_ADRCR003_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR003_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR003_SHCT (rw) */
#define RBA_REG_DMA_ADRCR003_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR003_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR003_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR003_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR003_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR003_RES (r) */
#define RBA_REG_DMA_ADRCR003_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR003_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR003_SADR (rwh) */
#define RBA_REG_DMA_SADR003_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR003_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR003_DADR (rwh) */
#define RBA_REG_DMA_DADR003_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR003_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR003_SHADR (rwh) */
#define RBA_REG_DMA_SHADR003_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR003_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR004_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR004_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR004_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR004_LXO (rh) */
#define RBA_REG_DMA_CHSR004_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR004_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR004_WRPS (rh) */
#define RBA_REG_DMA_CHSR004_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR004_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR004_WRPD (rh) */
#define RBA_REG_DMA_CHSR004_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR004_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR004_ICH (rh) */
#define RBA_REG_DMA_CHSR004_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR004_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR004_IPM (rh) */
#define RBA_REG_DMA_CHSR004_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR004_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR004_TRL (rh) */
#define RBA_REG_DMA_CHSR004_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR004_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR004_CH (rh) */
#define RBA_REG_DMA_CHSR004_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR004_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR004_HTRE (rh) */
#define RBA_REG_DMA_CHSR004_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR004_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR004_RES (r) */
#define RBA_REG_DMA_CHSR004_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR004_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR004_TREL (rw) */
#define RBA_REG_DMA_CHCR004_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR004_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR004_BLKM (rw) */
#define RBA_REG_DMA_CHCR004_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR004_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR004_RROAT (rw) */
#define RBA_REG_DMA_CHCR004_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR004_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR004_CHMODE (rw) */
#define RBA_REG_DMA_CHCR004_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR004_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR004_CHDW (rw) */
#define RBA_REG_DMA_CHCR004_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR004_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR004_PATSEL (rw) */
#define RBA_REG_DMA_CHCR004_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR004_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR004_ECH (w) */
#define RBA_REG_DMA_CHCR004_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR004_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR004_DCH (w) */
#define RBA_REG_DMA_CHCR004_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR004_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR004_PRSEL (rw) */
#define RBA_REG_DMA_CHCR004_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR004_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR004_SCH (w) */
#define RBA_REG_DMA_CHCR004_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR004_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR004_RES (r) */
#define RBA_REG_DMA_CHCR004_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR004_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR004_WRPSE (rw) */
#define RBA_REG_DMA_CHICR004_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR004_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR004_WRPDE (rw) */
#define RBA_REG_DMA_CHICR004_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR004_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR004_INTCT (rw) */
#define RBA_REG_DMA_CHICR004_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR004_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR004_ETRL (rw) */
#define RBA_REG_DMA_CHICR004_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR004_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR004_IRDV (rw) */
#define RBA_REG_DMA_CHICR004_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR004_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR004_CWRP (w) */
#define RBA_REG_DMA_CHICR004_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR004_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR004_CICH (w) */
#define RBA_REG_DMA_CHICR004_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR004_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR004_CTL (w) */
#define RBA_REG_DMA_CHICR004_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR004_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR004_RES (r) */
#define RBA_REG_DMA_CHICR004_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR004_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR004_SMF (rw) */
#define RBA_REG_DMA_ADRCR004_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR004_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR004_INCS (rw) */
#define RBA_REG_DMA_ADRCR004_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR004_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR004_DMF (rw) */
#define RBA_REG_DMA_ADRCR004_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR004_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR004_INCD (rw) */
#define RBA_REG_DMA_ADRCR004_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR004_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR004_CBLS (rw) */
#define RBA_REG_DMA_ADRCR004_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR004_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR004_CBLD (rw) */
#define RBA_REG_DMA_ADRCR004_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR004_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR004_SHCT (rw) */
#define RBA_REG_DMA_ADRCR004_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR004_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR004_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR004_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR004_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR004_RES (r) */
#define RBA_REG_DMA_ADRCR004_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR004_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR004_SADR (rwh) */
#define RBA_REG_DMA_SADR004_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR004_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR004_DADR (rwh) */
#define RBA_REG_DMA_DADR004_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR004_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR004_SHADR (rwh) */
#define RBA_REG_DMA_SHADR004_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR004_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR005_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR005_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR005_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR005_LXO (rh) */
#define RBA_REG_DMA_CHSR005_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR005_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR005_WRPS (rh) */
#define RBA_REG_DMA_CHSR005_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR005_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR005_WRPD (rh) */
#define RBA_REG_DMA_CHSR005_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR005_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR005_ICH (rh) */
#define RBA_REG_DMA_CHSR005_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR005_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR005_IPM (rh) */
#define RBA_REG_DMA_CHSR005_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR005_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR005_TRL (rh) */
#define RBA_REG_DMA_CHSR005_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR005_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR005_CH (rh) */
#define RBA_REG_DMA_CHSR005_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR005_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR005_HTRE (rh) */
#define RBA_REG_DMA_CHSR005_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR005_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR005_RES (r) */
#define RBA_REG_DMA_CHSR005_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR005_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR005_TREL (rw) */
#define RBA_REG_DMA_CHCR005_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR005_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR005_BLKM (rw) */
#define RBA_REG_DMA_CHCR005_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR005_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR005_RROAT (rw) */
#define RBA_REG_DMA_CHCR005_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR005_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR005_CHMODE (rw) */
#define RBA_REG_DMA_CHCR005_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR005_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR005_CHDW (rw) */
#define RBA_REG_DMA_CHCR005_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR005_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR005_PATSEL (rw) */
#define RBA_REG_DMA_CHCR005_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR005_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR005_ECH (w) */
#define RBA_REG_DMA_CHCR005_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR005_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR005_DCH (w) */
#define RBA_REG_DMA_CHCR005_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR005_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR005_PRSEL (rw) */
#define RBA_REG_DMA_CHCR005_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR005_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR005_SCH (w) */
#define RBA_REG_DMA_CHCR005_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR005_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR005_RES (r) */
#define RBA_REG_DMA_CHCR005_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR005_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR005_WRPSE (rw) */
#define RBA_REG_DMA_CHICR005_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR005_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR005_WRPDE (rw) */
#define RBA_REG_DMA_CHICR005_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR005_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR005_INTCT (rw) */
#define RBA_REG_DMA_CHICR005_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR005_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR005_ETRL (rw) */
#define RBA_REG_DMA_CHICR005_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR005_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR005_IRDV (rw) */
#define RBA_REG_DMA_CHICR005_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR005_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR005_CWRP (w) */
#define RBA_REG_DMA_CHICR005_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR005_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR005_CICH (w) */
#define RBA_REG_DMA_CHICR005_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR005_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR005_CTL (w) */
#define RBA_REG_DMA_CHICR005_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR005_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR005_RES (r) */
#define RBA_REG_DMA_CHICR005_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR005_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR005_SMF (rw) */
#define RBA_REG_DMA_ADRCR005_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR005_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR005_INCS (rw) */
#define RBA_REG_DMA_ADRCR005_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR005_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR005_DMF (rw) */
#define RBA_REG_DMA_ADRCR005_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR005_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR005_INCD (rw) */
#define RBA_REG_DMA_ADRCR005_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR005_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR005_CBLS (rw) */
#define RBA_REG_DMA_ADRCR005_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR005_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR005_CBLD (rw) */
#define RBA_REG_DMA_ADRCR005_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR005_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR005_SHCT (rw) */
#define RBA_REG_DMA_ADRCR005_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR005_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR005_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR005_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR005_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR005_RES (r) */
#define RBA_REG_DMA_ADRCR005_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR005_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR005_SADR (rwh) */
#define RBA_REG_DMA_SADR005_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR005_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR005_DADR (rwh) */
#define RBA_REG_DMA_DADR005_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR005_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR005_SHADR (rwh) */
#define RBA_REG_DMA_SHADR005_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR005_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR006_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR006_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR006_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR006_LXO (rh) */
#define RBA_REG_DMA_CHSR006_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR006_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR006_WRPS (rh) */
#define RBA_REG_DMA_CHSR006_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR006_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR006_WRPD (rh) */
#define RBA_REG_DMA_CHSR006_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR006_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR006_ICH (rh) */
#define RBA_REG_DMA_CHSR006_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR006_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR006_IPM (rh) */
#define RBA_REG_DMA_CHSR006_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR006_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR006_TRL (rh) */
#define RBA_REG_DMA_CHSR006_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR006_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR006_CH (rh) */
#define RBA_REG_DMA_CHSR006_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR006_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR006_HTRE (rh) */
#define RBA_REG_DMA_CHSR006_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR006_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR006_RES (r) */
#define RBA_REG_DMA_CHSR006_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR006_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR006_TREL (rw) */
#define RBA_REG_DMA_CHCR006_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR006_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR006_BLKM (rw) */
#define RBA_REG_DMA_CHCR006_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR006_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR006_RROAT (rw) */
#define RBA_REG_DMA_CHCR006_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR006_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR006_CHMODE (rw) */
#define RBA_REG_DMA_CHCR006_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR006_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR006_CHDW (rw) */
#define RBA_REG_DMA_CHCR006_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR006_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR006_PATSEL (rw) */
#define RBA_REG_DMA_CHCR006_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR006_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR006_ECH (w) */
#define RBA_REG_DMA_CHCR006_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR006_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR006_DCH (w) */
#define RBA_REG_DMA_CHCR006_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR006_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR006_PRSEL (rw) */
#define RBA_REG_DMA_CHCR006_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR006_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR006_SCH (w) */
#define RBA_REG_DMA_CHCR006_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR006_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR006_RES (r) */
#define RBA_REG_DMA_CHCR006_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR006_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR006_WRPSE (rw) */
#define RBA_REG_DMA_CHICR006_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR006_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR006_WRPDE (rw) */
#define RBA_REG_DMA_CHICR006_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR006_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR006_INTCT (rw) */
#define RBA_REG_DMA_CHICR006_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR006_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR006_ETRL (rw) */
#define RBA_REG_DMA_CHICR006_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR006_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR006_IRDV (rw) */
#define RBA_REG_DMA_CHICR006_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR006_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR006_CWRP (w) */
#define RBA_REG_DMA_CHICR006_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR006_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR006_CICH (w) */
#define RBA_REG_DMA_CHICR006_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR006_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR006_CTL (w) */
#define RBA_REG_DMA_CHICR006_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR006_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR006_RES (r) */
#define RBA_REG_DMA_CHICR006_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR006_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR006_SMF (rw) */
#define RBA_REG_DMA_ADRCR006_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR006_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR006_INCS (rw) */
#define RBA_REG_DMA_ADRCR006_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR006_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR006_DMF (rw) */
#define RBA_REG_DMA_ADRCR006_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR006_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR006_INCD (rw) */
#define RBA_REG_DMA_ADRCR006_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR006_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR006_CBLS (rw) */
#define RBA_REG_DMA_ADRCR006_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR006_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR006_CBLD (rw) */
#define RBA_REG_DMA_ADRCR006_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR006_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR006_SHCT (rw) */
#define RBA_REG_DMA_ADRCR006_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR006_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR006_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR006_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR006_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR006_RES (r) */
#define RBA_REG_DMA_ADRCR006_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR006_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR006_SADR (rwh) */
#define RBA_REG_DMA_SADR006_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR006_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR006_DADR (rwh) */
#define RBA_REG_DMA_DADR006_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR006_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR006_SHADR (rwh) */
#define RBA_REG_DMA_SHADR006_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR006_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR007_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR007_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR007_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR007_LXO (rh) */
#define RBA_REG_DMA_CHSR007_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR007_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR007_WRPS (rh) */
#define RBA_REG_DMA_CHSR007_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR007_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR007_WRPD (rh) */
#define RBA_REG_DMA_CHSR007_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR007_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR007_ICH (rh) */
#define RBA_REG_DMA_CHSR007_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR007_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR007_IPM (rh) */
#define RBA_REG_DMA_CHSR007_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR007_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR007_TRL (rh) */
#define RBA_REG_DMA_CHSR007_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR007_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR007_CH (rh) */
#define RBA_REG_DMA_CHSR007_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR007_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR007_HTRE (rh) */
#define RBA_REG_DMA_CHSR007_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR007_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR007_RES (r) */
#define RBA_REG_DMA_CHSR007_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR007_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR007_TREL (rw) */
#define RBA_REG_DMA_CHCR007_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR007_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR007_BLKM (rw) */
#define RBA_REG_DMA_CHCR007_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR007_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR007_RROAT (rw) */
#define RBA_REG_DMA_CHCR007_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR007_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR007_CHMODE (rw) */
#define RBA_REG_DMA_CHCR007_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR007_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR007_CHDW (rw) */
#define RBA_REG_DMA_CHCR007_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR007_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR007_PATSEL (rw) */
#define RBA_REG_DMA_CHCR007_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR007_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR007_ECH (w) */
#define RBA_REG_DMA_CHCR007_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR007_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR007_DCH (w) */
#define RBA_REG_DMA_CHCR007_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR007_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR007_PRSEL (rw) */
#define RBA_REG_DMA_CHCR007_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR007_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR007_SCH (w) */
#define RBA_REG_DMA_CHCR007_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR007_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR007_RES (r) */
#define RBA_REG_DMA_CHCR007_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR007_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR007_WRPSE (rw) */
#define RBA_REG_DMA_CHICR007_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR007_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR007_WRPDE (rw) */
#define RBA_REG_DMA_CHICR007_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR007_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR007_INTCT (rw) */
#define RBA_REG_DMA_CHICR007_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR007_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR007_ETRL (rw) */
#define RBA_REG_DMA_CHICR007_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR007_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR007_IRDV (rw) */
#define RBA_REG_DMA_CHICR007_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR007_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR007_CWRP (w) */
#define RBA_REG_DMA_CHICR007_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR007_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR007_CICH (w) */
#define RBA_REG_DMA_CHICR007_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR007_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR007_CTL (w) */
#define RBA_REG_DMA_CHICR007_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR007_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR007_RES (r) */
#define RBA_REG_DMA_CHICR007_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR007_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR007_SMF (rw) */
#define RBA_REG_DMA_ADRCR007_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR007_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR007_INCS (rw) */
#define RBA_REG_DMA_ADRCR007_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR007_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR007_DMF (rw) */
#define RBA_REG_DMA_ADRCR007_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR007_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR007_INCD (rw) */
#define RBA_REG_DMA_ADRCR007_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR007_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR007_CBLS (rw) */
#define RBA_REG_DMA_ADRCR007_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR007_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR007_CBLD (rw) */
#define RBA_REG_DMA_ADRCR007_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR007_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR007_SHCT (rw) */
#define RBA_REG_DMA_ADRCR007_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR007_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR007_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR007_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR007_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR007_RES (r) */
#define RBA_REG_DMA_ADRCR007_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR007_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR007_SADR (rwh) */
#define RBA_REG_DMA_SADR007_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR007_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR007_DADR (rwh) */
#define RBA_REG_DMA_DADR007_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR007_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR007_SHADR (rwh) */
#define RBA_REG_DMA_SHADR007_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR007_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR008_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR008_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR008_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR008_LXO (rh) */
#define RBA_REG_DMA_CHSR008_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR008_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR008_WRPS (rh) */
#define RBA_REG_DMA_CHSR008_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR008_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR008_WRPD (rh) */
#define RBA_REG_DMA_CHSR008_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR008_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR008_ICH (rh) */
#define RBA_REG_DMA_CHSR008_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR008_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR008_IPM (rh) */
#define RBA_REG_DMA_CHSR008_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR008_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR008_TRL (rh) */
#define RBA_REG_DMA_CHSR008_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR008_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR008_CH (rh) */
#define RBA_REG_DMA_CHSR008_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR008_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR008_HTRE (rh) */
#define RBA_REG_DMA_CHSR008_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR008_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR008_RES (r) */
#define RBA_REG_DMA_CHSR008_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR008_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR008_TREL (rw) */
#define RBA_REG_DMA_CHCR008_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR008_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR008_BLKM (rw) */
#define RBA_REG_DMA_CHCR008_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR008_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR008_RROAT (rw) */
#define RBA_REG_DMA_CHCR008_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR008_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR008_CHMODE (rw) */
#define RBA_REG_DMA_CHCR008_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR008_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR008_CHDW (rw) */
#define RBA_REG_DMA_CHCR008_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR008_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR008_PATSEL (rw) */
#define RBA_REG_DMA_CHCR008_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR008_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR008_ECH (w) */
#define RBA_REG_DMA_CHCR008_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR008_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR008_DCH (w) */
#define RBA_REG_DMA_CHCR008_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR008_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR008_PRSEL (rw) */
#define RBA_REG_DMA_CHCR008_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR008_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR008_SCH (w) */
#define RBA_REG_DMA_CHCR008_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR008_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR008_RES (r) */
#define RBA_REG_DMA_CHCR008_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR008_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR008_WRPSE (rw) */
#define RBA_REG_DMA_CHICR008_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR008_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR008_WRPDE (rw) */
#define RBA_REG_DMA_CHICR008_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR008_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR008_INTCT (rw) */
#define RBA_REG_DMA_CHICR008_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR008_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR008_ETRL (rw) */
#define RBA_REG_DMA_CHICR008_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR008_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR008_IRDV (rw) */
#define RBA_REG_DMA_CHICR008_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR008_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR008_CWRP (w) */
#define RBA_REG_DMA_CHICR008_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR008_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR008_CICH (w) */
#define RBA_REG_DMA_CHICR008_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR008_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR008_CTL (w) */
#define RBA_REG_DMA_CHICR008_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR008_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR008_RES (r) */
#define RBA_REG_DMA_CHICR008_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR008_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR008_SMF (rw) */
#define RBA_REG_DMA_ADRCR008_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR008_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR008_INCS (rw) */
#define RBA_REG_DMA_ADRCR008_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR008_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR008_DMF (rw) */
#define RBA_REG_DMA_ADRCR008_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR008_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR008_INCD (rw) */
#define RBA_REG_DMA_ADRCR008_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR008_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR008_CBLS (rw) */
#define RBA_REG_DMA_ADRCR008_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR008_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR008_CBLD (rw) */
#define RBA_REG_DMA_ADRCR008_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR008_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR008_SHCT (rw) */
#define RBA_REG_DMA_ADRCR008_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR008_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR008_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR008_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR008_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR008_RES (r) */
#define RBA_REG_DMA_ADRCR008_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR008_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR008_SADR (rwh) */
#define RBA_REG_DMA_SADR008_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR008_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR008_DADR (rwh) */
#define RBA_REG_DMA_DADR008_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR008_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR008_SHADR (rwh) */
#define RBA_REG_DMA_SHADR008_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR008_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR009_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR009_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR009_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR009_LXO (rh) */
#define RBA_REG_DMA_CHSR009_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR009_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR009_WRPS (rh) */
#define RBA_REG_DMA_CHSR009_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR009_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR009_WRPD (rh) */
#define RBA_REG_DMA_CHSR009_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR009_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR009_ICH (rh) */
#define RBA_REG_DMA_CHSR009_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR009_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR009_IPM (rh) */
#define RBA_REG_DMA_CHSR009_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR009_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR009_TRL (rh) */
#define RBA_REG_DMA_CHSR009_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR009_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR009_CH (rh) */
#define RBA_REG_DMA_CHSR009_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR009_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR009_HTRE (rh) */
#define RBA_REG_DMA_CHSR009_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR009_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR009_RES (r) */
#define RBA_REG_DMA_CHSR009_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR009_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR009_TREL (rw) */
#define RBA_REG_DMA_CHCR009_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR009_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR009_BLKM (rw) */
#define RBA_REG_DMA_CHCR009_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR009_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR009_RROAT (rw) */
#define RBA_REG_DMA_CHCR009_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR009_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR009_CHMODE (rw) */
#define RBA_REG_DMA_CHCR009_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR009_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR009_CHDW (rw) */
#define RBA_REG_DMA_CHCR009_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR009_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR009_PATSEL (rw) */
#define RBA_REG_DMA_CHCR009_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR009_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR009_ECH (w) */
#define RBA_REG_DMA_CHCR009_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR009_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR009_DCH (w) */
#define RBA_REG_DMA_CHCR009_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR009_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR009_PRSEL (rw) */
#define RBA_REG_DMA_CHCR009_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR009_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR009_SCH (w) */
#define RBA_REG_DMA_CHCR009_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR009_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR009_RES (r) */
#define RBA_REG_DMA_CHCR009_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR009_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR009_WRPSE (rw) */
#define RBA_REG_DMA_CHICR009_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR009_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR009_WRPDE (rw) */
#define RBA_REG_DMA_CHICR009_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR009_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR009_INTCT (rw) */
#define RBA_REG_DMA_CHICR009_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR009_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR009_ETRL (rw) */
#define RBA_REG_DMA_CHICR009_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR009_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR009_IRDV (rw) */
#define RBA_REG_DMA_CHICR009_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR009_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR009_CWRP (w) */
#define RBA_REG_DMA_CHICR009_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR009_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR009_CICH (w) */
#define RBA_REG_DMA_CHICR009_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR009_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR009_CTL (w) */
#define RBA_REG_DMA_CHICR009_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR009_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR009_RES (r) */
#define RBA_REG_DMA_CHICR009_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR009_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR009_SMF (rw) */
#define RBA_REG_DMA_ADRCR009_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR009_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR009_INCS (rw) */
#define RBA_REG_DMA_ADRCR009_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR009_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR009_DMF (rw) */
#define RBA_REG_DMA_ADRCR009_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR009_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR009_INCD (rw) */
#define RBA_REG_DMA_ADRCR009_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR009_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR009_CBLS (rw) */
#define RBA_REG_DMA_ADRCR009_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR009_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR009_CBLD (rw) */
#define RBA_REG_DMA_ADRCR009_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR009_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR009_SHCT (rw) */
#define RBA_REG_DMA_ADRCR009_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR009_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR009_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR009_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR009_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR009_RES (r) */
#define RBA_REG_DMA_ADRCR009_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR009_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR009_SADR (rwh) */
#define RBA_REG_DMA_SADR009_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR009_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR009_DADR (rwh) */
#define RBA_REG_DMA_DADR009_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR009_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR009_SHADR (rwh) */
#define RBA_REG_DMA_SHADR009_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR009_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR010_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR010_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR010_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR010_LXO (rh) */
#define RBA_REG_DMA_CHSR010_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR010_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR010_WRPS (rh) */
#define RBA_REG_DMA_CHSR010_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR010_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR010_WRPD (rh) */
#define RBA_REG_DMA_CHSR010_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR010_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR010_ICH (rh) */
#define RBA_REG_DMA_CHSR010_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR010_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR010_IPM (rh) */
#define RBA_REG_DMA_CHSR010_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR010_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR010_TRL (rh) */
#define RBA_REG_DMA_CHSR010_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR010_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR010_CH (rh) */
#define RBA_REG_DMA_CHSR010_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR010_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR010_HTRE (rh) */
#define RBA_REG_DMA_CHSR010_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR010_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR010_RES (r) */
#define RBA_REG_DMA_CHSR010_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR010_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR010_TREL (rw) */
#define RBA_REG_DMA_CHCR010_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR010_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR010_BLKM (rw) */
#define RBA_REG_DMA_CHCR010_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR010_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR010_RROAT (rw) */
#define RBA_REG_DMA_CHCR010_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR010_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR010_CHMODE (rw) */
#define RBA_REG_DMA_CHCR010_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR010_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR010_CHDW (rw) */
#define RBA_REG_DMA_CHCR010_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR010_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR010_PATSEL (rw) */
#define RBA_REG_DMA_CHCR010_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR010_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR010_ECH (w) */
#define RBA_REG_DMA_CHCR010_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR010_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR010_DCH (w) */
#define RBA_REG_DMA_CHCR010_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR010_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR010_PRSEL (rw) */
#define RBA_REG_DMA_CHCR010_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR010_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR010_SCH (w) */
#define RBA_REG_DMA_CHCR010_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR010_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR010_RES (r) */
#define RBA_REG_DMA_CHCR010_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR010_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR010_WRPSE (rw) */
#define RBA_REG_DMA_CHICR010_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR010_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR010_WRPDE (rw) */
#define RBA_REG_DMA_CHICR010_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR010_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR010_INTCT (rw) */
#define RBA_REG_DMA_CHICR010_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR010_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR010_ETRL (rw) */
#define RBA_REG_DMA_CHICR010_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR010_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR010_IRDV (rw) */
#define RBA_REG_DMA_CHICR010_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR010_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR010_CWRP (w) */
#define RBA_REG_DMA_CHICR010_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR010_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR010_CICH (w) */
#define RBA_REG_DMA_CHICR010_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR010_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR010_CTL (w) */
#define RBA_REG_DMA_CHICR010_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR010_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR010_RES (r) */
#define RBA_REG_DMA_CHICR010_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR010_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR010_SMF (rw) */
#define RBA_REG_DMA_ADRCR010_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR010_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR010_INCS (rw) */
#define RBA_REG_DMA_ADRCR010_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR010_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR010_DMF (rw) */
#define RBA_REG_DMA_ADRCR010_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR010_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR010_INCD (rw) */
#define RBA_REG_DMA_ADRCR010_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR010_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR010_CBLS (rw) */
#define RBA_REG_DMA_ADRCR010_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR010_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR010_CBLD (rw) */
#define RBA_REG_DMA_ADRCR010_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR010_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR010_SHCT (rw) */
#define RBA_REG_DMA_ADRCR010_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR010_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR010_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR010_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR010_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR010_RES (r) */
#define RBA_REG_DMA_ADRCR010_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR010_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR010_SADR (rwh) */
#define RBA_REG_DMA_SADR010_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR010_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR010_DADR (rwh) */
#define RBA_REG_DMA_DADR010_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR010_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR010_SHADR (rwh) */
#define RBA_REG_DMA_SHADR010_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR010_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR011_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR011_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR011_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR011_LXO (rh) */
#define RBA_REG_DMA_CHSR011_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR011_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR011_WRPS (rh) */
#define RBA_REG_DMA_CHSR011_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR011_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR011_WRPD (rh) */
#define RBA_REG_DMA_CHSR011_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR011_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR011_ICH (rh) */
#define RBA_REG_DMA_CHSR011_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR011_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR011_IPM (rh) */
#define RBA_REG_DMA_CHSR011_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR011_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR011_TRL (rh) */
#define RBA_REG_DMA_CHSR011_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR011_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR011_CH (rh) */
#define RBA_REG_DMA_CHSR011_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR011_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR011_HTRE (rh) */
#define RBA_REG_DMA_CHSR011_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR011_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR011_RES (r) */
#define RBA_REG_DMA_CHSR011_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR011_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR011_TREL (rw) */
#define RBA_REG_DMA_CHCR011_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR011_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR011_BLKM (rw) */
#define RBA_REG_DMA_CHCR011_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR011_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR011_RROAT (rw) */
#define RBA_REG_DMA_CHCR011_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR011_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR011_CHMODE (rw) */
#define RBA_REG_DMA_CHCR011_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR011_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR011_CHDW (rw) */
#define RBA_REG_DMA_CHCR011_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR011_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR011_PATSEL (rw) */
#define RBA_REG_DMA_CHCR011_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR011_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR011_ECH (w) */
#define RBA_REG_DMA_CHCR011_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR011_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR011_DCH (w) */
#define RBA_REG_DMA_CHCR011_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR011_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR011_PRSEL (rw) */
#define RBA_REG_DMA_CHCR011_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR011_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR011_SCH (w) */
#define RBA_REG_DMA_CHCR011_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR011_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR011_RES (r) */
#define RBA_REG_DMA_CHCR011_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR011_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR011_WRPSE (rw) */
#define RBA_REG_DMA_CHICR011_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR011_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR011_WRPDE (rw) */
#define RBA_REG_DMA_CHICR011_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR011_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR011_INTCT (rw) */
#define RBA_REG_DMA_CHICR011_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR011_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR011_ETRL (rw) */
#define RBA_REG_DMA_CHICR011_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR011_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR011_IRDV (rw) */
#define RBA_REG_DMA_CHICR011_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR011_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR011_CWRP (w) */
#define RBA_REG_DMA_CHICR011_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR011_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR011_CICH (w) */
#define RBA_REG_DMA_CHICR011_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR011_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR011_CTL (w) */
#define RBA_REG_DMA_CHICR011_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR011_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR011_RES (r) */
#define RBA_REG_DMA_CHICR011_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR011_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR011_SMF (rw) */
#define RBA_REG_DMA_ADRCR011_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR011_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR011_INCS (rw) */
#define RBA_REG_DMA_ADRCR011_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR011_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR011_DMF (rw) */
#define RBA_REG_DMA_ADRCR011_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR011_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR011_INCD (rw) */
#define RBA_REG_DMA_ADRCR011_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR011_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR011_CBLS (rw) */
#define RBA_REG_DMA_ADRCR011_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR011_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR011_CBLD (rw) */
#define RBA_REG_DMA_ADRCR011_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR011_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR011_SHCT (rw) */
#define RBA_REG_DMA_ADRCR011_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR011_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR011_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR011_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR011_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR011_RES (r) */
#define RBA_REG_DMA_ADRCR011_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR011_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR011_SADR (rwh) */
#define RBA_REG_DMA_SADR011_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR011_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR011_DADR (rwh) */
#define RBA_REG_DMA_DADR011_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR011_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR011_SHADR (rwh) */
#define RBA_REG_DMA_SHADR011_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR011_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR012_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR012_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR012_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR012_LXO (rh) */
#define RBA_REG_DMA_CHSR012_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR012_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR012_WRPS (rh) */
#define RBA_REG_DMA_CHSR012_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR012_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR012_WRPD (rh) */
#define RBA_REG_DMA_CHSR012_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR012_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR012_ICH (rh) */
#define RBA_REG_DMA_CHSR012_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR012_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR012_IPM (rh) */
#define RBA_REG_DMA_CHSR012_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR012_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR012_TRL (rh) */
#define RBA_REG_DMA_CHSR012_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR012_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR012_CH (rh) */
#define RBA_REG_DMA_CHSR012_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR012_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR012_HTRE (rh) */
#define RBA_REG_DMA_CHSR012_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR012_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR012_RES (r) */
#define RBA_REG_DMA_CHSR012_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR012_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR012_TREL (rw) */
#define RBA_REG_DMA_CHCR012_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR012_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR012_BLKM (rw) */
#define RBA_REG_DMA_CHCR012_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR012_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR012_RROAT (rw) */
#define RBA_REG_DMA_CHCR012_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR012_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR012_CHMODE (rw) */
#define RBA_REG_DMA_CHCR012_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR012_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR012_CHDW (rw) */
#define RBA_REG_DMA_CHCR012_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR012_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR012_PATSEL (rw) */
#define RBA_REG_DMA_CHCR012_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR012_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR012_ECH (w) */
#define RBA_REG_DMA_CHCR012_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR012_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR012_DCH (w) */
#define RBA_REG_DMA_CHCR012_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR012_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR012_PRSEL (rw) */
#define RBA_REG_DMA_CHCR012_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR012_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR012_SCH (w) */
#define RBA_REG_DMA_CHCR012_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR012_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR012_RES (r) */
#define RBA_REG_DMA_CHCR012_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR012_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR012_WRPSE (rw) */
#define RBA_REG_DMA_CHICR012_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR012_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR012_WRPDE (rw) */
#define RBA_REG_DMA_CHICR012_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR012_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR012_INTCT (rw) */
#define RBA_REG_DMA_CHICR012_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR012_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR012_ETRL (rw) */
#define RBA_REG_DMA_CHICR012_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR012_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR012_IRDV (rw) */
#define RBA_REG_DMA_CHICR012_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR012_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR012_CWRP (w) */
#define RBA_REG_DMA_CHICR012_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR012_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR012_CICH (w) */
#define RBA_REG_DMA_CHICR012_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR012_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR012_CTL (w) */
#define RBA_REG_DMA_CHICR012_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR012_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR012_RES (r) */
#define RBA_REG_DMA_CHICR012_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR012_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR012_SMF (rw) */
#define RBA_REG_DMA_ADRCR012_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR012_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR012_INCS (rw) */
#define RBA_REG_DMA_ADRCR012_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR012_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR012_DMF (rw) */
#define RBA_REG_DMA_ADRCR012_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR012_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR012_INCD (rw) */
#define RBA_REG_DMA_ADRCR012_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR012_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR012_CBLS (rw) */
#define RBA_REG_DMA_ADRCR012_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR012_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR012_CBLD (rw) */
#define RBA_REG_DMA_ADRCR012_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR012_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR012_SHCT (rw) */
#define RBA_REG_DMA_ADRCR012_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR012_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR012_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR012_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR012_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR012_RES (r) */
#define RBA_REG_DMA_ADRCR012_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR012_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR012_SADR (rwh) */
#define RBA_REG_DMA_SADR012_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR012_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR012_DADR (rwh) */
#define RBA_REG_DMA_DADR012_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR012_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR012_SHADR (rwh) */
#define RBA_REG_DMA_SHADR012_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR012_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR013_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR013_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR013_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR013_LXO (rh) */
#define RBA_REG_DMA_CHSR013_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR013_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR013_WRPS (rh) */
#define RBA_REG_DMA_CHSR013_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR013_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR013_WRPD (rh) */
#define RBA_REG_DMA_CHSR013_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR013_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR013_ICH (rh) */
#define RBA_REG_DMA_CHSR013_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR013_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR013_IPM (rh) */
#define RBA_REG_DMA_CHSR013_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR013_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR013_TRL (rh) */
#define RBA_REG_DMA_CHSR013_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR013_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR013_CH (rh) */
#define RBA_REG_DMA_CHSR013_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR013_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR013_HTRE (rh) */
#define RBA_REG_DMA_CHSR013_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR013_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR013_RES (r) */
#define RBA_REG_DMA_CHSR013_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR013_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR013_TREL (rw) */
#define RBA_REG_DMA_CHCR013_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR013_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR013_BLKM (rw) */
#define RBA_REG_DMA_CHCR013_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR013_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR013_RROAT (rw) */
#define RBA_REG_DMA_CHCR013_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR013_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR013_CHMODE (rw) */
#define RBA_REG_DMA_CHCR013_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR013_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR013_CHDW (rw) */
#define RBA_REG_DMA_CHCR013_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR013_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR013_PATSEL (rw) */
#define RBA_REG_DMA_CHCR013_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR013_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR013_ECH (w) */
#define RBA_REG_DMA_CHCR013_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR013_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR013_DCH (w) */
#define RBA_REG_DMA_CHCR013_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR013_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR013_PRSEL (rw) */
#define RBA_REG_DMA_CHCR013_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR013_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR013_SCH (w) */
#define RBA_REG_DMA_CHCR013_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR013_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR013_RES (r) */
#define RBA_REG_DMA_CHCR013_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR013_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR013_WRPSE (rw) */
#define RBA_REG_DMA_CHICR013_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR013_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR013_WRPDE (rw) */
#define RBA_REG_DMA_CHICR013_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR013_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR013_INTCT (rw) */
#define RBA_REG_DMA_CHICR013_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR013_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR013_ETRL (rw) */
#define RBA_REG_DMA_CHICR013_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR013_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR013_IRDV (rw) */
#define RBA_REG_DMA_CHICR013_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR013_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR013_CWRP (w) */
#define RBA_REG_DMA_CHICR013_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR013_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR013_CICH (w) */
#define RBA_REG_DMA_CHICR013_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR013_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR013_CTL (w) */
#define RBA_REG_DMA_CHICR013_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR013_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR013_RES (r) */
#define RBA_REG_DMA_CHICR013_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR013_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR013_SMF (rw) */
#define RBA_REG_DMA_ADRCR013_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR013_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR013_INCS (rw) */
#define RBA_REG_DMA_ADRCR013_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR013_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR013_DMF (rw) */
#define RBA_REG_DMA_ADRCR013_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR013_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR013_INCD (rw) */
#define RBA_REG_DMA_ADRCR013_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR013_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR013_CBLS (rw) */
#define RBA_REG_DMA_ADRCR013_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR013_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR013_CBLD (rw) */
#define RBA_REG_DMA_ADRCR013_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR013_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR013_SHCT (rw) */
#define RBA_REG_DMA_ADRCR013_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR013_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR013_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR013_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR013_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR013_RES (r) */
#define RBA_REG_DMA_ADRCR013_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR013_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR013_SADR (rwh) */
#define RBA_REG_DMA_SADR013_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR013_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR013_DADR (rwh) */
#define RBA_REG_DMA_DADR013_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR013_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR013_SHADR (rwh) */
#define RBA_REG_DMA_SHADR013_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR013_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR014_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR014_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR014_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR014_LXO (rh) */
#define RBA_REG_DMA_CHSR014_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR014_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR014_WRPS (rh) */
#define RBA_REG_DMA_CHSR014_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR014_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR014_WRPD (rh) */
#define RBA_REG_DMA_CHSR014_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR014_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR014_ICH (rh) */
#define RBA_REG_DMA_CHSR014_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR014_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR014_IPM (rh) */
#define RBA_REG_DMA_CHSR014_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR014_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR014_TRL (rh) */
#define RBA_REG_DMA_CHSR014_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR014_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR014_CH (rh) */
#define RBA_REG_DMA_CHSR014_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR014_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR014_HTRE (rh) */
#define RBA_REG_DMA_CHSR014_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR014_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR014_RES (r) */
#define RBA_REG_DMA_CHSR014_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR014_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR014_TREL (rw) */
#define RBA_REG_DMA_CHCR014_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR014_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR014_BLKM (rw) */
#define RBA_REG_DMA_CHCR014_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR014_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR014_RROAT (rw) */
#define RBA_REG_DMA_CHCR014_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR014_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR014_CHMODE (rw) */
#define RBA_REG_DMA_CHCR014_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR014_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR014_CHDW (rw) */
#define RBA_REG_DMA_CHCR014_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR014_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR014_PATSEL (rw) */
#define RBA_REG_DMA_CHCR014_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR014_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR014_ECH (w) */
#define RBA_REG_DMA_CHCR014_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR014_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR014_DCH (w) */
#define RBA_REG_DMA_CHCR014_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR014_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR014_PRSEL (rw) */
#define RBA_REG_DMA_CHCR014_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR014_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR014_SCH (w) */
#define RBA_REG_DMA_CHCR014_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR014_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR014_RES (r) */
#define RBA_REG_DMA_CHCR014_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR014_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR014_WRPSE (rw) */
#define RBA_REG_DMA_CHICR014_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR014_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR014_WRPDE (rw) */
#define RBA_REG_DMA_CHICR014_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR014_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR014_INTCT (rw) */
#define RBA_REG_DMA_CHICR014_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR014_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR014_ETRL (rw) */
#define RBA_REG_DMA_CHICR014_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR014_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR014_IRDV (rw) */
#define RBA_REG_DMA_CHICR014_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR014_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR014_CWRP (w) */
#define RBA_REG_DMA_CHICR014_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR014_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR014_CICH (w) */
#define RBA_REG_DMA_CHICR014_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR014_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR014_CTL (w) */
#define RBA_REG_DMA_CHICR014_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR014_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR014_RES (r) */
#define RBA_REG_DMA_CHICR014_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR014_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR014_SMF (rw) */
#define RBA_REG_DMA_ADRCR014_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR014_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR014_INCS (rw) */
#define RBA_REG_DMA_ADRCR014_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR014_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR014_DMF (rw) */
#define RBA_REG_DMA_ADRCR014_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR014_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR014_INCD (rw) */
#define RBA_REG_DMA_ADRCR014_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR014_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR014_CBLS (rw) */
#define RBA_REG_DMA_ADRCR014_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR014_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR014_CBLD (rw) */
#define RBA_REG_DMA_ADRCR014_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR014_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR014_SHCT (rw) */
#define RBA_REG_DMA_ADRCR014_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR014_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR014_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR014_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR014_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR014_RES (r) */
#define RBA_REG_DMA_ADRCR014_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR014_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR014_SADR (rwh) */
#define RBA_REG_DMA_SADR014_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR014_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR014_DADR (rwh) */
#define RBA_REG_DMA_DADR014_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR014_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR014_SHADR (rwh) */
#define RBA_REG_DMA_SHADR014_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR014_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR015_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR015_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR015_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR015_LXO (rh) */
#define RBA_REG_DMA_CHSR015_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR015_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR015_WRPS (rh) */
#define RBA_REG_DMA_CHSR015_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR015_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR015_WRPD (rh) */
#define RBA_REG_DMA_CHSR015_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR015_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR015_ICH (rh) */
#define RBA_REG_DMA_CHSR015_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR015_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR015_IPM (rh) */
#define RBA_REG_DMA_CHSR015_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR015_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR015_TRL (rh) */
#define RBA_REG_DMA_CHSR015_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR015_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR015_CH (rh) */
#define RBA_REG_DMA_CHSR015_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR015_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR015_HTRE (rh) */
#define RBA_REG_DMA_CHSR015_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR015_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR015_RES (r) */
#define RBA_REG_DMA_CHSR015_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR015_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR015_TREL (rw) */
#define RBA_REG_DMA_CHCR015_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR015_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR015_BLKM (rw) */
#define RBA_REG_DMA_CHCR015_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR015_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR015_RROAT (rw) */
#define RBA_REG_DMA_CHCR015_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR015_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR015_CHMODE (rw) */
#define RBA_REG_DMA_CHCR015_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR015_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR015_CHDW (rw) */
#define RBA_REG_DMA_CHCR015_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR015_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR015_PATSEL (rw) */
#define RBA_REG_DMA_CHCR015_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR015_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR015_ECH (w) */
#define RBA_REG_DMA_CHCR015_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR015_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR015_DCH (w) */
#define RBA_REG_DMA_CHCR015_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR015_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR015_PRSEL (rw) */
#define RBA_REG_DMA_CHCR015_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR015_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR015_SCH (w) */
#define RBA_REG_DMA_CHCR015_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR015_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR015_RES (r) */
#define RBA_REG_DMA_CHCR015_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR015_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR015_WRPSE (rw) */
#define RBA_REG_DMA_CHICR015_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR015_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR015_WRPDE (rw) */
#define RBA_REG_DMA_CHICR015_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR015_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR015_INTCT (rw) */
#define RBA_REG_DMA_CHICR015_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR015_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR015_ETRL (rw) */
#define RBA_REG_DMA_CHICR015_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR015_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR015_IRDV (rw) */
#define RBA_REG_DMA_CHICR015_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR015_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR015_CWRP (w) */
#define RBA_REG_DMA_CHICR015_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR015_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR015_CICH (w) */
#define RBA_REG_DMA_CHICR015_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR015_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR015_CTL (w) */
#define RBA_REG_DMA_CHICR015_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR015_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR015_RES (r) */
#define RBA_REG_DMA_CHICR015_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR015_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR015_SMF (rw) */
#define RBA_REG_DMA_ADRCR015_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR015_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR015_INCS (rw) */
#define RBA_REG_DMA_ADRCR015_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR015_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR015_DMF (rw) */
#define RBA_REG_DMA_ADRCR015_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR015_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR015_INCD (rw) */
#define RBA_REG_DMA_ADRCR015_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR015_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR015_CBLS (rw) */
#define RBA_REG_DMA_ADRCR015_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR015_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR015_CBLD (rw) */
#define RBA_REG_DMA_ADRCR015_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR015_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR015_SHCT (rw) */
#define RBA_REG_DMA_ADRCR015_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR015_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR015_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR015_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR015_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR015_RES (r) */
#define RBA_REG_DMA_ADRCR015_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR015_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR015_SADR (rwh) */
#define RBA_REG_DMA_SADR015_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR015_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR015_DADR (rwh) */
#define RBA_REG_DMA_DADR015_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR015_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR015_SHADR (rwh) */
#define RBA_REG_DMA_SHADR015_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR015_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR016_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR016_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR016_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR016_LXO (rh) */
#define RBA_REG_DMA_CHSR016_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR016_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR016_WRPS (rh) */
#define RBA_REG_DMA_CHSR016_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR016_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR016_WRPD (rh) */
#define RBA_REG_DMA_CHSR016_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR016_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR016_ICH (rh) */
#define RBA_REG_DMA_CHSR016_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR016_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR016_IPM (rh) */
#define RBA_REG_DMA_CHSR016_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR016_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR016_TRL (rh) */
#define RBA_REG_DMA_CHSR016_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR016_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR016_CH (rh) */
#define RBA_REG_DMA_CHSR016_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR016_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR016_HTRE (rh) */
#define RBA_REG_DMA_CHSR016_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR016_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR016_RES (r) */
#define RBA_REG_DMA_CHSR016_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR016_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR016_TREL (rw) */
#define RBA_REG_DMA_CHCR016_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR016_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR016_BLKM (rw) */
#define RBA_REG_DMA_CHCR016_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR016_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR016_RROAT (rw) */
#define RBA_REG_DMA_CHCR016_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR016_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR016_CHMODE (rw) */
#define RBA_REG_DMA_CHCR016_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR016_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR016_CHDW (rw) */
#define RBA_REG_DMA_CHCR016_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR016_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR016_PATSEL (rw) */
#define RBA_REG_DMA_CHCR016_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR016_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR016_ECH (w) */
#define RBA_REG_DMA_CHCR016_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR016_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR016_DCH (w) */
#define RBA_REG_DMA_CHCR016_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR016_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR016_PRSEL (rw) */
#define RBA_REG_DMA_CHCR016_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR016_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR016_SCH (w) */
#define RBA_REG_DMA_CHCR016_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR016_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR016_RES (r) */
#define RBA_REG_DMA_CHCR016_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR016_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR016_WRPSE (rw) */
#define RBA_REG_DMA_CHICR016_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR016_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR016_WRPDE (rw) */
#define RBA_REG_DMA_CHICR016_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR016_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR016_INTCT (rw) */
#define RBA_REG_DMA_CHICR016_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR016_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR016_ETRL (rw) */
#define RBA_REG_DMA_CHICR016_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR016_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR016_IRDV (rw) */
#define RBA_REG_DMA_CHICR016_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR016_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR016_CWRP (w) */
#define RBA_REG_DMA_CHICR016_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR016_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR016_CICH (w) */
#define RBA_REG_DMA_CHICR016_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR016_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR016_CTL (w) */
#define RBA_REG_DMA_CHICR016_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR016_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR016_RES (r) */
#define RBA_REG_DMA_CHICR016_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR016_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR016_SMF (rw) */
#define RBA_REG_DMA_ADRCR016_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR016_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR016_INCS (rw) */
#define RBA_REG_DMA_ADRCR016_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR016_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR016_DMF (rw) */
#define RBA_REG_DMA_ADRCR016_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR016_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR016_INCD (rw) */
#define RBA_REG_DMA_ADRCR016_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR016_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR016_CBLS (rw) */
#define RBA_REG_DMA_ADRCR016_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR016_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR016_CBLD (rw) */
#define RBA_REG_DMA_ADRCR016_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR016_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR016_SHCT (rw) */
#define RBA_REG_DMA_ADRCR016_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR016_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR016_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR016_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR016_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR016_RES (r) */
#define RBA_REG_DMA_ADRCR016_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR016_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR016_SADR (rwh) */
#define RBA_REG_DMA_SADR016_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR016_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR016_DADR (rwh) */
#define RBA_REG_DMA_DADR016_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR016_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR016_SHADR (rwh) */
#define RBA_REG_DMA_SHADR016_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR016_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR017_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR017_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR017_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR017_LXO (rh) */
#define RBA_REG_DMA_CHSR017_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR017_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR017_WRPS (rh) */
#define RBA_REG_DMA_CHSR017_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR017_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR017_WRPD (rh) */
#define RBA_REG_DMA_CHSR017_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR017_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR017_ICH (rh) */
#define RBA_REG_DMA_CHSR017_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR017_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR017_IPM (rh) */
#define RBA_REG_DMA_CHSR017_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR017_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR017_TRL (rh) */
#define RBA_REG_DMA_CHSR017_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR017_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR017_CH (rh) */
#define RBA_REG_DMA_CHSR017_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR017_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR017_HTRE (rh) */
#define RBA_REG_DMA_CHSR017_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR017_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR017_RES (r) */
#define RBA_REG_DMA_CHSR017_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR017_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR017_TREL (rw) */
#define RBA_REG_DMA_CHCR017_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR017_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR017_BLKM (rw) */
#define RBA_REG_DMA_CHCR017_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR017_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR017_RROAT (rw) */
#define RBA_REG_DMA_CHCR017_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR017_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR017_CHMODE (rw) */
#define RBA_REG_DMA_CHCR017_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR017_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR017_CHDW (rw) */
#define RBA_REG_DMA_CHCR017_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR017_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR017_PATSEL (rw) */
#define RBA_REG_DMA_CHCR017_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR017_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR017_ECH (w) */
#define RBA_REG_DMA_CHCR017_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR017_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR017_DCH (w) */
#define RBA_REG_DMA_CHCR017_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR017_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR017_PRSEL (rw) */
#define RBA_REG_DMA_CHCR017_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR017_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR017_SCH (w) */
#define RBA_REG_DMA_CHCR017_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR017_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR017_RES (r) */
#define RBA_REG_DMA_CHCR017_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR017_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR017_WRPSE (rw) */
#define RBA_REG_DMA_CHICR017_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR017_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR017_WRPDE (rw) */
#define RBA_REG_DMA_CHICR017_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR017_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR017_INTCT (rw) */
#define RBA_REG_DMA_CHICR017_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR017_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR017_ETRL (rw) */
#define RBA_REG_DMA_CHICR017_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR017_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR017_IRDV (rw) */
#define RBA_REG_DMA_CHICR017_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR017_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR017_CWRP (w) */
#define RBA_REG_DMA_CHICR017_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR017_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR017_CICH (w) */
#define RBA_REG_DMA_CHICR017_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR017_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR017_CTL (w) */
#define RBA_REG_DMA_CHICR017_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR017_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR017_RES (r) */
#define RBA_REG_DMA_CHICR017_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR017_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR017_SMF (rw) */
#define RBA_REG_DMA_ADRCR017_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR017_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR017_INCS (rw) */
#define RBA_REG_DMA_ADRCR017_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR017_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR017_DMF (rw) */
#define RBA_REG_DMA_ADRCR017_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR017_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR017_INCD (rw) */
#define RBA_REG_DMA_ADRCR017_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR017_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR017_CBLS (rw) */
#define RBA_REG_DMA_ADRCR017_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR017_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR017_CBLD (rw) */
#define RBA_REG_DMA_ADRCR017_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR017_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR017_SHCT (rw) */
#define RBA_REG_DMA_ADRCR017_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR017_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR017_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR017_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR017_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR017_RES (r) */
#define RBA_REG_DMA_ADRCR017_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR017_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR017_SADR (rwh) */
#define RBA_REG_DMA_SADR017_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR017_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR017_DADR (rwh) */
#define RBA_REG_DMA_DADR017_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR017_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR017_SHADR (rwh) */
#define RBA_REG_DMA_SHADR017_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR017_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR018_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR018_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR018_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR018_LXO (rh) */
#define RBA_REG_DMA_CHSR018_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR018_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR018_WRPS (rh) */
#define RBA_REG_DMA_CHSR018_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR018_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR018_WRPD (rh) */
#define RBA_REG_DMA_CHSR018_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR018_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR018_ICH (rh) */
#define RBA_REG_DMA_CHSR018_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR018_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR018_IPM (rh) */
#define RBA_REG_DMA_CHSR018_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR018_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR018_TRL (rh) */
#define RBA_REG_DMA_CHSR018_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR018_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR018_CH (rh) */
#define RBA_REG_DMA_CHSR018_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR018_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR018_HTRE (rh) */
#define RBA_REG_DMA_CHSR018_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR018_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR018_RES (r) */
#define RBA_REG_DMA_CHSR018_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR018_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR018_TREL (rw) */
#define RBA_REG_DMA_CHCR018_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR018_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR018_BLKM (rw) */
#define RBA_REG_DMA_CHCR018_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR018_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR018_RROAT (rw) */
#define RBA_REG_DMA_CHCR018_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR018_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR018_CHMODE (rw) */
#define RBA_REG_DMA_CHCR018_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR018_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR018_CHDW (rw) */
#define RBA_REG_DMA_CHCR018_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR018_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR018_PATSEL (rw) */
#define RBA_REG_DMA_CHCR018_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR018_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR018_ECH (w) */
#define RBA_REG_DMA_CHCR018_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR018_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR018_DCH (w) */
#define RBA_REG_DMA_CHCR018_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR018_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR018_PRSEL (rw) */
#define RBA_REG_DMA_CHCR018_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR018_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR018_SCH (w) */
#define RBA_REG_DMA_CHCR018_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR018_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR018_RES (r) */
#define RBA_REG_DMA_CHCR018_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR018_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR018_WRPSE (rw) */
#define RBA_REG_DMA_CHICR018_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR018_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR018_WRPDE (rw) */
#define RBA_REG_DMA_CHICR018_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR018_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR018_INTCT (rw) */
#define RBA_REG_DMA_CHICR018_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR018_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR018_ETRL (rw) */
#define RBA_REG_DMA_CHICR018_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR018_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR018_IRDV (rw) */
#define RBA_REG_DMA_CHICR018_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR018_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR018_CWRP (w) */
#define RBA_REG_DMA_CHICR018_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR018_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR018_CICH (w) */
#define RBA_REG_DMA_CHICR018_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR018_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR018_CTL (w) */
#define RBA_REG_DMA_CHICR018_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR018_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR018_RES (r) */
#define RBA_REG_DMA_CHICR018_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR018_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR018_SMF (rw) */
#define RBA_REG_DMA_ADRCR018_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR018_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR018_INCS (rw) */
#define RBA_REG_DMA_ADRCR018_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR018_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR018_DMF (rw) */
#define RBA_REG_DMA_ADRCR018_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR018_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR018_INCD (rw) */
#define RBA_REG_DMA_ADRCR018_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR018_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR018_CBLS (rw) */
#define RBA_REG_DMA_ADRCR018_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR018_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR018_CBLD (rw) */
#define RBA_REG_DMA_ADRCR018_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR018_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR018_SHCT (rw) */
#define RBA_REG_DMA_ADRCR018_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR018_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR018_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR018_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR018_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR018_RES (r) */
#define RBA_REG_DMA_ADRCR018_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR018_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR018_SADR (rwh) */
#define RBA_REG_DMA_SADR018_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR018_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR018_DADR (rwh) */
#define RBA_REG_DMA_DADR018_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR018_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR018_SHADR (rwh) */
#define RBA_REG_DMA_SHADR018_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR018_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR019_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR019_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR019_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR019_LXO (rh) */
#define RBA_REG_DMA_CHSR019_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR019_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR019_WRPS (rh) */
#define RBA_REG_DMA_CHSR019_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR019_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR019_WRPD (rh) */
#define RBA_REG_DMA_CHSR019_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR019_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR019_ICH (rh) */
#define RBA_REG_DMA_CHSR019_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR019_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR019_IPM (rh) */
#define RBA_REG_DMA_CHSR019_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR019_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR019_TRL (rh) */
#define RBA_REG_DMA_CHSR019_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR019_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR019_CH (rh) */
#define RBA_REG_DMA_CHSR019_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR019_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR019_HTRE (rh) */
#define RBA_REG_DMA_CHSR019_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR019_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR019_RES (r) */
#define RBA_REG_DMA_CHSR019_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR019_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR019_TREL (rw) */
#define RBA_REG_DMA_CHCR019_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR019_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR019_BLKM (rw) */
#define RBA_REG_DMA_CHCR019_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR019_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR019_RROAT (rw) */
#define RBA_REG_DMA_CHCR019_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR019_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR019_CHMODE (rw) */
#define RBA_REG_DMA_CHCR019_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR019_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR019_CHDW (rw) */
#define RBA_REG_DMA_CHCR019_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR019_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR019_PATSEL (rw) */
#define RBA_REG_DMA_CHCR019_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR019_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR019_ECH (w) */
#define RBA_REG_DMA_CHCR019_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR019_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR019_DCH (w) */
#define RBA_REG_DMA_CHCR019_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR019_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR019_PRSEL (rw) */
#define RBA_REG_DMA_CHCR019_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR019_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR019_SCH (w) */
#define RBA_REG_DMA_CHCR019_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR019_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR019_RES (r) */
#define RBA_REG_DMA_CHCR019_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR019_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR019_WRPSE (rw) */
#define RBA_REG_DMA_CHICR019_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR019_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR019_WRPDE (rw) */
#define RBA_REG_DMA_CHICR019_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR019_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR019_INTCT (rw) */
#define RBA_REG_DMA_CHICR019_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR019_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR019_ETRL (rw) */
#define RBA_REG_DMA_CHICR019_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR019_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR019_IRDV (rw) */
#define RBA_REG_DMA_CHICR019_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR019_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR019_CWRP (w) */
#define RBA_REG_DMA_CHICR019_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR019_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR019_CICH (w) */
#define RBA_REG_DMA_CHICR019_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR019_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR019_CTL (w) */
#define RBA_REG_DMA_CHICR019_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR019_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR019_RES (r) */
#define RBA_REG_DMA_CHICR019_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR019_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR019_SMF (rw) */
#define RBA_REG_DMA_ADRCR019_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR019_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR019_INCS (rw) */
#define RBA_REG_DMA_ADRCR019_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR019_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR019_DMF (rw) */
#define RBA_REG_DMA_ADRCR019_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR019_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR019_INCD (rw) */
#define RBA_REG_DMA_ADRCR019_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR019_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR019_CBLS (rw) */
#define RBA_REG_DMA_ADRCR019_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR019_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR019_CBLD (rw) */
#define RBA_REG_DMA_ADRCR019_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR019_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR019_SHCT (rw) */
#define RBA_REG_DMA_ADRCR019_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR019_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR019_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR019_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR019_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR019_RES (r) */
#define RBA_REG_DMA_ADRCR019_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR019_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR019_SADR (rwh) */
#define RBA_REG_DMA_SADR019_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR019_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR019_DADR (rwh) */
#define RBA_REG_DMA_DADR019_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR019_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR019_SHADR (rwh) */
#define RBA_REG_DMA_SHADR019_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR019_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR020_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR020_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR020_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR020_LXO (rh) */
#define RBA_REG_DMA_CHSR020_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR020_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR020_WRPS (rh) */
#define RBA_REG_DMA_CHSR020_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR020_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR020_WRPD (rh) */
#define RBA_REG_DMA_CHSR020_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR020_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR020_ICH (rh) */
#define RBA_REG_DMA_CHSR020_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR020_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR020_IPM (rh) */
#define RBA_REG_DMA_CHSR020_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR020_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR020_TRL (rh) */
#define RBA_REG_DMA_CHSR020_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR020_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR020_CH (rh) */
#define RBA_REG_DMA_CHSR020_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR020_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR020_HTRE (rh) */
#define RBA_REG_DMA_CHSR020_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR020_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR020_RES (r) */
#define RBA_REG_DMA_CHSR020_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR020_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR020_TREL (rw) */
#define RBA_REG_DMA_CHCR020_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR020_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR020_BLKM (rw) */
#define RBA_REG_DMA_CHCR020_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR020_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR020_RROAT (rw) */
#define RBA_REG_DMA_CHCR020_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR020_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR020_CHMODE (rw) */
#define RBA_REG_DMA_CHCR020_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR020_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR020_CHDW (rw) */
#define RBA_REG_DMA_CHCR020_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR020_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR020_PATSEL (rw) */
#define RBA_REG_DMA_CHCR020_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR020_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR020_ECH (w) */
#define RBA_REG_DMA_CHCR020_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR020_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR020_DCH (w) */
#define RBA_REG_DMA_CHCR020_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR020_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR020_PRSEL (rw) */
#define RBA_REG_DMA_CHCR020_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR020_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR020_SCH (w) */
#define RBA_REG_DMA_CHCR020_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR020_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR020_RES (r) */
#define RBA_REG_DMA_CHCR020_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR020_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR020_WRPSE (rw) */
#define RBA_REG_DMA_CHICR020_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR020_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR020_WRPDE (rw) */
#define RBA_REG_DMA_CHICR020_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR020_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR020_INTCT (rw) */
#define RBA_REG_DMA_CHICR020_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR020_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR020_ETRL (rw) */
#define RBA_REG_DMA_CHICR020_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR020_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR020_IRDV (rw) */
#define RBA_REG_DMA_CHICR020_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR020_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR020_CWRP (w) */
#define RBA_REG_DMA_CHICR020_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR020_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR020_CICH (w) */
#define RBA_REG_DMA_CHICR020_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR020_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR020_CTL (w) */
#define RBA_REG_DMA_CHICR020_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR020_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR020_RES (r) */
#define RBA_REG_DMA_CHICR020_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR020_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR020_SMF (rw) */
#define RBA_REG_DMA_ADRCR020_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR020_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR020_INCS (rw) */
#define RBA_REG_DMA_ADRCR020_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR020_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR020_DMF (rw) */
#define RBA_REG_DMA_ADRCR020_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR020_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR020_INCD (rw) */
#define RBA_REG_DMA_ADRCR020_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR020_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR020_CBLS (rw) */
#define RBA_REG_DMA_ADRCR020_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR020_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR020_CBLD (rw) */
#define RBA_REG_DMA_ADRCR020_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR020_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR020_SHCT (rw) */
#define RBA_REG_DMA_ADRCR020_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR020_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR020_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR020_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR020_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR020_RES (r) */
#define RBA_REG_DMA_ADRCR020_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR020_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR020_SADR (rwh) */
#define RBA_REG_DMA_SADR020_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR020_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR020_DADR (rwh) */
#define RBA_REG_DMA_DADR020_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR020_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR020_SHADR (rwh) */
#define RBA_REG_DMA_SHADR020_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR020_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR021_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR021_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR021_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR021_LXO (rh) */
#define RBA_REG_DMA_CHSR021_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR021_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR021_WRPS (rh) */
#define RBA_REG_DMA_CHSR021_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR021_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR021_WRPD (rh) */
#define RBA_REG_DMA_CHSR021_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR021_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR021_ICH (rh) */
#define RBA_REG_DMA_CHSR021_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR021_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR021_IPM (rh) */
#define RBA_REG_DMA_CHSR021_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR021_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR021_TRL (rh) */
#define RBA_REG_DMA_CHSR021_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR021_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR021_CH (rh) */
#define RBA_REG_DMA_CHSR021_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR021_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR021_HTRE (rh) */
#define RBA_REG_DMA_CHSR021_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR021_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR021_RES (r) */
#define RBA_REG_DMA_CHSR021_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR021_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR021_TREL (rw) */
#define RBA_REG_DMA_CHCR021_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR021_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR021_BLKM (rw) */
#define RBA_REG_DMA_CHCR021_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR021_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR021_RROAT (rw) */
#define RBA_REG_DMA_CHCR021_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR021_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR021_CHMODE (rw) */
#define RBA_REG_DMA_CHCR021_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR021_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR021_CHDW (rw) */
#define RBA_REG_DMA_CHCR021_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR021_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR021_PATSEL (rw) */
#define RBA_REG_DMA_CHCR021_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR021_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR021_ECH (w) */
#define RBA_REG_DMA_CHCR021_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR021_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR021_DCH (w) */
#define RBA_REG_DMA_CHCR021_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR021_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR021_PRSEL (rw) */
#define RBA_REG_DMA_CHCR021_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR021_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR021_SCH (w) */
#define RBA_REG_DMA_CHCR021_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR021_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR021_RES (r) */
#define RBA_REG_DMA_CHCR021_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR021_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR021_WRPSE (rw) */
#define RBA_REG_DMA_CHICR021_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR021_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR021_WRPDE (rw) */
#define RBA_REG_DMA_CHICR021_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR021_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR021_INTCT (rw) */
#define RBA_REG_DMA_CHICR021_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR021_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR021_ETRL (rw) */
#define RBA_REG_DMA_CHICR021_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR021_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR021_IRDV (rw) */
#define RBA_REG_DMA_CHICR021_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR021_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR021_CWRP (w) */
#define RBA_REG_DMA_CHICR021_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR021_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR021_CICH (w) */
#define RBA_REG_DMA_CHICR021_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR021_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR021_CTL (w) */
#define RBA_REG_DMA_CHICR021_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR021_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR021_RES (r) */
#define RBA_REG_DMA_CHICR021_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR021_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR021_SMF (rw) */
#define RBA_REG_DMA_ADRCR021_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR021_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR021_INCS (rw) */
#define RBA_REG_DMA_ADRCR021_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR021_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR021_DMF (rw) */
#define RBA_REG_DMA_ADRCR021_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR021_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR021_INCD (rw) */
#define RBA_REG_DMA_ADRCR021_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR021_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR021_CBLS (rw) */
#define RBA_REG_DMA_ADRCR021_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR021_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR021_CBLD (rw) */
#define RBA_REG_DMA_ADRCR021_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR021_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR021_SHCT (rw) */
#define RBA_REG_DMA_ADRCR021_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR021_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR021_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR021_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR021_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR021_RES (r) */
#define RBA_REG_DMA_ADRCR021_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR021_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR021_SADR (rwh) */
#define RBA_REG_DMA_SADR021_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR021_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR021_DADR (rwh) */
#define RBA_REG_DMA_DADR021_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR021_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR021_SHADR (rwh) */
#define RBA_REG_DMA_SHADR021_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR021_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR022_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR022_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR022_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR022_LXO (rh) */
#define RBA_REG_DMA_CHSR022_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR022_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR022_WRPS (rh) */
#define RBA_REG_DMA_CHSR022_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR022_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR022_WRPD (rh) */
#define RBA_REG_DMA_CHSR022_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR022_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR022_ICH (rh) */
#define RBA_REG_DMA_CHSR022_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR022_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR022_IPM (rh) */
#define RBA_REG_DMA_CHSR022_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR022_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR022_TRL (rh) */
#define RBA_REG_DMA_CHSR022_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR022_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR022_CH (rh) */
#define RBA_REG_DMA_CHSR022_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR022_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR022_HTRE (rh) */
#define RBA_REG_DMA_CHSR022_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR022_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR022_RES (r) */
#define RBA_REG_DMA_CHSR022_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR022_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR022_TREL (rw) */
#define RBA_REG_DMA_CHCR022_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR022_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR022_BLKM (rw) */
#define RBA_REG_DMA_CHCR022_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR022_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR022_RROAT (rw) */
#define RBA_REG_DMA_CHCR022_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR022_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR022_CHMODE (rw) */
#define RBA_REG_DMA_CHCR022_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR022_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR022_CHDW (rw) */
#define RBA_REG_DMA_CHCR022_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR022_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR022_PATSEL (rw) */
#define RBA_REG_DMA_CHCR022_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR022_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR022_ECH (w) */
#define RBA_REG_DMA_CHCR022_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR022_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR022_DCH (w) */
#define RBA_REG_DMA_CHCR022_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR022_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR022_PRSEL (rw) */
#define RBA_REG_DMA_CHCR022_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR022_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR022_SCH (w) */
#define RBA_REG_DMA_CHCR022_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR022_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR022_RES (r) */
#define RBA_REG_DMA_CHCR022_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR022_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR022_WRPSE (rw) */
#define RBA_REG_DMA_CHICR022_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR022_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR022_WRPDE (rw) */
#define RBA_REG_DMA_CHICR022_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR022_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR022_INTCT (rw) */
#define RBA_REG_DMA_CHICR022_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR022_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR022_ETRL (rw) */
#define RBA_REG_DMA_CHICR022_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR022_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR022_IRDV (rw) */
#define RBA_REG_DMA_CHICR022_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR022_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR022_CWRP (w) */
#define RBA_REG_DMA_CHICR022_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR022_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR022_CICH (w) */
#define RBA_REG_DMA_CHICR022_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR022_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR022_CTL (w) */
#define RBA_REG_DMA_CHICR022_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR022_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR022_RES (r) */
#define RBA_REG_DMA_CHICR022_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR022_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR022_SMF (rw) */
#define RBA_REG_DMA_ADRCR022_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR022_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR022_INCS (rw) */
#define RBA_REG_DMA_ADRCR022_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR022_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR022_DMF (rw) */
#define RBA_REG_DMA_ADRCR022_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR022_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR022_INCD (rw) */
#define RBA_REG_DMA_ADRCR022_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR022_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR022_CBLS (rw) */
#define RBA_REG_DMA_ADRCR022_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR022_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR022_CBLD (rw) */
#define RBA_REG_DMA_ADRCR022_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR022_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR022_SHCT (rw) */
#define RBA_REG_DMA_ADRCR022_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR022_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR022_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR022_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR022_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR022_RES (r) */
#define RBA_REG_DMA_ADRCR022_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR022_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR022_SADR (rwh) */
#define RBA_REG_DMA_SADR022_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR022_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR022_DADR (rwh) */
#define RBA_REG_DMA_DADR022_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR022_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR022_SHADR (rwh) */
#define RBA_REG_DMA_SHADR022_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR022_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR023_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR023_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR023_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR023_LXO (rh) */
#define RBA_REG_DMA_CHSR023_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR023_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR023_WRPS (rh) */
#define RBA_REG_DMA_CHSR023_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR023_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR023_WRPD (rh) */
#define RBA_REG_DMA_CHSR023_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR023_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR023_ICH (rh) */
#define RBA_REG_DMA_CHSR023_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR023_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR023_IPM (rh) */
#define RBA_REG_DMA_CHSR023_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR023_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR023_TRL (rh) */
#define RBA_REG_DMA_CHSR023_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR023_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR023_CH (rh) */
#define RBA_REG_DMA_CHSR023_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR023_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR023_HTRE (rh) */
#define RBA_REG_DMA_CHSR023_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR023_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR023_RES (r) */
#define RBA_REG_DMA_CHSR023_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR023_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR023_TREL (rw) */
#define RBA_REG_DMA_CHCR023_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR023_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR023_BLKM (rw) */
#define RBA_REG_DMA_CHCR023_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR023_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR023_RROAT (rw) */
#define RBA_REG_DMA_CHCR023_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR023_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR023_CHMODE (rw) */
#define RBA_REG_DMA_CHCR023_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR023_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR023_CHDW (rw) */
#define RBA_REG_DMA_CHCR023_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR023_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR023_PATSEL (rw) */
#define RBA_REG_DMA_CHCR023_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR023_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR023_ECH (w) */
#define RBA_REG_DMA_CHCR023_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR023_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR023_DCH (w) */
#define RBA_REG_DMA_CHCR023_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR023_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR023_PRSEL (rw) */
#define RBA_REG_DMA_CHCR023_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR023_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR023_SCH (w) */
#define RBA_REG_DMA_CHCR023_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR023_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR023_RES (r) */
#define RBA_REG_DMA_CHCR023_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR023_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR023_WRPSE (rw) */
#define RBA_REG_DMA_CHICR023_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR023_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR023_WRPDE (rw) */
#define RBA_REG_DMA_CHICR023_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR023_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR023_INTCT (rw) */
#define RBA_REG_DMA_CHICR023_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR023_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR023_ETRL (rw) */
#define RBA_REG_DMA_CHICR023_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR023_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR023_IRDV (rw) */
#define RBA_REG_DMA_CHICR023_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR023_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR023_CWRP (w) */
#define RBA_REG_DMA_CHICR023_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR023_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR023_CICH (w) */
#define RBA_REG_DMA_CHICR023_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR023_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR023_CTL (w) */
#define RBA_REG_DMA_CHICR023_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR023_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR023_RES (r) */
#define RBA_REG_DMA_CHICR023_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR023_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR023_SMF (rw) */
#define RBA_REG_DMA_ADRCR023_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR023_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR023_INCS (rw) */
#define RBA_REG_DMA_ADRCR023_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR023_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR023_DMF (rw) */
#define RBA_REG_DMA_ADRCR023_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR023_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR023_INCD (rw) */
#define RBA_REG_DMA_ADRCR023_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR023_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR023_CBLS (rw) */
#define RBA_REG_DMA_ADRCR023_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR023_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR023_CBLD (rw) */
#define RBA_REG_DMA_ADRCR023_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR023_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR023_SHCT (rw) */
#define RBA_REG_DMA_ADRCR023_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR023_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR023_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR023_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR023_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR023_RES (r) */
#define RBA_REG_DMA_ADRCR023_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR023_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR023_SADR (rwh) */
#define RBA_REG_DMA_SADR023_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR023_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR023_DADR (rwh) */
#define RBA_REG_DMA_DADR023_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR023_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR023_SHADR (rwh) */
#define RBA_REG_DMA_SHADR023_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR023_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_ACCEN01_RES (r) */
#define RBA_REG_DMA_ACCEN01_RES_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ACCEN01_RES_LEN                                        RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_ACCEN00_EN0 (rw) */
#define RBA_REG_DMA_ACCEN00_EN0_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ACCEN00_EN0_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN1 (rw) */
#define RBA_REG_DMA_ACCEN00_EN1_POS                                        RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_ACCEN00_EN1_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN2 (rw) */
#define RBA_REG_DMA_ACCEN00_EN2_POS                                        RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_ACCEN00_EN2_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN3 (rw) */
#define RBA_REG_DMA_ACCEN00_EN3_POS                                        RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ACCEN00_EN3_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN4 (rw) */
#define RBA_REG_DMA_ACCEN00_EN4_POS                                        RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ACCEN00_EN4_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN5 (rw) */
#define RBA_REG_DMA_ACCEN00_EN5_POS                                        RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_ACCEN00_EN5_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN6 (rw) */
#define RBA_REG_DMA_ACCEN00_EN6_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_ACCEN00_EN6_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN7 (rw) */
#define RBA_REG_DMA_ACCEN00_EN7_POS                                        RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ACCEN00_EN7_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN8 (rw) */
#define RBA_REG_DMA_ACCEN00_EN8_POS                                        RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ACCEN00_EN8_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN9 (rw) */
#define RBA_REG_DMA_ACCEN00_EN9_POS                                        RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_ACCEN00_EN9_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN10 (rw) */
#define RBA_REG_DMA_ACCEN00_EN10_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_ACCEN00_EN10_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN11 (rw) */
#define RBA_REG_DMA_ACCEN00_EN11_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_ACCEN00_EN11_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN12 (rw) */
#define RBA_REG_DMA_ACCEN00_EN12_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ACCEN00_EN12_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN13 (rw) */
#define RBA_REG_DMA_ACCEN00_EN13_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_ACCEN00_EN13_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN14 (rw) */
#define RBA_REG_DMA_ACCEN00_EN14_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_ACCEN00_EN14_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN15 (rw) */
#define RBA_REG_DMA_ACCEN00_EN15_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_ACCEN00_EN15_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN16 (rw) */
#define RBA_REG_DMA_ACCEN00_EN16_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ACCEN00_EN16_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN17 (rw) */
#define RBA_REG_DMA_ACCEN00_EN17_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_ACCEN00_EN17_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN18 (rw) */
#define RBA_REG_DMA_ACCEN00_EN18_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ACCEN00_EN18_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN19 (rw) */
#define RBA_REG_DMA_ACCEN00_EN19_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ACCEN00_EN19_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN20 (rw) */
#define RBA_REG_DMA_ACCEN00_EN20_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_ACCEN00_EN20_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN21 (rw) */
#define RBA_REG_DMA_ACCEN00_EN21_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_ACCEN00_EN21_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN22 (rw) */
#define RBA_REG_DMA_ACCEN00_EN22_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_ACCEN00_EN22_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN23 (rw) */
#define RBA_REG_DMA_ACCEN00_EN23_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_ACCEN00_EN23_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN24 (rw) */
#define RBA_REG_DMA_ACCEN00_EN24_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ACCEN00_EN24_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN25 (rw) */
#define RBA_REG_DMA_ACCEN00_EN25_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_ACCEN00_EN25_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN26 (rw) */
#define RBA_REG_DMA_ACCEN00_EN26_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_ACCEN00_EN26_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN27 (rw) */
#define RBA_REG_DMA_ACCEN00_EN27_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_ACCEN00_EN27_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN28 (rw) */
#define RBA_REG_DMA_ACCEN00_EN28_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_ACCEN00_EN28_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN29 (rw) */
#define RBA_REG_DMA_ACCEN00_EN29_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_ACCEN00_EN29_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN30 (rw) */
#define RBA_REG_DMA_ACCEN00_EN30_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_ACCEN00_EN30_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN31 (rw) */
#define RBA_REG_DMA_ACCEN00_EN31_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_ACCEN00_EN31_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLC1_DISR (rw) */
#define RBA_REG_DMA_CLC1_DISR_POS                                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CLC1_DISR_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLC1_DISS (rh) */
#define RBA_REG_DMA_CLC1_DISS_POS                                          RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CLC1_DISS_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLC1_EDIS (rw) */
#define RBA_REG_DMA_CLC1_EDIS_POS                                          RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_CLC1_EDIS_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLC1_RES (r) */
#define RBA_REG_DMA_CLC1_RES_POS                                           RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CLC1_RES_LEN                                           RBA_REG_DMA_UL(28)

/* RBA_REG_DMA_EER1_ESER (rw) */
#define RBA_REG_DMA_EER1_ESER_POS                                          RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_EER1_ESER_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EER1_EDER (rw) */
#define RBA_REG_DMA_EER1_EDER_POS                                          RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_EER1_EDER_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EER1_RES (r) */
#define RBA_REG_DMA_EER1_RES_POS                                           RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_EER1_RES_LEN                                           RBA_REG_DMA_UL(16)

/* RBA_REG_DMA_ERRSR1_LEC (rh) */
#define RBA_REG_DMA_ERRSR1_LEC_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ERRSR1_LEC_LEN                                         RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_ERRSR1_SER (rh) */
#define RBA_REG_DMA_ERRSR1_SER_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ERRSR1_SER_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRSR1_DER (rh) */
#define RBA_REG_DMA_ERRSR1_DER_POS                                         RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_ERRSR1_DER_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRSR1_FPIER (rh) */
#define RBA_REG_DMA_ERRSR1_FPIER_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_ERRSR1_FPIER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRSR1_SRIER (rh) */
#define RBA_REG_DMA_ERRSR1_SRIER_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_ERRSR1_SRIER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRSR1_PERER (rh) */
#define RBA_REG_DMA_ERRSR1_PERER_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_ERRSR1_PERER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRSR1_RES (r) */
#define RBA_REG_DMA_ERRSR1_RES_POS                                         RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_ERRSR1_RES_LEN                                         RBA_REG_DMA_UL(10)

/* RBA_REG_DMA_CLRE1_CMExSER (w) */
#define RBA_REG_DMA_CLRE1_CMExSER_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CLRE1_CMExSER_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLRE1_CMExDER (w) */
#define RBA_REG_DMA_CLRE1_CMExDER_POS                                      RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CLRE1_CMExDER_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLRE1_CFPIER (w) */
#define RBA_REG_DMA_CLRE1_CFPIER_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CLRE1_CFPIER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLRE1_CSRIER (w) */
#define RBA_REG_DMA_CLRE1_CSRIER_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CLRE1_CSRIER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLRE1_CPERER (w) */
#define RBA_REG_DMA_CLRE1_CPERER_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_CLRE1_CPERER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLRE1_RES (r) */
#define RBA_REG_DMA_CLRE1_RES_POS                                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CLRE1_RES_LEN                                          RBA_REG_DMA_UL(16)

/* RBA_REG_DMA_ME1SR_RS (rh) */
#define RBA_REG_DMA_ME1SR_RS_POS                                           RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME1SR_RS_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME1SR_WS (rh) */
#define RBA_REG_DMA_ME1SR_WS_POS                                           RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ME1SR_WS_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME1SR_CH (rh) */
#define RBA_REG_DMA_ME1SR_CH_POS                                           RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME1SR_CH_LEN                                           RBA_REG_DMA_UL(6)

/* RBA_REG_DMA_ME1SR_RES (r) */
#define RBA_REG_DMA_ME1SR_RES_POS                                          RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_ME1SR_RES_LEN                                          RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ME1R_RD00 (rh) */
#define RBA_REG_DMA_ME1R_RD00_POS                                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME1R_RD00_LEN                                          RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME1R_RD01 (rh) */
#define RBA_REG_DMA_ME1R_RD01_POS                                          RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ME1R_RD01_LEN                                          RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME1R_RD02 (rh) */
#define RBA_REG_DMA_ME1R_RD02_POS                                          RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME1R_RD02_LEN                                          RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME1R_RD03 (rh) */
#define RBA_REG_DMA_ME1R_RD03_POS                                          RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ME1R_RD03_LEN                                          RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME1INTR_SIT (w) */
#define RBA_REG_DMA_ME1INTR_SIT_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME1INTR_SIT_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME1INTR_RES (r) */
#define RBA_REG_DMA_ME1INTR_RES_POS                                        RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_ME1INTR_RES_LEN                                        RBA_REG_DMA_UL(31)

/* RBA_REG_DMA_ME1PR_PAT00 (rw) */
#define RBA_REG_DMA_ME1PR_PAT00_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME1PR_PAT00_LEN                                        RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME1PR_PAT01 (rw) */
#define RBA_REG_DMA_ME1PR_PAT01_POS                                        RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ME1PR_PAT01_LEN                                        RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME1PR_PAT02 (rw) */
#define RBA_REG_DMA_ME1PR_PAT02_POS                                        RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME1PR_PAT02_LEN                                        RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME1PR_PAT03 (rw) */
#define RBA_REG_DMA_ME1PR_PAT03_POS                                        RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ME1PR_PAT03_LEN                                        RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_CHRSTR10_CH0 (rwh) */
#define RBA_REG_DMA_CHRSTR10_CH0_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHRSTR10_CH0_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR10_CH1 (rwh) */
#define RBA_REG_DMA_CHRSTR10_CH1_POS                                       RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHRSTR10_CH1_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR10_CH2 (rwh) */
#define RBA_REG_DMA_CHRSTR10_CH2_POS                                       RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHRSTR10_CH2_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR10_CH3 (rwh) */
#define RBA_REG_DMA_CHRSTR10_CH3_POS                                       RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_CHRSTR10_CH3_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR10_CH4 (rwh) */
#define RBA_REG_DMA_CHRSTR10_CH4_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHRSTR10_CH4_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR10_CH5 (rwh) */
#define RBA_REG_DMA_CHRSTR10_CH5_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHRSTR10_CH5_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR10_CH6 (rwh) */
#define RBA_REG_DMA_CHRSTR10_CH6_POS                                       RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_CHRSTR10_CH6_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR10_CH7 (rwh) */
#define RBA_REG_DMA_CHRSTR10_CH7_POS                                       RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_CHRSTR10_CH7_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR10_CH8 (rwh) */
#define RBA_REG_DMA_CHRSTR10_CH8_POS                                       RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_CHRSTR10_CH8_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR10_CH9 (rwh) */
#define RBA_REG_DMA_CHRSTR10_CH9_POS                                       RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_CHRSTR10_CH9_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR10_CH10 (rwh) */
#define RBA_REG_DMA_CHRSTR10_CH10_POS                                      RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_CHRSTR10_CH10_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR10_CH11 (rwh) */
#define RBA_REG_DMA_CHRSTR10_CH11_POS                                      RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_CHRSTR10_CH11_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR10_CH12 (rwh) */
#define RBA_REG_DMA_CHRSTR10_CH12_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHRSTR10_CH12_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR10_CH13 (rwh) */
#define RBA_REG_DMA_CHRSTR10_CH13_POS                                      RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_CHRSTR10_CH13_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR10_CH14 (rwh) */
#define RBA_REG_DMA_CHRSTR10_CH14_POS                                      RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHRSTR10_CH14_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR10_CH15 (rwh) */
#define RBA_REG_DMA_CHRSTR10_CH15_POS                                      RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHRSTR10_CH15_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR10_CH16 (rwh) */
#define RBA_REG_DMA_CHRSTR10_CH16_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHRSTR10_CH16_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR10_CH17 (rwh) */
#define RBA_REG_DMA_CHRSTR10_CH17_POS                                      RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHRSTR10_CH17_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR10_CH18 (rwh) */
#define RBA_REG_DMA_CHRSTR10_CH18_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHRSTR10_CH18_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR10_CH19 (rwh) */
#define RBA_REG_DMA_CHRSTR10_CH19_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHRSTR10_CH19_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR10_CH20 (rwh) */
#define RBA_REG_DMA_CHRSTR10_CH20_POS                                      RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHRSTR10_CH20_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR10_CH21 (rwh) */
#define RBA_REG_DMA_CHRSTR10_CH21_POS                                      RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHRSTR10_CH21_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR10_CH22 (rwh) */
#define RBA_REG_DMA_CHRSTR10_CH22_POS                                      RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_CHRSTR10_CH22_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR10_CH23 (rwh) */
#define RBA_REG_DMA_CHRSTR10_CH23_POS                                      RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_CHRSTR10_CH23_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHRSTR10_RES (r) */
#define RBA_REG_DMA_CHRSTR10_RES_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHRSTR10_RES_LEN                                       RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_SUSENR10_SUSEN0 (rw) */
#define RBA_REG_DMA_SUSENR10_SUSEN0_POS                                    RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SUSENR10_SUSEN0_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR10_SUSEN1 (rw) */
#define RBA_REG_DMA_SUSENR10_SUSEN1_POS                                    RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_SUSENR10_SUSEN1_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR10_SUSEN2 (rw) */
#define RBA_REG_DMA_SUSENR10_SUSEN2_POS                                    RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_SUSENR10_SUSEN2_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR10_SUSEN3 (rw) */
#define RBA_REG_DMA_SUSENR10_SUSEN3_POS                                    RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_SUSENR10_SUSEN3_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR10_SUSEN4 (rw) */
#define RBA_REG_DMA_SUSENR10_SUSEN4_POS                                    RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_SUSENR10_SUSEN4_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR10_SUSEN5 (rw) */
#define RBA_REG_DMA_SUSENR10_SUSEN5_POS                                    RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_SUSENR10_SUSEN5_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR10_SUSEN6 (rw) */
#define RBA_REG_DMA_SUSENR10_SUSEN6_POS                                    RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_SUSENR10_SUSEN6_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR10_SUSEN7 (rw) */
#define RBA_REG_DMA_SUSENR10_SUSEN7_POS                                    RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_SUSENR10_SUSEN7_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR10_SUSEN8 (rw) */
#define RBA_REG_DMA_SUSENR10_SUSEN8_POS                                    RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_SUSENR10_SUSEN8_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR10_SUSEN9 (rw) */
#define RBA_REG_DMA_SUSENR10_SUSEN9_POS                                    RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_SUSENR10_SUSEN9_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR10_SUSEN10 (rw) */
#define RBA_REG_DMA_SUSENR10_SUSEN10_POS                                   RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_SUSENR10_SUSEN10_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR10_SUSEN11 (rw) */
#define RBA_REG_DMA_SUSENR10_SUSEN11_POS                                   RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_SUSENR10_SUSEN11_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR10_SUSEN12 (rw) */
#define RBA_REG_DMA_SUSENR10_SUSEN12_POS                                   RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_SUSENR10_SUSEN12_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR10_SUSEN13 (rw) */
#define RBA_REG_DMA_SUSENR10_SUSEN13_POS                                   RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_SUSENR10_SUSEN13_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR10_SUSEN14 (rw) */
#define RBA_REG_DMA_SUSENR10_SUSEN14_POS                                   RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_SUSENR10_SUSEN14_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR10_SUSEN15 (rw) */
#define RBA_REG_DMA_SUSENR10_SUSEN15_POS                                   RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_SUSENR10_SUSEN15_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR10_SUSEN16 (rw) */
#define RBA_REG_DMA_SUSENR10_SUSEN16_POS                                   RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_SUSENR10_SUSEN16_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR10_SUSEN17 (rw) */
#define RBA_REG_DMA_SUSENR10_SUSEN17_POS                                   RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_SUSENR10_SUSEN17_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR10_SUSEN18 (rw) */
#define RBA_REG_DMA_SUSENR10_SUSEN18_POS                                   RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_SUSENR10_SUSEN18_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR10_SUSEN19 (rw) */
#define RBA_REG_DMA_SUSENR10_SUSEN19_POS                                   RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_SUSENR10_SUSEN19_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR10_SUSEN20 (rw) */
#define RBA_REG_DMA_SUSENR10_SUSEN20_POS                                   RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_SUSENR10_SUSEN20_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR10_SUSEN21 (rw) */
#define RBA_REG_DMA_SUSENR10_SUSEN21_POS                                   RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_SUSENR10_SUSEN21_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR10_SUSEN22 (rw) */
#define RBA_REG_DMA_SUSENR10_SUSEN22_POS                                   RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_SUSENR10_SUSEN22_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR10_SUSEN23 (rw) */
#define RBA_REG_DMA_SUSENR10_SUSEN23_POS                                   RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_SUSENR10_SUSEN23_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENR10_RES (r) */
#define RBA_REG_DMA_SUSENR10_RES_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_SUSENR10_RES_LEN                                       RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_SUSACR10_SUSAC0 (rh) */
#define RBA_REG_DMA_SUSACR10_SUSAC0_POS                                    RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SUSACR10_SUSAC0_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR10_SUSAC1 (rh) */
#define RBA_REG_DMA_SUSACR10_SUSAC1_POS                                    RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_SUSACR10_SUSAC1_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR10_SUSAC2 (rh) */
#define RBA_REG_DMA_SUSACR10_SUSAC2_POS                                    RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_SUSACR10_SUSAC2_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR10_SUSAC3 (rh) */
#define RBA_REG_DMA_SUSACR10_SUSAC3_POS                                    RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_SUSACR10_SUSAC3_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR10_SUSAC4 (rh) */
#define RBA_REG_DMA_SUSACR10_SUSAC4_POS                                    RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_SUSACR10_SUSAC4_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR10_SUSAC5 (rh) */
#define RBA_REG_DMA_SUSACR10_SUSAC5_POS                                    RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_SUSACR10_SUSAC5_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR10_SUSAC6 (rh) */
#define RBA_REG_DMA_SUSACR10_SUSAC6_POS                                    RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_SUSACR10_SUSAC6_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR10_SUSAC7 (rh) */
#define RBA_REG_DMA_SUSACR10_SUSAC7_POS                                    RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_SUSACR10_SUSAC7_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR10_SUSAC8 (rh) */
#define RBA_REG_DMA_SUSACR10_SUSAC8_POS                                    RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_SUSACR10_SUSAC8_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR10_SUSAC9 (rh) */
#define RBA_REG_DMA_SUSACR10_SUSAC9_POS                                    RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_SUSACR10_SUSAC9_LEN                                    RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR10_SUSAC10 (rh) */
#define RBA_REG_DMA_SUSACR10_SUSAC10_POS                                   RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_SUSACR10_SUSAC10_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR10_SUSAC11 (rh) */
#define RBA_REG_DMA_SUSACR10_SUSAC11_POS                                   RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_SUSACR10_SUSAC11_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR10_SUSAC12 (rh) */
#define RBA_REG_DMA_SUSACR10_SUSAC12_POS                                   RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_SUSACR10_SUSAC12_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR10_SUSAC13 (rh) */
#define RBA_REG_DMA_SUSACR10_SUSAC13_POS                                   RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_SUSACR10_SUSAC13_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR10_SUSAC14 (rh) */
#define RBA_REG_DMA_SUSACR10_SUSAC14_POS                                   RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_SUSACR10_SUSAC14_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR10_SUSAC15 (rh) */
#define RBA_REG_DMA_SUSACR10_SUSAC15_POS                                   RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_SUSACR10_SUSAC15_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR10_SUSAC16 (rh) */
#define RBA_REG_DMA_SUSACR10_SUSAC16_POS                                   RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_SUSACR10_SUSAC16_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR10_SUSAC17 (rh) */
#define RBA_REG_DMA_SUSACR10_SUSAC17_POS                                   RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_SUSACR10_SUSAC17_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR10_SUSAC18 (rh) */
#define RBA_REG_DMA_SUSACR10_SUSAC18_POS                                   RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_SUSACR10_SUSAC18_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR10_SUSAC19 (rh) */
#define RBA_REG_DMA_SUSACR10_SUSAC19_POS                                   RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_SUSACR10_SUSAC19_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR10_SUSAC20 (rh) */
#define RBA_REG_DMA_SUSACR10_SUSAC20_POS                                   RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_SUSACR10_SUSAC20_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR10_SUSAC21 (rh) */
#define RBA_REG_DMA_SUSACR10_SUSAC21_POS                                   RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_SUSACR10_SUSAC21_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR10_SUSAC22 (rh) */
#define RBA_REG_DMA_SUSACR10_SUSAC22_POS                                   RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_SUSACR10_SUSAC22_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR10_SUSAC23 (rh) */
#define RBA_REG_DMA_SUSACR10_SUSAC23_POS                                   RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_SUSACR10_SUSAC23_LEN                                   RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACR10_RES (r) */
#define RBA_REG_DMA_SUSACR10_RES_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_SUSACR10_RES_LEN                                       RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_CHINTR10_SIT0 (w) */
#define RBA_REG_DMA_CHINTR10_SIT0_POS                                      RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHINTR10_SIT0_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR10_SIT1 (w) */
#define RBA_REG_DMA_CHINTR10_SIT1_POS                                      RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHINTR10_SIT1_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR10_SIT2 (w) */
#define RBA_REG_DMA_CHINTR10_SIT2_POS                                      RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHINTR10_SIT2_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR10_SIT3 (w) */
#define RBA_REG_DMA_CHINTR10_SIT3_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_CHINTR10_SIT3_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR10_SIT4 (w) */
#define RBA_REG_DMA_CHINTR10_SIT4_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHINTR10_SIT4_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR10_SIT5 (w) */
#define RBA_REG_DMA_CHINTR10_SIT5_POS                                      RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHINTR10_SIT5_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR10_SIT6 (w) */
#define RBA_REG_DMA_CHINTR10_SIT6_POS                                      RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_CHINTR10_SIT6_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR10_SIT7 (w) */
#define RBA_REG_DMA_CHINTR10_SIT7_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_CHINTR10_SIT7_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR10_SIT8 (w) */
#define RBA_REG_DMA_CHINTR10_SIT8_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_CHINTR10_SIT8_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR10_SIT9 (w) */
#define RBA_REG_DMA_CHINTR10_SIT9_POS                                      RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_CHINTR10_SIT9_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR10_SIT10 (w) */
#define RBA_REG_DMA_CHINTR10_SIT10_POS                                     RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_CHINTR10_SIT10_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR10_SIT11 (w) */
#define RBA_REG_DMA_CHINTR10_SIT11_POS                                     RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_CHINTR10_SIT11_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR10_SIT12 (w) */
#define RBA_REG_DMA_CHINTR10_SIT12_POS                                     RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHINTR10_SIT12_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR10_SIT13 (w) */
#define RBA_REG_DMA_CHINTR10_SIT13_POS                                     RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_CHINTR10_SIT13_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR10_SIT14 (w) */
#define RBA_REG_DMA_CHINTR10_SIT14_POS                                     RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHINTR10_SIT14_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR10_SIT15 (w) */
#define RBA_REG_DMA_CHINTR10_SIT15_POS                                     RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHINTR10_SIT15_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR10_SIT16 (w) */
#define RBA_REG_DMA_CHINTR10_SIT16_POS                                     RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHINTR10_SIT16_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR10_SIT17 (w) */
#define RBA_REG_DMA_CHINTR10_SIT17_POS                                     RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHINTR10_SIT17_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR10_SIT18 (w) */
#define RBA_REG_DMA_CHINTR10_SIT18_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHINTR10_SIT18_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR10_SIT19 (w) */
#define RBA_REG_DMA_CHINTR10_SIT19_POS                                     RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHINTR10_SIT19_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR10_SIT20 (w) */
#define RBA_REG_DMA_CHINTR10_SIT20_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHINTR10_SIT20_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR10_SIT21 (w) */
#define RBA_REG_DMA_CHINTR10_SIT21_POS                                     RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHINTR10_SIT21_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR10_SIT22 (w) */
#define RBA_REG_DMA_CHINTR10_SIT22_POS                                     RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_CHINTR10_SIT22_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR10_SIT23 (w) */
#define RBA_REG_DMA_CHINTR10_SIT23_POS                                     RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_CHINTR10_SIT23_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHINTR10_RES (r) */
#define RBA_REG_DMA_CHINTR10_RES_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHINTR10_RES_LEN                                       RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_CHSR100_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR100_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR100_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR100_LXO (rh) */
#define RBA_REG_DMA_CHSR100_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR100_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR100_WRPS (rh) */
#define RBA_REG_DMA_CHSR100_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR100_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR100_WRPD (rh) */
#define RBA_REG_DMA_CHSR100_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR100_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR100_ICH (rh) */
#define RBA_REG_DMA_CHSR100_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR100_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR100_IPM (rh) */
#define RBA_REG_DMA_CHSR100_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR100_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR100_TRL (rh) */
#define RBA_REG_DMA_CHSR100_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR100_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR100_CH (rh) */
#define RBA_REG_DMA_CHSR100_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR100_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR100_HTRE (rh) */
#define RBA_REG_DMA_CHSR100_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR100_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR100_RES (r) */
#define RBA_REG_DMA_CHSR100_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR100_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR100_TREL (rw) */
#define RBA_REG_DMA_CHCR100_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR100_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR100_BLKM (rw) */
#define RBA_REG_DMA_CHCR100_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR100_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR100_RROAT (rw) */
#define RBA_REG_DMA_CHCR100_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR100_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR100_CHMODE (rw) */
#define RBA_REG_DMA_CHCR100_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR100_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR100_CHDW (rw) */
#define RBA_REG_DMA_CHCR100_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR100_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR100_PATSEL (rw) */
#define RBA_REG_DMA_CHCR100_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR100_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR100_ECH (w) */
#define RBA_REG_DMA_CHCR100_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR100_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR100_DCH (w) */
#define RBA_REG_DMA_CHCR100_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR100_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR100_PRSEL (rw) */
#define RBA_REG_DMA_CHCR100_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR100_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR100_SCH (w) */
#define RBA_REG_DMA_CHCR100_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR100_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR100_RES (r) */
#define RBA_REG_DMA_CHCR100_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR100_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR100_WRPSE (rw) */
#define RBA_REG_DMA_CHICR100_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR100_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR100_WRPDE (rw) */
#define RBA_REG_DMA_CHICR100_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR100_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR100_INTCT (rw) */
#define RBA_REG_DMA_CHICR100_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR100_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR100_ETRL (rw) */
#define RBA_REG_DMA_CHICR100_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR100_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR100_IRDV (rw) */
#define RBA_REG_DMA_CHICR100_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR100_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR100_CWRP (w) */
#define RBA_REG_DMA_CHICR100_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR100_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR100_CICH (w) */
#define RBA_REG_DMA_CHICR100_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR100_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR100_CTL (w) */
#define RBA_REG_DMA_CHICR100_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR100_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR100_RES (r) */
#define RBA_REG_DMA_CHICR100_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR100_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR100_SMF (rw) */
#define RBA_REG_DMA_ADRCR100_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR100_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR100_INCS (rw) */
#define RBA_REG_DMA_ADRCR100_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR100_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR100_DMF (rw) */
#define RBA_REG_DMA_ADRCR100_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR100_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR100_INCD (rw) */
#define RBA_REG_DMA_ADRCR100_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR100_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR100_CBLS (rw) */
#define RBA_REG_DMA_ADRCR100_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR100_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR100_CBLD (rw) */
#define RBA_REG_DMA_ADRCR100_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR100_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR100_SHCT (rw) */
#define RBA_REG_DMA_ADRCR100_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR100_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR100_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR100_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR100_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR100_RES (r) */
#define RBA_REG_DMA_ADRCR100_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR100_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR100_SADR (rwh) */
#define RBA_REG_DMA_SADR100_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR100_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR100_DADR (rwh) */
#define RBA_REG_DMA_DADR100_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR100_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR100_SHADR (rwh) */
#define RBA_REG_DMA_SHADR100_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR100_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR101_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR101_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR101_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR101_LXO (rh) */
#define RBA_REG_DMA_CHSR101_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR101_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR101_WRPS (rh) */
#define RBA_REG_DMA_CHSR101_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR101_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR101_WRPD (rh) */
#define RBA_REG_DMA_CHSR101_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR101_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR101_ICH (rh) */
#define RBA_REG_DMA_CHSR101_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR101_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR101_IPM (rh) */
#define RBA_REG_DMA_CHSR101_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR101_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR101_TRL (rh) */
#define RBA_REG_DMA_CHSR101_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR101_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR101_CH (rh) */
#define RBA_REG_DMA_CHSR101_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR101_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR101_HTRE (rh) */
#define RBA_REG_DMA_CHSR101_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR101_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR101_RES (r) */
#define RBA_REG_DMA_CHSR101_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR101_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR101_TREL (rw) */
#define RBA_REG_DMA_CHCR101_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR101_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR101_BLKM (rw) */
#define RBA_REG_DMA_CHCR101_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR101_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR101_RROAT (rw) */
#define RBA_REG_DMA_CHCR101_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR101_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR101_CHMODE (rw) */
#define RBA_REG_DMA_CHCR101_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR101_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR101_CHDW (rw) */
#define RBA_REG_DMA_CHCR101_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR101_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR101_PATSEL (rw) */
#define RBA_REG_DMA_CHCR101_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR101_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR101_ECH (w) */
#define RBA_REG_DMA_CHCR101_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR101_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR101_DCH (w) */
#define RBA_REG_DMA_CHCR101_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR101_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR101_PRSEL (rw) */
#define RBA_REG_DMA_CHCR101_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR101_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR101_SCH (w) */
#define RBA_REG_DMA_CHCR101_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR101_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR101_RES (r) */
#define RBA_REG_DMA_CHCR101_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR101_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR101_WRPSE (rw) */
#define RBA_REG_DMA_CHICR101_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR101_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR101_WRPDE (rw) */
#define RBA_REG_DMA_CHICR101_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR101_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR101_INTCT (rw) */
#define RBA_REG_DMA_CHICR101_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR101_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR101_ETRL (rw) */
#define RBA_REG_DMA_CHICR101_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR101_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR101_IRDV (rw) */
#define RBA_REG_DMA_CHICR101_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR101_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR101_CWRP (w) */
#define RBA_REG_DMA_CHICR101_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR101_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR101_CICH (w) */
#define RBA_REG_DMA_CHICR101_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR101_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR101_CTL (w) */
#define RBA_REG_DMA_CHICR101_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR101_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR101_RES (r) */
#define RBA_REG_DMA_CHICR101_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR101_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR101_SMF (rw) */
#define RBA_REG_DMA_ADRCR101_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR101_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR101_INCS (rw) */
#define RBA_REG_DMA_ADRCR101_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR101_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR101_DMF (rw) */
#define RBA_REG_DMA_ADRCR101_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR101_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR101_INCD (rw) */
#define RBA_REG_DMA_ADRCR101_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR101_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR101_CBLS (rw) */
#define RBA_REG_DMA_ADRCR101_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR101_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR101_CBLD (rw) */
#define RBA_REG_DMA_ADRCR101_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR101_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR101_SHCT (rw) */
#define RBA_REG_DMA_ADRCR101_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR101_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR101_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR101_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR101_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR101_RES (r) */
#define RBA_REG_DMA_ADRCR101_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR101_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR101_SADR (rwh) */
#define RBA_REG_DMA_SADR101_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR101_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR101_DADR (rwh) */
#define RBA_REG_DMA_DADR101_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR101_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR101_SHADR (rwh) */
#define RBA_REG_DMA_SHADR101_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR101_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR102_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR102_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR102_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR102_LXO (rh) */
#define RBA_REG_DMA_CHSR102_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR102_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR102_WRPS (rh) */
#define RBA_REG_DMA_CHSR102_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR102_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR102_WRPD (rh) */
#define RBA_REG_DMA_CHSR102_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR102_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR102_ICH (rh) */
#define RBA_REG_DMA_CHSR102_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR102_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR102_IPM (rh) */
#define RBA_REG_DMA_CHSR102_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR102_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR102_TRL (rh) */
#define RBA_REG_DMA_CHSR102_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR102_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR102_CH (rh) */
#define RBA_REG_DMA_CHSR102_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR102_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR102_HTRE (rh) */
#define RBA_REG_DMA_CHSR102_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR102_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR102_RES (r) */
#define RBA_REG_DMA_CHSR102_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR102_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR102_TREL (rw) */
#define RBA_REG_DMA_CHCR102_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR102_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR102_BLKM (rw) */
#define RBA_REG_DMA_CHCR102_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR102_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR102_RROAT (rw) */
#define RBA_REG_DMA_CHCR102_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR102_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR102_CHMODE (rw) */
#define RBA_REG_DMA_CHCR102_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR102_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR102_CHDW (rw) */
#define RBA_REG_DMA_CHCR102_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR102_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR102_PATSEL (rw) */
#define RBA_REG_DMA_CHCR102_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR102_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR102_ECH (w) */
#define RBA_REG_DMA_CHCR102_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR102_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR102_DCH (w) */
#define RBA_REG_DMA_CHCR102_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR102_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR102_PRSEL (rw) */
#define RBA_REG_DMA_CHCR102_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR102_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR102_SCH (w) */
#define RBA_REG_DMA_CHCR102_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR102_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR102_RES (r) */
#define RBA_REG_DMA_CHCR102_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR102_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR102_WRPSE (rw) */
#define RBA_REG_DMA_CHICR102_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR102_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR102_WRPDE (rw) */
#define RBA_REG_DMA_CHICR102_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR102_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR102_INTCT (rw) */
#define RBA_REG_DMA_CHICR102_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR102_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR102_ETRL (rw) */
#define RBA_REG_DMA_CHICR102_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR102_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR102_IRDV (rw) */
#define RBA_REG_DMA_CHICR102_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR102_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR102_CWRP (w) */
#define RBA_REG_DMA_CHICR102_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR102_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR102_CICH (w) */
#define RBA_REG_DMA_CHICR102_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR102_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR102_CTL (w) */
#define RBA_REG_DMA_CHICR102_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR102_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR102_RES (r) */
#define RBA_REG_DMA_CHICR102_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR102_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR102_SMF (rw) */
#define RBA_REG_DMA_ADRCR102_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR102_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR102_INCS (rw) */
#define RBA_REG_DMA_ADRCR102_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR102_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR102_DMF (rw) */
#define RBA_REG_DMA_ADRCR102_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR102_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR102_INCD (rw) */
#define RBA_REG_DMA_ADRCR102_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR102_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR102_CBLS (rw) */
#define RBA_REG_DMA_ADRCR102_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR102_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR102_CBLD (rw) */
#define RBA_REG_DMA_ADRCR102_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR102_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR102_SHCT (rw) */
#define RBA_REG_DMA_ADRCR102_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR102_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR102_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR102_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR102_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR102_RES (r) */
#define RBA_REG_DMA_ADRCR102_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR102_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR102_SADR (rwh) */
#define RBA_REG_DMA_SADR102_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR102_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR102_DADR (rwh) */
#define RBA_REG_DMA_DADR102_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR102_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR102_SHADR (rwh) */
#define RBA_REG_DMA_SHADR102_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR102_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR103_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR103_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR103_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR103_LXO (rh) */
#define RBA_REG_DMA_CHSR103_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR103_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR103_WRPS (rh) */
#define RBA_REG_DMA_CHSR103_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR103_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR103_WRPD (rh) */
#define RBA_REG_DMA_CHSR103_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR103_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR103_ICH (rh) */
#define RBA_REG_DMA_CHSR103_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR103_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR103_IPM (rh) */
#define RBA_REG_DMA_CHSR103_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR103_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR103_TRL (rh) */
#define RBA_REG_DMA_CHSR103_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR103_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR103_CH (rh) */
#define RBA_REG_DMA_CHSR103_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR103_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR103_HTRE (rh) */
#define RBA_REG_DMA_CHSR103_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR103_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR103_RES (r) */
#define RBA_REG_DMA_CHSR103_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR103_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR103_TREL (rw) */
#define RBA_REG_DMA_CHCR103_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR103_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR103_BLKM (rw) */
#define RBA_REG_DMA_CHCR103_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR103_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR103_RROAT (rw) */
#define RBA_REG_DMA_CHCR103_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR103_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR103_CHMODE (rw) */
#define RBA_REG_DMA_CHCR103_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR103_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR103_CHDW (rw) */
#define RBA_REG_DMA_CHCR103_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR103_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR103_PATSEL (rw) */
#define RBA_REG_DMA_CHCR103_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR103_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR103_ECH (w) */
#define RBA_REG_DMA_CHCR103_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR103_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR103_DCH (w) */
#define RBA_REG_DMA_CHCR103_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR103_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR103_PRSEL (rw) */
#define RBA_REG_DMA_CHCR103_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR103_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR103_SCH (w) */
#define RBA_REG_DMA_CHCR103_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR103_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR103_RES (r) */
#define RBA_REG_DMA_CHCR103_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR103_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR103_WRPSE (rw) */
#define RBA_REG_DMA_CHICR103_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR103_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR103_WRPDE (rw) */
#define RBA_REG_DMA_CHICR103_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR103_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR103_INTCT (rw) */
#define RBA_REG_DMA_CHICR103_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR103_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR103_ETRL (rw) */
#define RBA_REG_DMA_CHICR103_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR103_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR103_IRDV (rw) */
#define RBA_REG_DMA_CHICR103_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR103_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR103_CWRP (w) */
#define RBA_REG_DMA_CHICR103_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR103_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR103_CICH (w) */
#define RBA_REG_DMA_CHICR103_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR103_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR103_CTL (w) */
#define RBA_REG_DMA_CHICR103_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR103_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR103_RES (r) */
#define RBA_REG_DMA_CHICR103_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR103_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR103_SMF (rw) */
#define RBA_REG_DMA_ADRCR103_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR103_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR103_INCS (rw) */
#define RBA_REG_DMA_ADRCR103_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR103_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR103_DMF (rw) */
#define RBA_REG_DMA_ADRCR103_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR103_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR103_INCD (rw) */
#define RBA_REG_DMA_ADRCR103_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR103_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR103_CBLS (rw) */
#define RBA_REG_DMA_ADRCR103_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR103_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR103_CBLD (rw) */
#define RBA_REG_DMA_ADRCR103_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR103_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR103_SHCT (rw) */
#define RBA_REG_DMA_ADRCR103_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR103_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR103_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR103_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR103_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR103_RES (r) */
#define RBA_REG_DMA_ADRCR103_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR103_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR103_SADR (rwh) */
#define RBA_REG_DMA_SADR103_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR103_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR103_DADR (rwh) */
#define RBA_REG_DMA_DADR103_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR103_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR103_SHADR (rwh) */
#define RBA_REG_DMA_SHADR103_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR103_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR104_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR104_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR104_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR104_LXO (rh) */
#define RBA_REG_DMA_CHSR104_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR104_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR104_WRPS (rh) */
#define RBA_REG_DMA_CHSR104_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR104_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR104_WRPD (rh) */
#define RBA_REG_DMA_CHSR104_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR104_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR104_ICH (rh) */
#define RBA_REG_DMA_CHSR104_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR104_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR104_IPM (rh) */
#define RBA_REG_DMA_CHSR104_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR104_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR104_TRL (rh) */
#define RBA_REG_DMA_CHSR104_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR104_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR104_CH (rh) */
#define RBA_REG_DMA_CHSR104_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR104_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR104_HTRE (rh) */
#define RBA_REG_DMA_CHSR104_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR104_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR104_RES (r) */
#define RBA_REG_DMA_CHSR104_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR104_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR104_TREL (rw) */
#define RBA_REG_DMA_CHCR104_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR104_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR104_BLKM (rw) */
#define RBA_REG_DMA_CHCR104_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR104_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR104_RROAT (rw) */
#define RBA_REG_DMA_CHCR104_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR104_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR104_CHMODE (rw) */
#define RBA_REG_DMA_CHCR104_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR104_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR104_CHDW (rw) */
#define RBA_REG_DMA_CHCR104_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR104_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR104_PATSEL (rw) */
#define RBA_REG_DMA_CHCR104_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR104_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR104_ECH (w) */
#define RBA_REG_DMA_CHCR104_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR104_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR104_DCH (w) */
#define RBA_REG_DMA_CHCR104_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR104_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR104_PRSEL (rw) */
#define RBA_REG_DMA_CHCR104_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR104_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR104_SCH (w) */
#define RBA_REG_DMA_CHCR104_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR104_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR104_RES (r) */
#define RBA_REG_DMA_CHCR104_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR104_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR104_WRPSE (rw) */
#define RBA_REG_DMA_CHICR104_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR104_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR104_WRPDE (rw) */
#define RBA_REG_DMA_CHICR104_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR104_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR104_INTCT (rw) */
#define RBA_REG_DMA_CHICR104_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR104_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR104_ETRL (rw) */
#define RBA_REG_DMA_CHICR104_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR104_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR104_IRDV (rw) */
#define RBA_REG_DMA_CHICR104_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR104_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR104_CWRP (w) */
#define RBA_REG_DMA_CHICR104_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR104_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR104_CICH (w) */
#define RBA_REG_DMA_CHICR104_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR104_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR104_CTL (w) */
#define RBA_REG_DMA_CHICR104_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR104_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR104_RES (r) */
#define RBA_REG_DMA_CHICR104_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR104_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR104_SMF (rw) */
#define RBA_REG_DMA_ADRCR104_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR104_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR104_INCS (rw) */
#define RBA_REG_DMA_ADRCR104_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR104_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR104_DMF (rw) */
#define RBA_REG_DMA_ADRCR104_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR104_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR104_INCD (rw) */
#define RBA_REG_DMA_ADRCR104_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR104_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR104_CBLS (rw) */
#define RBA_REG_DMA_ADRCR104_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR104_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR104_CBLD (rw) */
#define RBA_REG_DMA_ADRCR104_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR104_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR104_SHCT (rw) */
#define RBA_REG_DMA_ADRCR104_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR104_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR104_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR104_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR104_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR104_RES (r) */
#define RBA_REG_DMA_ADRCR104_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR104_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR104_SADR (rwh) */
#define RBA_REG_DMA_SADR104_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR104_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR104_DADR (rwh) */
#define RBA_REG_DMA_DADR104_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR104_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR104_SHADR (rwh) */
#define RBA_REG_DMA_SHADR104_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR104_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR105_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR105_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR105_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR105_LXO (rh) */
#define RBA_REG_DMA_CHSR105_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR105_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR105_WRPS (rh) */
#define RBA_REG_DMA_CHSR105_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR105_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR105_WRPD (rh) */
#define RBA_REG_DMA_CHSR105_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR105_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR105_ICH (rh) */
#define RBA_REG_DMA_CHSR105_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR105_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR105_IPM (rh) */
#define RBA_REG_DMA_CHSR105_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR105_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR105_TRL (rh) */
#define RBA_REG_DMA_CHSR105_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR105_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR105_CH (rh) */
#define RBA_REG_DMA_CHSR105_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR105_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR105_HTRE (rh) */
#define RBA_REG_DMA_CHSR105_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR105_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR105_RES (r) */
#define RBA_REG_DMA_CHSR105_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR105_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR105_TREL (rw) */
#define RBA_REG_DMA_CHCR105_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR105_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR105_BLKM (rw) */
#define RBA_REG_DMA_CHCR105_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR105_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR105_RROAT (rw) */
#define RBA_REG_DMA_CHCR105_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR105_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR105_CHMODE (rw) */
#define RBA_REG_DMA_CHCR105_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR105_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR105_CHDW (rw) */
#define RBA_REG_DMA_CHCR105_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR105_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR105_PATSEL (rw) */
#define RBA_REG_DMA_CHCR105_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR105_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR105_ECH (w) */
#define RBA_REG_DMA_CHCR105_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR105_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR105_DCH (w) */
#define RBA_REG_DMA_CHCR105_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR105_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR105_PRSEL (rw) */
#define RBA_REG_DMA_CHCR105_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR105_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR105_SCH (w) */
#define RBA_REG_DMA_CHCR105_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR105_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR105_RES (r) */
#define RBA_REG_DMA_CHCR105_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR105_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR105_WRPSE (rw) */
#define RBA_REG_DMA_CHICR105_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR105_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR105_WRPDE (rw) */
#define RBA_REG_DMA_CHICR105_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR105_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR105_INTCT (rw) */
#define RBA_REG_DMA_CHICR105_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR105_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR105_ETRL (rw) */
#define RBA_REG_DMA_CHICR105_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR105_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR105_IRDV (rw) */
#define RBA_REG_DMA_CHICR105_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR105_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR105_CWRP (w) */
#define RBA_REG_DMA_CHICR105_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR105_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR105_CICH (w) */
#define RBA_REG_DMA_CHICR105_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR105_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR105_CTL (w) */
#define RBA_REG_DMA_CHICR105_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR105_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR105_RES (r) */
#define RBA_REG_DMA_CHICR105_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR105_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR105_SMF (rw) */
#define RBA_REG_DMA_ADRCR105_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR105_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR105_INCS (rw) */
#define RBA_REG_DMA_ADRCR105_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR105_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR105_DMF (rw) */
#define RBA_REG_DMA_ADRCR105_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR105_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR105_INCD (rw) */
#define RBA_REG_DMA_ADRCR105_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR105_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR105_CBLS (rw) */
#define RBA_REG_DMA_ADRCR105_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR105_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR105_CBLD (rw) */
#define RBA_REG_DMA_ADRCR105_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR105_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR105_SHCT (rw) */
#define RBA_REG_DMA_ADRCR105_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR105_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR105_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR105_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR105_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR105_RES (r) */
#define RBA_REG_DMA_ADRCR105_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR105_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR105_SADR (rwh) */
#define RBA_REG_DMA_SADR105_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR105_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR105_DADR (rwh) */
#define RBA_REG_DMA_DADR105_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR105_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR105_SHADR (rwh) */
#define RBA_REG_DMA_SHADR105_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR105_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR106_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR106_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR106_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR106_LXO (rh) */
#define RBA_REG_DMA_CHSR106_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR106_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR106_WRPS (rh) */
#define RBA_REG_DMA_CHSR106_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR106_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR106_WRPD (rh) */
#define RBA_REG_DMA_CHSR106_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR106_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR106_ICH (rh) */
#define RBA_REG_DMA_CHSR106_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR106_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR106_IPM (rh) */
#define RBA_REG_DMA_CHSR106_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR106_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR106_TRL (rh) */
#define RBA_REG_DMA_CHSR106_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR106_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR106_CH (rh) */
#define RBA_REG_DMA_CHSR106_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR106_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR106_HTRE (rh) */
#define RBA_REG_DMA_CHSR106_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR106_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR106_RES (r) */
#define RBA_REG_DMA_CHSR106_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR106_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR106_TREL (rw) */
#define RBA_REG_DMA_CHCR106_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR106_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR106_BLKM (rw) */
#define RBA_REG_DMA_CHCR106_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR106_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR106_RROAT (rw) */
#define RBA_REG_DMA_CHCR106_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR106_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR106_CHMODE (rw) */
#define RBA_REG_DMA_CHCR106_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR106_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR106_CHDW (rw) */
#define RBA_REG_DMA_CHCR106_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR106_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR106_PATSEL (rw) */
#define RBA_REG_DMA_CHCR106_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR106_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR106_ECH (w) */
#define RBA_REG_DMA_CHCR106_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR106_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR106_DCH (w) */
#define RBA_REG_DMA_CHCR106_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR106_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR106_PRSEL (rw) */
#define RBA_REG_DMA_CHCR106_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR106_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR106_SCH (w) */
#define RBA_REG_DMA_CHCR106_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR106_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR106_RES (r) */
#define RBA_REG_DMA_CHCR106_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR106_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR106_WRPSE (rw) */
#define RBA_REG_DMA_CHICR106_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR106_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR106_WRPDE (rw) */
#define RBA_REG_DMA_CHICR106_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR106_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR106_INTCT (rw) */
#define RBA_REG_DMA_CHICR106_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR106_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR106_ETRL (rw) */
#define RBA_REG_DMA_CHICR106_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR106_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR106_IRDV (rw) */
#define RBA_REG_DMA_CHICR106_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR106_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR106_CWRP (w) */
#define RBA_REG_DMA_CHICR106_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR106_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR106_CICH (w) */
#define RBA_REG_DMA_CHICR106_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR106_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR106_CTL (w) */
#define RBA_REG_DMA_CHICR106_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR106_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR106_RES (r) */
#define RBA_REG_DMA_CHICR106_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR106_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR106_SMF (rw) */
#define RBA_REG_DMA_ADRCR106_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR106_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR106_INCS (rw) */
#define RBA_REG_DMA_ADRCR106_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR106_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR106_DMF (rw) */
#define RBA_REG_DMA_ADRCR106_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR106_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR106_INCD (rw) */
#define RBA_REG_DMA_ADRCR106_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR106_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR106_CBLS (rw) */
#define RBA_REG_DMA_ADRCR106_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR106_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR106_CBLD (rw) */
#define RBA_REG_DMA_ADRCR106_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR106_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR106_SHCT (rw) */
#define RBA_REG_DMA_ADRCR106_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR106_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR106_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR106_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR106_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR106_RES (r) */
#define RBA_REG_DMA_ADRCR106_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR106_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR106_SADR (rwh) */
#define RBA_REG_DMA_SADR106_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR106_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR106_DADR (rwh) */
#define RBA_REG_DMA_DADR106_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR106_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR106_SHADR (rwh) */
#define RBA_REG_DMA_SHADR106_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR106_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR107_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR107_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR107_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR107_LXO (rh) */
#define RBA_REG_DMA_CHSR107_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR107_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR107_WRPS (rh) */
#define RBA_REG_DMA_CHSR107_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR107_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR107_WRPD (rh) */
#define RBA_REG_DMA_CHSR107_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR107_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR107_ICH (rh) */
#define RBA_REG_DMA_CHSR107_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR107_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR107_IPM (rh) */
#define RBA_REG_DMA_CHSR107_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR107_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR107_TRL (rh) */
#define RBA_REG_DMA_CHSR107_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR107_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR107_CH (rh) */
#define RBA_REG_DMA_CHSR107_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR107_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR107_HTRE (rh) */
#define RBA_REG_DMA_CHSR107_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR107_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR107_RES (r) */
#define RBA_REG_DMA_CHSR107_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR107_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR107_TREL (rw) */
#define RBA_REG_DMA_CHCR107_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR107_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR107_BLKM (rw) */
#define RBA_REG_DMA_CHCR107_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR107_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR107_RROAT (rw) */
#define RBA_REG_DMA_CHCR107_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR107_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR107_CHMODE (rw) */
#define RBA_REG_DMA_CHCR107_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR107_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR107_CHDW (rw) */
#define RBA_REG_DMA_CHCR107_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR107_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR107_PATSEL (rw) */
#define RBA_REG_DMA_CHCR107_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR107_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR107_ECH (w) */
#define RBA_REG_DMA_CHCR107_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR107_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR107_DCH (w) */
#define RBA_REG_DMA_CHCR107_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR107_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR107_PRSEL (rw) */
#define RBA_REG_DMA_CHCR107_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR107_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR107_SCH (w) */
#define RBA_REG_DMA_CHCR107_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR107_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR107_RES (r) */
#define RBA_REG_DMA_CHCR107_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR107_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR107_WRPSE (rw) */
#define RBA_REG_DMA_CHICR107_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR107_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR107_WRPDE (rw) */
#define RBA_REG_DMA_CHICR107_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR107_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR107_INTCT (rw) */
#define RBA_REG_DMA_CHICR107_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR107_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR107_ETRL (rw) */
#define RBA_REG_DMA_CHICR107_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR107_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR107_IRDV (rw) */
#define RBA_REG_DMA_CHICR107_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR107_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR107_CWRP (w) */
#define RBA_REG_DMA_CHICR107_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR107_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR107_CICH (w) */
#define RBA_REG_DMA_CHICR107_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR107_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR107_CTL (w) */
#define RBA_REG_DMA_CHICR107_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR107_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR107_RES (r) */
#define RBA_REG_DMA_CHICR107_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR107_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR107_SMF (rw) */
#define RBA_REG_DMA_ADRCR107_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR107_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR107_INCS (rw) */
#define RBA_REG_DMA_ADRCR107_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR107_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR107_DMF (rw) */
#define RBA_REG_DMA_ADRCR107_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR107_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR107_INCD (rw) */
#define RBA_REG_DMA_ADRCR107_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR107_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR107_CBLS (rw) */
#define RBA_REG_DMA_ADRCR107_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR107_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR107_CBLD (rw) */
#define RBA_REG_DMA_ADRCR107_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR107_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR107_SHCT (rw) */
#define RBA_REG_DMA_ADRCR107_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR107_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR107_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR107_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR107_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR107_RES (r) */
#define RBA_REG_DMA_ADRCR107_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR107_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR107_SADR (rwh) */
#define RBA_REG_DMA_SADR107_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR107_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR107_DADR (rwh) */
#define RBA_REG_DMA_DADR107_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR107_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR107_SHADR (rwh) */
#define RBA_REG_DMA_SHADR107_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR107_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR108_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR108_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR108_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR108_LXO (rh) */
#define RBA_REG_DMA_CHSR108_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR108_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR108_WRPS (rh) */
#define RBA_REG_DMA_CHSR108_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR108_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR108_WRPD (rh) */
#define RBA_REG_DMA_CHSR108_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR108_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR108_ICH (rh) */
#define RBA_REG_DMA_CHSR108_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR108_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR108_IPM (rh) */
#define RBA_REG_DMA_CHSR108_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR108_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR108_TRL (rh) */
#define RBA_REG_DMA_CHSR108_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR108_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR108_CH (rh) */
#define RBA_REG_DMA_CHSR108_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR108_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR108_HTRE (rh) */
#define RBA_REG_DMA_CHSR108_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR108_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR108_RES (r) */
#define RBA_REG_DMA_CHSR108_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR108_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR108_TREL (rw) */
#define RBA_REG_DMA_CHCR108_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR108_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR108_BLKM (rw) */
#define RBA_REG_DMA_CHCR108_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR108_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR108_RROAT (rw) */
#define RBA_REG_DMA_CHCR108_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR108_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR108_CHMODE (rw) */
#define RBA_REG_DMA_CHCR108_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR108_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR108_CHDW (rw) */
#define RBA_REG_DMA_CHCR108_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR108_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR108_PATSEL (rw) */
#define RBA_REG_DMA_CHCR108_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR108_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR108_ECH (w) */
#define RBA_REG_DMA_CHCR108_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR108_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR108_DCH (w) */
#define RBA_REG_DMA_CHCR108_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR108_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR108_PRSEL (rw) */
#define RBA_REG_DMA_CHCR108_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR108_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR108_SCH (w) */
#define RBA_REG_DMA_CHCR108_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR108_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR108_RES (r) */
#define RBA_REG_DMA_CHCR108_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR108_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR108_WRPSE (rw) */
#define RBA_REG_DMA_CHICR108_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR108_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR108_WRPDE (rw) */
#define RBA_REG_DMA_CHICR108_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR108_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR108_INTCT (rw) */
#define RBA_REG_DMA_CHICR108_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR108_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR108_ETRL (rw) */
#define RBA_REG_DMA_CHICR108_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR108_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR108_IRDV (rw) */
#define RBA_REG_DMA_CHICR108_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR108_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR108_CWRP (w) */
#define RBA_REG_DMA_CHICR108_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR108_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR108_CICH (w) */
#define RBA_REG_DMA_CHICR108_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR108_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR108_CTL (w) */
#define RBA_REG_DMA_CHICR108_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR108_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR108_RES (r) */
#define RBA_REG_DMA_CHICR108_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR108_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR108_SMF (rw) */
#define RBA_REG_DMA_ADRCR108_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR108_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR108_INCS (rw) */
#define RBA_REG_DMA_ADRCR108_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR108_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR108_DMF (rw) */
#define RBA_REG_DMA_ADRCR108_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR108_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR108_INCD (rw) */
#define RBA_REG_DMA_ADRCR108_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR108_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR108_CBLS (rw) */
#define RBA_REG_DMA_ADRCR108_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR108_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR108_CBLD (rw) */
#define RBA_REG_DMA_ADRCR108_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR108_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR108_SHCT (rw) */
#define RBA_REG_DMA_ADRCR108_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR108_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR108_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR108_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR108_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR108_RES (r) */
#define RBA_REG_DMA_ADRCR108_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR108_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR108_SADR (rwh) */
#define RBA_REG_DMA_SADR108_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR108_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR108_DADR (rwh) */
#define RBA_REG_DMA_DADR108_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR108_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR108_SHADR (rwh) */
#define RBA_REG_DMA_SHADR108_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR108_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR109_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR109_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR109_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR109_LXO (rh) */
#define RBA_REG_DMA_CHSR109_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR109_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR109_WRPS (rh) */
#define RBA_REG_DMA_CHSR109_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR109_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR109_WRPD (rh) */
#define RBA_REG_DMA_CHSR109_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR109_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR109_ICH (rh) */
#define RBA_REG_DMA_CHSR109_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR109_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR109_IPM (rh) */
#define RBA_REG_DMA_CHSR109_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR109_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR109_TRL (rh) */
#define RBA_REG_DMA_CHSR109_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR109_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR109_CH (rh) */
#define RBA_REG_DMA_CHSR109_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR109_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR109_HTRE (rh) */
#define RBA_REG_DMA_CHSR109_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR109_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR109_RES (r) */
#define RBA_REG_DMA_CHSR109_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR109_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR109_TREL (rw) */
#define RBA_REG_DMA_CHCR109_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR109_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR109_BLKM (rw) */
#define RBA_REG_DMA_CHCR109_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR109_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR109_RROAT (rw) */
#define RBA_REG_DMA_CHCR109_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR109_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR109_CHMODE (rw) */
#define RBA_REG_DMA_CHCR109_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR109_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR109_CHDW (rw) */
#define RBA_REG_DMA_CHCR109_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR109_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR109_PATSEL (rw) */
#define RBA_REG_DMA_CHCR109_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR109_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR109_ECH (w) */
#define RBA_REG_DMA_CHCR109_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR109_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR109_DCH (w) */
#define RBA_REG_DMA_CHCR109_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR109_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR109_PRSEL (rw) */
#define RBA_REG_DMA_CHCR109_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR109_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR109_SCH (w) */
#define RBA_REG_DMA_CHCR109_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR109_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR109_RES (r) */
#define RBA_REG_DMA_CHCR109_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR109_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR109_WRPSE (rw) */
#define RBA_REG_DMA_CHICR109_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR109_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR109_WRPDE (rw) */
#define RBA_REG_DMA_CHICR109_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR109_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR109_INTCT (rw) */
#define RBA_REG_DMA_CHICR109_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR109_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR109_ETRL (rw) */
#define RBA_REG_DMA_CHICR109_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR109_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR109_IRDV (rw) */
#define RBA_REG_DMA_CHICR109_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR109_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR109_CWRP (w) */
#define RBA_REG_DMA_CHICR109_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR109_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR109_CICH (w) */
#define RBA_REG_DMA_CHICR109_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR109_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR109_CTL (w) */
#define RBA_REG_DMA_CHICR109_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR109_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR109_RES (r) */
#define RBA_REG_DMA_CHICR109_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR109_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR109_SMF (rw) */
#define RBA_REG_DMA_ADRCR109_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR109_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR109_INCS (rw) */
#define RBA_REG_DMA_ADRCR109_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR109_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR109_DMF (rw) */
#define RBA_REG_DMA_ADRCR109_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR109_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR109_INCD (rw) */
#define RBA_REG_DMA_ADRCR109_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR109_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR109_CBLS (rw) */
#define RBA_REG_DMA_ADRCR109_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR109_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR109_CBLD (rw) */
#define RBA_REG_DMA_ADRCR109_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR109_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR109_SHCT (rw) */
#define RBA_REG_DMA_ADRCR109_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR109_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR109_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR109_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR109_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR109_RES (r) */
#define RBA_REG_DMA_ADRCR109_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR109_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR109_SADR (rwh) */
#define RBA_REG_DMA_SADR109_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR109_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR109_DADR (rwh) */
#define RBA_REG_DMA_DADR109_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR109_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR109_SHADR (rwh) */
#define RBA_REG_DMA_SHADR109_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR109_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR110_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR110_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR110_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR110_LXO (rh) */
#define RBA_REG_DMA_CHSR110_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR110_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR110_WRPS (rh) */
#define RBA_REG_DMA_CHSR110_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR110_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR110_WRPD (rh) */
#define RBA_REG_DMA_CHSR110_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR110_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR110_ICH (rh) */
#define RBA_REG_DMA_CHSR110_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR110_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR110_IPM (rh) */
#define RBA_REG_DMA_CHSR110_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR110_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR110_TRL (rh) */
#define RBA_REG_DMA_CHSR110_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR110_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR110_CH (rh) */
#define RBA_REG_DMA_CHSR110_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR110_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR110_HTRE (rh) */
#define RBA_REG_DMA_CHSR110_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR110_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR110_RES (r) */
#define RBA_REG_DMA_CHSR110_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR110_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR110_TREL (rw) */
#define RBA_REG_DMA_CHCR110_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR110_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR110_BLKM (rw) */
#define RBA_REG_DMA_CHCR110_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR110_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR110_RROAT (rw) */
#define RBA_REG_DMA_CHCR110_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR110_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR110_CHMODE (rw) */
#define RBA_REG_DMA_CHCR110_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR110_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR110_CHDW (rw) */
#define RBA_REG_DMA_CHCR110_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR110_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR110_PATSEL (rw) */
#define RBA_REG_DMA_CHCR110_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR110_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR110_ECH (w) */
#define RBA_REG_DMA_CHCR110_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR110_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR110_DCH (w) */
#define RBA_REG_DMA_CHCR110_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR110_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR110_PRSEL (rw) */
#define RBA_REG_DMA_CHCR110_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR110_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR110_SCH (w) */
#define RBA_REG_DMA_CHCR110_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR110_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR110_RES (r) */
#define RBA_REG_DMA_CHCR110_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR110_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR110_WRPSE (rw) */
#define RBA_REG_DMA_CHICR110_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR110_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR110_WRPDE (rw) */
#define RBA_REG_DMA_CHICR110_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR110_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR110_INTCT (rw) */
#define RBA_REG_DMA_CHICR110_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR110_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR110_ETRL (rw) */
#define RBA_REG_DMA_CHICR110_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR110_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR110_IRDV (rw) */
#define RBA_REG_DMA_CHICR110_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR110_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR110_CWRP (w) */
#define RBA_REG_DMA_CHICR110_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR110_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR110_CICH (w) */
#define RBA_REG_DMA_CHICR110_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR110_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR110_CTL (w) */
#define RBA_REG_DMA_CHICR110_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR110_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR110_RES (r) */
#define RBA_REG_DMA_CHICR110_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR110_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR110_SMF (rw) */
#define RBA_REG_DMA_ADRCR110_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR110_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR110_INCS (rw) */
#define RBA_REG_DMA_ADRCR110_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR110_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR110_DMF (rw) */
#define RBA_REG_DMA_ADRCR110_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR110_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR110_INCD (rw) */
#define RBA_REG_DMA_ADRCR110_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR110_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR110_CBLS (rw) */
#define RBA_REG_DMA_ADRCR110_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR110_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR110_CBLD (rw) */
#define RBA_REG_DMA_ADRCR110_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR110_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR110_SHCT (rw) */
#define RBA_REG_DMA_ADRCR110_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR110_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR110_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR110_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR110_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR110_RES (r) */
#define RBA_REG_DMA_ADRCR110_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR110_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR110_SADR (rwh) */
#define RBA_REG_DMA_SADR110_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR110_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR110_DADR (rwh) */
#define RBA_REG_DMA_DADR110_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR110_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR110_SHADR (rwh) */
#define RBA_REG_DMA_SHADR110_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR110_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR111_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR111_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR111_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR111_LXO (rh) */
#define RBA_REG_DMA_CHSR111_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR111_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR111_WRPS (rh) */
#define RBA_REG_DMA_CHSR111_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR111_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR111_WRPD (rh) */
#define RBA_REG_DMA_CHSR111_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR111_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR111_ICH (rh) */
#define RBA_REG_DMA_CHSR111_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR111_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR111_IPM (rh) */
#define RBA_REG_DMA_CHSR111_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR111_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR111_TRL (rh) */
#define RBA_REG_DMA_CHSR111_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR111_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR111_CH (rh) */
#define RBA_REG_DMA_CHSR111_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR111_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR111_HTRE (rh) */
#define RBA_REG_DMA_CHSR111_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR111_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR111_RES (r) */
#define RBA_REG_DMA_CHSR111_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR111_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR111_TREL (rw) */
#define RBA_REG_DMA_CHCR111_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR111_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR111_BLKM (rw) */
#define RBA_REG_DMA_CHCR111_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR111_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR111_RROAT (rw) */
#define RBA_REG_DMA_CHCR111_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR111_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR111_CHMODE (rw) */
#define RBA_REG_DMA_CHCR111_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR111_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR111_CHDW (rw) */
#define RBA_REG_DMA_CHCR111_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR111_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR111_PATSEL (rw) */
#define RBA_REG_DMA_CHCR111_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR111_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR111_ECH (w) */
#define RBA_REG_DMA_CHCR111_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR111_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR111_DCH (w) */
#define RBA_REG_DMA_CHCR111_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR111_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR111_PRSEL (rw) */
#define RBA_REG_DMA_CHCR111_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR111_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR111_SCH (w) */
#define RBA_REG_DMA_CHCR111_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR111_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR111_RES (r) */
#define RBA_REG_DMA_CHCR111_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR111_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR111_WRPSE (rw) */
#define RBA_REG_DMA_CHICR111_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR111_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR111_WRPDE (rw) */
#define RBA_REG_DMA_CHICR111_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR111_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR111_INTCT (rw) */
#define RBA_REG_DMA_CHICR111_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR111_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR111_ETRL (rw) */
#define RBA_REG_DMA_CHICR111_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR111_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR111_IRDV (rw) */
#define RBA_REG_DMA_CHICR111_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR111_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR111_CWRP (w) */
#define RBA_REG_DMA_CHICR111_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR111_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR111_CICH (w) */
#define RBA_REG_DMA_CHICR111_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR111_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR111_CTL (w) */
#define RBA_REG_DMA_CHICR111_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR111_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR111_RES (r) */
#define RBA_REG_DMA_CHICR111_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR111_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR111_SMF (rw) */
#define RBA_REG_DMA_ADRCR111_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR111_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR111_INCS (rw) */
#define RBA_REG_DMA_ADRCR111_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR111_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR111_DMF (rw) */
#define RBA_REG_DMA_ADRCR111_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR111_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR111_INCD (rw) */
#define RBA_REG_DMA_ADRCR111_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR111_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR111_CBLS (rw) */
#define RBA_REG_DMA_ADRCR111_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR111_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR111_CBLD (rw) */
#define RBA_REG_DMA_ADRCR111_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR111_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR111_SHCT (rw) */
#define RBA_REG_DMA_ADRCR111_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR111_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR111_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR111_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR111_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR111_RES (r) */
#define RBA_REG_DMA_ADRCR111_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR111_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR111_SADR (rwh) */
#define RBA_REG_DMA_SADR111_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR111_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR111_DADR (rwh) */
#define RBA_REG_DMA_DADR111_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR111_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR111_SHADR (rwh) */
#define RBA_REG_DMA_SHADR111_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR111_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR112_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR112_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR112_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR112_LXO (rh) */
#define RBA_REG_DMA_CHSR112_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR112_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR112_WRPS (rh) */
#define RBA_REG_DMA_CHSR112_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR112_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR112_WRPD (rh) */
#define RBA_REG_DMA_CHSR112_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR112_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR112_ICH (rh) */
#define RBA_REG_DMA_CHSR112_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR112_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR112_IPM (rh) */
#define RBA_REG_DMA_CHSR112_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR112_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR112_TRL (rh) */
#define RBA_REG_DMA_CHSR112_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR112_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR112_CH (rh) */
#define RBA_REG_DMA_CHSR112_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR112_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR112_HTRE (rh) */
#define RBA_REG_DMA_CHSR112_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR112_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR112_RES (r) */
#define RBA_REG_DMA_CHSR112_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR112_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR112_TREL (rw) */
#define RBA_REG_DMA_CHCR112_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR112_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR112_BLKM (rw) */
#define RBA_REG_DMA_CHCR112_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR112_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR112_RROAT (rw) */
#define RBA_REG_DMA_CHCR112_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR112_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR112_CHMODE (rw) */
#define RBA_REG_DMA_CHCR112_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR112_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR112_CHDW (rw) */
#define RBA_REG_DMA_CHCR112_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR112_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR112_PATSEL (rw) */
#define RBA_REG_DMA_CHCR112_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR112_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR112_ECH (w) */
#define RBA_REG_DMA_CHCR112_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR112_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR112_DCH (w) */
#define RBA_REG_DMA_CHCR112_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR112_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR112_PRSEL (rw) */
#define RBA_REG_DMA_CHCR112_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR112_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR112_SCH (w) */
#define RBA_REG_DMA_CHCR112_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR112_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR112_RES (r) */
#define RBA_REG_DMA_CHCR112_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR112_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR112_WRPSE (rw) */
#define RBA_REG_DMA_CHICR112_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR112_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR112_WRPDE (rw) */
#define RBA_REG_DMA_CHICR112_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR112_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR112_INTCT (rw) */
#define RBA_REG_DMA_CHICR112_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR112_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR112_ETRL (rw) */
#define RBA_REG_DMA_CHICR112_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR112_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR112_IRDV (rw) */
#define RBA_REG_DMA_CHICR112_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR112_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR112_CWRP (w) */
#define RBA_REG_DMA_CHICR112_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR112_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR112_CICH (w) */
#define RBA_REG_DMA_CHICR112_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR112_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR112_CTL (w) */
#define RBA_REG_DMA_CHICR112_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR112_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR112_RES (r) */
#define RBA_REG_DMA_CHICR112_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR112_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR112_SMF (rw) */
#define RBA_REG_DMA_ADRCR112_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR112_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR112_INCS (rw) */
#define RBA_REG_DMA_ADRCR112_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR112_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR112_DMF (rw) */
#define RBA_REG_DMA_ADRCR112_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR112_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR112_INCD (rw) */
#define RBA_REG_DMA_ADRCR112_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR112_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR112_CBLS (rw) */
#define RBA_REG_DMA_ADRCR112_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR112_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR112_CBLD (rw) */
#define RBA_REG_DMA_ADRCR112_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR112_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR112_SHCT (rw) */
#define RBA_REG_DMA_ADRCR112_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR112_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR112_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR112_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR112_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR112_RES (r) */
#define RBA_REG_DMA_ADRCR112_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR112_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR112_SADR (rwh) */
#define RBA_REG_DMA_SADR112_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR112_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR112_DADR (rwh) */
#define RBA_REG_DMA_DADR112_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR112_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR112_SHADR (rwh) */
#define RBA_REG_DMA_SHADR112_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR112_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR113_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR113_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR113_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR113_LXO (rh) */
#define RBA_REG_DMA_CHSR113_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR113_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR113_WRPS (rh) */
#define RBA_REG_DMA_CHSR113_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR113_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR113_WRPD (rh) */
#define RBA_REG_DMA_CHSR113_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR113_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR113_ICH (rh) */
#define RBA_REG_DMA_CHSR113_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR113_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR113_IPM (rh) */
#define RBA_REG_DMA_CHSR113_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR113_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR113_TRL (rh) */
#define RBA_REG_DMA_CHSR113_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR113_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR113_CH (rh) */
#define RBA_REG_DMA_CHSR113_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR113_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR113_HTRE (rh) */
#define RBA_REG_DMA_CHSR113_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR113_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR113_RES (r) */
#define RBA_REG_DMA_CHSR113_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR113_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR113_TREL (rw) */
#define RBA_REG_DMA_CHCR113_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR113_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR113_BLKM (rw) */
#define RBA_REG_DMA_CHCR113_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR113_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR113_RROAT (rw) */
#define RBA_REG_DMA_CHCR113_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR113_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR113_CHMODE (rw) */
#define RBA_REG_DMA_CHCR113_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR113_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR113_CHDW (rw) */
#define RBA_REG_DMA_CHCR113_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR113_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR113_PATSEL (rw) */
#define RBA_REG_DMA_CHCR113_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR113_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR113_ECH (w) */
#define RBA_REG_DMA_CHCR113_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR113_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR113_DCH (w) */
#define RBA_REG_DMA_CHCR113_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR113_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR113_PRSEL (rw) */
#define RBA_REG_DMA_CHCR113_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR113_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR113_SCH (w) */
#define RBA_REG_DMA_CHCR113_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR113_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR113_RES (r) */
#define RBA_REG_DMA_CHCR113_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR113_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR113_WRPSE (rw) */
#define RBA_REG_DMA_CHICR113_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR113_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR113_WRPDE (rw) */
#define RBA_REG_DMA_CHICR113_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR113_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR113_INTCT (rw) */
#define RBA_REG_DMA_CHICR113_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR113_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR113_ETRL (rw) */
#define RBA_REG_DMA_CHICR113_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR113_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR113_IRDV (rw) */
#define RBA_REG_DMA_CHICR113_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR113_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR113_CWRP (w) */
#define RBA_REG_DMA_CHICR113_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR113_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR113_CICH (w) */
#define RBA_REG_DMA_CHICR113_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR113_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR113_CTL (w) */
#define RBA_REG_DMA_CHICR113_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR113_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR113_RES (r) */
#define RBA_REG_DMA_CHICR113_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR113_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR113_SMF (rw) */
#define RBA_REG_DMA_ADRCR113_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR113_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR113_INCS (rw) */
#define RBA_REG_DMA_ADRCR113_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR113_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR113_DMF (rw) */
#define RBA_REG_DMA_ADRCR113_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR113_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR113_INCD (rw) */
#define RBA_REG_DMA_ADRCR113_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR113_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR113_CBLS (rw) */
#define RBA_REG_DMA_ADRCR113_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR113_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR113_CBLD (rw) */
#define RBA_REG_DMA_ADRCR113_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR113_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR113_SHCT (rw) */
#define RBA_REG_DMA_ADRCR113_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR113_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR113_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR113_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR113_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR113_RES (r) */
#define RBA_REG_DMA_ADRCR113_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR113_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR113_SADR (rwh) */
#define RBA_REG_DMA_SADR113_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR113_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR113_DADR (rwh) */
#define RBA_REG_DMA_DADR113_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR113_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR113_SHADR (rwh) */
#define RBA_REG_DMA_SHADR113_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR113_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR114_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR114_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR114_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR114_LXO (rh) */
#define RBA_REG_DMA_CHSR114_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR114_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR114_WRPS (rh) */
#define RBA_REG_DMA_CHSR114_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR114_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR114_WRPD (rh) */
#define RBA_REG_DMA_CHSR114_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR114_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR114_ICH (rh) */
#define RBA_REG_DMA_CHSR114_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR114_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR114_IPM (rh) */
#define RBA_REG_DMA_CHSR114_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR114_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR114_TRL (rh) */
#define RBA_REG_DMA_CHSR114_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR114_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR114_CH (rh) */
#define RBA_REG_DMA_CHSR114_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR114_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR114_HTRE (rh) */
#define RBA_REG_DMA_CHSR114_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR114_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR114_RES (r) */
#define RBA_REG_DMA_CHSR114_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR114_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR114_TREL (rw) */
#define RBA_REG_DMA_CHCR114_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR114_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR114_BLKM (rw) */
#define RBA_REG_DMA_CHCR114_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR114_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR114_RROAT (rw) */
#define RBA_REG_DMA_CHCR114_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR114_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR114_CHMODE (rw) */
#define RBA_REG_DMA_CHCR114_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR114_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR114_CHDW (rw) */
#define RBA_REG_DMA_CHCR114_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR114_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR114_PATSEL (rw) */
#define RBA_REG_DMA_CHCR114_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR114_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR114_ECH (w) */
#define RBA_REG_DMA_CHCR114_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR114_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR114_DCH (w) */
#define RBA_REG_DMA_CHCR114_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR114_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR114_PRSEL (rw) */
#define RBA_REG_DMA_CHCR114_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR114_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR114_SCH (w) */
#define RBA_REG_DMA_CHCR114_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR114_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR114_RES (r) */
#define RBA_REG_DMA_CHCR114_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR114_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR114_WRPSE (rw) */
#define RBA_REG_DMA_CHICR114_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR114_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR114_WRPDE (rw) */
#define RBA_REG_DMA_CHICR114_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR114_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR114_INTCT (rw) */
#define RBA_REG_DMA_CHICR114_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR114_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR114_ETRL (rw) */
#define RBA_REG_DMA_CHICR114_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR114_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR114_IRDV (rw) */
#define RBA_REG_DMA_CHICR114_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR114_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR114_CWRP (w) */
#define RBA_REG_DMA_CHICR114_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR114_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR114_CICH (w) */
#define RBA_REG_DMA_CHICR114_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR114_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR114_CTL (w) */
#define RBA_REG_DMA_CHICR114_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR114_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR114_RES (r) */
#define RBA_REG_DMA_CHICR114_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR114_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR114_SMF (rw) */
#define RBA_REG_DMA_ADRCR114_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR114_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR114_INCS (rw) */
#define RBA_REG_DMA_ADRCR114_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR114_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR114_DMF (rw) */
#define RBA_REG_DMA_ADRCR114_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR114_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR114_INCD (rw) */
#define RBA_REG_DMA_ADRCR114_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR114_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR114_CBLS (rw) */
#define RBA_REG_DMA_ADRCR114_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR114_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR114_CBLD (rw) */
#define RBA_REG_DMA_ADRCR114_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR114_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR114_SHCT (rw) */
#define RBA_REG_DMA_ADRCR114_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR114_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR114_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR114_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR114_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR114_RES (r) */
#define RBA_REG_DMA_ADRCR114_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR114_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR114_SADR (rwh) */
#define RBA_REG_DMA_SADR114_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR114_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR114_DADR (rwh) */
#define RBA_REG_DMA_DADR114_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR114_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR114_SHADR (rwh) */
#define RBA_REG_DMA_SHADR114_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR114_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR115_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR115_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR115_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR115_LXO (rh) */
#define RBA_REG_DMA_CHSR115_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR115_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR115_WRPS (rh) */
#define RBA_REG_DMA_CHSR115_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR115_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR115_WRPD (rh) */
#define RBA_REG_DMA_CHSR115_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR115_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR115_ICH (rh) */
#define RBA_REG_DMA_CHSR115_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR115_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR115_IPM (rh) */
#define RBA_REG_DMA_CHSR115_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR115_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR115_TRL (rh) */
#define RBA_REG_DMA_CHSR115_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR115_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR115_CH (rh) */
#define RBA_REG_DMA_CHSR115_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR115_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR115_HTRE (rh) */
#define RBA_REG_DMA_CHSR115_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR115_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR115_RES (r) */
#define RBA_REG_DMA_CHSR115_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR115_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR115_TREL (rw) */
#define RBA_REG_DMA_CHCR115_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR115_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR115_BLKM (rw) */
#define RBA_REG_DMA_CHCR115_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR115_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR115_RROAT (rw) */
#define RBA_REG_DMA_CHCR115_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR115_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR115_CHMODE (rw) */
#define RBA_REG_DMA_CHCR115_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR115_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR115_CHDW (rw) */
#define RBA_REG_DMA_CHCR115_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR115_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR115_PATSEL (rw) */
#define RBA_REG_DMA_CHCR115_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR115_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR115_ECH (w) */
#define RBA_REG_DMA_CHCR115_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR115_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR115_DCH (w) */
#define RBA_REG_DMA_CHCR115_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR115_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR115_PRSEL (rw) */
#define RBA_REG_DMA_CHCR115_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR115_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR115_SCH (w) */
#define RBA_REG_DMA_CHCR115_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR115_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR115_RES (r) */
#define RBA_REG_DMA_CHCR115_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR115_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR115_WRPSE (rw) */
#define RBA_REG_DMA_CHICR115_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR115_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR115_WRPDE (rw) */
#define RBA_REG_DMA_CHICR115_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR115_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR115_INTCT (rw) */
#define RBA_REG_DMA_CHICR115_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR115_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR115_ETRL (rw) */
#define RBA_REG_DMA_CHICR115_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR115_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR115_IRDV (rw) */
#define RBA_REG_DMA_CHICR115_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR115_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR115_CWRP (w) */
#define RBA_REG_DMA_CHICR115_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR115_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR115_CICH (w) */
#define RBA_REG_DMA_CHICR115_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR115_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR115_CTL (w) */
#define RBA_REG_DMA_CHICR115_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR115_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR115_RES (r) */
#define RBA_REG_DMA_CHICR115_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR115_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR115_SMF (rw) */
#define RBA_REG_DMA_ADRCR115_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR115_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR115_INCS (rw) */
#define RBA_REG_DMA_ADRCR115_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR115_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR115_DMF (rw) */
#define RBA_REG_DMA_ADRCR115_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR115_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR115_INCD (rw) */
#define RBA_REG_DMA_ADRCR115_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR115_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR115_CBLS (rw) */
#define RBA_REG_DMA_ADRCR115_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR115_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR115_CBLD (rw) */
#define RBA_REG_DMA_ADRCR115_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR115_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR115_SHCT (rw) */
#define RBA_REG_DMA_ADRCR115_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR115_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR115_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR115_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR115_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR115_RES (r) */
#define RBA_REG_DMA_ADRCR115_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR115_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR115_SADR (rwh) */
#define RBA_REG_DMA_SADR115_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR115_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR115_DADR (rwh) */
#define RBA_REG_DMA_DADR115_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR115_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR115_SHADR (rwh) */
#define RBA_REG_DMA_SHADR115_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR115_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR116_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR116_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR116_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR116_LXO (rh) */
#define RBA_REG_DMA_CHSR116_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR116_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR116_WRPS (rh) */
#define RBA_REG_DMA_CHSR116_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR116_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR116_WRPD (rh) */
#define RBA_REG_DMA_CHSR116_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR116_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR116_ICH (rh) */
#define RBA_REG_DMA_CHSR116_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR116_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR116_IPM (rh) */
#define RBA_REG_DMA_CHSR116_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR116_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR116_TRL (rh) */
#define RBA_REG_DMA_CHSR116_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR116_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR116_CH (rh) */
#define RBA_REG_DMA_CHSR116_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR116_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR116_HTRE (rh) */
#define RBA_REG_DMA_CHSR116_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR116_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR116_RES (r) */
#define RBA_REG_DMA_CHSR116_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR116_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR116_TREL (rw) */
#define RBA_REG_DMA_CHCR116_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR116_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR116_BLKM (rw) */
#define RBA_REG_DMA_CHCR116_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR116_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR116_RROAT (rw) */
#define RBA_REG_DMA_CHCR116_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR116_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR116_CHMODE (rw) */
#define RBA_REG_DMA_CHCR116_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR116_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR116_CHDW (rw) */
#define RBA_REG_DMA_CHCR116_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR116_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR116_PATSEL (rw) */
#define RBA_REG_DMA_CHCR116_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR116_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR116_ECH (w) */
#define RBA_REG_DMA_CHCR116_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR116_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR116_DCH (w) */
#define RBA_REG_DMA_CHCR116_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR116_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR116_PRSEL (rw) */
#define RBA_REG_DMA_CHCR116_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR116_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR116_SCH (w) */
#define RBA_REG_DMA_CHCR116_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR116_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR116_RES (r) */
#define RBA_REG_DMA_CHCR116_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR116_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR116_WRPSE (rw) */
#define RBA_REG_DMA_CHICR116_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR116_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR116_WRPDE (rw) */
#define RBA_REG_DMA_CHICR116_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR116_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR116_INTCT (rw) */
#define RBA_REG_DMA_CHICR116_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR116_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR116_ETRL (rw) */
#define RBA_REG_DMA_CHICR116_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR116_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR116_IRDV (rw) */
#define RBA_REG_DMA_CHICR116_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR116_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR116_CWRP (w) */
#define RBA_REG_DMA_CHICR116_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR116_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR116_CICH (w) */
#define RBA_REG_DMA_CHICR116_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR116_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR116_CTL (w) */
#define RBA_REG_DMA_CHICR116_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR116_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR116_RES (r) */
#define RBA_REG_DMA_CHICR116_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR116_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR116_SMF (rw) */
#define RBA_REG_DMA_ADRCR116_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR116_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR116_INCS (rw) */
#define RBA_REG_DMA_ADRCR116_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR116_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR116_DMF (rw) */
#define RBA_REG_DMA_ADRCR116_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR116_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR116_INCD (rw) */
#define RBA_REG_DMA_ADRCR116_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR116_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR116_CBLS (rw) */
#define RBA_REG_DMA_ADRCR116_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR116_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR116_CBLD (rw) */
#define RBA_REG_DMA_ADRCR116_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR116_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR116_SHCT (rw) */
#define RBA_REG_DMA_ADRCR116_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR116_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR116_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR116_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR116_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR116_RES (r) */
#define RBA_REG_DMA_ADRCR116_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR116_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR116_SADR (rwh) */
#define RBA_REG_DMA_SADR116_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR116_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR116_DADR (rwh) */
#define RBA_REG_DMA_DADR116_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR116_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR116_SHADR (rwh) */
#define RBA_REG_DMA_SHADR116_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR116_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR117_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR117_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR117_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR117_LXO (rh) */
#define RBA_REG_DMA_CHSR117_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR117_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR117_WRPS (rh) */
#define RBA_REG_DMA_CHSR117_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR117_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR117_WRPD (rh) */
#define RBA_REG_DMA_CHSR117_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR117_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR117_ICH (rh) */
#define RBA_REG_DMA_CHSR117_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR117_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR117_IPM (rh) */
#define RBA_REG_DMA_CHSR117_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR117_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR117_TRL (rh) */
#define RBA_REG_DMA_CHSR117_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR117_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR117_CH (rh) */
#define RBA_REG_DMA_CHSR117_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR117_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR117_HTRE (rh) */
#define RBA_REG_DMA_CHSR117_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR117_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR117_RES (r) */
#define RBA_REG_DMA_CHSR117_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR117_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR117_TREL (rw) */
#define RBA_REG_DMA_CHCR117_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR117_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR117_BLKM (rw) */
#define RBA_REG_DMA_CHCR117_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR117_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR117_RROAT (rw) */
#define RBA_REG_DMA_CHCR117_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR117_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR117_CHMODE (rw) */
#define RBA_REG_DMA_CHCR117_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR117_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR117_CHDW (rw) */
#define RBA_REG_DMA_CHCR117_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR117_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR117_PATSEL (rw) */
#define RBA_REG_DMA_CHCR117_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR117_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR117_ECH (w) */
#define RBA_REG_DMA_CHCR117_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR117_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR117_DCH (w) */
#define RBA_REG_DMA_CHCR117_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR117_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR117_PRSEL (rw) */
#define RBA_REG_DMA_CHCR117_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR117_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR117_SCH (w) */
#define RBA_REG_DMA_CHCR117_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR117_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR117_RES (r) */
#define RBA_REG_DMA_CHCR117_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR117_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR117_WRPSE (rw) */
#define RBA_REG_DMA_CHICR117_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR117_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR117_WRPDE (rw) */
#define RBA_REG_DMA_CHICR117_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR117_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR117_INTCT (rw) */
#define RBA_REG_DMA_CHICR117_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR117_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR117_ETRL (rw) */
#define RBA_REG_DMA_CHICR117_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR117_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR117_IRDV (rw) */
#define RBA_REG_DMA_CHICR117_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR117_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR117_CWRP (w) */
#define RBA_REG_DMA_CHICR117_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR117_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR117_CICH (w) */
#define RBA_REG_DMA_CHICR117_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR117_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR117_CTL (w) */
#define RBA_REG_DMA_CHICR117_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR117_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR117_RES (r) */
#define RBA_REG_DMA_CHICR117_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR117_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR117_SMF (rw) */
#define RBA_REG_DMA_ADRCR117_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR117_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR117_INCS (rw) */
#define RBA_REG_DMA_ADRCR117_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR117_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR117_DMF (rw) */
#define RBA_REG_DMA_ADRCR117_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR117_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR117_INCD (rw) */
#define RBA_REG_DMA_ADRCR117_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR117_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR117_CBLS (rw) */
#define RBA_REG_DMA_ADRCR117_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR117_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR117_CBLD (rw) */
#define RBA_REG_DMA_ADRCR117_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR117_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR117_SHCT (rw) */
#define RBA_REG_DMA_ADRCR117_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR117_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR117_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR117_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR117_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR117_RES (r) */
#define RBA_REG_DMA_ADRCR117_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR117_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR117_SADR (rwh) */
#define RBA_REG_DMA_SADR117_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR117_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR117_DADR (rwh) */
#define RBA_REG_DMA_DADR117_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR117_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR117_SHADR (rwh) */
#define RBA_REG_DMA_SHADR117_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR117_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR118_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR118_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR118_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR118_LXO (rh) */
#define RBA_REG_DMA_CHSR118_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR118_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR118_WRPS (rh) */
#define RBA_REG_DMA_CHSR118_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR118_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR118_WRPD (rh) */
#define RBA_REG_DMA_CHSR118_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR118_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR118_ICH (rh) */
#define RBA_REG_DMA_CHSR118_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR118_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR118_IPM (rh) */
#define RBA_REG_DMA_CHSR118_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR118_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR118_TRL (rh) */
#define RBA_REG_DMA_CHSR118_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR118_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR118_CH (rh) */
#define RBA_REG_DMA_CHSR118_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR118_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR118_HTRE (rh) */
#define RBA_REG_DMA_CHSR118_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR118_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR118_RES (r) */
#define RBA_REG_DMA_CHSR118_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR118_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR118_TREL (rw) */
#define RBA_REG_DMA_CHCR118_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR118_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR118_BLKM (rw) */
#define RBA_REG_DMA_CHCR118_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR118_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR118_RROAT (rw) */
#define RBA_REG_DMA_CHCR118_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR118_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR118_CHMODE (rw) */
#define RBA_REG_DMA_CHCR118_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR118_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR118_CHDW (rw) */
#define RBA_REG_DMA_CHCR118_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR118_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR118_PATSEL (rw) */
#define RBA_REG_DMA_CHCR118_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR118_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR118_ECH (w) */
#define RBA_REG_DMA_CHCR118_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR118_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR118_DCH (w) */
#define RBA_REG_DMA_CHCR118_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR118_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR118_PRSEL (rw) */
#define RBA_REG_DMA_CHCR118_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR118_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR118_SCH (w) */
#define RBA_REG_DMA_CHCR118_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR118_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR118_RES (r) */
#define RBA_REG_DMA_CHCR118_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR118_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR118_WRPSE (rw) */
#define RBA_REG_DMA_CHICR118_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR118_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR118_WRPDE (rw) */
#define RBA_REG_DMA_CHICR118_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR118_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR118_INTCT (rw) */
#define RBA_REG_DMA_CHICR118_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR118_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR118_ETRL (rw) */
#define RBA_REG_DMA_CHICR118_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR118_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR118_IRDV (rw) */
#define RBA_REG_DMA_CHICR118_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR118_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR118_CWRP (w) */
#define RBA_REG_DMA_CHICR118_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR118_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR118_CICH (w) */
#define RBA_REG_DMA_CHICR118_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR118_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR118_CTL (w) */
#define RBA_REG_DMA_CHICR118_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR118_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR118_RES (r) */
#define RBA_REG_DMA_CHICR118_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR118_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR118_SMF (rw) */
#define RBA_REG_DMA_ADRCR118_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR118_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR118_INCS (rw) */
#define RBA_REG_DMA_ADRCR118_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR118_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR118_DMF (rw) */
#define RBA_REG_DMA_ADRCR118_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR118_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR118_INCD (rw) */
#define RBA_REG_DMA_ADRCR118_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR118_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR118_CBLS (rw) */
#define RBA_REG_DMA_ADRCR118_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR118_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR118_CBLD (rw) */
#define RBA_REG_DMA_ADRCR118_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR118_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR118_SHCT (rw) */
#define RBA_REG_DMA_ADRCR118_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR118_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR118_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR118_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR118_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR118_RES (r) */
#define RBA_REG_DMA_ADRCR118_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR118_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR118_SADR (rwh) */
#define RBA_REG_DMA_SADR118_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR118_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR118_DADR (rwh) */
#define RBA_REG_DMA_DADR118_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR118_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR118_SHADR (rwh) */
#define RBA_REG_DMA_SHADR118_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR118_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR119_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR119_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR119_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR119_LXO (rh) */
#define RBA_REG_DMA_CHSR119_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR119_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR119_WRPS (rh) */
#define RBA_REG_DMA_CHSR119_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR119_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR119_WRPD (rh) */
#define RBA_REG_DMA_CHSR119_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR119_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR119_ICH (rh) */
#define RBA_REG_DMA_CHSR119_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR119_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR119_IPM (rh) */
#define RBA_REG_DMA_CHSR119_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR119_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR119_TRL (rh) */
#define RBA_REG_DMA_CHSR119_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR119_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR119_CH (rh) */
#define RBA_REG_DMA_CHSR119_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR119_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR119_HTRE (rh) */
#define RBA_REG_DMA_CHSR119_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR119_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR119_RES (r) */
#define RBA_REG_DMA_CHSR119_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR119_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR119_TREL (rw) */
#define RBA_REG_DMA_CHCR119_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR119_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR119_BLKM (rw) */
#define RBA_REG_DMA_CHCR119_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR119_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR119_RROAT (rw) */
#define RBA_REG_DMA_CHCR119_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR119_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR119_CHMODE (rw) */
#define RBA_REG_DMA_CHCR119_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR119_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR119_CHDW (rw) */
#define RBA_REG_DMA_CHCR119_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR119_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR119_PATSEL (rw) */
#define RBA_REG_DMA_CHCR119_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR119_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR119_ECH (w) */
#define RBA_REG_DMA_CHCR119_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR119_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR119_DCH (w) */
#define RBA_REG_DMA_CHCR119_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR119_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR119_PRSEL (rw) */
#define RBA_REG_DMA_CHCR119_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR119_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR119_SCH (w) */
#define RBA_REG_DMA_CHCR119_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR119_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR119_RES (r) */
#define RBA_REG_DMA_CHCR119_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR119_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR119_WRPSE (rw) */
#define RBA_REG_DMA_CHICR119_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR119_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR119_WRPDE (rw) */
#define RBA_REG_DMA_CHICR119_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR119_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR119_INTCT (rw) */
#define RBA_REG_DMA_CHICR119_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR119_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR119_ETRL (rw) */
#define RBA_REG_DMA_CHICR119_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR119_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR119_IRDV (rw) */
#define RBA_REG_DMA_CHICR119_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR119_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR119_CWRP (w) */
#define RBA_REG_DMA_CHICR119_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR119_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR119_CICH (w) */
#define RBA_REG_DMA_CHICR119_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR119_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR119_CTL (w) */
#define RBA_REG_DMA_CHICR119_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR119_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR119_RES (r) */
#define RBA_REG_DMA_CHICR119_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR119_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR119_SMF (rw) */
#define RBA_REG_DMA_ADRCR119_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR119_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR119_INCS (rw) */
#define RBA_REG_DMA_ADRCR119_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR119_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR119_DMF (rw) */
#define RBA_REG_DMA_ADRCR119_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR119_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR119_INCD (rw) */
#define RBA_REG_DMA_ADRCR119_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR119_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR119_CBLS (rw) */
#define RBA_REG_DMA_ADRCR119_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR119_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR119_CBLD (rw) */
#define RBA_REG_DMA_ADRCR119_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR119_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR119_SHCT (rw) */
#define RBA_REG_DMA_ADRCR119_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR119_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR119_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR119_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR119_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR119_RES (r) */
#define RBA_REG_DMA_ADRCR119_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR119_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR119_SADR (rwh) */
#define RBA_REG_DMA_SADR119_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR119_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR119_DADR (rwh) */
#define RBA_REG_DMA_DADR119_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR119_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR119_SHADR (rwh) */
#define RBA_REG_DMA_SHADR119_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR119_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR120_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR120_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR120_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR120_LXO (rh) */
#define RBA_REG_DMA_CHSR120_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR120_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR120_WRPS (rh) */
#define RBA_REG_DMA_CHSR120_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR120_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR120_WRPD (rh) */
#define RBA_REG_DMA_CHSR120_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR120_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR120_ICH (rh) */
#define RBA_REG_DMA_CHSR120_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR120_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR120_IPM (rh) */
#define RBA_REG_DMA_CHSR120_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR120_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR120_TRL (rh) */
#define RBA_REG_DMA_CHSR120_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR120_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR120_CH (rh) */
#define RBA_REG_DMA_CHSR120_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR120_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR120_HTRE (rh) */
#define RBA_REG_DMA_CHSR120_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR120_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR120_RES (r) */
#define RBA_REG_DMA_CHSR120_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR120_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR120_TREL (rw) */
#define RBA_REG_DMA_CHCR120_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR120_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR120_BLKM (rw) */
#define RBA_REG_DMA_CHCR120_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR120_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR120_RROAT (rw) */
#define RBA_REG_DMA_CHCR120_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR120_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR120_CHMODE (rw) */
#define RBA_REG_DMA_CHCR120_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR120_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR120_CHDW (rw) */
#define RBA_REG_DMA_CHCR120_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR120_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR120_PATSEL (rw) */
#define RBA_REG_DMA_CHCR120_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR120_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR120_ECH (w) */
#define RBA_REG_DMA_CHCR120_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR120_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR120_DCH (w) */
#define RBA_REG_DMA_CHCR120_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR120_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR120_PRSEL (rw) */
#define RBA_REG_DMA_CHCR120_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR120_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR120_SCH (w) */
#define RBA_REG_DMA_CHCR120_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR120_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR120_RES (r) */
#define RBA_REG_DMA_CHCR120_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR120_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR120_WRPSE (rw) */
#define RBA_REG_DMA_CHICR120_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR120_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR120_WRPDE (rw) */
#define RBA_REG_DMA_CHICR120_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR120_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR120_INTCT (rw) */
#define RBA_REG_DMA_CHICR120_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR120_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR120_ETRL (rw) */
#define RBA_REG_DMA_CHICR120_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR120_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR120_IRDV (rw) */
#define RBA_REG_DMA_CHICR120_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR120_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR120_CWRP (w) */
#define RBA_REG_DMA_CHICR120_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR120_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR120_CICH (w) */
#define RBA_REG_DMA_CHICR120_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR120_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR120_CTL (w) */
#define RBA_REG_DMA_CHICR120_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR120_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR120_RES (r) */
#define RBA_REG_DMA_CHICR120_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR120_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR120_SMF (rw) */
#define RBA_REG_DMA_ADRCR120_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR120_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR120_INCS (rw) */
#define RBA_REG_DMA_ADRCR120_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR120_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR120_DMF (rw) */
#define RBA_REG_DMA_ADRCR120_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR120_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR120_INCD (rw) */
#define RBA_REG_DMA_ADRCR120_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR120_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR120_CBLS (rw) */
#define RBA_REG_DMA_ADRCR120_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR120_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR120_CBLD (rw) */
#define RBA_REG_DMA_ADRCR120_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR120_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR120_SHCT (rw) */
#define RBA_REG_DMA_ADRCR120_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR120_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR120_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR120_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR120_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR120_RES (r) */
#define RBA_REG_DMA_ADRCR120_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR120_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR120_SADR (rwh) */
#define RBA_REG_DMA_SADR120_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR120_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR120_DADR (rwh) */
#define RBA_REG_DMA_DADR120_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR120_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR120_SHADR (rwh) */
#define RBA_REG_DMA_SHADR120_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR120_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR121_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR121_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR121_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR121_LXO (rh) */
#define RBA_REG_DMA_CHSR121_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR121_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR121_WRPS (rh) */
#define RBA_REG_DMA_CHSR121_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR121_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR121_WRPD (rh) */
#define RBA_REG_DMA_CHSR121_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR121_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR121_ICH (rh) */
#define RBA_REG_DMA_CHSR121_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR121_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR121_IPM (rh) */
#define RBA_REG_DMA_CHSR121_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR121_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR121_TRL (rh) */
#define RBA_REG_DMA_CHSR121_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR121_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR121_CH (rh) */
#define RBA_REG_DMA_CHSR121_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR121_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR121_HTRE (rh) */
#define RBA_REG_DMA_CHSR121_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR121_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR121_RES (r) */
#define RBA_REG_DMA_CHSR121_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR121_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR121_TREL (rw) */
#define RBA_REG_DMA_CHCR121_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR121_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR121_BLKM (rw) */
#define RBA_REG_DMA_CHCR121_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR121_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR121_RROAT (rw) */
#define RBA_REG_DMA_CHCR121_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR121_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR121_CHMODE (rw) */
#define RBA_REG_DMA_CHCR121_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR121_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR121_CHDW (rw) */
#define RBA_REG_DMA_CHCR121_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR121_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR121_PATSEL (rw) */
#define RBA_REG_DMA_CHCR121_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR121_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR121_ECH (w) */
#define RBA_REG_DMA_CHCR121_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR121_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR121_DCH (w) */
#define RBA_REG_DMA_CHCR121_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR121_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR121_PRSEL (rw) */
#define RBA_REG_DMA_CHCR121_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR121_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR121_SCH (w) */
#define RBA_REG_DMA_CHCR121_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR121_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR121_RES (r) */
#define RBA_REG_DMA_CHCR121_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR121_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR121_WRPSE (rw) */
#define RBA_REG_DMA_CHICR121_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR121_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR121_WRPDE (rw) */
#define RBA_REG_DMA_CHICR121_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR121_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR121_INTCT (rw) */
#define RBA_REG_DMA_CHICR121_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR121_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR121_ETRL (rw) */
#define RBA_REG_DMA_CHICR121_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR121_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR121_IRDV (rw) */
#define RBA_REG_DMA_CHICR121_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR121_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR121_CWRP (w) */
#define RBA_REG_DMA_CHICR121_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR121_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR121_CICH (w) */
#define RBA_REG_DMA_CHICR121_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR121_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR121_CTL (w) */
#define RBA_REG_DMA_CHICR121_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR121_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR121_RES (r) */
#define RBA_REG_DMA_CHICR121_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR121_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR121_SMF (rw) */
#define RBA_REG_DMA_ADRCR121_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR121_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR121_INCS (rw) */
#define RBA_REG_DMA_ADRCR121_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR121_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR121_DMF (rw) */
#define RBA_REG_DMA_ADRCR121_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR121_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR121_INCD (rw) */
#define RBA_REG_DMA_ADRCR121_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR121_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR121_CBLS (rw) */
#define RBA_REG_DMA_ADRCR121_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR121_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR121_CBLD (rw) */
#define RBA_REG_DMA_ADRCR121_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR121_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR121_SHCT (rw) */
#define RBA_REG_DMA_ADRCR121_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR121_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR121_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR121_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR121_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR121_RES (r) */
#define RBA_REG_DMA_ADRCR121_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR121_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR121_SADR (rwh) */
#define RBA_REG_DMA_SADR121_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR121_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR121_DADR (rwh) */
#define RBA_REG_DMA_DADR121_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR121_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR121_SHADR (rwh) */
#define RBA_REG_DMA_SHADR121_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR121_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR122_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR122_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR122_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR122_LXO (rh) */
#define RBA_REG_DMA_CHSR122_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR122_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR122_WRPS (rh) */
#define RBA_REG_DMA_CHSR122_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR122_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR122_WRPD (rh) */
#define RBA_REG_DMA_CHSR122_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR122_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR122_ICH (rh) */
#define RBA_REG_DMA_CHSR122_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR122_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR122_IPM (rh) */
#define RBA_REG_DMA_CHSR122_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR122_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR122_TRL (rh) */
#define RBA_REG_DMA_CHSR122_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR122_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR122_CH (rh) */
#define RBA_REG_DMA_CHSR122_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR122_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR122_HTRE (rh) */
#define RBA_REG_DMA_CHSR122_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR122_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR122_RES (r) */
#define RBA_REG_DMA_CHSR122_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR122_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR122_TREL (rw) */
#define RBA_REG_DMA_CHCR122_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR122_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR122_BLKM (rw) */
#define RBA_REG_DMA_CHCR122_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR122_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR122_RROAT (rw) */
#define RBA_REG_DMA_CHCR122_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR122_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR122_CHMODE (rw) */
#define RBA_REG_DMA_CHCR122_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR122_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR122_CHDW (rw) */
#define RBA_REG_DMA_CHCR122_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR122_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR122_PATSEL (rw) */
#define RBA_REG_DMA_CHCR122_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR122_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR122_ECH (w) */
#define RBA_REG_DMA_CHCR122_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR122_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR122_DCH (w) */
#define RBA_REG_DMA_CHCR122_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR122_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR122_PRSEL (rw) */
#define RBA_REG_DMA_CHCR122_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR122_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR122_SCH (w) */
#define RBA_REG_DMA_CHCR122_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR122_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR122_RES (r) */
#define RBA_REG_DMA_CHCR122_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR122_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR122_WRPSE (rw) */
#define RBA_REG_DMA_CHICR122_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR122_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR122_WRPDE (rw) */
#define RBA_REG_DMA_CHICR122_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR122_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR122_INTCT (rw) */
#define RBA_REG_DMA_CHICR122_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR122_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR122_ETRL (rw) */
#define RBA_REG_DMA_CHICR122_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR122_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR122_IRDV (rw) */
#define RBA_REG_DMA_CHICR122_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR122_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR122_CWRP (w) */
#define RBA_REG_DMA_CHICR122_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR122_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR122_CICH (w) */
#define RBA_REG_DMA_CHICR122_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR122_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR122_CTL (w) */
#define RBA_REG_DMA_CHICR122_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR122_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR122_RES (r) */
#define RBA_REG_DMA_CHICR122_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR122_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR122_SMF (rw) */
#define RBA_REG_DMA_ADRCR122_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR122_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR122_INCS (rw) */
#define RBA_REG_DMA_ADRCR122_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR122_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR122_DMF (rw) */
#define RBA_REG_DMA_ADRCR122_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR122_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR122_INCD (rw) */
#define RBA_REG_DMA_ADRCR122_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR122_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR122_CBLS (rw) */
#define RBA_REG_DMA_ADRCR122_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR122_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR122_CBLD (rw) */
#define RBA_REG_DMA_ADRCR122_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR122_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR122_SHCT (rw) */
#define RBA_REG_DMA_ADRCR122_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR122_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR122_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR122_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR122_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR122_RES (r) */
#define RBA_REG_DMA_ADRCR122_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR122_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR122_SADR (rwh) */
#define RBA_REG_DMA_SADR122_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR122_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR122_DADR (rwh) */
#define RBA_REG_DMA_DADR122_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR122_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR122_SHADR (rwh) */
#define RBA_REG_DMA_SHADR122_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR122_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHSR123_TCOUNT (rh) */
#define RBA_REG_DMA_CHSR123_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHSR123_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHSR123_LXO (rh) */
#define RBA_REG_DMA_CHSR123_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHSR123_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR123_WRPS (rh) */
#define RBA_REG_DMA_CHSR123_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHSR123_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR123_WRPD (rh) */
#define RBA_REG_DMA_CHSR123_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHSR123_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR123_ICH (rh) */
#define RBA_REG_DMA_CHSR123_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHSR123_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR123_IPM (rh) */
#define RBA_REG_DMA_CHSR123_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHSR123_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR123_TRL (rh) */
#define RBA_REG_DMA_CHSR123_TRL_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHSR123_TRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR123_CH (rh) */
#define RBA_REG_DMA_CHSR123_CH_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHSR123_CH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR123_HTRE (rh) */
#define RBA_REG_DMA_CHSR123_HTRE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHSR123_HTRE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHSR123_RES (r) */
#define RBA_REG_DMA_CHSR123_RES_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHSR123_RES_LEN                                        RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR123_TREL (rw) */
#define RBA_REG_DMA_CHCR123_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCR123_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCR123_BLKM (rw) */
#define RBA_REG_DMA_CHCR123_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCR123_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCR123_RROAT (rw) */
#define RBA_REG_DMA_CHCR123_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCR123_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR123_CHMODE (rw) */
#define RBA_REG_DMA_CHCR123_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCR123_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR123_CHDW (rw) */
#define RBA_REG_DMA_CHCR123_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCR123_CHDW_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR123_PATSEL (rw) */
#define RBA_REG_DMA_CHCR123_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCR123_PATSEL_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCR123_ECH (w) */
#define RBA_REG_DMA_CHCR123_ECH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCR123_ECH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR123_DCH (w) */
#define RBA_REG_DMA_CHCR123_DCH_POS                                        RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCR123_DCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR123_PRSEL (rw) */
#define RBA_REG_DMA_CHCR123_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCR123_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR123_SCH (w) */
#define RBA_REG_DMA_CHCR123_SCH_POS                                        RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_CHCR123_SCH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCR123_RES (r) */
#define RBA_REG_DMA_CHCR123_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCR123_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR123_WRPSE (rw) */
#define RBA_REG_DMA_CHICR123_WRPSE_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHICR123_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR123_WRPDE (rw) */
#define RBA_REG_DMA_CHICR123_WRPDE_POS                                     RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CHICR123_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR123_INTCT (rw) */
#define RBA_REG_DMA_CHICR123_INTCT_POS                                     RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_CHICR123_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHICR123_ETRL (rw) */
#define RBA_REG_DMA_CHICR123_ETRL_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CHICR123_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR123_IRDV (rw) */
#define RBA_REG_DMA_CHICR123_IRDV_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_CHICR123_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHICR123_CWRP (w) */
#define RBA_REG_DMA_CHICR123_CWRP_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHICR123_CWRP_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR123_CICH (w) */
#define RBA_REG_DMA_CHICR123_CICH_POS                                      RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHICR123_CICH_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR123_CTL (w) */
#define RBA_REG_DMA_CHICR123_CTL_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHICR123_CTL_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHICR123_RES (r) */
#define RBA_REG_DMA_CHICR123_RES_POS                                       RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_CHICR123_RES_LEN                                       RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ADRCR123_SMF (rw) */
#define RBA_REG_DMA_ADRCR123_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADRCR123_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR123_INCS (rw) */
#define RBA_REG_DMA_ADRCR123_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADRCR123_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR123_DMF (rw) */
#define RBA_REG_DMA_ADRCR123_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADRCR123_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADRCR123_INCD (rw) */
#define RBA_REG_DMA_ADRCR123_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADRCR123_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR123_CBLS (rw) */
#define RBA_REG_DMA_ADRCR123_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADRCR123_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR123_CBLD (rw) */
#define RBA_REG_DMA_ADRCR123_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADRCR123_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADRCR123_SHCT (rw) */
#define RBA_REG_DMA_ADRCR123_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADRCR123_SHCT_LEN                                      RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADRCR123_SHWEN (rw) */
#define RBA_REG_DMA_ADRCR123_SHWEN_POS                                     RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADRCR123_SHWEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADRCR123_RES (r) */
#define RBA_REG_DMA_ADRCR123_RES_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADRCR123_RES_LEN                                       RBA_REG_DMA_UL(13)

/* RBA_REG_DMA_SADR123_SADR (rwh) */
#define RBA_REG_DMA_SADR123_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADR123_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADR123_DADR (rwh) */
#define RBA_REG_DMA_DADR123_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADR123_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SHADR123_SHADR (rwh) */
#define RBA_REG_DMA_SHADR123_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADR123_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_ACCEN11_RES (r) */
#define RBA_REG_DMA_ACCEN11_RES_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ACCEN11_RES_LEN                                        RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_ACCEN10_EN0 (rw) */
#define RBA_REG_DMA_ACCEN10_EN0_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ACCEN10_EN0_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN1 (rw) */
#define RBA_REG_DMA_ACCEN10_EN1_POS                                        RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_ACCEN10_EN1_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN2 (rw) */
#define RBA_REG_DMA_ACCEN10_EN2_POS                                        RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_ACCEN10_EN2_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN3 (rw) */
#define RBA_REG_DMA_ACCEN10_EN3_POS                                        RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ACCEN10_EN3_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN4 (rw) */
#define RBA_REG_DMA_ACCEN10_EN4_POS                                        RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ACCEN10_EN4_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN5 (rw) */
#define RBA_REG_DMA_ACCEN10_EN5_POS                                        RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_ACCEN10_EN5_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN6 (rw) */
#define RBA_REG_DMA_ACCEN10_EN6_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_ACCEN10_EN6_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN7 (rw) */
#define RBA_REG_DMA_ACCEN10_EN7_POS                                        RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ACCEN10_EN7_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN8 (rw) */
#define RBA_REG_DMA_ACCEN10_EN8_POS                                        RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ACCEN10_EN8_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN9 (rw) */
#define RBA_REG_DMA_ACCEN10_EN9_POS                                        RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_ACCEN10_EN9_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN10 (rw) */
#define RBA_REG_DMA_ACCEN10_EN10_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_ACCEN10_EN10_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN11 (rw) */
#define RBA_REG_DMA_ACCEN10_EN11_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_ACCEN10_EN11_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN12 (rw) */
#define RBA_REG_DMA_ACCEN10_EN12_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ACCEN10_EN12_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN13 (rw) */
#define RBA_REG_DMA_ACCEN10_EN13_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_ACCEN10_EN13_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN14 (rw) */
#define RBA_REG_DMA_ACCEN10_EN14_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_ACCEN10_EN14_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN15 (rw) */
#define RBA_REG_DMA_ACCEN10_EN15_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_ACCEN10_EN15_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN16 (rw) */
#define RBA_REG_DMA_ACCEN10_EN16_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ACCEN10_EN16_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN17 (rw) */
#define RBA_REG_DMA_ACCEN10_EN17_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_ACCEN10_EN17_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN18 (rw) */
#define RBA_REG_DMA_ACCEN10_EN18_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ACCEN10_EN18_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN19 (rw) */
#define RBA_REG_DMA_ACCEN10_EN19_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ACCEN10_EN19_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN20 (rw) */
#define RBA_REG_DMA_ACCEN10_EN20_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_ACCEN10_EN20_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN21 (rw) */
#define RBA_REG_DMA_ACCEN10_EN21_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_ACCEN10_EN21_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN22 (rw) */
#define RBA_REG_DMA_ACCEN10_EN22_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_ACCEN10_EN22_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN23 (rw) */
#define RBA_REG_DMA_ACCEN10_EN23_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_ACCEN10_EN23_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN24 (rw) */
#define RBA_REG_DMA_ACCEN10_EN24_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ACCEN10_EN24_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN25 (rw) */
#define RBA_REG_DMA_ACCEN10_EN25_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_ACCEN10_EN25_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN26 (rw) */
#define RBA_REG_DMA_ACCEN10_EN26_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_ACCEN10_EN26_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN27 (rw) */
#define RBA_REG_DMA_ACCEN10_EN27_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_ACCEN10_EN27_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN28 (rw) */
#define RBA_REG_DMA_ACCEN10_EN28_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_ACCEN10_EN28_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN29 (rw) */
#define RBA_REG_DMA_ACCEN10_EN29_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_ACCEN10_EN29_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN30 (rw) */
#define RBA_REG_DMA_ACCEN10_EN30_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_ACCEN10_EN30_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN31 (rw) */
#define RBA_REG_DMA_ACCEN10_EN31_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_ACCEN10_EN31_LEN                                       RBA_REG_DMA_UL(1)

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
