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

#ifndef RBA_STCU2_JDP_DEV2_C2_H
#define RBA_STCU2_JDP_DEV2_C2_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_STCU2_UL(x) x##UL

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module STCU2 on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 CTRL;
    volatile uint32 PCS;
    volatile uint32 PRPGL;
    volatile uint32 PRPGH;
    volatile uint32 MISREL;
    volatile uint32 MISREH;
    volatile uint32 MISRRL;
    volatile uint32 MISRRH;
    volatile uint32 MISRELSW;
    volatile uint32 MISREHSW;
    volatile uint32 MISRRLSW;
    volatile uint32 MISRRHSW;
    volatile uint32 RESERVED[4];
} rba_Reg_STCU2_Lb_tst;

typedef struct
{
    volatile uint32 CTRL;
} rba_Reg_STCU2_Mb_tst;

typedef struct
{
    volatile uint32 RUN;                                             //[0xFFF44000] : STCU2 Run Register
    volatile uint32 RUNSW;                                           //[0xFFF44004] : STCU2 Run Software Register
    volatile uint32 SKC;                                             //[0xFFF44008] : STCU2 SK Code Register
    volatile uint32 CFG;                                             //[0xFFF4400C] : STCU2 Configuration Register
    volatile uint32 PLL_CFG;                                         //[0xFFF44010] : STCU2 PLL Configuration Register
    volatile uint32 WDG;                                             //[0xFFF44014] : STCU2 Watchdog Register Granularity
    volatile uint32 INT_FLG;                                         //[0xFFF44018] : STCU2 Interrupt Flag Register
    volatile uint32 CRCE;                                            //[0xFFF4401C] : STCU2 CRC Expected Status Register
    volatile uint32 CRCR;                                            //[0xFFF44020] : STCU2 CRC Read Status Register
    volatile uint32 ERR_STAT;                                        //[0xFFF44024] : STCU2 Error Register
    volatile uint32 ERR_FM;                                          //[0xFFF44028] : STCU2 Error FM Register
    volatile uint32 LBS;                                             //[0xFFF4402C] : STCU2 Off-Line LBIST Status Register
    volatile uint32 LBE;                                             //[0xFFF44030] : STCU2 Off-Line LBIST End Flag Register
    volatile uint32 LBSSW;                                           //[0xFFF44034] : STCU2 On-Line LBIST Status Register
    volatile uint32 LBESW;                                           //[0xFFF44038] : STCU2 On-Line LBIST End Flag Register
    volatile uint32 LBRMSW;                                          //[0xFFF4403C] : STCU2 On-Line LBIST Reset Management
    volatile uint32 LBCFM;                                           //[0xFFF44040] : STCU2 LBIST Critical FM Register
    volatile uint32 MBSL;                                            //[0xFFF44044] : STCU2 Off-Line MBIST Status Low Register
    volatile uint32 MBSM;                                            //[0xFFF44048] : STCU2 Off-Line MBIST Status Medium Register
    volatile uint32 MBSH;                                            //[0xFFF4404C] : STCU2 Off-Line MBIST Status High Register
    volatile uint32 MBEL;                                            //[0xFFF44050] : STCU2 Off-Line MBIST End Flag Low Register
    volatile uint32 MBEM;                                            //[0xFFF44054] : STCU2 Off-Line MBIST End Flag Medium Register
    volatile uint32 MBEH;                                            //[0xFFF44058] : STCU2 Off-Line MBIST End Flag High Register
    volatile uint32 MBSLSW;                                          //[0xFFF4405C] : STCU2 On-Line MBIST Status Low Register
    volatile uint32 MBSMSW;                                          //[0xFFF44060] : STCU2 On-Line MBIST Status Medium Register
    volatile uint32 MBSHSW;                                          //[0xFFF44064] : STCU2 On-Line MBIST Status High Register
    volatile uint32 MBELSW;                                          //[0xFFF44068] : STCU2 On-Line MBIST End Flag Low Register
    volatile uint32 MBEMSW;                                          //[0xFFF4406C] : STCU2 On-Line MBIST End Flag Medium Register
    volatile uint32 MBEHSW;                                          //[0xFFF44070] : STCU2 On-Line MBIST End Flag High Register
    volatile uint32 MBCFML;                                          //[0xFFF44074] : STCU2 MBIST Critical FM Low Register
    volatile uint32 MBCFMM;                                          //[0xFFF44078] : STCU2 MBIST Critical FM Medium Register
    volatile uint32 MBCFMH;                                          //[0xFFF4407C] : STCU2 MBIST Critical FM High Register
    volatile uint32 RESERVED0[176];                                  //[0xFFF44080...0xFFF4433F] : reserved space
    rba_Reg_STCU2_Lb_tst           LB[16];
    volatile uint32 RESERVED1[64];                                   //[0xFFF44370...0xFFF44713] : reserved space
    rba_Reg_STCU2_Mb_tst           MB[96];
} rba_Reg_STCU2_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_STCU2_tst STCU2          RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_STCU2_RUN_RUN (RW) */
#define RBA_REG_STCU2_RUN_RUN_POS                                          RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_RUN_RUN_LEN                                          RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_RUN_LBPLLEN (RW) */
#define RBA_REG_STCU2_RUN_LBPLLEN_POS                                      RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_RUN_LBPLLEN_LEN                                      RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_RUN_MBPLLEN (RW) */
#define RBA_REG_STCU2_RUN_MBPLLEN_POS                                      RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_RUN_MBPLLEN_LEN                                      RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_RUN_BYP (RW) */
#define RBA_REG_STCU2_RUN_BYP_POS                                          RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_RUN_BYP_LEN                                          RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_RUNSW_RUNSW (RW) */
#define RBA_REG_STCU2_RUNSW_RUNSW_POS                                      RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_RUNSW_RUNSW_LEN                                      RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_RUNSW_RUNSW_ABORT (RW) */
#define RBA_REG_STCU2_RUNSW_RUNSW_ABORT_POS                                RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_RUNSW_RUNSW_ABORT_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_RUNSW_LBSWPLLEN (RW) */
#define RBA_REG_STCU2_RUNSW_LBSWPLLEN_POS                                  RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_RUNSW_LBSWPLLEN_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_RUNSW_MBSWPLLEN (RW) */
#define RBA_REG_STCU2_RUNSW_MBSWPLLEN_POS                                  RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_RUNSW_MBSWPLLEN_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_RUNSW_LBIE (RW) */
#define RBA_REG_STCU2_RUNSW_LBIE_POS                                       RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_RUNSW_LBIE_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_RUNSW_MBIE (RW) */
#define RBA_REG_STCU2_RUNSW_MBIE_POS                                       RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_RUNSW_MBIE_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_SKC_SKC (RW) */
#define RBA_REG_STCU2_SKC_SKC_POS                                          RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_SKC_SKC_LEN                                          RBA_REG_STCU2_UL(32)

/* RBA_REG_STCU2_CFG_CLK_CFG (RW) */
#define RBA_REG_STCU2_CFG_CLK_CFG_POS                                      RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_CFG_CLK_CFG_LEN                                      RBA_REG_STCU2_UL(3)

/* RBA_REG_STCU2_CFG_CHBRD (RW) */
#define RBA_REG_STCU2_CFG_CHBRD_POS                                        RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_CFG_CHBRD_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_CFG_PMOSEN (RW) */
#define RBA_REG_STCU2_CFG_PMOSEN_POS                                       RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_CFG_PMOSEN_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_CFG_CRCEN (RW) */
#define RBA_REG_STCU2_CFG_CRCEN_POS                                        RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_CFG_CRCEN_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_CFG_WRP (RW) */
#define RBA_REG_STCU2_CFG_WRP_POS                                          RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_CFG_WRP_LEN                                          RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_CFG_LB_DELAY (RW) */
#define RBA_REG_STCU2_CFG_LB_DELAY_POS                                     RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_CFG_LB_DELAY_LEN                                     RBA_REG_STCU2_UL(8)

/* RBA_REG_STCU2_CFG_PTR (RW) */
#define RBA_REG_STCU2_CFG_PTR_POS                                          RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_CFG_PTR_LEN                                          RBA_REG_STCU2_UL(7)

/* RBA_REG_STCU2_PLL_CFG_PLLLDF (RW) */
#define RBA_REG_STCU2_PLL_CFG_PLLLDF_POS                                   RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_PLL_CFG_PLLLDF_LEN                                   RBA_REG_STCU2_UL(7)

/* RBA_REG_STCU2_PLL_CFG_PLLIDF (RW) */
#define RBA_REG_STCU2_PLL_CFG_PLLIDF_POS                                   RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_PLL_CFG_PLLIDF_LEN                                   RBA_REG_STCU2_UL(3)

/* RBA_REG_STCU2_PLL_CFG_PLLODF (RW) */
#define RBA_REG_STCU2_PLL_CFG_PLLODF_POS                                   RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_PLL_CFG_PLLODF_LEN                                   RBA_REG_STCU2_UL(6)

/* RBA_REG_STCU2_WDG_WDGEOC (RW) */
#define RBA_REG_STCU2_WDG_WDGEOC_POS                                       RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_WDG_WDGEOC_LEN                                       RBA_REG_STCU2_UL(32)

/* RBA_REG_STCU2_INT_FLG_LBIFLG (RW) */
#define RBA_REG_STCU2_INT_FLG_LBIFLG_POS                                   RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_INT_FLG_LBIFLG_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_INT_FLG_MBIFLG (RW) */
#define RBA_REG_STCU2_INT_FLG_MBIFLG_POS                                   RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_INT_FLG_MBIFLG_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_CRCE_CRCE (RW) */
#define RBA_REG_STCU2_CRCE_CRCE_POS                                        RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_CRCE_CRCE_LEN                                        RBA_REG_STCU2_UL(32)

/* RBA_REG_STCU2_CRCR_CRCR (RW) */
#define RBA_REG_STCU2_CRCR_CRCR_POS                                        RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_CRCR_CRCR_LEN                                        RBA_REG_STCU2_UL(32)

/* RBA_REG_STCU2_ERR_STAT_INVP (RW) */
#define RBA_REG_STCU2_ERR_STAT_INVP_POS                                    RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_ERR_STAT_INVP_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_ENGE (RW) */
#define RBA_REG_STCU2_ERR_STAT_ENGE_POS                                    RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_ERR_STAT_ENGE_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_CRCS (RW) */
#define RBA_REG_STCU2_ERR_STAT_CRCS_POS                                    RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_ERR_STAT_CRCS_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_WDTO (RW) */
#define RBA_REG_STCU2_ERR_STAT_WDTO_POS                                    RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_ERR_STAT_WDTO_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_LOCKE (RW) */
#define RBA_REG_STCU2_ERR_STAT_LOCKE_POS                                   RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_ERR_STAT_LOCKE_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_NCFSF (RW) */
#define RBA_REG_STCU2_ERR_STAT_NCFSF_POS                                   RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_ERR_STAT_NCFSF_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_CFSF (RW) */
#define RBA_REG_STCU2_ERR_STAT_CFSF_POS                                    RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_ERR_STAT_CFSF_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_INVPSW (RW) */
#define RBA_REG_STCU2_ERR_STAT_INVPSW_POS                                  RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_ERR_STAT_INVPSW_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_ENGESW (RW) */
#define RBA_REG_STCU2_ERR_STAT_ENGESW_POS                                  RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_ERR_STAT_ENGESW_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_CRCSSW (RW) */
#define RBA_REG_STCU2_ERR_STAT_CRCSSW_POS                                  RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_ERR_STAT_CRCSSW_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_WDTOSW (RW) */
#define RBA_REG_STCU2_ERR_STAT_WDTOSW_POS                                  RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_ERR_STAT_WDTOSW_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_LOCKESW (RW) */
#define RBA_REG_STCU2_ERR_STAT_LOCKESW_POS                                 RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_ERR_STAT_LOCKESW_LEN                                 RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_ABORTSW (RW) */
#define RBA_REG_STCU2_ERR_STAT_ABORTSW_POS                                 RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_ERR_STAT_ABORTSW_LEN                                 RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_ABORTHW (RW) */
#define RBA_REG_STCU2_ERR_STAT_ABORTHW_POS                                 RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_ERR_STAT_ABORTHW_LEN                                 RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_FM_INVPCFM (RW) */
#define RBA_REG_STCU2_ERR_FM_INVPCFM_POS                                   RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_ERR_FM_INVPCFM_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_FM_ENGECFM (RW) */
#define RBA_REG_STCU2_ERR_FM_ENGECFM_POS                                   RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_ERR_FM_ENGECFM_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_FM_CRCSFM (RW) */
#define RBA_REG_STCU2_ERR_FM_CRCSFM_POS                                    RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_ERR_FM_CRCSFM_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_FM_WDTOCFM (RW) */
#define RBA_REG_STCU2_ERR_FM_WDTOCFM_POS                                   RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_ERR_FM_WDTOCFM_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_FM_LOCKECFM (RW) */
#define RBA_REG_STCU2_ERR_FM_LOCKECFM_POS                                  RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_ERR_FM_LOCKECFM_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS0 (RW) */
#define RBA_REG_STCU2_LBS_LBS0_POS                                         RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LBS_LBS0_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS1 (RW) */
#define RBA_REG_STCU2_LBS_LBS1_POS                                         RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_LBS_LBS1_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS2 (RW) */
#define RBA_REG_STCU2_LBS_LBS2_POS                                         RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_LBS_LBS2_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS3 (RW) */
#define RBA_REG_STCU2_LBS_LBS3_POS                                         RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_LBS_LBS3_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS4 (RW) */
#define RBA_REG_STCU2_LBS_LBS4_POS                                         RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_LBS_LBS4_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS5 (RW) */
#define RBA_REG_STCU2_LBS_LBS5_POS                                         RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_LBS_LBS5_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS6 (RW) */
#define RBA_REG_STCU2_LBS_LBS6_POS                                         RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_LBS_LBS6_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS7 (RW) */
#define RBA_REG_STCU2_LBS_LBS7_POS                                         RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_LBS_LBS7_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS8 (RW) */
#define RBA_REG_STCU2_LBS_LBS8_POS                                         RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_LBS_LBS8_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS9 (RW) */
#define RBA_REG_STCU2_LBS_LBS9_POS                                         RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_LBS_LBS9_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS10 (RW) */
#define RBA_REG_STCU2_LBS_LBS10_POS                                        RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_LBS_LBS10_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS11 (RW) */
#define RBA_REG_STCU2_LBS_LBS11_POS                                        RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_LBS_LBS11_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS12 (RW) */
#define RBA_REG_STCU2_LBS_LBS12_POS                                        RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_LBS_LBS12_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS13 (RW) */
#define RBA_REG_STCU2_LBS_LBS13_POS                                        RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_LBS_LBS13_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS14 (RW) */
#define RBA_REG_STCU2_LBS_LBS14_POS                                        RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_LBS_LBS14_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS15 (RW) */
#define RBA_REG_STCU2_LBS_LBS15_POS                                        RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_LBS_LBS15_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE0 (RW) */
#define RBA_REG_STCU2_LBE_LBE0_POS                                         RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LBE_LBE0_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE1 (RW) */
#define RBA_REG_STCU2_LBE_LBE1_POS                                         RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_LBE_LBE1_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE2 (RW) */
#define RBA_REG_STCU2_LBE_LBE2_POS                                         RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_LBE_LBE2_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE3 (RW) */
#define RBA_REG_STCU2_LBE_LBE3_POS                                         RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_LBE_LBE3_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE4 (RW) */
#define RBA_REG_STCU2_LBE_LBE4_POS                                         RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_LBE_LBE4_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE5 (RW) */
#define RBA_REG_STCU2_LBE_LBE5_POS                                         RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_LBE_LBE5_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE6 (RW) */
#define RBA_REG_STCU2_LBE_LBE6_POS                                         RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_LBE_LBE6_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE7 (RW) */
#define RBA_REG_STCU2_LBE_LBE7_POS                                         RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_LBE_LBE7_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE8 (RW) */
#define RBA_REG_STCU2_LBE_LBE8_POS                                         RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_LBE_LBE8_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE9 (RW) */
#define RBA_REG_STCU2_LBE_LBE9_POS                                         RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_LBE_LBE9_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE10 (RW) */
#define RBA_REG_STCU2_LBE_LBE10_POS                                        RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_LBE_LBE10_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE11 (RW) */
#define RBA_REG_STCU2_LBE_LBE11_POS                                        RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_LBE_LBE11_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE12 (RW) */
#define RBA_REG_STCU2_LBE_LBE12_POS                                        RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_LBE_LBE12_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE13 (RW) */
#define RBA_REG_STCU2_LBE_LBE13_POS                                        RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_LBE_LBE13_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE14 (RW) */
#define RBA_REG_STCU2_LBE_LBE14_POS                                        RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_LBE_LBE14_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE15 (RW) */
#define RBA_REG_STCU2_LBE_LBE15_POS                                        RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_LBE_LBE15_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW0 (RW) */
#define RBA_REG_STCU2_LBSSW_LBSSW0_POS                                     RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LBSSW_LBSSW0_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW1 (RW) */
#define RBA_REG_STCU2_LBSSW_LBSSW1_POS                                     RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_LBSSW_LBSSW1_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW2 (RW) */
#define RBA_REG_STCU2_LBSSW_LBSSW2_POS                                     RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_LBSSW_LBSSW2_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW3 (RW) */
#define RBA_REG_STCU2_LBSSW_LBSSW3_POS                                     RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_LBSSW_LBSSW3_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW4 (RW) */
#define RBA_REG_STCU2_LBSSW_LBSSW4_POS                                     RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_LBSSW_LBSSW4_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW5 (RW) */
#define RBA_REG_STCU2_LBSSW_LBSSW5_POS                                     RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_LBSSW_LBSSW5_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW6 (RW) */
#define RBA_REG_STCU2_LBSSW_LBSSW6_POS                                     RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_LBSSW_LBSSW6_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW7 (RW) */
#define RBA_REG_STCU2_LBSSW_LBSSW7_POS                                     RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_LBSSW_LBSSW7_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW8 (RW) */
#define RBA_REG_STCU2_LBSSW_LBSSW8_POS                                     RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_LBSSW_LBSSW8_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW9 (RW) */
#define RBA_REG_STCU2_LBSSW_LBSSW9_POS                                     RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_LBSSW_LBSSW9_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW10 (RW) */
#define RBA_REG_STCU2_LBSSW_LBSSW10_POS                                    RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_LBSSW_LBSSW10_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW11 (RW) */
#define RBA_REG_STCU2_LBSSW_LBSSW11_POS                                    RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_LBSSW_LBSSW11_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW12 (RW) */
#define RBA_REG_STCU2_LBSSW_LBSSW12_POS                                    RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_LBSSW_LBSSW12_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW13 (RW) */
#define RBA_REG_STCU2_LBSSW_LBSSW13_POS                                    RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_LBSSW_LBSSW13_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW14 (RW) */
#define RBA_REG_STCU2_LBSSW_LBSSW14_POS                                    RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_LBSSW_LBSSW14_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW15 (RW) */
#define RBA_REG_STCU2_LBSSW_LBSSW15_POS                                    RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_LBSSW_LBSSW15_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW0 (RW) */
#define RBA_REG_STCU2_LBESW_LBESW0_POS                                     RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LBESW_LBESW0_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW1 (RW) */
#define RBA_REG_STCU2_LBESW_LBESW1_POS                                     RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_LBESW_LBESW1_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW2 (RW) */
#define RBA_REG_STCU2_LBESW_LBESW2_POS                                     RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_LBESW_LBESW2_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW3 (RW) */
#define RBA_REG_STCU2_LBESW_LBESW3_POS                                     RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_LBESW_LBESW3_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW4 (RW) */
#define RBA_REG_STCU2_LBESW_LBESW4_POS                                     RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_LBESW_LBESW4_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW5 (RW) */
#define RBA_REG_STCU2_LBESW_LBESW5_POS                                     RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_LBESW_LBESW5_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW6 (RW) */
#define RBA_REG_STCU2_LBESW_LBESW6_POS                                     RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_LBESW_LBESW6_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW7 (RW) */
#define RBA_REG_STCU2_LBESW_LBESW7_POS                                     RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_LBESW_LBESW7_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW8 (RW) */
#define RBA_REG_STCU2_LBESW_LBESW8_POS                                     RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_LBESW_LBESW8_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW9 (RW) */
#define RBA_REG_STCU2_LBESW_LBESW9_POS                                     RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_LBESW_LBESW9_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW10 (RW) */
#define RBA_REG_STCU2_LBESW_LBESW10_POS                                    RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_LBESW_LBESW10_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW11 (RW) */
#define RBA_REG_STCU2_LBESW_LBESW11_POS                                    RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_LBESW_LBESW11_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW12 (RW) */
#define RBA_REG_STCU2_LBESW_LBESW12_POS                                    RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_LBESW_LBESW12_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW13 (RW) */
#define RBA_REG_STCU2_LBESW_LBESW13_POS                                    RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_LBESW_LBESW13_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW14 (RW) */
#define RBA_REG_STCU2_LBESW_LBESW14_POS                                    RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_LBESW_LBESW14_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW15 (RW) */
#define RBA_REG_STCU2_LBESW_LBESW15_POS                                    RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_LBESW_LBESW15_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBRMSW_LBRMSW0 (RW) */
#define RBA_REG_STCU2_LBRMSW_LBRMSW0_POS                                   RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LBRMSW_LBRMSW0_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBRMSW_LBRMSW1 (RW) */
#define RBA_REG_STCU2_LBRMSW_LBRMSW1_POS                                   RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_LBRMSW_LBRMSW1_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBRMSW_LBRMSW2 (RW) */
#define RBA_REG_STCU2_LBRMSW_LBRMSW2_POS                                   RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_LBRMSW_LBRMSW2_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBRMSW_LBRMSW3 (RW) */
#define RBA_REG_STCU2_LBRMSW_LBRMSW3_POS                                   RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_LBRMSW_LBRMSW3_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBRMSW_LBRMSW4 (RW) */
#define RBA_REG_STCU2_LBRMSW_LBRMSW4_POS                                   RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_LBRMSW_LBRMSW4_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBRMSW_LBRMSW5 (RW) */
#define RBA_REG_STCU2_LBRMSW_LBRMSW5_POS                                   RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_LBRMSW_LBRMSW5_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBRMSW_LBRMSW6 (RW) */
#define RBA_REG_STCU2_LBRMSW_LBRMSW6_POS                                   RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_LBRMSW_LBRMSW6_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBRMSW_LBRMSW7 (RW) */
#define RBA_REG_STCU2_LBRMSW_LBRMSW7_POS                                   RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_LBRMSW_LBRMSW7_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBRMSW_LBRMSW8 (RW) */
#define RBA_REG_STCU2_LBRMSW_LBRMSW8_POS                                   RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_LBRMSW_LBRMSW8_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBRMSW_LBRMSW9 (RW) */
#define RBA_REG_STCU2_LBRMSW_LBRMSW9_POS                                   RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_LBRMSW_LBRMSW9_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBRMSW_LBRMSW10 (RW) */
#define RBA_REG_STCU2_LBRMSW_LBRMSW10_POS                                  RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_LBRMSW_LBRMSW10_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBRMSW_LBRMSW11 (RW) */
#define RBA_REG_STCU2_LBRMSW_LBRMSW11_POS                                  RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_LBRMSW_LBRMSW11_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBRMSW_LBRMSW12 (RW) */
#define RBA_REG_STCU2_LBRMSW_LBRMSW12_POS                                  RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_LBRMSW_LBRMSW12_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBRMSW_LBRMSW13 (RW) */
#define RBA_REG_STCU2_LBRMSW_LBRMSW13_POS                                  RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_LBRMSW_LBRMSW13_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBRMSW_LBRMSW14 (RW) */
#define RBA_REG_STCU2_LBRMSW_LBRMSW14_POS                                  RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_LBRMSW_LBRMSW14_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBRMSW_LBRMSW15 (RW) */
#define RBA_REG_STCU2_LBRMSW_LBRMSW15_POS                                  RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_LBRMSW_LBRMSW15_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBCFM_LBCFM0 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM0_POS                                     RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LBCFM_LBCFM0_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBCFM_LBCFM1 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM1_POS                                     RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_LBCFM_LBCFM1_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBCFM_LBCFM2 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM2_POS                                     RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_LBCFM_LBCFM2_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBCFM_LBCFM3 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM3_POS                                     RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_LBCFM_LBCFM3_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBCFM_LBCFM4 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM4_POS                                     RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_LBCFM_LBCFM4_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBCFM_LBCFM5 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM5_POS                                     RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_LBCFM_LBCFM5_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBCFM_LBCFM6 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM6_POS                                     RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_LBCFM_LBCFM6_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBCFM_LBCFM7 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM7_POS                                     RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_LBCFM_LBCFM7_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBCFM_LBCFM8 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM8_POS                                     RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_LBCFM_LBCFM8_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBCFM_LBCFM9 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM9_POS                                     RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_LBCFM_LBCFM9_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBCFM_LBCFM10 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM10_POS                                    RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_LBCFM_LBCFM10_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBCFM_LBCFM11 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM11_POS                                    RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_LBCFM_LBCFM11_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBCFM_LBCFM12 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM12_POS                                    RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_LBCFM_LBCFM12_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBCFM_LBCFM13 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM13_POS                                    RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_LBCFM_LBCFM13_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBCFM_LBCFM14 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM14_POS                                    RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_LBCFM_LBCFM14_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBCFM_LBCFM15 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM15_POS                                    RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_LBCFM_LBCFM15_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS0 (RW) */
#define RBA_REG_STCU2_MBSL_MBS0_POS                                        RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBSL_MBS0_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS1 (RW) */
#define RBA_REG_STCU2_MBSL_MBS1_POS                                        RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBSL_MBS1_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS2 (RW) */
#define RBA_REG_STCU2_MBSL_MBS2_POS                                        RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBSL_MBS2_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS3 (RW) */
#define RBA_REG_STCU2_MBSL_MBS3_POS                                        RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBSL_MBS3_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS4 (RW) */
#define RBA_REG_STCU2_MBSL_MBS4_POS                                        RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBSL_MBS4_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS5 (RW) */
#define RBA_REG_STCU2_MBSL_MBS5_POS                                        RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBSL_MBS5_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS6 (RW) */
#define RBA_REG_STCU2_MBSL_MBS6_POS                                        RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBSL_MBS6_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS7 (RW) */
#define RBA_REG_STCU2_MBSL_MBS7_POS                                        RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBSL_MBS7_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS8 (RW) */
#define RBA_REG_STCU2_MBSL_MBS8_POS                                        RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBSL_MBS8_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS9 (RW) */
#define RBA_REG_STCU2_MBSL_MBS9_POS                                        RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBSL_MBS9_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS10 (RW) */
#define RBA_REG_STCU2_MBSL_MBS10_POS                                       RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBSL_MBS10_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS11 (RW) */
#define RBA_REG_STCU2_MBSL_MBS11_POS                                       RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBSL_MBS11_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS12 (RW) */
#define RBA_REG_STCU2_MBSL_MBS12_POS                                       RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBSL_MBS12_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS13 (RW) */
#define RBA_REG_STCU2_MBSL_MBS13_POS                                       RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBSL_MBS13_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS14 (RW) */
#define RBA_REG_STCU2_MBSL_MBS14_POS                                       RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBSL_MBS14_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS15 (RW) */
#define RBA_REG_STCU2_MBSL_MBS15_POS                                       RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBSL_MBS15_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS16 (RW) */
#define RBA_REG_STCU2_MBSL_MBS16_POS                                       RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBSL_MBS16_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS17 (RW) */
#define RBA_REG_STCU2_MBSL_MBS17_POS                                       RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBSL_MBS17_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS18 (RW) */
#define RBA_REG_STCU2_MBSL_MBS18_POS                                       RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBSL_MBS18_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS19 (RW) */
#define RBA_REG_STCU2_MBSL_MBS19_POS                                       RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBSL_MBS19_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS20 (RW) */
#define RBA_REG_STCU2_MBSL_MBS20_POS                                       RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBSL_MBS20_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS21 (RW) */
#define RBA_REG_STCU2_MBSL_MBS21_POS                                       RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBSL_MBS21_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS22 (RW) */
#define RBA_REG_STCU2_MBSL_MBS22_POS                                       RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBSL_MBS22_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS23 (RW) */
#define RBA_REG_STCU2_MBSL_MBS23_POS                                       RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBSL_MBS23_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS24 (RW) */
#define RBA_REG_STCU2_MBSL_MBS24_POS                                       RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBSL_MBS24_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS25 (RW) */
#define RBA_REG_STCU2_MBSL_MBS25_POS                                       RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBSL_MBS25_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS26 (RW) */
#define RBA_REG_STCU2_MBSL_MBS26_POS                                       RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBSL_MBS26_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS27 (RW) */
#define RBA_REG_STCU2_MBSL_MBS27_POS                                       RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBSL_MBS27_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS28 (RW) */
#define RBA_REG_STCU2_MBSL_MBS28_POS                                       RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBSL_MBS28_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS29 (RW) */
#define RBA_REG_STCU2_MBSL_MBS29_POS                                       RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBSL_MBS29_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS30 (RW) */
#define RBA_REG_STCU2_MBSL_MBS30_POS                                       RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBSL_MBS30_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS31 (RW) */
#define RBA_REG_STCU2_MBSL_MBS31_POS                                       RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBSL_MBS31_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS32 (RW) */
#define RBA_REG_STCU2_MBSM_MBS32_POS                                       RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBSM_MBS32_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS33 (RW) */
#define RBA_REG_STCU2_MBSM_MBS33_POS                                       RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBSM_MBS33_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS34 (RW) */
#define RBA_REG_STCU2_MBSM_MBS34_POS                                       RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBSM_MBS34_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS35 (RW) */
#define RBA_REG_STCU2_MBSM_MBS35_POS                                       RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBSM_MBS35_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS36 (RW) */
#define RBA_REG_STCU2_MBSM_MBS36_POS                                       RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBSM_MBS36_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS37 (RW) */
#define RBA_REG_STCU2_MBSM_MBS37_POS                                       RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBSM_MBS37_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS38 (RW) */
#define RBA_REG_STCU2_MBSM_MBS38_POS                                       RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBSM_MBS38_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS39 (RW) */
#define RBA_REG_STCU2_MBSM_MBS39_POS                                       RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBSM_MBS39_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS40 (RW) */
#define RBA_REG_STCU2_MBSM_MBS40_POS                                       RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBSM_MBS40_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS41 (RW) */
#define RBA_REG_STCU2_MBSM_MBS41_POS                                       RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBSM_MBS41_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS42 (RW) */
#define RBA_REG_STCU2_MBSM_MBS42_POS                                       RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBSM_MBS42_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS43 (RW) */
#define RBA_REG_STCU2_MBSM_MBS43_POS                                       RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBSM_MBS43_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS44 (RW) */
#define RBA_REG_STCU2_MBSM_MBS44_POS                                       RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBSM_MBS44_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS45 (RW) */
#define RBA_REG_STCU2_MBSM_MBS45_POS                                       RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBSM_MBS45_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS46 (RW) */
#define RBA_REG_STCU2_MBSM_MBS46_POS                                       RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBSM_MBS46_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS47 (RW) */
#define RBA_REG_STCU2_MBSM_MBS47_POS                                       RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBSM_MBS47_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS48 (RW) */
#define RBA_REG_STCU2_MBSM_MBS48_POS                                       RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBSM_MBS48_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS49 (RW) */
#define RBA_REG_STCU2_MBSM_MBS49_POS                                       RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBSM_MBS49_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS50 (RW) */
#define RBA_REG_STCU2_MBSM_MBS50_POS                                       RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBSM_MBS50_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS51 (RW) */
#define RBA_REG_STCU2_MBSM_MBS51_POS                                       RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBSM_MBS51_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS52 (RW) */
#define RBA_REG_STCU2_MBSM_MBS52_POS                                       RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBSM_MBS52_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS53 (RW) */
#define RBA_REG_STCU2_MBSM_MBS53_POS                                       RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBSM_MBS53_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS54 (RW) */
#define RBA_REG_STCU2_MBSM_MBS54_POS                                       RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBSM_MBS54_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS55 (RW) */
#define RBA_REG_STCU2_MBSM_MBS55_POS                                       RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBSM_MBS55_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS56 (RW) */
#define RBA_REG_STCU2_MBSM_MBS56_POS                                       RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBSM_MBS56_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS57 (RW) */
#define RBA_REG_STCU2_MBSM_MBS57_POS                                       RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBSM_MBS57_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS58 (RW) */
#define RBA_REG_STCU2_MBSM_MBS58_POS                                       RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBSM_MBS58_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS59 (RW) */
#define RBA_REG_STCU2_MBSM_MBS59_POS                                       RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBSM_MBS59_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS60 (RW) */
#define RBA_REG_STCU2_MBSM_MBS60_POS                                       RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBSM_MBS60_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS61 (RW) */
#define RBA_REG_STCU2_MBSM_MBS61_POS                                       RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBSM_MBS61_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS62 (RW) */
#define RBA_REG_STCU2_MBSM_MBS62_POS                                       RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBSM_MBS62_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS63 (RW) */
#define RBA_REG_STCU2_MBSM_MBS63_POS                                       RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBSM_MBS63_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS64 (RW) */
#define RBA_REG_STCU2_MBSH_MBS64_POS                                       RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBSH_MBS64_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS65 (RW) */
#define RBA_REG_STCU2_MBSH_MBS65_POS                                       RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBSH_MBS65_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS66 (RW) */
#define RBA_REG_STCU2_MBSH_MBS66_POS                                       RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBSH_MBS66_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS67 (RW) */
#define RBA_REG_STCU2_MBSH_MBS67_POS                                       RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBSH_MBS67_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS68 (RW) */
#define RBA_REG_STCU2_MBSH_MBS68_POS                                       RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBSH_MBS68_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS69 (RW) */
#define RBA_REG_STCU2_MBSH_MBS69_POS                                       RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBSH_MBS69_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS70 (RW) */
#define RBA_REG_STCU2_MBSH_MBS70_POS                                       RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBSH_MBS70_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS71 (RW) */
#define RBA_REG_STCU2_MBSH_MBS71_POS                                       RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBSH_MBS71_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS72 (RW) */
#define RBA_REG_STCU2_MBSH_MBS72_POS                                       RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBSH_MBS72_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS73 (RW) */
#define RBA_REG_STCU2_MBSH_MBS73_POS                                       RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBSH_MBS73_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS74 (RW) */
#define RBA_REG_STCU2_MBSH_MBS74_POS                                       RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBSH_MBS74_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS75 (RW) */
#define RBA_REG_STCU2_MBSH_MBS75_POS                                       RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBSH_MBS75_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS76 (RW) */
#define RBA_REG_STCU2_MBSH_MBS76_POS                                       RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBSH_MBS76_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS77 (RW) */
#define RBA_REG_STCU2_MBSH_MBS77_POS                                       RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBSH_MBS77_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS78 (RW) */
#define RBA_REG_STCU2_MBSH_MBS78_POS                                       RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBSH_MBS78_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS79 (RW) */
#define RBA_REG_STCU2_MBSH_MBS79_POS                                       RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBSH_MBS79_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS80 (RW) */
#define RBA_REG_STCU2_MBSH_MBS80_POS                                       RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBSH_MBS80_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS81 (RW) */
#define RBA_REG_STCU2_MBSH_MBS81_POS                                       RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBSH_MBS81_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS82 (RW) */
#define RBA_REG_STCU2_MBSH_MBS82_POS                                       RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBSH_MBS82_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS83 (RW) */
#define RBA_REG_STCU2_MBSH_MBS83_POS                                       RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBSH_MBS83_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS84 (RW) */
#define RBA_REG_STCU2_MBSH_MBS84_POS                                       RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBSH_MBS84_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS85 (RW) */
#define RBA_REG_STCU2_MBSH_MBS85_POS                                       RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBSH_MBS85_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS86 (RW) */
#define RBA_REG_STCU2_MBSH_MBS86_POS                                       RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBSH_MBS86_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS87 (RW) */
#define RBA_REG_STCU2_MBSH_MBS87_POS                                       RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBSH_MBS87_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS88 (RW) */
#define RBA_REG_STCU2_MBSH_MBS88_POS                                       RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBSH_MBS88_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS89 (RW) */
#define RBA_REG_STCU2_MBSH_MBS89_POS                                       RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBSH_MBS89_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS90 (RW) */
#define RBA_REG_STCU2_MBSH_MBS90_POS                                       RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBSH_MBS90_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS91 (RW) */
#define RBA_REG_STCU2_MBSH_MBS91_POS                                       RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBSH_MBS91_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS92 (RW) */
#define RBA_REG_STCU2_MBSH_MBS92_POS                                       RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBSH_MBS92_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS93 (RW) */
#define RBA_REG_STCU2_MBSH_MBS93_POS                                       RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBSH_MBS93_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS94 (RW) */
#define RBA_REG_STCU2_MBSH_MBS94_POS                                       RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBSH_MBS94_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS95 (RW) */
#define RBA_REG_STCU2_MBSH_MBS95_POS                                       RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBSH_MBS95_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE0 (RW) */
#define RBA_REG_STCU2_MBEL_MBE0_POS                                        RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBEL_MBE0_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE1 (RW) */
#define RBA_REG_STCU2_MBEL_MBE1_POS                                        RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBEL_MBE1_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE2 (RW) */
#define RBA_REG_STCU2_MBEL_MBE2_POS                                        RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBEL_MBE2_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE3 (RW) */
#define RBA_REG_STCU2_MBEL_MBE3_POS                                        RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBEL_MBE3_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE4 (RW) */
#define RBA_REG_STCU2_MBEL_MBE4_POS                                        RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBEL_MBE4_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE5 (RW) */
#define RBA_REG_STCU2_MBEL_MBE5_POS                                        RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBEL_MBE5_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE6 (RW) */
#define RBA_REG_STCU2_MBEL_MBE6_POS                                        RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBEL_MBE6_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE7 (RW) */
#define RBA_REG_STCU2_MBEL_MBE7_POS                                        RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBEL_MBE7_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE8 (RW) */
#define RBA_REG_STCU2_MBEL_MBE8_POS                                        RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBEL_MBE8_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE9 (RW) */
#define RBA_REG_STCU2_MBEL_MBE9_POS                                        RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBEL_MBE9_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE10 (RW) */
#define RBA_REG_STCU2_MBEL_MBE10_POS                                       RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBEL_MBE10_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE11 (RW) */
#define RBA_REG_STCU2_MBEL_MBE11_POS                                       RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBEL_MBE11_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE12 (RW) */
#define RBA_REG_STCU2_MBEL_MBE12_POS                                       RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBEL_MBE12_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE13 (RW) */
#define RBA_REG_STCU2_MBEL_MBE13_POS                                       RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBEL_MBE13_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE14 (RW) */
#define RBA_REG_STCU2_MBEL_MBE14_POS                                       RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBEL_MBE14_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE15 (RW) */
#define RBA_REG_STCU2_MBEL_MBE15_POS                                       RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBEL_MBE15_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE16 (RW) */
#define RBA_REG_STCU2_MBEL_MBE16_POS                                       RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBEL_MBE16_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE17 (RW) */
#define RBA_REG_STCU2_MBEL_MBE17_POS                                       RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBEL_MBE17_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE18 (RW) */
#define RBA_REG_STCU2_MBEL_MBE18_POS                                       RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBEL_MBE18_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE19 (RW) */
#define RBA_REG_STCU2_MBEL_MBE19_POS                                       RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBEL_MBE19_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE20 (RW) */
#define RBA_REG_STCU2_MBEL_MBE20_POS                                       RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBEL_MBE20_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE21 (RW) */
#define RBA_REG_STCU2_MBEL_MBE21_POS                                       RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBEL_MBE21_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE22 (RW) */
#define RBA_REG_STCU2_MBEL_MBE22_POS                                       RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBEL_MBE22_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE23 (RW) */
#define RBA_REG_STCU2_MBEL_MBE23_POS                                       RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBEL_MBE23_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE24 (RW) */
#define RBA_REG_STCU2_MBEL_MBE24_POS                                       RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBEL_MBE24_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE25 (RW) */
#define RBA_REG_STCU2_MBEL_MBE25_POS                                       RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBEL_MBE25_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE26 (RW) */
#define RBA_REG_STCU2_MBEL_MBE26_POS                                       RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBEL_MBE26_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE27 (RW) */
#define RBA_REG_STCU2_MBEL_MBE27_POS                                       RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBEL_MBE27_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE28 (RW) */
#define RBA_REG_STCU2_MBEL_MBE28_POS                                       RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBEL_MBE28_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE29 (RW) */
#define RBA_REG_STCU2_MBEL_MBE29_POS                                       RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBEL_MBE29_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE30 (RW) */
#define RBA_REG_STCU2_MBEL_MBE30_POS                                       RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBEL_MBE30_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE31 (RW) */
#define RBA_REG_STCU2_MBEL_MBE31_POS                                       RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBEL_MBE31_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE32 (RW) */
#define RBA_REG_STCU2_MBEM_MBE32_POS                                       RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBEM_MBE32_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE33 (RW) */
#define RBA_REG_STCU2_MBEM_MBE33_POS                                       RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBEM_MBE33_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE34 (RW) */
#define RBA_REG_STCU2_MBEM_MBE34_POS                                       RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBEM_MBE34_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE35 (RW) */
#define RBA_REG_STCU2_MBEM_MBE35_POS                                       RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBEM_MBE35_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE36 (RW) */
#define RBA_REG_STCU2_MBEM_MBE36_POS                                       RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBEM_MBE36_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE37 (RW) */
#define RBA_REG_STCU2_MBEM_MBE37_POS                                       RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBEM_MBE37_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE38 (RW) */
#define RBA_REG_STCU2_MBEM_MBE38_POS                                       RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBEM_MBE38_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE39 (RW) */
#define RBA_REG_STCU2_MBEM_MBE39_POS                                       RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBEM_MBE39_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE40 (RW) */
#define RBA_REG_STCU2_MBEM_MBE40_POS                                       RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBEM_MBE40_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE41 (RW) */
#define RBA_REG_STCU2_MBEM_MBE41_POS                                       RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBEM_MBE41_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE42 (RW) */
#define RBA_REG_STCU2_MBEM_MBE42_POS                                       RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBEM_MBE42_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE43 (RW) */
#define RBA_REG_STCU2_MBEM_MBE43_POS                                       RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBEM_MBE43_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE44 (RW) */
#define RBA_REG_STCU2_MBEM_MBE44_POS                                       RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBEM_MBE44_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE45 (RW) */
#define RBA_REG_STCU2_MBEM_MBE45_POS                                       RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBEM_MBE45_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE46 (RW) */
#define RBA_REG_STCU2_MBEM_MBE46_POS                                       RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBEM_MBE46_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE47 (RW) */
#define RBA_REG_STCU2_MBEM_MBE47_POS                                       RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBEM_MBE47_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE48 (RW) */
#define RBA_REG_STCU2_MBEM_MBE48_POS                                       RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBEM_MBE48_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE49 (RW) */
#define RBA_REG_STCU2_MBEM_MBE49_POS                                       RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBEM_MBE49_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE50 (RW) */
#define RBA_REG_STCU2_MBEM_MBE50_POS                                       RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBEM_MBE50_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE51 (RW) */
#define RBA_REG_STCU2_MBEM_MBE51_POS                                       RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBEM_MBE51_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE52 (RW) */
#define RBA_REG_STCU2_MBEM_MBE52_POS                                       RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBEM_MBE52_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE53 (RW) */
#define RBA_REG_STCU2_MBEM_MBE53_POS                                       RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBEM_MBE53_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE54 (RW) */
#define RBA_REG_STCU2_MBEM_MBE54_POS                                       RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBEM_MBE54_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE55 (RW) */
#define RBA_REG_STCU2_MBEM_MBE55_POS                                       RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBEM_MBE55_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE56 (RW) */
#define RBA_REG_STCU2_MBEM_MBE56_POS                                       RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBEM_MBE56_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE57 (RW) */
#define RBA_REG_STCU2_MBEM_MBE57_POS                                       RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBEM_MBE57_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE58 (RW) */
#define RBA_REG_STCU2_MBEM_MBE58_POS                                       RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBEM_MBE58_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE59 (RW) */
#define RBA_REG_STCU2_MBEM_MBE59_POS                                       RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBEM_MBE59_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE60 (RW) */
#define RBA_REG_STCU2_MBEM_MBE60_POS                                       RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBEM_MBE60_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE61 (RW) */
#define RBA_REG_STCU2_MBEM_MBE61_POS                                       RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBEM_MBE61_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE62 (RW) */
#define RBA_REG_STCU2_MBEM_MBE62_POS                                       RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBEM_MBE62_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE63 (RW) */
#define RBA_REG_STCU2_MBEM_MBE63_POS                                       RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBEM_MBE63_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE64 (RW) */
#define RBA_REG_STCU2_MBEH_MBE64_POS                                       RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBEH_MBE64_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE65 (RW) */
#define RBA_REG_STCU2_MBEH_MBE65_POS                                       RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBEH_MBE65_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE66 (RW) */
#define RBA_REG_STCU2_MBEH_MBE66_POS                                       RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBEH_MBE66_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE67 (RW) */
#define RBA_REG_STCU2_MBEH_MBE67_POS                                       RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBEH_MBE67_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE68 (RW) */
#define RBA_REG_STCU2_MBEH_MBE68_POS                                       RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBEH_MBE68_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE69 (RW) */
#define RBA_REG_STCU2_MBEH_MBE69_POS                                       RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBEH_MBE69_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE70 (RW) */
#define RBA_REG_STCU2_MBEH_MBE70_POS                                       RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBEH_MBE70_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE71 (RW) */
#define RBA_REG_STCU2_MBEH_MBE71_POS                                       RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBEH_MBE71_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE72 (RW) */
#define RBA_REG_STCU2_MBEH_MBE72_POS                                       RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBEH_MBE72_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE73 (RW) */
#define RBA_REG_STCU2_MBEH_MBE73_POS                                       RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBEH_MBE73_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE74 (RW) */
#define RBA_REG_STCU2_MBEH_MBE74_POS                                       RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBEH_MBE74_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE75 (RW) */
#define RBA_REG_STCU2_MBEH_MBE75_POS                                       RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBEH_MBE75_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE76 (RW) */
#define RBA_REG_STCU2_MBEH_MBE76_POS                                       RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBEH_MBE76_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE77 (RW) */
#define RBA_REG_STCU2_MBEH_MBE77_POS                                       RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBEH_MBE77_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE78 (RW) */
#define RBA_REG_STCU2_MBEH_MBE78_POS                                       RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBEH_MBE78_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE79 (RW) */
#define RBA_REG_STCU2_MBEH_MBE79_POS                                       RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBEH_MBE79_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE80 (RW) */
#define RBA_REG_STCU2_MBEH_MBE80_POS                                       RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBEH_MBE80_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE81 (RW) */
#define RBA_REG_STCU2_MBEH_MBE81_POS                                       RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBEH_MBE81_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE82 (RW) */
#define RBA_REG_STCU2_MBEH_MBE82_POS                                       RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBEH_MBE82_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE83 (RW) */
#define RBA_REG_STCU2_MBEH_MBE83_POS                                       RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBEH_MBE83_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE84 (RW) */
#define RBA_REG_STCU2_MBEH_MBE84_POS                                       RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBEH_MBE84_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE85 (RW) */
#define RBA_REG_STCU2_MBEH_MBE85_POS                                       RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBEH_MBE85_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE86 (RW) */
#define RBA_REG_STCU2_MBEH_MBE86_POS                                       RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBEH_MBE86_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE87 (RW) */
#define RBA_REG_STCU2_MBEH_MBE87_POS                                       RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBEH_MBE87_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE88 (RW) */
#define RBA_REG_STCU2_MBEH_MBE88_POS                                       RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBEH_MBE88_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE89 (RW) */
#define RBA_REG_STCU2_MBEH_MBE89_POS                                       RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBEH_MBE89_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE90 (RW) */
#define RBA_REG_STCU2_MBEH_MBE90_POS                                       RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBEH_MBE90_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE91 (RW) */
#define RBA_REG_STCU2_MBEH_MBE91_POS                                       RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBEH_MBE91_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE92 (RW) */
#define RBA_REG_STCU2_MBEH_MBE92_POS                                       RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBEH_MBE92_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE93 (RW) */
#define RBA_REG_STCU2_MBEH_MBE93_POS                                       RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBEH_MBE93_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE94 (RW) */
#define RBA_REG_STCU2_MBEH_MBE94_POS                                       RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBEH_MBE94_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE95 (RW) */
#define RBA_REG_STCU2_MBEH_MBE95_POS                                       RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBEH_MBE95_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW0 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW0_POS                                    RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBSLSW_MBSSW0_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW1 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW1_POS                                    RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBSLSW_MBSSW1_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW2 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW2_POS                                    RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBSLSW_MBSSW2_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW3 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW3_POS                                    RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBSLSW_MBSSW3_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW4 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW4_POS                                    RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBSLSW_MBSSW4_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW5 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW5_POS                                    RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBSLSW_MBSSW5_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW6 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW6_POS                                    RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBSLSW_MBSSW6_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW7 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW7_POS                                    RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBSLSW_MBSSW7_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW8 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW8_POS                                    RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBSLSW_MBSSW8_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW9 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW9_POS                                    RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBSLSW_MBSSW9_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW10 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW10_POS                                   RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBSLSW_MBSSW10_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW11 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW11_POS                                   RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBSLSW_MBSSW11_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW12 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW12_POS                                   RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBSLSW_MBSSW12_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW13 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW13_POS                                   RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBSLSW_MBSSW13_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW14 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW14_POS                                   RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBSLSW_MBSSW14_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW15 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW15_POS                                   RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBSLSW_MBSSW15_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW16 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW16_POS                                   RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBSLSW_MBSSW16_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW17 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW17_POS                                   RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBSLSW_MBSSW17_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW18 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW18_POS                                   RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBSLSW_MBSSW18_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW19 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW19_POS                                   RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBSLSW_MBSSW19_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW20 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW20_POS                                   RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBSLSW_MBSSW20_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW21 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW21_POS                                   RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBSLSW_MBSSW21_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW22 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW22_POS                                   RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBSLSW_MBSSW22_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW23 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW23_POS                                   RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBSLSW_MBSSW23_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW24 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW24_POS                                   RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBSLSW_MBSSW24_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW25 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW25_POS                                   RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBSLSW_MBSSW25_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW26 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW26_POS                                   RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBSLSW_MBSSW26_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW27 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW27_POS                                   RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBSLSW_MBSSW27_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW28 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW28_POS                                   RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBSLSW_MBSSW28_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW29 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW29_POS                                   RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBSLSW_MBSSW29_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW30 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW30_POS                                   RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBSLSW_MBSSW30_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW31 (RW) */
#define RBA_REG_STCU2_MBSLSW_MBSSW31_POS                                   RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBSLSW_MBSSW31_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW32 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW32_POS                                   RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBSMSW_MBSSW32_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW33 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW33_POS                                   RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBSMSW_MBSSW33_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW34 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW34_POS                                   RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBSMSW_MBSSW34_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW35 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW35_POS                                   RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBSMSW_MBSSW35_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW36 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW36_POS                                   RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBSMSW_MBSSW36_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW37 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW37_POS                                   RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBSMSW_MBSSW37_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW38 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW38_POS                                   RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBSMSW_MBSSW38_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW39 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW39_POS                                   RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBSMSW_MBSSW39_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW40 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW40_POS                                   RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBSMSW_MBSSW40_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW41 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW41_POS                                   RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBSMSW_MBSSW41_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW42 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW42_POS                                   RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBSMSW_MBSSW42_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW43 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW43_POS                                   RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBSMSW_MBSSW43_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW44 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW44_POS                                   RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBSMSW_MBSSW44_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW45 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW45_POS                                   RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBSMSW_MBSSW45_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW46 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW46_POS                                   RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBSMSW_MBSSW46_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW47 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW47_POS                                   RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBSMSW_MBSSW47_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW48 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW48_POS                                   RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBSMSW_MBSSW48_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW49 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW49_POS                                   RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBSMSW_MBSSW49_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW50 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW50_POS                                   RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBSMSW_MBSSW50_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW51 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW51_POS                                   RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBSMSW_MBSSW51_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW52 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW52_POS                                   RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBSMSW_MBSSW52_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW53 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW53_POS                                   RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBSMSW_MBSSW53_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW54 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW54_POS                                   RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBSMSW_MBSSW54_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW55 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW55_POS                                   RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBSMSW_MBSSW55_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW56 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW56_POS                                   RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBSMSW_MBSSW56_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW57 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW57_POS                                   RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBSMSW_MBSSW57_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW58 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW58_POS                                   RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBSMSW_MBSSW58_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW59 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW59_POS                                   RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBSMSW_MBSSW59_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW60 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW60_POS                                   RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBSMSW_MBSSW60_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW61 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW61_POS                                   RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBSMSW_MBSSW61_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW62 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW62_POS                                   RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBSMSW_MBSSW62_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW63 (RW) */
#define RBA_REG_STCU2_MBSMSW_MBSSW63_POS                                   RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBSMSW_MBSSW63_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW64 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW64_POS                                   RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBSHSW_MBSSW64_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW65 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW65_POS                                   RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBSHSW_MBSSW65_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW66 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW66_POS                                   RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBSHSW_MBSSW66_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW67 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW67_POS                                   RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBSHSW_MBSSW67_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW68 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW68_POS                                   RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBSHSW_MBSSW68_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW69 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW69_POS                                   RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBSHSW_MBSSW69_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW70 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW70_POS                                   RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBSHSW_MBSSW70_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW71 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW71_POS                                   RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBSHSW_MBSSW71_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW72 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW72_POS                                   RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBSHSW_MBSSW72_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW73 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW73_POS                                   RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBSHSW_MBSSW73_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW74 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW74_POS                                   RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBSHSW_MBSSW74_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW75 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW75_POS                                   RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBSHSW_MBSSW75_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW76 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW76_POS                                   RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBSHSW_MBSSW76_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW77 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW77_POS                                   RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBSHSW_MBSSW77_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW78 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW78_POS                                   RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBSHSW_MBSSW78_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW79 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW79_POS                                   RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBSHSW_MBSSW79_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW80 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW80_POS                                   RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBSHSW_MBSSW80_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW81 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW81_POS                                   RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBSHSW_MBSSW81_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW82 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW82_POS                                   RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBSHSW_MBSSW82_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW83 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW83_POS                                   RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBSHSW_MBSSW83_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW84 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW84_POS                                   RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBSHSW_MBSSW84_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW85 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW85_POS                                   RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBSHSW_MBSSW85_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW86 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW86_POS                                   RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBSHSW_MBSSW86_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW87 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW87_POS                                   RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBSHSW_MBSSW87_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW88 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW88_POS                                   RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBSHSW_MBSSW88_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW89 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW89_POS                                   RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBSHSW_MBSSW89_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW90 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW90_POS                                   RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBSHSW_MBSSW90_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW91 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW91_POS                                   RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBSHSW_MBSSW91_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW92 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW92_POS                                   RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBSHSW_MBSSW92_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW93 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW93_POS                                   RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBSHSW_MBSSW93_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW94 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW94_POS                                   RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBSHSW_MBSSW94_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW95 (RW) */
#define RBA_REG_STCU2_MBSHSW_MBSSW95_POS                                   RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBSHSW_MBSSW95_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW0 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW0_POS                                    RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBELSW_MBESW0_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW1 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW1_POS                                    RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBELSW_MBESW1_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW2 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW2_POS                                    RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBELSW_MBESW2_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW3 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW3_POS                                    RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBELSW_MBESW3_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW4 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW4_POS                                    RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBELSW_MBESW4_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW5 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW5_POS                                    RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBELSW_MBESW5_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW6 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW6_POS                                    RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBELSW_MBESW6_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW7 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW7_POS                                    RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBELSW_MBESW7_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW8 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW8_POS                                    RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBELSW_MBESW8_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW9 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW9_POS                                    RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBELSW_MBESW9_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW10 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW10_POS                                   RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBELSW_MBESW10_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW11 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW11_POS                                   RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBELSW_MBESW11_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW12 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW12_POS                                   RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBELSW_MBESW12_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW13 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW13_POS                                   RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBELSW_MBESW13_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW14 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW14_POS                                   RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBELSW_MBESW14_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW15 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW15_POS                                   RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBELSW_MBESW15_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW16 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW16_POS                                   RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBELSW_MBESW16_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW17 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW17_POS                                   RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBELSW_MBESW17_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW18 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW18_POS                                   RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBELSW_MBESW18_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW19 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW19_POS                                   RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBELSW_MBESW19_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW20 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW20_POS                                   RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBELSW_MBESW20_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW21 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW21_POS                                   RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBELSW_MBESW21_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW22 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW22_POS                                   RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBELSW_MBESW22_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW23 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW23_POS                                   RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBELSW_MBESW23_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW24 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW24_POS                                   RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBELSW_MBESW24_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW25 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW25_POS                                   RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBELSW_MBESW25_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW26 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW26_POS                                   RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBELSW_MBESW26_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW27 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW27_POS                                   RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBELSW_MBESW27_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW28 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW28_POS                                   RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBELSW_MBESW28_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW29 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW29_POS                                   RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBELSW_MBESW29_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW30 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW30_POS                                   RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBELSW_MBESW30_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW31 (RW) */
#define RBA_REG_STCU2_MBELSW_MBESW31_POS                                   RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBELSW_MBESW31_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW32 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW32_POS                                   RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBEMSW_MBESW32_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW33 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW33_POS                                   RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBEMSW_MBESW33_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW34 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW34_POS                                   RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBEMSW_MBESW34_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW35 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW35_POS                                   RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBEMSW_MBESW35_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW36 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW36_POS                                   RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBEMSW_MBESW36_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW37 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW37_POS                                   RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBEMSW_MBESW37_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW38 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW38_POS                                   RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBEMSW_MBESW38_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW39 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW39_POS                                   RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBEMSW_MBESW39_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW40 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW40_POS                                   RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBEMSW_MBESW40_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW41 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW41_POS                                   RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBEMSW_MBESW41_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW42 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW42_POS                                   RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBEMSW_MBESW42_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW43 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW43_POS                                   RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBEMSW_MBESW43_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW44 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW44_POS                                   RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBEMSW_MBESW44_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW45 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW45_POS                                   RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBEMSW_MBESW45_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW46 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW46_POS                                   RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBEMSW_MBESW46_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW47 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW47_POS                                   RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBEMSW_MBESW47_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW48 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW48_POS                                   RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBEMSW_MBESW48_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW49 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW49_POS                                   RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBEMSW_MBESW49_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW50 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW50_POS                                   RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBEMSW_MBESW50_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW51 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW51_POS                                   RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBEMSW_MBESW51_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW52 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW52_POS                                   RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBEMSW_MBESW52_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW53 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW53_POS                                   RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBEMSW_MBESW53_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW54 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW54_POS                                   RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBEMSW_MBESW54_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW55 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW55_POS                                   RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBEMSW_MBESW55_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW56 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW56_POS                                   RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBEMSW_MBESW56_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW57 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW57_POS                                   RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBEMSW_MBESW57_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW58 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW58_POS                                   RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBEMSW_MBESW58_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW59 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW59_POS                                   RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBEMSW_MBESW59_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW60 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW60_POS                                   RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBEMSW_MBESW60_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW61 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW61_POS                                   RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBEMSW_MBESW61_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW62 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW62_POS                                   RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBEMSW_MBESW62_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW63 (RW) */
#define RBA_REG_STCU2_MBEMSW_MBESW63_POS                                   RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBEMSW_MBESW63_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW64 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW64_POS                                   RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBEHSW_MBESW64_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW65 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW65_POS                                   RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBEHSW_MBESW65_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW66 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW66_POS                                   RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBEHSW_MBESW66_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW67 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW67_POS                                   RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBEHSW_MBESW67_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW68 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW68_POS                                   RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBEHSW_MBESW68_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW69 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW69_POS                                   RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBEHSW_MBESW69_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW70 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW70_POS                                   RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBEHSW_MBESW70_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW71 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW71_POS                                   RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBEHSW_MBESW71_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW72 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW72_POS                                   RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBEHSW_MBESW72_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW73 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW73_POS                                   RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBEHSW_MBESW73_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW74 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW74_POS                                   RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBEHSW_MBESW74_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW75 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW75_POS                                   RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBEHSW_MBESW75_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW76 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW76_POS                                   RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBEHSW_MBESW76_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW77 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW77_POS                                   RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBEHSW_MBESW77_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW78 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW78_POS                                   RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBEHSW_MBESW78_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW79 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW79_POS                                   RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBEHSW_MBESW79_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW80 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW80_POS                                   RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBEHSW_MBESW80_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW81 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW81_POS                                   RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBEHSW_MBESW81_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW82 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW82_POS                                   RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBEHSW_MBESW82_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW83 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW83_POS                                   RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBEHSW_MBESW83_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW84 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW84_POS                                   RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBEHSW_MBESW84_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW85 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW85_POS                                   RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBEHSW_MBESW85_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW86 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW86_POS                                   RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBEHSW_MBESW86_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW87 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW87_POS                                   RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBEHSW_MBESW87_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW88 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW88_POS                                   RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBEHSW_MBESW88_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW89 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW89_POS                                   RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBEHSW_MBESW89_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW90 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW90_POS                                   RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBEHSW_MBESW90_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW91 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW91_POS                                   RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBEHSW_MBESW91_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW92 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW92_POS                                   RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBEHSW_MBESW92_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW93 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW93_POS                                   RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBEHSW_MBESW93_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW94 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW94_POS                                   RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBEHSW_MBESW94_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW95 (RW) */
#define RBA_REG_STCU2_MBEHSW_MBESW95_POS                                   RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBEHSW_MBESW95_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM0 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM0_POS                                    RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBCFML_MBCFM0_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM1 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM1_POS                                    RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBCFML_MBCFM1_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM2 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM2_POS                                    RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBCFML_MBCFM2_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM3 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM3_POS                                    RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBCFML_MBCFM3_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM4 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM4_POS                                    RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBCFML_MBCFM4_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM5 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM5_POS                                    RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBCFML_MBCFM5_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM6 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM6_POS                                    RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBCFML_MBCFM6_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM7 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM7_POS                                    RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBCFML_MBCFM7_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM8 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM8_POS                                    RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBCFML_MBCFM8_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM9 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM9_POS                                    RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBCFML_MBCFM9_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM10 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM10_POS                                   RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBCFML_MBCFM10_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM11 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM11_POS                                   RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBCFML_MBCFM11_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM12 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM12_POS                                   RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBCFML_MBCFM12_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM13 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM13_POS                                   RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBCFML_MBCFM13_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM14 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM14_POS                                   RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBCFML_MBCFM14_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM15 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM15_POS                                   RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBCFML_MBCFM15_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM16 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM16_POS                                   RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBCFML_MBCFM16_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM17 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM17_POS                                   RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBCFML_MBCFM17_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM18 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM18_POS                                   RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBCFML_MBCFM18_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM19 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM19_POS                                   RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBCFML_MBCFM19_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM20 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM20_POS                                   RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBCFML_MBCFM20_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM21 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM21_POS                                   RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBCFML_MBCFM21_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM22 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM22_POS                                   RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBCFML_MBCFM22_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM23 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM23_POS                                   RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBCFML_MBCFM23_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM24 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM24_POS                                   RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBCFML_MBCFM24_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM25 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM25_POS                                   RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBCFML_MBCFM25_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM26 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM26_POS                                   RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBCFML_MBCFM26_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM27 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM27_POS                                   RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBCFML_MBCFM27_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM28 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM28_POS                                   RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBCFML_MBCFM28_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM29 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM29_POS                                   RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBCFML_MBCFM29_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM30 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM30_POS                                   RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBCFML_MBCFM30_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFML_MBCFM31 (RW) */
#define RBA_REG_STCU2_MBCFML_MBCFM31_POS                                   RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBCFML_MBCFM31_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM32 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM32_POS                                   RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBCFMM_MBCFM32_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM33 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM33_POS                                   RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBCFMM_MBCFM33_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM34 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM34_POS                                   RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBCFMM_MBCFM34_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM35 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM35_POS                                   RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBCFMM_MBCFM35_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM36 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM36_POS                                   RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBCFMM_MBCFM36_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM37 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM37_POS                                   RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBCFMM_MBCFM37_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM38 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM38_POS                                   RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBCFMM_MBCFM38_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM39 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM39_POS                                   RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBCFMM_MBCFM39_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM40 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM40_POS                                   RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBCFMM_MBCFM40_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM41 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM41_POS                                   RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBCFMM_MBCFM41_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM42 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM42_POS                                   RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBCFMM_MBCFM42_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM43 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM43_POS                                   RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBCFMM_MBCFM43_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM44 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM44_POS                                   RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBCFMM_MBCFM44_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM45 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM45_POS                                   RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBCFMM_MBCFM45_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM46 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM46_POS                                   RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBCFMM_MBCFM46_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM47 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM47_POS                                   RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBCFMM_MBCFM47_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM48 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM48_POS                                   RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBCFMM_MBCFM48_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM49 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM49_POS                                   RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBCFMM_MBCFM49_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM50 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM50_POS                                   RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBCFMM_MBCFM50_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM51 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM51_POS                                   RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBCFMM_MBCFM51_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM52 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM52_POS                                   RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBCFMM_MBCFM52_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM53 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM53_POS                                   RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBCFMM_MBCFM53_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM54 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM54_POS                                   RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBCFMM_MBCFM54_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM55 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM55_POS                                   RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBCFMM_MBCFM55_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM56 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM56_POS                                   RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBCFMM_MBCFM56_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM57 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM57_POS                                   RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBCFMM_MBCFM57_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM58 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM58_POS                                   RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBCFMM_MBCFM58_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM59 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM59_POS                                   RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBCFMM_MBCFM59_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM60 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM60_POS                                   RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBCFMM_MBCFM60_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM61 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM61_POS                                   RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBCFMM_MBCFM61_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM62 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM62_POS                                   RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBCFMM_MBCFM62_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMM_MBCFM63 (RW) */
#define RBA_REG_STCU2_MBCFMM_MBCFM63_POS                                   RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBCFMM_MBCFM63_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM64 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM64_POS                                   RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBCFMH_MBCFM64_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM65 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM65_POS                                   RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBCFMH_MBCFM65_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM66 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM66_POS                                   RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBCFMH_MBCFM66_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM67 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM67_POS                                   RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBCFMH_MBCFM67_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM68 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM68_POS                                   RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBCFMH_MBCFM68_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM69 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM69_POS                                   RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBCFMH_MBCFM69_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM70 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM70_POS                                   RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBCFMH_MBCFM70_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM71 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM71_POS                                   RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBCFMH_MBCFM71_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM72 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM72_POS                                   RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBCFMH_MBCFM72_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM73 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM73_POS                                   RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBCFMH_MBCFM73_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM74 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM74_POS                                   RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBCFMH_MBCFM74_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM75 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM75_POS                                   RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBCFMH_MBCFM75_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM76 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM76_POS                                   RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBCFMH_MBCFM76_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM77 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM77_POS                                   RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBCFMH_MBCFM77_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM78 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM78_POS                                   RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBCFMH_MBCFM78_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM79 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM79_POS                                   RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBCFMH_MBCFM79_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM80 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM80_POS                                   RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBCFMH_MBCFM80_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM81 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM81_POS                                   RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBCFMH_MBCFM81_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM82 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM82_POS                                   RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBCFMH_MBCFM82_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM83 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM83_POS                                   RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBCFMH_MBCFM83_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM84 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM84_POS                                   RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBCFMH_MBCFM84_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM85 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM85_POS                                   RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBCFMH_MBCFM85_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM86 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM86_POS                                   RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBCFMH_MBCFM86_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM87 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM87_POS                                   RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBCFMH_MBCFM87_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM88 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM88_POS                                   RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBCFMH_MBCFM88_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM89 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM89_POS                                   RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBCFMH_MBCFM89_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM90 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM90_POS                                   RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBCFMH_MBCFM90_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM91 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM91_POS                                   RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBCFMH_MBCFM91_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM92 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM92_POS                                   RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBCFMH_MBCFM92_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM93 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM93_POS                                   RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBCFMH_MBCFM93_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM94 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM94_POS                                   RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBCFMH_MBCFM94_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBCFMH_MBCFM95 (RW) */
#define RBA_REG_STCU2_MBCFMH_MBCFM95_POS                                   RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBCFMH_MBCFM95_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_CTRL_CWS (RW) */
#define RBA_REG_STCU2_LB_CTRL_CWS_POS                                      RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LB_CTRL_CWS_LEN                                      RBA_REG_STCU2_UL(3)

/* RBA_REG_STCU2_LB_CTRL_PFT (RW) */
#define RBA_REG_STCU2_LB_CTRL_PFT_POS                                      RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_LB_CTRL_PFT_LEN                                      RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_CTRL_SCEN_ON (RW) */
#define RBA_REG_STCU2_LB_CTRL_SCEN_ON_POS                                  RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_LB_CTRL_SCEN_ON_LEN                                  RBA_REG_STCU2_UL(4)

/* RBA_REG_STCU2_LB_CTRL_SCEN_OFF (RW) */
#define RBA_REG_STCU2_LB_CTRL_SCEN_OFF_POS                                 RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_LB_CTRL_SCEN_OFF_LEN                                 RBA_REG_STCU2_UL(4)

/* RBA_REG_STCU2_LB_CTRL_SHS (RW) */
#define RBA_REG_STCU2_LB_CTRL_SHS_POS                                      RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_LB_CTRL_SHS_LEN                                      RBA_REG_STCU2_UL(3)

/* RBA_REG_STCU2_LB_CTRL_PRPGEN (RW) */
#define RBA_REG_STCU2_LB_CTRL_PRPGEN_POS                                   RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_LB_CTRL_PRPGEN_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_CTRL_PTR (RW) */
#define RBA_REG_STCU2_LB_CTRL_PTR_POS                                      RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_LB_CTRL_PTR_LEN                                      RBA_REG_STCU2_UL(7)

/* RBA_REG_STCU2_LB_CTRL_CSM (RW) */
#define RBA_REG_STCU2_LB_CTRL_CSM_POS                                      RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_LB_CTRL_CSM_LEN                                      RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PCS_PCS (RW) */
#define RBA_REG_STCU2_LB_PCS_PCS_POS                                       RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LB_PCS_PCS_LEN                                       RBA_REG_STCU2_UL(26)

/* RBA_REG_STCU2_LB_PRPGL_PRPG0 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG0_POS                                   RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LB_PRPGL_PRPG0_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG1 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG1_POS                                   RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_LB_PRPGL_PRPG1_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG2 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG2_POS                                   RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_LB_PRPGL_PRPG2_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG3 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG3_POS                                   RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_LB_PRPGL_PRPG3_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG4 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG4_POS                                   RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_LB_PRPGL_PRPG4_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG5 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG5_POS                                   RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_LB_PRPGL_PRPG5_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG6 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG6_POS                                   RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_LB_PRPGL_PRPG6_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG7 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG7_POS                                   RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_LB_PRPGL_PRPG7_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG8 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG8_POS                                   RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_LB_PRPGL_PRPG8_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG9 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG9_POS                                   RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_LB_PRPGL_PRPG9_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG10 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG10_POS                                  RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_LB_PRPGL_PRPG10_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG11 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG11_POS                                  RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_LB_PRPGL_PRPG11_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG12 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG12_POS                                  RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_LB_PRPGL_PRPG12_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG13 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG13_POS                                  RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_LB_PRPGL_PRPG13_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG14 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG14_POS                                  RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_LB_PRPGL_PRPG14_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG15 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG15_POS                                  RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_LB_PRPGL_PRPG15_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG16 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG16_POS                                  RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_LB_PRPGL_PRPG16_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG17 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG17_POS                                  RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_LB_PRPGL_PRPG17_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG18 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG18_POS                                  RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_LB_PRPGL_PRPG18_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG19 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG19_POS                                  RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_LB_PRPGL_PRPG19_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG20 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG20_POS                                  RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_LB_PRPGL_PRPG20_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG21 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG21_POS                                  RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_LB_PRPGL_PRPG21_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG22 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG22_POS                                  RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_LB_PRPGL_PRPG22_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG23 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG23_POS                                  RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_LB_PRPGL_PRPG23_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG24 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG24_POS                                  RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_LB_PRPGL_PRPG24_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG25 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG25_POS                                  RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_LB_PRPGL_PRPG25_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG26 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG26_POS                                  RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_LB_PRPGL_PRPG26_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG27 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG27_POS                                  RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_LB_PRPGL_PRPG27_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG28 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG28_POS                                  RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_LB_PRPGL_PRPG28_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG29 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG29_POS                                  RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_LB_PRPGL_PRPG29_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG30 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG30_POS                                  RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_LB_PRPGL_PRPG30_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGL_PRPG31 (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPG31_POS                                  RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_LB_PRPGL_PRPG31_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG32 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG32_POS                                  RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LB_PRPGH_PRPG32_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG33 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG33_POS                                  RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_LB_PRPGH_PRPG33_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG34 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG34_POS                                  RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_LB_PRPGH_PRPG34_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG35 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG35_POS                                  RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_LB_PRPGH_PRPG35_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG36 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG36_POS                                  RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_LB_PRPGH_PRPG36_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG37 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG37_POS                                  RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_LB_PRPGH_PRPG37_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG38 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG38_POS                                  RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_LB_PRPGH_PRPG38_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG39 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG39_POS                                  RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_LB_PRPGH_PRPG39_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG40 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG40_POS                                  RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_LB_PRPGH_PRPG40_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG41 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG41_POS                                  RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_LB_PRPGH_PRPG41_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG42 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG42_POS                                  RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_LB_PRPGH_PRPG42_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG43 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG43_POS                                  RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_LB_PRPGH_PRPG43_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG44 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG44_POS                                  RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_LB_PRPGH_PRPG44_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG45 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG45_POS                                  RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_LB_PRPGH_PRPG45_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG46 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG46_POS                                  RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_LB_PRPGH_PRPG46_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG47 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG47_POS                                  RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_LB_PRPGH_PRPG47_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG48 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG48_POS                                  RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_LB_PRPGH_PRPG48_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG49 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG49_POS                                  RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_LB_PRPGH_PRPG49_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG50 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG50_POS                                  RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_LB_PRPGH_PRPG50_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG51 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG51_POS                                  RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_LB_PRPGH_PRPG51_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG52 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG52_POS                                  RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_LB_PRPGH_PRPG52_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG53 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG53_POS                                  RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_LB_PRPGH_PRPG53_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG54 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG54_POS                                  RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_LB_PRPGH_PRPG54_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG55 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG55_POS                                  RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_LB_PRPGH_PRPG55_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG56 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG56_POS                                  RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_LB_PRPGH_PRPG56_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG57 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG57_POS                                  RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_LB_PRPGH_PRPG57_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG58 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG58_POS                                  RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_LB_PRPGH_PRPG58_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG59 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG59_POS                                  RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_LB_PRPGH_PRPG59_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG60 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG60_POS                                  RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_LB_PRPGH_PRPG60_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG61 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG61_POS                                  RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_LB_PRPGH_PRPG61_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG62 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG62_POS                                  RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_LB_PRPGH_PRPG62_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_PRPGH_PRPG63 (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPG63_POS                                  RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_LB_PRPGH_PRPG63_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREL_MISREX (RW) */
#define RBA_REG_STCU2_LB_MISREL_MISREX_POS                                 RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LB_MISREL_MISREX_LEN                                 RBA_REG_STCU2_UL(32)

/* RBA_REG_STCU2_LB_MISREH_MISREX (RW) */
#define RBA_REG_STCU2_LB_MISREH_MISREX_POS                                 RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LB_MISREH_MISREX_LEN                                 RBA_REG_STCU2_UL(32)

/* RBA_REG_STCU2_LB_MISRRL_MISRR0 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR0_POS                                 RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LB_MISRRL_MISRR0_LEN                                 RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR1 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR1_POS                                 RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_LB_MISRRL_MISRR1_LEN                                 RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR2 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR2_POS                                 RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_LB_MISRRL_MISRR2_LEN                                 RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR3 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR3_POS                                 RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_LB_MISRRL_MISRR3_LEN                                 RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR4 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR4_POS                                 RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_LB_MISRRL_MISRR4_LEN                                 RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR5 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR5_POS                                 RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_LB_MISRRL_MISRR5_LEN                                 RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR6 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR6_POS                                 RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_LB_MISRRL_MISRR6_LEN                                 RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR7 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR7_POS                                 RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_LB_MISRRL_MISRR7_LEN                                 RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR8 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR8_POS                                 RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_LB_MISRRL_MISRR8_LEN                                 RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR9 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR9_POS                                 RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_LB_MISRRL_MISRR9_LEN                                 RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR10 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR10_POS                                RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_LB_MISRRL_MISRR10_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR11 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR11_POS                                RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_LB_MISRRL_MISRR11_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR12 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR12_POS                                RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_LB_MISRRL_MISRR12_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR13 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR13_POS                                RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_LB_MISRRL_MISRR13_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR14 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR14_POS                                RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_LB_MISRRL_MISRR14_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR15 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR15_POS                                RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_LB_MISRRL_MISRR15_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR16 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR16_POS                                RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_LB_MISRRL_MISRR16_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR17 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR17_POS                                RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_LB_MISRRL_MISRR17_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR18 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR18_POS                                RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_LB_MISRRL_MISRR18_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR19 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR19_POS                                RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_LB_MISRRL_MISRR19_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR20 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR20_POS                                RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_LB_MISRRL_MISRR20_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR21 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR21_POS                                RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_LB_MISRRL_MISRR21_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR22 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR22_POS                                RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_LB_MISRRL_MISRR22_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR23 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR23_POS                                RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_LB_MISRRL_MISRR23_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR24 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR24_POS                                RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_LB_MISRRL_MISRR24_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR25 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR25_POS                                RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_LB_MISRRL_MISRR25_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR26 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR26_POS                                RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_LB_MISRRL_MISRR26_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR27 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR27_POS                                RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_LB_MISRRL_MISRR27_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR28 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR28_POS                                RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_LB_MISRRL_MISRR28_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR29 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR29_POS                                RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_LB_MISRRL_MISRR29_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR30 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR30_POS                                RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_LB_MISRRL_MISRR30_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRL_MISRR31 (RW) */
#define RBA_REG_STCU2_LB_MISRRL_MISRR31_POS                                RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_LB_MISRRL_MISRR31_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR32 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR32_POS                                RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LB_MISRRH_MISRR32_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR33 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR33_POS                                RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_LB_MISRRH_MISRR33_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR34 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR34_POS                                RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_LB_MISRRH_MISRR34_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR35 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR35_POS                                RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_LB_MISRRH_MISRR35_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR36 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR36_POS                                RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_LB_MISRRH_MISRR36_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR37 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR37_POS                                RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_LB_MISRRH_MISRR37_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR38 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR38_POS                                RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_LB_MISRRH_MISRR38_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR39 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR39_POS                                RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_LB_MISRRH_MISRR39_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR40 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR40_POS                                RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_LB_MISRRH_MISRR40_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR41 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR41_POS                                RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_LB_MISRRH_MISRR41_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR42 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR42_POS                                RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_LB_MISRRH_MISRR42_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR43 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR43_POS                                RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_LB_MISRRH_MISRR43_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR44 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR44_POS                                RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_LB_MISRRH_MISRR44_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR45 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR45_POS                                RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_LB_MISRRH_MISRR45_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR46 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR46_POS                                RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_LB_MISRRH_MISRR46_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR47 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR47_POS                                RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_LB_MISRRH_MISRR47_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR48 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR48_POS                                RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_LB_MISRRH_MISRR48_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR49 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR49_POS                                RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_LB_MISRRH_MISRR49_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR50 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR50_POS                                RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_LB_MISRRH_MISRR50_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR51 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR51_POS                                RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_LB_MISRRH_MISRR51_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR52 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR52_POS                                RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_LB_MISRRH_MISRR52_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR53 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR53_POS                                RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_LB_MISRRH_MISRR53_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR54 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR54_POS                                RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_LB_MISRRH_MISRR54_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR55 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR55_POS                                RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_LB_MISRRH_MISRR55_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR56 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR56_POS                                RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_LB_MISRRH_MISRR56_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR57 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR57_POS                                RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_LB_MISRRH_MISRR57_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR58 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR58_POS                                RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_LB_MISRRH_MISRR58_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR59 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR59_POS                                RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_LB_MISRRH_MISRR59_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR60 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR60_POS                                RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_LB_MISRRH_MISRR60_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR61 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR61_POS                                RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_LB_MISRRH_MISRR61_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR62 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR62_POS                                RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_LB_MISRRH_MISRR62_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRH_MISRR63 (RW) */
#define RBA_REG_STCU2_LB_MISRRH_MISRR63_POS                                RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_LB_MISRRH_MISRR63_LEN                                RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW0 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW0_POS                             RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW0_LEN                             RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW1 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW1_POS                             RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW1_LEN                             RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW2 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW2_POS                             RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW2_LEN                             RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW3 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW3_POS                             RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW3_LEN                             RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW4 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW4_POS                             RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW4_LEN                             RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW5 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW5_POS                             RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW5_LEN                             RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW6 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW6_POS                             RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW6_LEN                             RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW7 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW7_POS                             RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW7_LEN                             RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW8 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW8_POS                             RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW8_LEN                             RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW9 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW9_POS                             RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW9_LEN                             RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW10 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW10_POS                            RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW10_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW11 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW11_POS                            RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW11_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW12 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW12_POS                            RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW12_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW13 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW13_POS                            RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW13_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW14 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW14_POS                            RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW14_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW15 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW15_POS                            RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW15_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW16 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW16_POS                            RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW16_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW17 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW17_POS                            RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW17_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW18 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW18_POS                            RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW18_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW19 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW19_POS                            RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW19_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW20 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW20_POS                            RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW20_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW21 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW21_POS                            RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW21_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW22 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW22_POS                            RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW22_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW23 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW23_POS                            RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW23_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW24 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW24_POS                            RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW24_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW25 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW25_POS                            RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW25_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW26 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW26_POS                            RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW26_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW27 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW27_POS                            RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW27_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW28 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW28_POS                            RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW28_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW29 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW29_POS                            RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW29_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW30 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW30_POS                            RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW30_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESW31 (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW31_POS                            RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESW31_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW32 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW32_POS                            RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW32_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW33 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW33_POS                            RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW33_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW34 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW34_POS                            RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW34_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW35 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW35_POS                            RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW35_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW36 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW36_POS                            RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW36_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW37 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW37_POS                            RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW37_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW38 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW38_POS                            RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW38_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW39 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW39_POS                            RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW39_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW40 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW40_POS                            RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW40_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW41 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW41_POS                            RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW41_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW42 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW42_POS                            RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW42_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW43 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW43_POS                            RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW43_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW44 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW44_POS                            RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW44_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW45 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW45_POS                            RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW45_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW46 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW46_POS                            RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW46_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW47 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW47_POS                            RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW47_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW48 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW48_POS                            RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW48_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW49 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW49_POS                            RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW49_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW50 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW50_POS                            RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW50_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW51 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW51_POS                            RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW51_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW52 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW52_POS                            RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW52_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW53 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW53_POS                            RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW53_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW54 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW54_POS                            RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW54_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW55 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW55_POS                            RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW55_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW56 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW56_POS                            RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW56_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW57 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW57_POS                            RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW57_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW58 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW58_POS                            RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW58_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW59 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW59_POS                            RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW59_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW60 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW60_POS                            RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW60_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW61 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW61_POS                            RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW61_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW62 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW62_POS                            RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW62_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESW63 (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW63_POS                            RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESW63_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW0 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW0_POS                             RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW0_LEN                             RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW1 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW1_POS                             RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW1_LEN                             RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW2 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW2_POS                             RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW2_LEN                             RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW3 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW3_POS                             RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW3_LEN                             RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW4 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW4_POS                             RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW4_LEN                             RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW5 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW5_POS                             RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW5_LEN                             RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW6 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW6_POS                             RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW6_LEN                             RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW7 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW7_POS                             RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW7_LEN                             RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW8 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW8_POS                             RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW8_LEN                             RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW9 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW9_POS                             RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW9_LEN                             RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW10 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW10_POS                            RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW10_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW11 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW11_POS                            RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW11_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW12 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW12_POS                            RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW12_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW13 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW13_POS                            RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW13_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW14 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW14_POS                            RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW14_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW15 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW15_POS                            RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW15_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW16 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW16_POS                            RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW16_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW17 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW17_POS                            RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW17_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW18 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW18_POS                            RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW18_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW19 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW19_POS                            RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW19_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW20 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW20_POS                            RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW20_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW21 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW21_POS                            RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW21_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW22 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW22_POS                            RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW22_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW23 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW23_POS                            RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW23_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW24 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW24_POS                            RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW24_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW25 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW25_POS                            RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW25_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW26 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW26_POS                            RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW26_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW27 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW27_POS                            RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW27_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW28 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW28_POS                            RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW28_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW29 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW29_POS                            RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW29_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW30 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW30_POS                            RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW30_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSW31 (RW) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW31_POS                            RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSW31_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRR32 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRR32_POS                              RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRR32_LEN                              RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRR33 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRR33_POS                              RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRR33_LEN                              RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRR34 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRR34_POS                              RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRR34_LEN                              RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRR35 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRR35_POS                              RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRR35_LEN                              RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRR36 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRR36_POS                              RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRR36_LEN                              RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRR37 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRR37_POS                              RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRR37_LEN                              RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRR38 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRR38_POS                              RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRR38_LEN                              RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRR39 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRR39_POS                              RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRR39_LEN                              RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRR40 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRR40_POS                              RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRR40_LEN                              RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRR41 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRR41_POS                              RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRR41_LEN                              RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRR42 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRR42_POS                              RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRR42_LEN                              RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRRSW43 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW43_POS                            RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW43_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRRSW44 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW44_POS                            RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW44_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRRSW45 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW45_POS                            RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW45_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRRSW46 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW46_POS                            RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW46_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRRSW47 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW47_POS                            RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW47_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRRSW48 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW48_POS                            RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW48_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRRSW49 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW49_POS                            RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW49_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRRSW50 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW50_POS                            RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW50_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRRSW51 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW51_POS                            RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW51_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRRSW52 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW52_POS                            RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW52_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRRSW53 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW53_POS                            RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW53_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRRSW54 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW54_POS                            RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW54_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRRSW55 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW55_POS                            RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW55_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRRSW56 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW56_POS                            RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW56_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRRSW57 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW57_POS                            RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW57_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRRSW58 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW58_POS                            RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW58_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRRSW59 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW59_POS                            RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW59_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRRSW60 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW60_POS                            RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW60_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRRSW61 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW61_POS                            RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW61_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRRSW62 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW62_POS                            RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW62_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRRSW63 (RW) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW63_POS                            RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSW63_LEN                            RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MB_CTRL_PTR (RW) */
#define RBA_REG_STCU2_MB_CTRL_PTR_POS                                      RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MB_CTRL_PTR_LEN                                      RBA_REG_STCU2_UL(7)

/* RBA_REG_STCU2_MB_CTRL_CSM (RW) */
#define RBA_REG_STCU2_MB_CTRL_CSM_POS                                      RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MB_CTRL_CSM_LEN                                      RBA_REG_STCU2_UL(1)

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
