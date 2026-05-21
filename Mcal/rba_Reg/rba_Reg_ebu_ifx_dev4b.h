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

 #ifndef RBA_EBU_IFX_DEV4B_H
 #define RBA_EBU_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_EBU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module EBU on TC29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CLC;                                             //[0xF8000000] : EBU Clock Control Register
    volatile uint32 MODCON;                                          //[0xF8000004] : EBU Configuration Register
    volatile uint32 ID;                                              //[0xF8000008] : EBU Module Identification Register
    volatile uint32 USERCON;                                         //[0xF800000C] : EBU Test/Control Configuration Register
    volatile uint32 EXTBOOT;                                         //[0xF8000010] : EBU External Boot Configuration Register
    volatile uint32 RESERVED0[1];                                    //[0xF8000014...0xF8000017] : reserved space
    volatile uint32 ADDRSEL[3];                                      //[0xF8000018...0xF8000020] : EBU Address Select Register 0
    volatile uint32 RESERVED1[1];                                    //[0xF8000024...0xF8000027] : reserved space
    volatile uint32 BUSRCON0;                                        //[0xF8000028] : EBU Bus Configuration Register
    volatile uint32 BUSRAP0;                                         //[0xF800002C] : EBU Bus Read Access Parameter Register
    volatile uint32 BUSWCON0;                                        //[0xF8000030] : EBU Bus Write Configuration Register
    volatile uint32 BUSWAP0;                                         //[0xF8000034] : EBU Bus Write Access Parameter Register
    volatile uint32 BUSRCON1;                                        //[0xF8000038] : EBU Bus Configuration Register
    volatile uint32 BUSRAP1;                                         //[0xF800003C] : EBU Bus Read Access Parameter Register
    volatile uint32 BUSWCON1;                                        //[0xF8000040] : EBU Bus Write Configuration Register
    volatile uint32 BUSWAP1;                                         //[0xF8000044] : EBU Bus Write Access Parameter Register
    volatile uint32 BUSRCON2;                                        //[0xF8000048] : EBU Bus Configuration Register
    volatile uint32 BUSRAP2;                                         //[0xF800004C] : EBU Bus Read Access Parameter Register
    volatile uint32 BUSWCON2;                                        //[0xF8000050] : EBU Bus Write Configuration Register
    volatile uint32 BUSWAP2;                                         //[0xF8000054] : EBU Bus Write Access Parameter Register
    volatile uint32 RESERVED2[4];                                    //[0xF8000058...0xF8000067] : reserved space
    volatile uint32 SDRMCON;                                         //[0xF8000068] : EBU SDRAM Control Register
    volatile uint32 SDRMOD;                                          //[0xF800006C] : EBU SDRAM Mode Register
    volatile uint32 SDRMREF;                                         //[0xF8000070] : EBU SDRAM Refresh Control Register
    volatile uint32 SDRSTAT;                                         //[0xF8000074] : EBU SDRAM Status Register
    volatile uint32 RESERVED3[14];                                   //[0xF8000078...0xF80000AF] : reserved space
    volatile uint32 ACCEN0;                                          //[0xF80000B0] : EBU Access Enable Register 0
    volatile uint32 ACCEN1;                                          //[0xF80000B4] : EBU Access Enable Register 1
} rba_Reg_EBU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_EBU_tst EBU              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_EBU_CLC_DISR (RW) */
#define RBA_REG_EBU_CLC_DISR_POS                                           RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_CLC_DISR_LEN                                           RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_CLC_DISS (R) */
#define RBA_REG_EBU_CLC_DISS_POS                                           RBA_REG_EBU_UL(1)
#define RBA_REG_EBU_CLC_DISS_LEN                                           RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_CLC_RES (R) */
#define RBA_REG_EBU_CLC_RES_POS                                            RBA_REG_EBU_UL(2)
#define RBA_REG_EBU_CLC_RES_LEN                                            RBA_REG_EBU_UL(6)

/* RBA_REG_EBU_CLC_EPE (RW) */
#define RBA_REG_EBU_CLC_EPE_POS                                            RBA_REG_EBU_UL(8)
#define RBA_REG_EBU_CLC_EPE_LEN                                            RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_CLC_SYNC (RW) */
#define RBA_REG_EBU_CLC_SYNC_POS                                           RBA_REG_EBU_UL(16)
#define RBA_REG_EBU_CLC_SYNC_LEN                                           RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_CLC_DIV2 (RW) */
#define RBA_REG_EBU_CLC_DIV2_POS                                           RBA_REG_EBU_UL(17)
#define RBA_REG_EBU_CLC_DIV2_LEN                                           RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_CLC_EBUDIV (RW) */
#define RBA_REG_EBU_CLC_EBUDIV_POS                                         RBA_REG_EBU_UL(18)
#define RBA_REG_EBU_CLC_EBUDIV_LEN                                         RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_CLC_SYNCACK (R) */
#define RBA_REG_EBU_CLC_SYNCACK_POS                                        RBA_REG_EBU_UL(20)
#define RBA_REG_EBU_CLC_SYNCACK_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_CLC_DIV2ACK (R) */
#define RBA_REG_EBU_CLC_DIV2ACK_POS                                        RBA_REG_EBU_UL(21)
#define RBA_REG_EBU_CLC_DIV2ACK_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_CLC_EBUDIVACK (R) */
#define RBA_REG_EBU_CLC_EBUDIVACK_POS                                      RBA_REG_EBU_UL(22)
#define RBA_REG_EBU_CLC_EBUDIVACK_LEN                                      RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_MODCON_STS (R) */
#define RBA_REG_EBU_MODCON_STS_POS                                         RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_MODCON_STS_LEN                                         RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_MODCON_LCKABRT (RWH) */
#define RBA_REG_EBU_MODCON_LCKABRT_POS                                     RBA_REG_EBU_UL(1)
#define RBA_REG_EBU_MODCON_LCKABRT_LEN                                     RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_MODCON_SDTRI (RW) */
#define RBA_REG_EBU_MODCON_SDTRI_POS                                       RBA_REG_EBU_UL(2)
#define RBA_REG_EBU_MODCON_SDTRI_LEN                                       RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_MODCON_CLK_COMB (RW) */
#define RBA_REG_EBU_MODCON_CLK_COMB_POS                                    RBA_REG_EBU_UL(3)
#define RBA_REG_EBU_MODCON_CLK_COMB_LEN                                    RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_MODCON_EXTLOCK (RW) */
#define RBA_REG_EBU_MODCON_EXTLOCK_POS                                     RBA_REG_EBU_UL(4)
#define RBA_REG_EBU_MODCON_EXTLOCK_LEN                                     RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_MODCON_ARBSYNC (RW) */
#define RBA_REG_EBU_MODCON_ARBSYNC_POS                                     RBA_REG_EBU_UL(5)
#define RBA_REG_EBU_MODCON_ARBSYNC_LEN                                     RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_MODCON_ARBMODE (RW) */
#define RBA_REG_EBU_MODCON_ARBMODE_POS                                     RBA_REG_EBU_UL(6)
#define RBA_REG_EBU_MODCON_ARBMODE_LEN                                     RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_MODCON_TIMEOUTC (RW) */
#define RBA_REG_EBU_MODCON_TIMEOUTC_POS                                    RBA_REG_EBU_UL(8)
#define RBA_REG_EBU_MODCON_TIMEOUTC_LEN                                    RBA_REG_EBU_UL(8)

/* RBA_REG_EBU_MODCON_LOCKTIMEOUT (RW) */
#define RBA_REG_EBU_MODCON_LOCKTIMEOUT_POS                                 RBA_REG_EBU_UL(16)
#define RBA_REG_EBU_MODCON_LOCKTIMEOUT_LEN                                 RBA_REG_EBU_UL(8)

/* RBA_REG_EBU_MODCON_FIFO_BYPASS (RW) */
#define RBA_REG_EBU_MODCON_FIFO_BYPASS_POS                                 RBA_REG_EBU_UL(24)
#define RBA_REG_EBU_MODCON_FIFO_BYPASS_LEN                                 RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_MODCON_FAST_SRI (RW) */
#define RBA_REG_EBU_MODCON_FAST_SRI_POS                                    RBA_REG_EBU_UL(25)
#define RBA_REG_EBU_MODCON_FAST_SRI_LEN                                    RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_MODCON_OCDS_SUSP_DIS (RW) */
#define RBA_REG_EBU_MODCON_OCDS_SUSP_DIS_POS                               RBA_REG_EBU_UL(26)
#define RBA_REG_EBU_MODCON_OCDS_SUSP_DIS_LEN                               RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_MODCON_RES (R) */
#define RBA_REG_EBU_MODCON_RES_POS                                         RBA_REG_EBU_UL(27)
#define RBA_REG_EBU_MODCON_RES_LEN                                         RBA_REG_EBU_UL(3)

/* RBA_REG_EBU_MODCON_BUSSTATE (RH) */
#define RBA_REG_EBU_MODCON_BUSSTATE_POS                                    RBA_REG_EBU_UL(30)
#define RBA_REG_EBU_MODCON_BUSSTATE_LEN                                    RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_MODCON_ALE (RW) */
#define RBA_REG_EBU_MODCON_ALE_POS                                         RBA_REG_EBU_UL(31)
#define RBA_REG_EBU_MODCON_ALE_LEN                                         RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ID_ID_VALUE (R) */
#define RBA_REG_EBU_ID_ID_VALUE_POS                                        RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_ID_ID_VALUE_LEN                                        RBA_REG_EBU_UL(32)

/* RBA_REG_EBU_USERCON_DIP (RW) */
#define RBA_REG_EBU_USERCON_DIP_POS                                        RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_USERCON_DIP_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_USERCON_NAF (RW) */
#define RBA_REG_EBU_USERCON_NAF_POS                                        RBA_REG_EBU_UL(1)
#define RBA_REG_EBU_USERCON_NAF_LEN                                        RBA_REG_EBU_UL(7)

/* RBA_REG_EBU_USERCON_RES1 (R) */
#define RBA_REG_EBU_USERCON_RES1_POS                                       RBA_REG_EBU_UL(8)
#define RBA_REG_EBU_USERCON_RES1_LEN                                       RBA_REG_EBU_UL(8)

/* RBA_REG_EBU_USERCON_ADDIO (RW) */
#define RBA_REG_EBU_USERCON_ADDIO_POS                                      RBA_REG_EBU_UL(16)
#define RBA_REG_EBU_USERCON_ADDIO_LEN                                      RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_USERCON_RES (R) */
#define RBA_REG_EBU_USERCON_RES_POS                                        RBA_REG_EBU_UL(20)
#define RBA_REG_EBU_USERCON_RES_LEN                                        RBA_REG_EBU_UL(8)

/* RBA_REG_EBU_USERCON_ADVIO (RW) */
#define RBA_REG_EBU_USERCON_ADVIO_POS                                      RBA_REG_EBU_UL(30)
#define RBA_REG_EBU_USERCON_ADVIO_LEN                                      RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_USERCON_ADDLSW (RW) */
#define RBA_REG_EBU_USERCON_ADDLSW_POS                                     RBA_REG_EBU_UL(31)
#define RBA_REG_EBU_USERCON_ADDLSW_LEN                                     RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_EXTBOOT_CFGEND (RH) */
#define RBA_REG_EBU_EXTBOOT_CFGEND_POS                                     RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_EXTBOOT_CFGEND_LEN                                     RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_EXTBOOT_CFGERR (RH) */
#define RBA_REG_EBU_EXTBOOT_CFGERR_POS                                     RBA_REG_EBU_UL(1)
#define RBA_REG_EBU_EXTBOOT_CFGERR_LEN                                     RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_EXTBOOT_RES (R) */
#define RBA_REG_EBU_EXTBOOT_RES_POS                                        RBA_REG_EBU_UL(2)
#define RBA_REG_EBU_EXTBOOT_RES_LEN                                        RBA_REG_EBU_UL(29)

/* RBA_REG_EBU_EXTBOOT_EBUCFG (W) */
#define RBA_REG_EBU_EXTBOOT_EBUCFG_POS                                     RBA_REG_EBU_UL(31)
#define RBA_REG_EBU_EXTBOOT_EBUCFG_LEN                                     RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ADDRSEL0_REGENAB (RW) */
#define RBA_REG_EBU_ADDRSEL0_REGENAB_POS                                   RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_ADDRSEL0_REGENAB_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ADDRSEL0_ALTENAB (RW) */
#define RBA_REG_EBU_ADDRSEL0_ALTENAB_POS                                   RBA_REG_EBU_UL(1)
#define RBA_REG_EBU_ADDRSEL0_ALTENAB_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ADDRSEL0_WPROT (RW) */
#define RBA_REG_EBU_ADDRSEL0_WPROT_POS                                     RBA_REG_EBU_UL(2)
#define RBA_REG_EBU_ADDRSEL0_WPROT_LEN                                     RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ADDRSEL0_GLOBALCS (RW) */
#define RBA_REG_EBU_ADDRSEL0_GLOBALCS_POS                                  RBA_REG_EBU_UL(3)
#define RBA_REG_EBU_ADDRSEL0_GLOBALCS_LEN                                  RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ADDRSEL0_MASK (RW) */
#define RBA_REG_EBU_ADDRSEL0_MASK_POS                                      RBA_REG_EBU_UL(4)
#define RBA_REG_EBU_ADDRSEL0_MASK_LEN                                      RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_ADDRSEL0_ALTSEG (RW) */
#define RBA_REG_EBU_ADDRSEL0_ALTSEG_POS                                    RBA_REG_EBU_UL(8)
#define RBA_REG_EBU_ADDRSEL0_ALTSEG_LEN                                    RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_ADDRSEL0_BASE (RW) */
#define RBA_REG_EBU_ADDRSEL0_BASE_POS                                      RBA_REG_EBU_UL(12)
#define RBA_REG_EBU_ADDRSEL0_BASE_LEN                                      RBA_REG_EBU_UL(20)

/* RBA_REG_EBU_ADDRSEL1_REGENAB (RW) */
#define RBA_REG_EBU_ADDRSEL1_REGENAB_POS                                   RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_ADDRSEL1_REGENAB_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ADDRSEL1_ALTENAB (RW) */
#define RBA_REG_EBU_ADDRSEL1_ALTENAB_POS                                   RBA_REG_EBU_UL(1)
#define RBA_REG_EBU_ADDRSEL1_ALTENAB_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ADDRSEL1_WPROT (RW) */
#define RBA_REG_EBU_ADDRSEL1_WPROT_POS                                     RBA_REG_EBU_UL(2)
#define RBA_REG_EBU_ADDRSEL1_WPROT_LEN                                     RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ADDRSEL1_GLOBALCS (RW) */
#define RBA_REG_EBU_ADDRSEL1_GLOBALCS_POS                                  RBA_REG_EBU_UL(3)
#define RBA_REG_EBU_ADDRSEL1_GLOBALCS_LEN                                  RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ADDRSEL1_MASK (RW) */
#define RBA_REG_EBU_ADDRSEL1_MASK_POS                                      RBA_REG_EBU_UL(4)
#define RBA_REG_EBU_ADDRSEL1_MASK_LEN                                      RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_ADDRSEL1_ALTSEG (RW) */
#define RBA_REG_EBU_ADDRSEL1_ALTSEG_POS                                    RBA_REG_EBU_UL(8)
#define RBA_REG_EBU_ADDRSEL1_ALTSEG_LEN                                    RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_ADDRSEL1_BASE (RW) */
#define RBA_REG_EBU_ADDRSEL1_BASE_POS                                      RBA_REG_EBU_UL(12)
#define RBA_REG_EBU_ADDRSEL1_BASE_LEN                                      RBA_REG_EBU_UL(20)

/* RBA_REG_EBU_ADDRSEL2_REGENAB (RW) */
#define RBA_REG_EBU_ADDRSEL2_REGENAB_POS                                   RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_ADDRSEL2_REGENAB_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ADDRSEL2_ALTENAB (RW) */
#define RBA_REG_EBU_ADDRSEL2_ALTENAB_POS                                   RBA_REG_EBU_UL(1)
#define RBA_REG_EBU_ADDRSEL2_ALTENAB_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ADDRSEL2_WPROT (RW) */
#define RBA_REG_EBU_ADDRSEL2_WPROT_POS                                     RBA_REG_EBU_UL(2)
#define RBA_REG_EBU_ADDRSEL2_WPROT_LEN                                     RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ADDRSEL2_GLOBALCS (RW) */
#define RBA_REG_EBU_ADDRSEL2_GLOBALCS_POS                                  RBA_REG_EBU_UL(3)
#define RBA_REG_EBU_ADDRSEL2_GLOBALCS_LEN                                  RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ADDRSEL2_MASK (RW) */
#define RBA_REG_EBU_ADDRSEL2_MASK_POS                                      RBA_REG_EBU_UL(4)
#define RBA_REG_EBU_ADDRSEL2_MASK_LEN                                      RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_ADDRSEL2_ALTSEG (RW) */
#define RBA_REG_EBU_ADDRSEL2_ALTSEG_POS                                    RBA_REG_EBU_UL(8)
#define RBA_REG_EBU_ADDRSEL2_ALTSEG_LEN                                    RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_ADDRSEL2_BASE (RW) */
#define RBA_REG_EBU_ADDRSEL2_BASE_POS                                      RBA_REG_EBU_UL(12)
#define RBA_REG_EBU_ADDRSEL2_BASE_LEN                                      RBA_REG_EBU_UL(20)

/* RBA_REG_EBU_BUSRCON0_FETBLEN (RW) */
#define RBA_REG_EBU_BUSRCON0_FETBLEN_POS                                   RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_BUSRCON0_FETBLEN_LEN                                   RBA_REG_EBU_UL(3)

/* RBA_REG_EBU_BUSRCON0_FBBMSEL (RW) */
#define RBA_REG_EBU_BUSRCON0_FBBMSEL_POS                                   RBA_REG_EBU_UL(3)
#define RBA_REG_EBU_BUSRCON0_FBBMSEL_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON0_FDBKEN (RW) */
#define RBA_REG_EBU_BUSRCON0_FDBKEN_POS                                    RBA_REG_EBU_UL(5)
#define RBA_REG_EBU_BUSRCON0_FDBKEN_LEN                                    RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON0_BFCMSEL (RW) */
#define RBA_REG_EBU_BUSRCON0_BFCMSEL_POS                                   RBA_REG_EBU_UL(6)
#define RBA_REG_EBU_BUSRCON0_BFCMSEL_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON0_NAA (RW) */
#define RBA_REG_EBU_BUSRCON0_NAA_POS                                       RBA_REG_EBU_UL(7)
#define RBA_REG_EBU_BUSRCON0_NAA_LEN                                       RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON0_RES1 (R) */
#define RBA_REG_EBU_BUSRCON0_RES1_POS                                      RBA_REG_EBU_UL(8)
#define RBA_REG_EBU_BUSRCON0_RES1_LEN                                      RBA_REG_EBU_UL(8)

/* RBA_REG_EBU_BUSRCON0_ECSE (RW) */
#define RBA_REG_EBU_BUSRCON0_ECSE_POS                                      RBA_REG_EBU_UL(16)
#define RBA_REG_EBU_BUSRCON0_ECSE_LEN                                      RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON0_EBSE (RW) */
#define RBA_REG_EBU_BUSRCON0_EBSE_POS                                      RBA_REG_EBU_UL(17)
#define RBA_REG_EBU_BUSRCON0_EBSE_LEN                                      RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON0_DBA (RW) */
#define RBA_REG_EBU_BUSRCON0_DBA_POS                                       RBA_REG_EBU_UL(18)
#define RBA_REG_EBU_BUSRCON0_DBA_LEN                                       RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON0_WAITINV (RW) */
#define RBA_REG_EBU_BUSRCON0_WAITINV_POS                                   RBA_REG_EBU_UL(19)
#define RBA_REG_EBU_BUSRCON0_WAITINV_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON0_BCGEN (RW) */
#define RBA_REG_EBU_BUSRCON0_BCGEN_POS                                     RBA_REG_EBU_UL(20)
#define RBA_REG_EBU_BUSRCON0_BCGEN_LEN                                     RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSRCON0_PORTW (RW) */
#define RBA_REG_EBU_BUSRCON0_PORTW_POS                                     RBA_REG_EBU_UL(22)
#define RBA_REG_EBU_BUSRCON0_PORTW_LEN                                     RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSRCON0_WAIT (RW) */
#define RBA_REG_EBU_BUSRCON0_WAIT_POS                                      RBA_REG_EBU_UL(24)
#define RBA_REG_EBU_BUSRCON0_WAIT_LEN                                      RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSRCON0_AAP (RW) */
#define RBA_REG_EBU_BUSRCON0_AAP_POS                                       RBA_REG_EBU_UL(26)
#define RBA_REG_EBU_BUSRCON0_AAP_LEN                                       RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON0_LCKABRT (RWH) */
#define RBA_REG_EBU_BUSRCON0_LCKABRT_POS                                   RBA_REG_EBU_UL(27)
#define RBA_REG_EBU_BUSRCON0_LCKABRT_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON0_AGEN (RW) */
#define RBA_REG_EBU_BUSRCON0_AGEN_POS                                      RBA_REG_EBU_UL(28)
#define RBA_REG_EBU_BUSRCON0_AGEN_LEN                                      RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSRAP0_RDDTACS (RW) */
#define RBA_REG_EBU_BUSRAP0_RDDTACS_POS                                    RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_BUSRAP0_RDDTACS_LEN                                    RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSRAP0_RDRECOVC (RW) */
#define RBA_REG_EBU_BUSRAP0_RDRECOVC_POS                                   RBA_REG_EBU_UL(4)
#define RBA_REG_EBU_BUSRAP0_RDRECOVC_LEN                                   RBA_REG_EBU_UL(3)

/* RBA_REG_EBU_BUSRAP0_WAITRDC (RW) */
#define RBA_REG_EBU_BUSRAP0_WAITRDC_POS                                    RBA_REG_EBU_UL(7)
#define RBA_REG_EBU_BUSRAP0_WAITRDC_LEN                                    RBA_REG_EBU_UL(5)

/* RBA_REG_EBU_BUSRAP0_DATAC (RW) */
#define RBA_REG_EBU_BUSRAP0_DATAC_POS                                      RBA_REG_EBU_UL(12)
#define RBA_REG_EBU_BUSRAP0_DATAC_LEN                                      RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSRAP0_EXTCLOCK (RW) */
#define RBA_REG_EBU_BUSRAP0_EXTCLOCK_POS                                   RBA_REG_EBU_UL(16)
#define RBA_REG_EBU_BUSRAP0_EXTCLOCK_LEN                                   RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSRAP0_EXTDATA (RW) */
#define RBA_REG_EBU_BUSRAP0_EXTDATA_POS                                    RBA_REG_EBU_UL(18)
#define RBA_REG_EBU_BUSRAP0_EXTDATA_LEN                                    RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSRAP0_CMDDELAY (RW) */
#define RBA_REG_EBU_BUSRAP0_CMDDELAY_POS                                   RBA_REG_EBU_UL(20)
#define RBA_REG_EBU_BUSRAP0_CMDDELAY_LEN                                   RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSRAP0_AHOLDC (RW) */
#define RBA_REG_EBU_BUSRAP0_AHOLDC_POS                                     RBA_REG_EBU_UL(24)
#define RBA_REG_EBU_BUSRAP0_AHOLDC_LEN                                     RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSRAP0_ADDRC (RW) */
#define RBA_REG_EBU_BUSRAP0_ADDRC_POS                                      RBA_REG_EBU_UL(28)
#define RBA_REG_EBU_BUSRAP0_ADDRC_LEN                                      RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSWCON0_FETBLEN (RW) */
#define RBA_REG_EBU_BUSWCON0_FETBLEN_POS                                   RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_BUSWCON0_FETBLEN_LEN                                   RBA_REG_EBU_UL(3)

/* RBA_REG_EBU_BUSWCON0_FBBMSEL (RW) */
#define RBA_REG_EBU_BUSWCON0_FBBMSEL_POS                                   RBA_REG_EBU_UL(3)
#define RBA_REG_EBU_BUSWCON0_FBBMSEL_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSWCON0_RES (R) */
#define RBA_REG_EBU_BUSWCON0_RES_POS                                       RBA_REG_EBU_UL(4)
#define RBA_REG_EBU_BUSWCON0_RES_LEN                                       RBA_REG_EBU_UL(3)

/* RBA_REG_EBU_BUSWCON0_NAA (R) */
#define RBA_REG_EBU_BUSWCON0_NAA_POS                                       RBA_REG_EBU_UL(7)
#define RBA_REG_EBU_BUSWCON0_NAA_LEN                                       RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSWCON0_RES0 (R) */
#define RBA_REG_EBU_BUSWCON0_RES0_POS                                      RBA_REG_EBU_UL(8)
#define RBA_REG_EBU_BUSWCON0_RES0_LEN                                      RBA_REG_EBU_UL(8)

/* RBA_REG_EBU_BUSWCON0_ECSE (RW) */
#define RBA_REG_EBU_BUSWCON0_ECSE_POS                                      RBA_REG_EBU_UL(16)
#define RBA_REG_EBU_BUSWCON0_ECSE_LEN                                      RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSWCON0_EBSE (RW) */
#define RBA_REG_EBU_BUSWCON0_EBSE_POS                                      RBA_REG_EBU_UL(17)
#define RBA_REG_EBU_BUSWCON0_EBSE_LEN                                      RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSWCON0_RES1 (R) */
#define RBA_REG_EBU_BUSWCON0_RES1_POS                                      RBA_REG_EBU_UL(18)
#define RBA_REG_EBU_BUSWCON0_RES1_LEN                                      RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSWCON0_WAITINV (RW) */
#define RBA_REG_EBU_BUSWCON0_WAITINV_POS                                   RBA_REG_EBU_UL(19)
#define RBA_REG_EBU_BUSWCON0_WAITINV_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSWCON0_BCGEN (RW) */
#define RBA_REG_EBU_BUSWCON0_BCGEN_POS                                     RBA_REG_EBU_UL(20)
#define RBA_REG_EBU_BUSWCON0_BCGEN_LEN                                     RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSWCON0_PORTW (R) */
#define RBA_REG_EBU_BUSWCON0_PORTW_POS                                     RBA_REG_EBU_UL(22)
#define RBA_REG_EBU_BUSWCON0_PORTW_LEN                                     RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSWCON0_WAIT (RW) */
#define RBA_REG_EBU_BUSWCON0_WAIT_POS                                      RBA_REG_EBU_UL(24)
#define RBA_REG_EBU_BUSWCON0_WAIT_LEN                                      RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSWCON0_AAP (RW) */
#define RBA_REG_EBU_BUSWCON0_AAP_POS                                       RBA_REG_EBU_UL(26)
#define RBA_REG_EBU_BUSWCON0_AAP_LEN                                       RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSWCON0_LOCKCS (RW) */
#define RBA_REG_EBU_BUSWCON0_LOCKCS_POS                                    RBA_REG_EBU_UL(27)
#define RBA_REG_EBU_BUSWCON0_LOCKCS_LEN                                    RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSWCON0_AGEN (RW) */
#define RBA_REG_EBU_BUSWCON0_AGEN_POS                                      RBA_REG_EBU_UL(28)
#define RBA_REG_EBU_BUSWCON0_AGEN_LEN                                      RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSWAP0_WRDTACS (RW) */
#define RBA_REG_EBU_BUSWAP0_WRDTACS_POS                                    RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_BUSWAP0_WRDTACS_LEN                                    RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSWAP0_WRRECOVC (RW) */
#define RBA_REG_EBU_BUSWAP0_WRRECOVC_POS                                   RBA_REG_EBU_UL(4)
#define RBA_REG_EBU_BUSWAP0_WRRECOVC_LEN                                   RBA_REG_EBU_UL(3)

/* RBA_REG_EBU_BUSWAP0_WAITWRC (RW) */
#define RBA_REG_EBU_BUSWAP0_WAITWRC_POS                                    RBA_REG_EBU_UL(7)
#define RBA_REG_EBU_BUSWAP0_WAITWRC_LEN                                    RBA_REG_EBU_UL(5)

/* RBA_REG_EBU_BUSWAP0_DATAC (RW) */
#define RBA_REG_EBU_BUSWAP0_DATAC_POS                                      RBA_REG_EBU_UL(12)
#define RBA_REG_EBU_BUSWAP0_DATAC_LEN                                      RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSWAP0_EXTCLOCK (RW) */
#define RBA_REG_EBU_BUSWAP0_EXTCLOCK_POS                                   RBA_REG_EBU_UL(16)
#define RBA_REG_EBU_BUSWAP0_EXTCLOCK_LEN                                   RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSWAP0_EXTDATA (RW) */
#define RBA_REG_EBU_BUSWAP0_EXTDATA_POS                                    RBA_REG_EBU_UL(18)
#define RBA_REG_EBU_BUSWAP0_EXTDATA_LEN                                    RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSWAP0_CMDDELAY (RW) */
#define RBA_REG_EBU_BUSWAP0_CMDDELAY_POS                                   RBA_REG_EBU_UL(20)
#define RBA_REG_EBU_BUSWAP0_CMDDELAY_LEN                                   RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSWAP0_AHOLDC (RW) */
#define RBA_REG_EBU_BUSWAP0_AHOLDC_POS                                     RBA_REG_EBU_UL(24)
#define RBA_REG_EBU_BUSWAP0_AHOLDC_LEN                                     RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSWAP0_ADDRC (RW) */
#define RBA_REG_EBU_BUSWAP0_ADDRC_POS                                      RBA_REG_EBU_UL(28)
#define RBA_REG_EBU_BUSWAP0_ADDRC_LEN                                      RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSRCON1_FETBLEN (RW) */
#define RBA_REG_EBU_BUSRCON1_FETBLEN_POS                                   RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_BUSRCON1_FETBLEN_LEN                                   RBA_REG_EBU_UL(3)

/* RBA_REG_EBU_BUSRCON1_FBBMSEL (RW) */
#define RBA_REG_EBU_BUSRCON1_FBBMSEL_POS                                   RBA_REG_EBU_UL(3)
#define RBA_REG_EBU_BUSRCON1_FBBMSEL_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON1_FDBKEN (RW) */
#define RBA_REG_EBU_BUSRCON1_FDBKEN_POS                                    RBA_REG_EBU_UL(5)
#define RBA_REG_EBU_BUSRCON1_FDBKEN_LEN                                    RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON1_BFCMSEL (RW) */
#define RBA_REG_EBU_BUSRCON1_BFCMSEL_POS                                   RBA_REG_EBU_UL(6)
#define RBA_REG_EBU_BUSRCON1_BFCMSEL_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON1_NAA (RW) */
#define RBA_REG_EBU_BUSRCON1_NAA_POS                                       RBA_REG_EBU_UL(7)
#define RBA_REG_EBU_BUSRCON1_NAA_LEN                                       RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON1_RES1 (R) */
#define RBA_REG_EBU_BUSRCON1_RES1_POS                                      RBA_REG_EBU_UL(8)
#define RBA_REG_EBU_BUSRCON1_RES1_LEN                                      RBA_REG_EBU_UL(8)

/* RBA_REG_EBU_BUSRCON1_ECSE (RW) */
#define RBA_REG_EBU_BUSRCON1_ECSE_POS                                      RBA_REG_EBU_UL(16)
#define RBA_REG_EBU_BUSRCON1_ECSE_LEN                                      RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON1_EBSE (RW) */
#define RBA_REG_EBU_BUSRCON1_EBSE_POS                                      RBA_REG_EBU_UL(17)
#define RBA_REG_EBU_BUSRCON1_EBSE_LEN                                      RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON1_DBA (RW) */
#define RBA_REG_EBU_BUSRCON1_DBA_POS                                       RBA_REG_EBU_UL(18)
#define RBA_REG_EBU_BUSRCON1_DBA_LEN                                       RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON1_WAITINV (RW) */
#define RBA_REG_EBU_BUSRCON1_WAITINV_POS                                   RBA_REG_EBU_UL(19)
#define RBA_REG_EBU_BUSRCON1_WAITINV_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON1_BCGEN (RW) */
#define RBA_REG_EBU_BUSRCON1_BCGEN_POS                                     RBA_REG_EBU_UL(20)
#define RBA_REG_EBU_BUSRCON1_BCGEN_LEN                                     RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSRCON1_PORTW (RW) */
#define RBA_REG_EBU_BUSRCON1_PORTW_POS                                     RBA_REG_EBU_UL(22)
#define RBA_REG_EBU_BUSRCON1_PORTW_LEN                                     RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSRCON1_WAIT (RW) */
#define RBA_REG_EBU_BUSRCON1_WAIT_POS                                      RBA_REG_EBU_UL(24)
#define RBA_REG_EBU_BUSRCON1_WAIT_LEN                                      RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSRCON1_AAP (RW) */
#define RBA_REG_EBU_BUSRCON1_AAP_POS                                       RBA_REG_EBU_UL(26)
#define RBA_REG_EBU_BUSRCON1_AAP_LEN                                       RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON1_LCKABRT (RWH) */
#define RBA_REG_EBU_BUSRCON1_LCKABRT_POS                                   RBA_REG_EBU_UL(27)
#define RBA_REG_EBU_BUSRCON1_LCKABRT_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON1_AGEN (RW) */
#define RBA_REG_EBU_BUSRCON1_AGEN_POS                                      RBA_REG_EBU_UL(28)
#define RBA_REG_EBU_BUSRCON1_AGEN_LEN                                      RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSRAP1_RDDTACS (RW) */
#define RBA_REG_EBU_BUSRAP1_RDDTACS_POS                                    RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_BUSRAP1_RDDTACS_LEN                                    RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSRAP1_RDRECOVC (RW) */
#define RBA_REG_EBU_BUSRAP1_RDRECOVC_POS                                   RBA_REG_EBU_UL(4)
#define RBA_REG_EBU_BUSRAP1_RDRECOVC_LEN                                   RBA_REG_EBU_UL(3)

/* RBA_REG_EBU_BUSRAP1_WAITRDC (RW) */
#define RBA_REG_EBU_BUSRAP1_WAITRDC_POS                                    RBA_REG_EBU_UL(7)
#define RBA_REG_EBU_BUSRAP1_WAITRDC_LEN                                    RBA_REG_EBU_UL(5)

/* RBA_REG_EBU_BUSRAP1_DATAC (RW) */
#define RBA_REG_EBU_BUSRAP1_DATAC_POS                                      RBA_REG_EBU_UL(12)
#define RBA_REG_EBU_BUSRAP1_DATAC_LEN                                      RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSRAP1_EXTCLOCK (RW) */
#define RBA_REG_EBU_BUSRAP1_EXTCLOCK_POS                                   RBA_REG_EBU_UL(16)
#define RBA_REG_EBU_BUSRAP1_EXTCLOCK_LEN                                   RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSRAP1_EXTDATA (RW) */
#define RBA_REG_EBU_BUSRAP1_EXTDATA_POS                                    RBA_REG_EBU_UL(18)
#define RBA_REG_EBU_BUSRAP1_EXTDATA_LEN                                    RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSRAP1_CMDDELAY (RW) */
#define RBA_REG_EBU_BUSRAP1_CMDDELAY_POS                                   RBA_REG_EBU_UL(20)
#define RBA_REG_EBU_BUSRAP1_CMDDELAY_LEN                                   RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSRAP1_AHOLDC (RW) */
#define RBA_REG_EBU_BUSRAP1_AHOLDC_POS                                     RBA_REG_EBU_UL(24)
#define RBA_REG_EBU_BUSRAP1_AHOLDC_LEN                                     RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSRAP1_ADDRC (RW) */
#define RBA_REG_EBU_BUSRAP1_ADDRC_POS                                      RBA_REG_EBU_UL(28)
#define RBA_REG_EBU_BUSRAP1_ADDRC_LEN                                      RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSWCON1_FETBLEN (RW) */
#define RBA_REG_EBU_BUSWCON1_FETBLEN_POS                                   RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_BUSWCON1_FETBLEN_LEN                                   RBA_REG_EBU_UL(3)

/* RBA_REG_EBU_BUSWCON1_FBBMSEL (RW) */
#define RBA_REG_EBU_BUSWCON1_FBBMSEL_POS                                   RBA_REG_EBU_UL(3)
#define RBA_REG_EBU_BUSWCON1_FBBMSEL_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSWCON1_RES (R) */
#define RBA_REG_EBU_BUSWCON1_RES_POS                                       RBA_REG_EBU_UL(4)
#define RBA_REG_EBU_BUSWCON1_RES_LEN                                       RBA_REG_EBU_UL(3)

/* RBA_REG_EBU_BUSWCON1_NAA (R) */
#define RBA_REG_EBU_BUSWCON1_NAA_POS                                       RBA_REG_EBU_UL(7)
#define RBA_REG_EBU_BUSWCON1_NAA_LEN                                       RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSWCON1_RES0 (R) */
#define RBA_REG_EBU_BUSWCON1_RES0_POS                                      RBA_REG_EBU_UL(8)
#define RBA_REG_EBU_BUSWCON1_RES0_LEN                                      RBA_REG_EBU_UL(8)

/* RBA_REG_EBU_BUSWCON1_ECSE (RW) */
#define RBA_REG_EBU_BUSWCON1_ECSE_POS                                      RBA_REG_EBU_UL(16)
#define RBA_REG_EBU_BUSWCON1_ECSE_LEN                                      RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSWCON1_EBSE (RW) */
#define RBA_REG_EBU_BUSWCON1_EBSE_POS                                      RBA_REG_EBU_UL(17)
#define RBA_REG_EBU_BUSWCON1_EBSE_LEN                                      RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSWCON1_RES1 (R) */
#define RBA_REG_EBU_BUSWCON1_RES1_POS                                      RBA_REG_EBU_UL(18)
#define RBA_REG_EBU_BUSWCON1_RES1_LEN                                      RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSWCON1_WAITINV (RW) */
#define RBA_REG_EBU_BUSWCON1_WAITINV_POS                                   RBA_REG_EBU_UL(19)
#define RBA_REG_EBU_BUSWCON1_WAITINV_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSWCON1_BCGEN (RW) */
#define RBA_REG_EBU_BUSWCON1_BCGEN_POS                                     RBA_REG_EBU_UL(20)
#define RBA_REG_EBU_BUSWCON1_BCGEN_LEN                                     RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSWCON1_PORTW (R) */
#define RBA_REG_EBU_BUSWCON1_PORTW_POS                                     RBA_REG_EBU_UL(22)
#define RBA_REG_EBU_BUSWCON1_PORTW_LEN                                     RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSWCON1_WAIT (RW) */
#define RBA_REG_EBU_BUSWCON1_WAIT_POS                                      RBA_REG_EBU_UL(24)
#define RBA_REG_EBU_BUSWCON1_WAIT_LEN                                      RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSWCON1_AAP (RW) */
#define RBA_REG_EBU_BUSWCON1_AAP_POS                                       RBA_REG_EBU_UL(26)
#define RBA_REG_EBU_BUSWCON1_AAP_LEN                                       RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSWCON1_LOCKCS (RW) */
#define RBA_REG_EBU_BUSWCON1_LOCKCS_POS                                    RBA_REG_EBU_UL(27)
#define RBA_REG_EBU_BUSWCON1_LOCKCS_LEN                                    RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSWCON1_AGEN (RW) */
#define RBA_REG_EBU_BUSWCON1_AGEN_POS                                      RBA_REG_EBU_UL(28)
#define RBA_REG_EBU_BUSWCON1_AGEN_LEN                                      RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSWAP1_WRDTACS (RW) */
#define RBA_REG_EBU_BUSWAP1_WRDTACS_POS                                    RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_BUSWAP1_WRDTACS_LEN                                    RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSWAP1_WRRECOVC (RW) */
#define RBA_REG_EBU_BUSWAP1_WRRECOVC_POS                                   RBA_REG_EBU_UL(4)
#define RBA_REG_EBU_BUSWAP1_WRRECOVC_LEN                                   RBA_REG_EBU_UL(3)

/* RBA_REG_EBU_BUSWAP1_WAITWRC (RW) */
#define RBA_REG_EBU_BUSWAP1_WAITWRC_POS                                    RBA_REG_EBU_UL(7)
#define RBA_REG_EBU_BUSWAP1_WAITWRC_LEN                                    RBA_REG_EBU_UL(5)

/* RBA_REG_EBU_BUSWAP1_DATAC (RW) */
#define RBA_REG_EBU_BUSWAP1_DATAC_POS                                      RBA_REG_EBU_UL(12)
#define RBA_REG_EBU_BUSWAP1_DATAC_LEN                                      RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSWAP1_EXTCLOCK (RW) */
#define RBA_REG_EBU_BUSWAP1_EXTCLOCK_POS                                   RBA_REG_EBU_UL(16)
#define RBA_REG_EBU_BUSWAP1_EXTCLOCK_LEN                                   RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSWAP1_EXTDATA (RW) */
#define RBA_REG_EBU_BUSWAP1_EXTDATA_POS                                    RBA_REG_EBU_UL(18)
#define RBA_REG_EBU_BUSWAP1_EXTDATA_LEN                                    RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSWAP1_CMDDELAY (RW) */
#define RBA_REG_EBU_BUSWAP1_CMDDELAY_POS                                   RBA_REG_EBU_UL(20)
#define RBA_REG_EBU_BUSWAP1_CMDDELAY_LEN                                   RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSWAP1_AHOLDC (RW) */
#define RBA_REG_EBU_BUSWAP1_AHOLDC_POS                                     RBA_REG_EBU_UL(24)
#define RBA_REG_EBU_BUSWAP1_AHOLDC_LEN                                     RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSWAP1_ADDRC (RW) */
#define RBA_REG_EBU_BUSWAP1_ADDRC_POS                                      RBA_REG_EBU_UL(28)
#define RBA_REG_EBU_BUSWAP1_ADDRC_LEN                                      RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSRCON2_FETBLEN (RW) */
#define RBA_REG_EBU_BUSRCON2_FETBLEN_POS                                   RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_BUSRCON2_FETBLEN_LEN                                   RBA_REG_EBU_UL(3)

/* RBA_REG_EBU_BUSRCON2_FBBMSEL (RW) */
#define RBA_REG_EBU_BUSRCON2_FBBMSEL_POS                                   RBA_REG_EBU_UL(3)
#define RBA_REG_EBU_BUSRCON2_FBBMSEL_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON2_FDBKEN (RW) */
#define RBA_REG_EBU_BUSRCON2_FDBKEN_POS                                    RBA_REG_EBU_UL(5)
#define RBA_REG_EBU_BUSRCON2_FDBKEN_LEN                                    RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON2_BFCMSEL (RW) */
#define RBA_REG_EBU_BUSRCON2_BFCMSEL_POS                                   RBA_REG_EBU_UL(6)
#define RBA_REG_EBU_BUSRCON2_BFCMSEL_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON2_NAA (RW) */
#define RBA_REG_EBU_BUSRCON2_NAA_POS                                       RBA_REG_EBU_UL(7)
#define RBA_REG_EBU_BUSRCON2_NAA_LEN                                       RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON2_RES1 (R) */
#define RBA_REG_EBU_BUSRCON2_RES1_POS                                      RBA_REG_EBU_UL(8)
#define RBA_REG_EBU_BUSRCON2_RES1_LEN                                      RBA_REG_EBU_UL(8)

/* RBA_REG_EBU_BUSRCON2_ECSE (RW) */
#define RBA_REG_EBU_BUSRCON2_ECSE_POS                                      RBA_REG_EBU_UL(16)
#define RBA_REG_EBU_BUSRCON2_ECSE_LEN                                      RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON2_EBSE (RW) */
#define RBA_REG_EBU_BUSRCON2_EBSE_POS                                      RBA_REG_EBU_UL(17)
#define RBA_REG_EBU_BUSRCON2_EBSE_LEN                                      RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON2_DBA (RW) */
#define RBA_REG_EBU_BUSRCON2_DBA_POS                                       RBA_REG_EBU_UL(18)
#define RBA_REG_EBU_BUSRCON2_DBA_LEN                                       RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON2_WAITINV (RW) */
#define RBA_REG_EBU_BUSRCON2_WAITINV_POS                                   RBA_REG_EBU_UL(19)
#define RBA_REG_EBU_BUSRCON2_WAITINV_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON2_BCGEN (RW) */
#define RBA_REG_EBU_BUSRCON2_BCGEN_POS                                     RBA_REG_EBU_UL(20)
#define RBA_REG_EBU_BUSRCON2_BCGEN_LEN                                     RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSRCON2_PORTW (RW) */
#define RBA_REG_EBU_BUSRCON2_PORTW_POS                                     RBA_REG_EBU_UL(22)
#define RBA_REG_EBU_BUSRCON2_PORTW_LEN                                     RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSRCON2_WAIT (RW) */
#define RBA_REG_EBU_BUSRCON2_WAIT_POS                                      RBA_REG_EBU_UL(24)
#define RBA_REG_EBU_BUSRCON2_WAIT_LEN                                      RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSRCON2_AAP (RW) */
#define RBA_REG_EBU_BUSRCON2_AAP_POS                                       RBA_REG_EBU_UL(26)
#define RBA_REG_EBU_BUSRCON2_AAP_LEN                                       RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON2_LCKABRT (RWH) */
#define RBA_REG_EBU_BUSRCON2_LCKABRT_POS                                   RBA_REG_EBU_UL(27)
#define RBA_REG_EBU_BUSRCON2_LCKABRT_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSRCON2_AGEN (RW) */
#define RBA_REG_EBU_BUSRCON2_AGEN_POS                                      RBA_REG_EBU_UL(28)
#define RBA_REG_EBU_BUSRCON2_AGEN_LEN                                      RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSRAP2_RDDTACS (RW) */
#define RBA_REG_EBU_BUSRAP2_RDDTACS_POS                                    RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_BUSRAP2_RDDTACS_LEN                                    RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSRAP2_RDRECOVC (RW) */
#define RBA_REG_EBU_BUSRAP2_RDRECOVC_POS                                   RBA_REG_EBU_UL(4)
#define RBA_REG_EBU_BUSRAP2_RDRECOVC_LEN                                   RBA_REG_EBU_UL(3)

/* RBA_REG_EBU_BUSRAP2_WAITRDC (RW) */
#define RBA_REG_EBU_BUSRAP2_WAITRDC_POS                                    RBA_REG_EBU_UL(7)
#define RBA_REG_EBU_BUSRAP2_WAITRDC_LEN                                    RBA_REG_EBU_UL(5)

/* RBA_REG_EBU_BUSRAP2_DATAC (RW) */
#define RBA_REG_EBU_BUSRAP2_DATAC_POS                                      RBA_REG_EBU_UL(12)
#define RBA_REG_EBU_BUSRAP2_DATAC_LEN                                      RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSRAP2_EXTCLOCK (RW) */
#define RBA_REG_EBU_BUSRAP2_EXTCLOCK_POS                                   RBA_REG_EBU_UL(16)
#define RBA_REG_EBU_BUSRAP2_EXTCLOCK_LEN                                   RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSRAP2_EXTDATA (RW) */
#define RBA_REG_EBU_BUSRAP2_EXTDATA_POS                                    RBA_REG_EBU_UL(18)
#define RBA_REG_EBU_BUSRAP2_EXTDATA_LEN                                    RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSRAP2_CMDDELAY (RW) */
#define RBA_REG_EBU_BUSRAP2_CMDDELAY_POS                                   RBA_REG_EBU_UL(20)
#define RBA_REG_EBU_BUSRAP2_CMDDELAY_LEN                                   RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSRAP2_AHOLDC (RW) */
#define RBA_REG_EBU_BUSRAP2_AHOLDC_POS                                     RBA_REG_EBU_UL(24)
#define RBA_REG_EBU_BUSRAP2_AHOLDC_LEN                                     RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSRAP2_ADDRC (RW) */
#define RBA_REG_EBU_BUSRAP2_ADDRC_POS                                      RBA_REG_EBU_UL(28)
#define RBA_REG_EBU_BUSRAP2_ADDRC_LEN                                      RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSWCON2_FETBLEN (RW) */
#define RBA_REG_EBU_BUSWCON2_FETBLEN_POS                                   RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_BUSWCON2_FETBLEN_LEN                                   RBA_REG_EBU_UL(3)

/* RBA_REG_EBU_BUSWCON2_FBBMSEL (RW) */
#define RBA_REG_EBU_BUSWCON2_FBBMSEL_POS                                   RBA_REG_EBU_UL(3)
#define RBA_REG_EBU_BUSWCON2_FBBMSEL_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSWCON2_RES (R) */
#define RBA_REG_EBU_BUSWCON2_RES_POS                                       RBA_REG_EBU_UL(4)
#define RBA_REG_EBU_BUSWCON2_RES_LEN                                       RBA_REG_EBU_UL(3)

/* RBA_REG_EBU_BUSWCON2_NAA (R) */
#define RBA_REG_EBU_BUSWCON2_NAA_POS                                       RBA_REG_EBU_UL(7)
#define RBA_REG_EBU_BUSWCON2_NAA_LEN                                       RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSWCON2_RES0 (R) */
#define RBA_REG_EBU_BUSWCON2_RES0_POS                                      RBA_REG_EBU_UL(8)
#define RBA_REG_EBU_BUSWCON2_RES0_LEN                                      RBA_REG_EBU_UL(8)

/* RBA_REG_EBU_BUSWCON2_ECSE (RW) */
#define RBA_REG_EBU_BUSWCON2_ECSE_POS                                      RBA_REG_EBU_UL(16)
#define RBA_REG_EBU_BUSWCON2_ECSE_LEN                                      RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSWCON2_EBSE (RW) */
#define RBA_REG_EBU_BUSWCON2_EBSE_POS                                      RBA_REG_EBU_UL(17)
#define RBA_REG_EBU_BUSWCON2_EBSE_LEN                                      RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSWCON2_RES1 (R) */
#define RBA_REG_EBU_BUSWCON2_RES1_POS                                      RBA_REG_EBU_UL(18)
#define RBA_REG_EBU_BUSWCON2_RES1_LEN                                      RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSWCON2_WAITINV (RW) */
#define RBA_REG_EBU_BUSWCON2_WAITINV_POS                                   RBA_REG_EBU_UL(19)
#define RBA_REG_EBU_BUSWCON2_WAITINV_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSWCON2_BCGEN (RW) */
#define RBA_REG_EBU_BUSWCON2_BCGEN_POS                                     RBA_REG_EBU_UL(20)
#define RBA_REG_EBU_BUSWCON2_BCGEN_LEN                                     RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSWCON2_PORTW (R) */
#define RBA_REG_EBU_BUSWCON2_PORTW_POS                                     RBA_REG_EBU_UL(22)
#define RBA_REG_EBU_BUSWCON2_PORTW_LEN                                     RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSWCON2_WAIT (RW) */
#define RBA_REG_EBU_BUSWCON2_WAIT_POS                                      RBA_REG_EBU_UL(24)
#define RBA_REG_EBU_BUSWCON2_WAIT_LEN                                      RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSWCON2_AAP (RW) */
#define RBA_REG_EBU_BUSWCON2_AAP_POS                                       RBA_REG_EBU_UL(26)
#define RBA_REG_EBU_BUSWCON2_AAP_LEN                                       RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSWCON2_LOCKCS (RW) */
#define RBA_REG_EBU_BUSWCON2_LOCKCS_POS                                    RBA_REG_EBU_UL(27)
#define RBA_REG_EBU_BUSWCON2_LOCKCS_LEN                                    RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_BUSWCON2_AGEN (RW) */
#define RBA_REG_EBU_BUSWCON2_AGEN_POS                                      RBA_REG_EBU_UL(28)
#define RBA_REG_EBU_BUSWCON2_AGEN_LEN                                      RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSWAP2_WRDTACS (RW) */
#define RBA_REG_EBU_BUSWAP2_WRDTACS_POS                                    RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_BUSWAP2_WRDTACS_LEN                                    RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSWAP2_WRRECOVC (RW) */
#define RBA_REG_EBU_BUSWAP2_WRRECOVC_POS                                   RBA_REG_EBU_UL(4)
#define RBA_REG_EBU_BUSWAP2_WRRECOVC_LEN                                   RBA_REG_EBU_UL(3)

/* RBA_REG_EBU_BUSWAP2_WAITWRC (RW) */
#define RBA_REG_EBU_BUSWAP2_WAITWRC_POS                                    RBA_REG_EBU_UL(7)
#define RBA_REG_EBU_BUSWAP2_WAITWRC_LEN                                    RBA_REG_EBU_UL(5)

/* RBA_REG_EBU_BUSWAP2_DATAC (RW) */
#define RBA_REG_EBU_BUSWAP2_DATAC_POS                                      RBA_REG_EBU_UL(12)
#define RBA_REG_EBU_BUSWAP2_DATAC_LEN                                      RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSWAP2_EXTCLOCK (RW) */
#define RBA_REG_EBU_BUSWAP2_EXTCLOCK_POS                                   RBA_REG_EBU_UL(16)
#define RBA_REG_EBU_BUSWAP2_EXTCLOCK_LEN                                   RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSWAP2_EXTDATA (RW) */
#define RBA_REG_EBU_BUSWAP2_EXTDATA_POS                                    RBA_REG_EBU_UL(18)
#define RBA_REG_EBU_BUSWAP2_EXTDATA_LEN                                    RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_BUSWAP2_CMDDELAY (RW) */
#define RBA_REG_EBU_BUSWAP2_CMDDELAY_POS                                   RBA_REG_EBU_UL(20)
#define RBA_REG_EBU_BUSWAP2_CMDDELAY_LEN                                   RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSWAP2_AHOLDC (RW) */
#define RBA_REG_EBU_BUSWAP2_AHOLDC_POS                                     RBA_REG_EBU_UL(24)
#define RBA_REG_EBU_BUSWAP2_AHOLDC_LEN                                     RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_BUSWAP2_ADDRC (RW) */
#define RBA_REG_EBU_BUSWAP2_ADDRC_POS                                      RBA_REG_EBU_UL(28)
#define RBA_REG_EBU_BUSWAP2_ADDRC_LEN                                      RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_SDRMCON_CRAS (RW) */
#define RBA_REG_EBU_SDRMCON_CRAS_POS                                       RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_SDRMCON_CRAS_LEN                                       RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_SDRMCON_CRFSH (RW) */
#define RBA_REG_EBU_SDRMCON_CRFSH_POS                                      RBA_REG_EBU_UL(4)
#define RBA_REG_EBU_SDRMCON_CRFSH_LEN                                      RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_SDRMCON_CRSC (RW) */
#define RBA_REG_EBU_SDRMCON_CRSC_POS                                       RBA_REG_EBU_UL(8)
#define RBA_REG_EBU_SDRMCON_CRSC_LEN                                       RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_SDRMCON_CRP (RW) */
#define RBA_REG_EBU_SDRMCON_CRP_POS                                        RBA_REG_EBU_UL(10)
#define RBA_REG_EBU_SDRMCON_CRP_LEN                                        RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_SDRMCON_AWIDTH (RW) */
#define RBA_REG_EBU_SDRMCON_AWIDTH_POS                                     RBA_REG_EBU_UL(12)
#define RBA_REG_EBU_SDRMCON_AWIDTH_LEN                                     RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_SDRMCON_CRCD (RW) */
#define RBA_REG_EBU_SDRMCON_CRCD_POS                                       RBA_REG_EBU_UL(14)
#define RBA_REG_EBU_SDRMCON_CRCD_LEN                                       RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_SDRMCON_CRC (RW) */
#define RBA_REG_EBU_SDRMCON_CRC_POS                                        RBA_REG_EBU_UL(16)
#define RBA_REG_EBU_SDRMCON_CRC_LEN                                        RBA_REG_EBU_UL(6)

/* RBA_REG_EBU_SDRMCON_BANKM (RW) */
#define RBA_REG_EBU_SDRMCON_BANKM_POS                                      RBA_REG_EBU_UL(22)
#define RBA_REG_EBU_SDRMCON_BANKM_LEN                                      RBA_REG_EBU_UL(3)

/* RBA_REG_EBU_SDRMCON_RES (R) */
#define RBA_REG_EBU_SDRMCON_RES_POS                                        RBA_REG_EBU_UL(25)
#define RBA_REG_EBU_SDRMCON_RES_LEN                                        RBA_REG_EBU_UL(3)

/* RBA_REG_EBU_SDRMCON_CLKDIS (RW) */
#define RBA_REG_EBU_SDRMCON_CLKDIS_POS                                     RBA_REG_EBU_UL(28)
#define RBA_REG_EBU_SDRMCON_CLKDIS_LEN                                     RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_SDRMCON_PWR_MODE (RW) */
#define RBA_REG_EBU_SDRMCON_PWR_MODE_POS                                   RBA_REG_EBU_UL(29)
#define RBA_REG_EBU_SDRMCON_PWR_MODE_LEN                                   RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_SDRMCON_SDCMSEL (RW) */
#define RBA_REG_EBU_SDRMCON_SDCMSEL_POS                                    RBA_REG_EBU_UL(31)
#define RBA_REG_EBU_SDRMCON_SDCMSEL_LEN                                    RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_SDRMOD_BURSTL (RW) */
#define RBA_REG_EBU_SDRMOD_BURSTL_POS                                      RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_SDRMOD_BURSTL_LEN                                      RBA_REG_EBU_UL(3)

/* RBA_REG_EBU_SDRMOD_BTYP (RW) */
#define RBA_REG_EBU_SDRMOD_BTYP_POS                                        RBA_REG_EBU_UL(3)
#define RBA_REG_EBU_SDRMOD_BTYP_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_SDRMOD_CASLAT (RW) */
#define RBA_REG_EBU_SDRMOD_CASLAT_POS                                      RBA_REG_EBU_UL(4)
#define RBA_REG_EBU_SDRMOD_CASLAT_LEN                                      RBA_REG_EBU_UL(3)

/* RBA_REG_EBU_SDRMOD_OPMODE (RW) */
#define RBA_REG_EBU_SDRMOD_OPMODE_POS                                      RBA_REG_EBU_UL(7)
#define RBA_REG_EBU_SDRMOD_OPMODE_LEN                                      RBA_REG_EBU_UL(7)

/* RBA_REG_EBU_SDRMOD_RES (R) */
#define RBA_REG_EBU_SDRMOD_RES_POS                                         RBA_REG_EBU_UL(14)
#define RBA_REG_EBU_SDRMOD_RES_LEN                                         RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_SDRMOD_COLDSTART (W) */
#define RBA_REG_EBU_SDRMOD_COLDSTART_POS                                   RBA_REG_EBU_UL(15)
#define RBA_REG_EBU_SDRMOD_COLDSTART_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_SDRMOD_XOPM (RW) */
#define RBA_REG_EBU_SDRMOD_XOPM_POS                                        RBA_REG_EBU_UL(16)
#define RBA_REG_EBU_SDRMOD_XOPM_LEN                                        RBA_REG_EBU_UL(14)

/* RBA_REG_EBU_SDRMOD_XBA (RW) */
#define RBA_REG_EBU_SDRMOD_XBA_POS                                         RBA_REG_EBU_UL(30)
#define RBA_REG_EBU_SDRMOD_XBA_LEN                                         RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_SDRMREF_REFRESHC (RW) */
#define RBA_REG_EBU_SDRMREF_REFRESHC_POS                                   RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_SDRMREF_REFRESHC_LEN                                   RBA_REG_EBU_UL(6)

/* RBA_REG_EBU_SDRMREF_REFRESHR (RW) */
#define RBA_REG_EBU_SDRMREF_REFRESHR_POS                                   RBA_REG_EBU_UL(6)
#define RBA_REG_EBU_SDRMREF_REFRESHR_LEN                                   RBA_REG_EBU_UL(3)

/* RBA_REG_EBU_SDRMREF_SELFREXST (RH) */
#define RBA_REG_EBU_SDRMREF_SELFREXST_POS                                  RBA_REG_EBU_UL(9)
#define RBA_REG_EBU_SDRMREF_SELFREXST_LEN                                  RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_SDRMREF_SELFREX (RW) */
#define RBA_REG_EBU_SDRMREF_SELFREX_POS                                    RBA_REG_EBU_UL(10)
#define RBA_REG_EBU_SDRMREF_SELFREX_LEN                                    RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_SDRMREF_SELFRENST (RH) */
#define RBA_REG_EBU_SDRMREF_SELFRENST_POS                                  RBA_REG_EBU_UL(11)
#define RBA_REG_EBU_SDRMREF_SELFRENST_LEN                                  RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_SDRMREF_SELFREN (RW) */
#define RBA_REG_EBU_SDRMREF_SELFREN_POS                                    RBA_REG_EBU_UL(12)
#define RBA_REG_EBU_SDRMREF_SELFREN_LEN                                    RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_SDRMREF_AUTOSELFR (RW) */
#define RBA_REG_EBU_SDRMREF_AUTOSELFR_POS                                  RBA_REG_EBU_UL(13)
#define RBA_REG_EBU_SDRMREF_AUTOSELFR_LEN                                  RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_SDRMREF_ERFSHC (RW) */
#define RBA_REG_EBU_SDRMREF_ERFSHC_POS                                     RBA_REG_EBU_UL(14)
#define RBA_REG_EBU_SDRMREF_ERFSHC_LEN                                     RBA_REG_EBU_UL(2)

/* RBA_REG_EBU_SDRMREF_SELFREX_DLY (RW) */
#define RBA_REG_EBU_SDRMREF_SELFREX_DLY_POS                                RBA_REG_EBU_UL(16)
#define RBA_REG_EBU_SDRMREF_SELFREX_DLY_LEN                                RBA_REG_EBU_UL(8)

/* RBA_REG_EBU_SDRMREF_ARFSH (RW) */
#define RBA_REG_EBU_SDRMREF_ARFSH_POS                                      RBA_REG_EBU_UL(24)
#define RBA_REG_EBU_SDRMREF_ARFSH_LEN                                      RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_SDRMREF_RES_DLY (RW) */
#define RBA_REG_EBU_SDRMREF_RES_DLY_POS                                    RBA_REG_EBU_UL(25)
#define RBA_REG_EBU_SDRMREF_RES_DLY_LEN                                    RBA_REG_EBU_UL(3)

/* RBA_REG_EBU_SDRMREF_RES (R) */
#define RBA_REG_EBU_SDRMREF_RES_POS                                        RBA_REG_EBU_UL(28)
#define RBA_REG_EBU_SDRMREF_RES_LEN                                        RBA_REG_EBU_UL(4)

/* RBA_REG_EBU_SDRSTAT_REFERR (RWH) */
#define RBA_REG_EBU_SDRSTAT_REFERR_POS                                     RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_SDRSTAT_REFERR_LEN                                     RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_SDRSTAT_SDRMBUSY (RH) */
#define RBA_REG_EBU_SDRSTAT_SDRMBUSY_POS                                   RBA_REG_EBU_UL(1)
#define RBA_REG_EBU_SDRSTAT_SDRMBUSY_LEN                                   RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_SDRSTAT_SDERR (RWH) */
#define RBA_REG_EBU_SDRSTAT_SDERR_POS                                      RBA_REG_EBU_UL(2)
#define RBA_REG_EBU_SDRSTAT_SDERR_LEN                                      RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_SDRSTAT_RES (R) */
#define RBA_REG_EBU_SDRSTAT_RES_POS                                        RBA_REG_EBU_UL(3)
#define RBA_REG_EBU_SDRSTAT_RES_LEN                                        RBA_REG_EBU_UL(29)

/* RBA_REG_EBU_ACCEN0_EN0 (RW) */
#define RBA_REG_EBU_ACCEN0_EN0_POS                                         RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_ACCEN0_EN0_LEN                                         RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN1 (RW) */
#define RBA_REG_EBU_ACCEN0_EN1_POS                                         RBA_REG_EBU_UL(1)
#define RBA_REG_EBU_ACCEN0_EN1_LEN                                         RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN2 (RW) */
#define RBA_REG_EBU_ACCEN0_EN2_POS                                         RBA_REG_EBU_UL(2)
#define RBA_REG_EBU_ACCEN0_EN2_LEN                                         RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN3 (RW) */
#define RBA_REG_EBU_ACCEN0_EN3_POS                                         RBA_REG_EBU_UL(3)
#define RBA_REG_EBU_ACCEN0_EN3_LEN                                         RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN4 (RW) */
#define RBA_REG_EBU_ACCEN0_EN4_POS                                         RBA_REG_EBU_UL(4)
#define RBA_REG_EBU_ACCEN0_EN4_LEN                                         RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN5 (RW) */
#define RBA_REG_EBU_ACCEN0_EN5_POS                                         RBA_REG_EBU_UL(5)
#define RBA_REG_EBU_ACCEN0_EN5_LEN                                         RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN6 (RW) */
#define RBA_REG_EBU_ACCEN0_EN6_POS                                         RBA_REG_EBU_UL(6)
#define RBA_REG_EBU_ACCEN0_EN6_LEN                                         RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN7 (RW) */
#define RBA_REG_EBU_ACCEN0_EN7_POS                                         RBA_REG_EBU_UL(7)
#define RBA_REG_EBU_ACCEN0_EN7_LEN                                         RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN8 (RW) */
#define RBA_REG_EBU_ACCEN0_EN8_POS                                         RBA_REG_EBU_UL(8)
#define RBA_REG_EBU_ACCEN0_EN8_LEN                                         RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN9 (RW) */
#define RBA_REG_EBU_ACCEN0_EN9_POS                                         RBA_REG_EBU_UL(9)
#define RBA_REG_EBU_ACCEN0_EN9_LEN                                         RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN10 (RW) */
#define RBA_REG_EBU_ACCEN0_EN10_POS                                        RBA_REG_EBU_UL(10)
#define RBA_REG_EBU_ACCEN0_EN10_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN11 (RW) */
#define RBA_REG_EBU_ACCEN0_EN11_POS                                        RBA_REG_EBU_UL(11)
#define RBA_REG_EBU_ACCEN0_EN11_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN12 (RW) */
#define RBA_REG_EBU_ACCEN0_EN12_POS                                        RBA_REG_EBU_UL(12)
#define RBA_REG_EBU_ACCEN0_EN12_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN13 (RW) */
#define RBA_REG_EBU_ACCEN0_EN13_POS                                        RBA_REG_EBU_UL(13)
#define RBA_REG_EBU_ACCEN0_EN13_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN14 (RW) */
#define RBA_REG_EBU_ACCEN0_EN14_POS                                        RBA_REG_EBU_UL(14)
#define RBA_REG_EBU_ACCEN0_EN14_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN15 (RW) */
#define RBA_REG_EBU_ACCEN0_EN15_POS                                        RBA_REG_EBU_UL(15)
#define RBA_REG_EBU_ACCEN0_EN15_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN16 (RW) */
#define RBA_REG_EBU_ACCEN0_EN16_POS                                        RBA_REG_EBU_UL(16)
#define RBA_REG_EBU_ACCEN0_EN16_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN17 (RW) */
#define RBA_REG_EBU_ACCEN0_EN17_POS                                        RBA_REG_EBU_UL(17)
#define RBA_REG_EBU_ACCEN0_EN17_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN18 (RW) */
#define RBA_REG_EBU_ACCEN0_EN18_POS                                        RBA_REG_EBU_UL(18)
#define RBA_REG_EBU_ACCEN0_EN18_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN19 (RW) */
#define RBA_REG_EBU_ACCEN0_EN19_POS                                        RBA_REG_EBU_UL(19)
#define RBA_REG_EBU_ACCEN0_EN19_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN20 (RW) */
#define RBA_REG_EBU_ACCEN0_EN20_POS                                        RBA_REG_EBU_UL(20)
#define RBA_REG_EBU_ACCEN0_EN20_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN21 (RW) */
#define RBA_REG_EBU_ACCEN0_EN21_POS                                        RBA_REG_EBU_UL(21)
#define RBA_REG_EBU_ACCEN0_EN21_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN22 (RW) */
#define RBA_REG_EBU_ACCEN0_EN22_POS                                        RBA_REG_EBU_UL(22)
#define RBA_REG_EBU_ACCEN0_EN22_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN23 (RW) */
#define RBA_REG_EBU_ACCEN0_EN23_POS                                        RBA_REG_EBU_UL(23)
#define RBA_REG_EBU_ACCEN0_EN23_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN24 (RW) */
#define RBA_REG_EBU_ACCEN0_EN24_POS                                        RBA_REG_EBU_UL(24)
#define RBA_REG_EBU_ACCEN0_EN24_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN25 (RW) */
#define RBA_REG_EBU_ACCEN0_EN25_POS                                        RBA_REG_EBU_UL(25)
#define RBA_REG_EBU_ACCEN0_EN25_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN26 (RW) */
#define RBA_REG_EBU_ACCEN0_EN26_POS                                        RBA_REG_EBU_UL(26)
#define RBA_REG_EBU_ACCEN0_EN26_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN27 (RW) */
#define RBA_REG_EBU_ACCEN0_EN27_POS                                        RBA_REG_EBU_UL(27)
#define RBA_REG_EBU_ACCEN0_EN27_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN28 (RW) */
#define RBA_REG_EBU_ACCEN0_EN28_POS                                        RBA_REG_EBU_UL(28)
#define RBA_REG_EBU_ACCEN0_EN28_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN29 (RW) */
#define RBA_REG_EBU_ACCEN0_EN29_POS                                        RBA_REG_EBU_UL(29)
#define RBA_REG_EBU_ACCEN0_EN29_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN30 (RW) */
#define RBA_REG_EBU_ACCEN0_EN30_POS                                        RBA_REG_EBU_UL(30)
#define RBA_REG_EBU_ACCEN0_EN30_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN0_EN31 (RW) */
#define RBA_REG_EBU_ACCEN0_EN31_POS                                        RBA_REG_EBU_UL(31)
#define RBA_REG_EBU_ACCEN0_EN31_LEN                                        RBA_REG_EBU_UL(1)

/* RBA_REG_EBU_ACCEN1_RES (R) */
#define RBA_REG_EBU_ACCEN1_RES_POS                                         RBA_REG_EBU_UL(0)
#define RBA_REG_EBU_ACCEN1_RES_LEN                                         RBA_REG_EBU_UL(32)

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
