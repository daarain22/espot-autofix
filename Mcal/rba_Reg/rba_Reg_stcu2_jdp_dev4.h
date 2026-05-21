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

#ifndef RBA_STCU2_JDP_DEV4_H
#define RBA_STCU2_JDP_DEV4_H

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

/* RBA_REG_STCU2_SKC_SKC (WO) */
#define RBA_REG_STCU2_SKC_SKC_POS                                          RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_SKC_SKC_LEN                                          RBA_REG_STCU2_UL(32)

/* RBA_REG_STCU2_CFG_CLK_CFG (RW) */
#define RBA_REG_STCU2_CFG_CLK_CFG_POS                                      RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_CFG_CLK_CFG_LEN                                      RBA_REG_STCU2_UL(3)

/* RBA_REG_STCU2_CFG_MBU (RW) */
#define RBA_REG_STCU2_CFG_MBU_POS                                          RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_CFG_MBU_LEN                                          RBA_REG_STCU2_UL(1)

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

/* RBA_REG_STCU2_INT_FLG_LBIFLG (W1C) */
#define RBA_REG_STCU2_INT_FLG_LBIFLG_POS                                   RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_INT_FLG_LBIFLG_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_INT_FLG_MBIFLG (W1C) */
#define RBA_REG_STCU2_INT_FLG_MBIFLG_POS                                   RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_INT_FLG_MBIFLG_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_CRCE_CRCE (RW) */
#define RBA_REG_STCU2_CRCE_CRCE_POS                                        RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_CRCE_CRCE_LEN                                        RBA_REG_STCU2_UL(32)

/* RBA_REG_STCU2_CRCR_CRCR (RO) */
#define RBA_REG_STCU2_CRCR_CRCR_POS                                        RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_CRCR_CRCR_LEN                                        RBA_REG_STCU2_UL(32)

/* RBA_REG_STCU2_ERR_STAT_INVP (RO) */
#define RBA_REG_STCU2_ERR_STAT_INVP_POS                                    RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_ERR_STAT_INVP_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_ENGE (RO) */
#define RBA_REG_STCU2_ERR_STAT_ENGE_POS                                    RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_ERR_STAT_ENGE_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_CRCS (RO) */
#define RBA_REG_STCU2_ERR_STAT_CRCS_POS                                    RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_ERR_STAT_CRCS_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_WDTO (RO) */
#define RBA_REG_STCU2_ERR_STAT_WDTO_POS                                    RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_ERR_STAT_WDTO_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_LOCKE (RO) */
#define RBA_REG_STCU2_ERR_STAT_LOCKE_POS                                   RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_ERR_STAT_LOCKE_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_RFSF (RW) */
#define RBA_REG_STCU2_ERR_STAT_RFSF_POS                                    RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_ERR_STAT_RFSF_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_UFSF (RW) */
#define RBA_REG_STCU2_ERR_STAT_UFSF_POS                                    RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_ERR_STAT_UFSF_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_INVPSW (RO) */
#define RBA_REG_STCU2_ERR_STAT_INVPSW_POS                                  RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_ERR_STAT_INVPSW_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_ENGESW (RO) */
#define RBA_REG_STCU2_ERR_STAT_ENGESW_POS                                  RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_ERR_STAT_ENGESW_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_CRCSSW (RO) */
#define RBA_REG_STCU2_ERR_STAT_CRCSSW_POS                                  RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_ERR_STAT_CRCSSW_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_WDTOSW (RO) */
#define RBA_REG_STCU2_ERR_STAT_WDTOSW_POS                                  RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_ERR_STAT_WDTOSW_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_LOCKESW (RO) */
#define RBA_REG_STCU2_ERR_STAT_LOCKESW_POS                                 RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_ERR_STAT_LOCKESW_LEN                                 RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_ABORTSW (RO) */
#define RBA_REG_STCU2_ERR_STAT_ABORTSW_POS                                 RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_ERR_STAT_ABORTSW_LEN                                 RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_STAT_ABORTHW (RO) */
#define RBA_REG_STCU2_ERR_STAT_ABORTHW_POS                                 RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_ERR_STAT_ABORTHW_LEN                                 RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_FM_INVPUFM (RW) */
#define RBA_REG_STCU2_ERR_FM_INVPCFM_POS                                   RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_ERR_FM_INVPCFM_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_FM_ENGEUFM (RW) */
#define RBA_REG_STCU2_ERR_FM_ENGECFM_POS                                   RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_ERR_FM_ENGECFM_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_FM_CRCSUFM (RW) */
#define RBA_REG_STCU2_ERR_FM_CRCSFM_POS                                    RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_ERR_FM_CRCSFM_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_FM_WDTOUFM (RW) */
#define RBA_REG_STCU2_ERR_FM_WDTOCFM_POS                                   RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_ERR_FM_WDTOCFM_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_ERR_FM_LOCKEUFM (RW) */
#define RBA_REG_STCU2_ERR_FM_LOCKECFM_POS                                  RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_ERR_FM_LOCKECFM_LEN                                  RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS0 (RO) */
#define RBA_REG_STCU2_LBS_LBS0_POS                                         RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LBS_LBS0_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS1 (RO) */
#define RBA_REG_STCU2_LBS_LBS1_POS                                         RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_LBS_LBS1_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS2 (RO) */
#define RBA_REG_STCU2_LBS_LBS2_POS                                         RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_LBS_LBS2_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS3 (RO) */
#define RBA_REG_STCU2_LBS_LBS3_POS                                         RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_LBS_LBS3_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS4 (RO) */
#define RBA_REG_STCU2_LBS_LBS4_POS                                         RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_LBS_LBS4_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS5 (RO) */
#define RBA_REG_STCU2_LBS_LBS5_POS                                         RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_LBS_LBS5_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS6 (RO) */
#define RBA_REG_STCU2_LBS_LBS6_POS                                         RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_LBS_LBS6_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS7 (RO) */
#define RBA_REG_STCU2_LBS_LBS7_POS                                         RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_LBS_LBS7_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS8 (RO) */
#define RBA_REG_STCU2_LBS_LBS8_POS                                         RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_LBS_LBS8_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS9 (RO) */
#define RBA_REG_STCU2_LBS_LBS9_POS                                         RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_LBS_LBS9_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS10 (RO) */
#define RBA_REG_STCU2_LBS_LBS10_POS                                        RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_LBS_LBS10_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS11 (RO) */
#define RBA_REG_STCU2_LBS_LBS11_POS                                        RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_LBS_LBS11_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS12 (RO) */
#define RBA_REG_STCU2_LBS_LBS12_POS                                        RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_LBS_LBS12_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS13 (RO) */
#define RBA_REG_STCU2_LBS_LBS13_POS                                        RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_LBS_LBS13_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS14 (RO) */
#define RBA_REG_STCU2_LBS_LBS14_POS                                        RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_LBS_LBS14_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBS_LBS15 (RO) */
#define RBA_REG_STCU2_LBS_LBS15_POS                                        RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_LBS_LBS15_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE0 (RO) */
#define RBA_REG_STCU2_LBE_LBE0_POS                                         RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LBE_LBE0_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE1 (RO) */
#define RBA_REG_STCU2_LBE_LBE1_POS                                         RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_LBE_LBE1_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE2 (RO) */
#define RBA_REG_STCU2_LBE_LBE2_POS                                         RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_LBE_LBE2_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE3 (RO) */
#define RBA_REG_STCU2_LBE_LBE3_POS                                         RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_LBE_LBE3_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE4 (RO) */
#define RBA_REG_STCU2_LBE_LBE4_POS                                         RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_LBE_LBE4_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE5 (RO) */
#define RBA_REG_STCU2_LBE_LBE5_POS                                         RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_LBE_LBE5_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE6 (RO) */
#define RBA_REG_STCU2_LBE_LBE6_POS                                         RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_LBE_LBE6_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE7 (RO) */
#define RBA_REG_STCU2_LBE_LBE7_POS                                         RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_LBE_LBE7_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE8 (RO) */
#define RBA_REG_STCU2_LBE_LBE8_POS                                         RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_LBE_LBE8_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE9 (RO) */
#define RBA_REG_STCU2_LBE_LBE9_POS                                         RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_LBE_LBE9_LEN                                         RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE10 (RO) */
#define RBA_REG_STCU2_LBE_LBE10_POS                                        RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_LBE_LBE10_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE11 (RO) */
#define RBA_REG_STCU2_LBE_LBE11_POS                                        RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_LBE_LBE11_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE12 (RO) */
#define RBA_REG_STCU2_LBE_LBE12_POS                                        RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_LBE_LBE12_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE13 (RO) */
#define RBA_REG_STCU2_LBE_LBE13_POS                                        RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_LBE_LBE13_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE14 (RO) */
#define RBA_REG_STCU2_LBE_LBE14_POS                                        RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_LBE_LBE14_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBE_LBE15 (RO) */
#define RBA_REG_STCU2_LBE_LBE15_POS                                        RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_LBE_LBE15_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW0 (RO) */
#define RBA_REG_STCU2_LBSSW_LBSSW0_POS                                     RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LBSSW_LBSSW0_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW1 (RO) */
#define RBA_REG_STCU2_LBSSW_LBSSW1_POS                                     RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_LBSSW_LBSSW1_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW2 (RO) */
#define RBA_REG_STCU2_LBSSW_LBSSW2_POS                                     RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_LBSSW_LBSSW2_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW3 (RO) */
#define RBA_REG_STCU2_LBSSW_LBSSW3_POS                                     RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_LBSSW_LBSSW3_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW4 (RO) */
#define RBA_REG_STCU2_LBSSW_LBSSW4_POS                                     RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_LBSSW_LBSSW4_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW5 (RO) */
#define RBA_REG_STCU2_LBSSW_LBSSW5_POS                                     RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_LBSSW_LBSSW5_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW6 (RO) */
#define RBA_REG_STCU2_LBSSW_LBSSW6_POS                                     RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_LBSSW_LBSSW6_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW7 (RO) */
#define RBA_REG_STCU2_LBSSW_LBSSW7_POS                                     RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_LBSSW_LBSSW7_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW8 (RO) */
#define RBA_REG_STCU2_LBSSW_LBSSW8_POS                                     RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_LBSSW_LBSSW8_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW9 (RO) */
#define RBA_REG_STCU2_LBSSW_LBSSW9_POS                                     RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_LBSSW_LBSSW9_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW10 (RO) */
#define RBA_REG_STCU2_LBSSW_LBSSW10_POS                                    RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_LBSSW_LBSSW10_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW11 (RO) */
#define RBA_REG_STCU2_LBSSW_LBSSW11_POS                                    RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_LBSSW_LBSSW11_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW12 (RO) */
#define RBA_REG_STCU2_LBSSW_LBSSW12_POS                                    RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_LBSSW_LBSSW12_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW13 (RO) */
#define RBA_REG_STCU2_LBSSW_LBSSW13_POS                                    RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_LBSSW_LBSSW13_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW14 (RO) */
#define RBA_REG_STCU2_LBSSW_LBSSW14_POS                                    RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_LBSSW_LBSSW14_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBSSW_LBSSW15 (RO) */
#define RBA_REG_STCU2_LBSSW_LBSSW15_POS                                    RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_LBSSW_LBSSW15_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW0 (RO) */
#define RBA_REG_STCU2_LBESW_LBESW0_POS                                     RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LBESW_LBESW0_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW1 (RO) */
#define RBA_REG_STCU2_LBESW_LBESW1_POS                                     RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_LBESW_LBESW1_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW2 (RO) */
#define RBA_REG_STCU2_LBESW_LBESW2_POS                                     RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_LBESW_LBESW2_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW3 (RO) */
#define RBA_REG_STCU2_LBESW_LBESW3_POS                                     RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_LBESW_LBESW3_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW4 (RO) */
#define RBA_REG_STCU2_LBESW_LBESW4_POS                                     RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_LBESW_LBESW4_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW5 (RO) */
#define RBA_REG_STCU2_LBESW_LBESW5_POS                                     RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_LBESW_LBESW5_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW6 (RO) */
#define RBA_REG_STCU2_LBESW_LBESW6_POS                                     RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_LBESW_LBESW6_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW7 (RO) */
#define RBA_REG_STCU2_LBESW_LBESW7_POS                                     RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_LBESW_LBESW7_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW8 (RO) */
#define RBA_REG_STCU2_LBESW_LBESW8_POS                                     RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_LBESW_LBESW8_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW9 (RO) */
#define RBA_REG_STCU2_LBESW_LBESW9_POS                                     RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_LBESW_LBESW9_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW10 (RO) */
#define RBA_REG_STCU2_LBESW_LBESW10_POS                                    RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_LBESW_LBESW10_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW11 (RO) */
#define RBA_REG_STCU2_LBESW_LBESW11_POS                                    RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_LBESW_LBESW11_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW12 (RO) */
#define RBA_REG_STCU2_LBESW_LBESW12_POS                                    RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_LBESW_LBESW12_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW13 (RO) */
#define RBA_REG_STCU2_LBESW_LBESW13_POS                                    RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_LBESW_LBESW13_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW14 (RO) */
#define RBA_REG_STCU2_LBESW_LBESW14_POS                                    RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_LBESW_LBESW14_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBESW_LBESW15 (RO) */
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

/* RBA_REG_STCU2_LBUFM_LBUFM0 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM0_POS                                     RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LBCFM_LBCFM0_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBUFM_LBUFM1 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM1_POS                                     RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_LBCFM_LBCFM1_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBUFM_LBUFM2 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM2_POS                                     RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_LBCFM_LBCFM2_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBUFM_LBUFM3 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM3_POS                                     RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_LBCFM_LBCFM3_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBUFM_LBUFM4 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM4_POS                                     RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_LBCFM_LBCFM4_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBUFM_LBUFM5 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM5_POS                                     RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_LBCFM_LBCFM5_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBUFM_LBUFM6 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM6_POS                                     RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_LBCFM_LBCFM6_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBUFM_LBUFM7 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM7_POS                                     RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_LBCFM_LBCFM7_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBUFM_LBUFM8 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM8_POS                                     RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_LBCFM_LBCFM8_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBUFM_LBUFM9 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM9_POS                                     RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_LBCFM_LBCFM9_LEN                                     RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBUFM_LBUFM10 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM10_POS                                    RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_LBCFM_LBCFM10_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBUFM_LBUFM11 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM11_POS                                    RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_LBCFM_LBCFM11_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBUFM_LBUFM12 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM12_POS                                    RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_LBCFM_LBCFM12_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBUFM_LBUFM13 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM13_POS                                    RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_LBCFM_LBCFM13_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBUFM_LBUFM14 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM14_POS                                    RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_LBCFM_LBCFM14_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_LBUFM_LBUFM15 (RW) */
#define RBA_REG_STCU2_LBCFM_LBCFM15_POS                                    RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_LBCFM_LBCFM15_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS0 (RO) */
#define RBA_REG_STCU2_MBSL_MBS0_POS                                        RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBSL_MBS0_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS1 (RO) */
#define RBA_REG_STCU2_MBSL_MBS1_POS                                        RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBSL_MBS1_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS2 (RO) */
#define RBA_REG_STCU2_MBSL_MBS2_POS                                        RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBSL_MBS2_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS3 (RO) */
#define RBA_REG_STCU2_MBSL_MBS3_POS                                        RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBSL_MBS3_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS4 (RO) */
#define RBA_REG_STCU2_MBSL_MBS4_POS                                        RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBSL_MBS4_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS5 (RO) */
#define RBA_REG_STCU2_MBSL_MBS5_POS                                        RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBSL_MBS5_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS6 (RO) */
#define RBA_REG_STCU2_MBSL_MBS6_POS                                        RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBSL_MBS6_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS7 (RO) */
#define RBA_REG_STCU2_MBSL_MBS7_POS                                        RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBSL_MBS7_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS8 (RO) */
#define RBA_REG_STCU2_MBSL_MBS8_POS                                        RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBSL_MBS8_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS9 (RO) */
#define RBA_REG_STCU2_MBSL_MBS9_POS                                        RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBSL_MBS9_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS10 (RO) */
#define RBA_REG_STCU2_MBSL_MBS10_POS                                       RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBSL_MBS10_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS11 (RO) */
#define RBA_REG_STCU2_MBSL_MBS11_POS                                       RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBSL_MBS11_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS12 (RO) */
#define RBA_REG_STCU2_MBSL_MBS12_POS                                       RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBSL_MBS12_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS13 (RO) */
#define RBA_REG_STCU2_MBSL_MBS13_POS                                       RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBSL_MBS13_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS14 (RO) */
#define RBA_REG_STCU2_MBSL_MBS14_POS                                       RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBSL_MBS14_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS15 (RO) */
#define RBA_REG_STCU2_MBSL_MBS15_POS                                       RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBSL_MBS15_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS16 (RO) */
#define RBA_REG_STCU2_MBSL_MBS16_POS                                       RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBSL_MBS16_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS17 (RO) */
#define RBA_REG_STCU2_MBSL_MBS17_POS                                       RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBSL_MBS17_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS18 (RO) */
#define RBA_REG_STCU2_MBSL_MBS18_POS                                       RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBSL_MBS18_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS19 (RO) */
#define RBA_REG_STCU2_MBSL_MBS19_POS                                       RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBSL_MBS19_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS20 (RO) */
#define RBA_REG_STCU2_MBSL_MBS20_POS                                       RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBSL_MBS20_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS21 (RO) */
#define RBA_REG_STCU2_MBSL_MBS21_POS                                       RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBSL_MBS21_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS22 (RO) */
#define RBA_REG_STCU2_MBSL_MBS22_POS                                       RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBSL_MBS22_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS23 (RO) */
#define RBA_REG_STCU2_MBSL_MBS23_POS                                       RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBSL_MBS23_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS24 (RO) */
#define RBA_REG_STCU2_MBSL_MBS24_POS                                       RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBSL_MBS24_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS25 (RO) */
#define RBA_REG_STCU2_MBSL_MBS25_POS                                       RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBSL_MBS25_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS26 (RO) */
#define RBA_REG_STCU2_MBSL_MBS26_POS                                       RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBSL_MBS26_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS27 (RO) */
#define RBA_REG_STCU2_MBSL_MBS27_POS                                       RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBSL_MBS27_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS28 (RO) */
#define RBA_REG_STCU2_MBSL_MBS28_POS                                       RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBSL_MBS28_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS29 (RO) */
#define RBA_REG_STCU2_MBSL_MBS29_POS                                       RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBSL_MBS29_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS30 (RO) */
#define RBA_REG_STCU2_MBSL_MBS30_POS                                       RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBSL_MBS30_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSL_MBS31 (RO) */
#define RBA_REG_STCU2_MBSL_MBS31_POS                                       RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBSL_MBS31_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS32 (RO) */
#define RBA_REG_STCU2_MBSM_MBS32_POS                                       RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBSM_MBS32_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS33 (RO) */
#define RBA_REG_STCU2_MBSM_MBS33_POS                                       RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBSM_MBS33_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS34 (RO) */
#define RBA_REG_STCU2_MBSM_MBS34_POS                                       RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBSM_MBS34_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS35 (RO) */
#define RBA_REG_STCU2_MBSM_MBS35_POS                                       RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBSM_MBS35_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS36 (RO) */
#define RBA_REG_STCU2_MBSM_MBS36_POS                                       RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBSM_MBS36_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS37 (RO) */
#define RBA_REG_STCU2_MBSM_MBS37_POS                                       RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBSM_MBS37_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS38 (RO) */
#define RBA_REG_STCU2_MBSM_MBS38_POS                                       RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBSM_MBS38_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS39 (RO) */
#define RBA_REG_STCU2_MBSM_MBS39_POS                                       RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBSM_MBS39_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS40 (RO) */
#define RBA_REG_STCU2_MBSM_MBS40_POS                                       RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBSM_MBS40_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS41 (RO) */
#define RBA_REG_STCU2_MBSM_MBS41_POS                                       RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBSM_MBS41_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS42 (RO) */
#define RBA_REG_STCU2_MBSM_MBS42_POS                                       RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBSM_MBS42_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS43 (RO) */
#define RBA_REG_STCU2_MBSM_MBS43_POS                                       RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBSM_MBS43_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS44 (RO) */
#define RBA_REG_STCU2_MBSM_MBS44_POS                                       RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBSM_MBS44_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS45 (RO) */
#define RBA_REG_STCU2_MBSM_MBS45_POS                                       RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBSM_MBS45_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS46 (RO) */
#define RBA_REG_STCU2_MBSM_MBS46_POS                                       RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBSM_MBS46_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS47 (RO) */
#define RBA_REG_STCU2_MBSM_MBS47_POS                                       RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBSM_MBS47_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS48 (RO) */
#define RBA_REG_STCU2_MBSM_MBS48_POS                                       RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBSM_MBS48_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS49 (RO) */
#define RBA_REG_STCU2_MBSM_MBS49_POS                                       RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBSM_MBS49_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS50 (RO) */
#define RBA_REG_STCU2_MBSM_MBS50_POS                                       RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBSM_MBS50_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS51 (RO) */
#define RBA_REG_STCU2_MBSM_MBS51_POS                                       RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBSM_MBS51_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS52 (RO) */
#define RBA_REG_STCU2_MBSM_MBS52_POS                                       RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBSM_MBS52_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS53 (RO) */
#define RBA_REG_STCU2_MBSM_MBS53_POS                                       RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBSM_MBS53_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS54 (RO) */
#define RBA_REG_STCU2_MBSM_MBS54_POS                                       RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBSM_MBS54_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS55 (RO) */
#define RBA_REG_STCU2_MBSM_MBS55_POS                                       RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBSM_MBS55_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS56 (RO) */
#define RBA_REG_STCU2_MBSM_MBS56_POS                                       RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBSM_MBS56_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS57 (RO) */
#define RBA_REG_STCU2_MBSM_MBS57_POS                                       RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBSM_MBS57_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS58 (RO) */
#define RBA_REG_STCU2_MBSM_MBS58_POS                                       RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBSM_MBS58_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS59 (RO) */
#define RBA_REG_STCU2_MBSM_MBS59_POS                                       RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBSM_MBS59_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS60 (RO) */
#define RBA_REG_STCU2_MBSM_MBS60_POS                                       RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBSM_MBS60_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS61 (RO) */
#define RBA_REG_STCU2_MBSM_MBS61_POS                                       RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBSM_MBS61_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS62 (RO) */
#define RBA_REG_STCU2_MBSM_MBS62_POS                                       RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBSM_MBS62_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSM_MBS63 (RO) */
#define RBA_REG_STCU2_MBSM_MBS63_POS                                       RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBSM_MBS63_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS64 (RO) */
#define RBA_REG_STCU2_MBSH_MBS64_POS                                       RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBSH_MBS64_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS65 (RO) */
#define RBA_REG_STCU2_MBSH_MBS65_POS                                       RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBSH_MBS65_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS66 (RO) */
#define RBA_REG_STCU2_MBSH_MBS66_POS                                       RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBSH_MBS66_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS67 (RO) */
#define RBA_REG_STCU2_MBSH_MBS67_POS                                       RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBSH_MBS67_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS68 (RO) */
#define RBA_REG_STCU2_MBSH_MBS68_POS                                       RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBSH_MBS68_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS69 (RO) */
#define RBA_REG_STCU2_MBSH_MBS69_POS                                       RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBSH_MBS69_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS70 (RO) */
#define RBA_REG_STCU2_MBSH_MBS70_POS                                       RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBSH_MBS70_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS71 (RO) */
#define RBA_REG_STCU2_MBSH_MBS71_POS                                       RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBSH_MBS71_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS72 (RO) */
#define RBA_REG_STCU2_MBSH_MBS72_POS                                       RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBSH_MBS72_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS73 (RO) */
#define RBA_REG_STCU2_MBSH_MBS73_POS                                       RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBSH_MBS73_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS74 (RO) */
#define RBA_REG_STCU2_MBSH_MBS74_POS                                       RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBSH_MBS74_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS75 (RO) */
#define RBA_REG_STCU2_MBSH_MBS75_POS                                       RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBSH_MBS75_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS76 (RO) */
#define RBA_REG_STCU2_MBSH_MBS76_POS                                       RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBSH_MBS76_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS77 (RO) */
#define RBA_REG_STCU2_MBSH_MBS77_POS                                       RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBSH_MBS77_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS78 (RO) */
#define RBA_REG_STCU2_MBSH_MBS78_POS                                       RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBSH_MBS78_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS79 (RO) */
#define RBA_REG_STCU2_MBSH_MBS79_POS                                       RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBSH_MBS79_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS80 (RO) */
#define RBA_REG_STCU2_MBSH_MBS80_POS                                       RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBSH_MBS80_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS81 (RO) */
#define RBA_REG_STCU2_MBSH_MBS81_POS                                       RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBSH_MBS81_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS82 (RO) */
#define RBA_REG_STCU2_MBSH_MBS82_POS                                       RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBSH_MBS82_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS83 (RO) */
#define RBA_REG_STCU2_MBSH_MBS83_POS                                       RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBSH_MBS83_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS84 (RO) */
#define RBA_REG_STCU2_MBSH_MBS84_POS                                       RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBSH_MBS84_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS85 (RO) */
#define RBA_REG_STCU2_MBSH_MBS85_POS                                       RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBSH_MBS85_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS86 (RO) */
#define RBA_REG_STCU2_MBSH_MBS86_POS                                       RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBSH_MBS86_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS87 (RO) */
#define RBA_REG_STCU2_MBSH_MBS87_POS                                       RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBSH_MBS87_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS88 (RO) */
#define RBA_REG_STCU2_MBSH_MBS88_POS                                       RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBSH_MBS88_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS89 (RO) */
#define RBA_REG_STCU2_MBSH_MBS89_POS                                       RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBSH_MBS89_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS90 (RO) */
#define RBA_REG_STCU2_MBSH_MBS90_POS                                       RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBSH_MBS90_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS91 (RO) */
#define RBA_REG_STCU2_MBSH_MBS91_POS                                       RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBSH_MBS91_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS92 (RO) */
#define RBA_REG_STCU2_MBSH_MBS92_POS                                       RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBSH_MBS92_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS93 (RO) */
#define RBA_REG_STCU2_MBSH_MBS93_POS                                       RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBSH_MBS93_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS94 (RO) */
#define RBA_REG_STCU2_MBSH_MBS94_POS                                       RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBSH_MBS94_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSH_MBS95 (RO) */
#define RBA_REG_STCU2_MBSH_MBS95_POS                                       RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBSH_MBS95_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE0 (RO) */
#define RBA_REG_STCU2_MBEL_MBE0_POS                                        RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBEL_MBE0_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE1 (RO) */
#define RBA_REG_STCU2_MBEL_MBE1_POS                                        RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBEL_MBE1_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE2 (RO) */
#define RBA_REG_STCU2_MBEL_MBE2_POS                                        RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBEL_MBE2_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE3 (RO) */
#define RBA_REG_STCU2_MBEL_MBE3_POS                                        RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBEL_MBE3_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE4 (RO) */
#define RBA_REG_STCU2_MBEL_MBE4_POS                                        RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBEL_MBE4_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE5 (RO) */
#define RBA_REG_STCU2_MBEL_MBE5_POS                                        RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBEL_MBE5_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE6 (RO) */
#define RBA_REG_STCU2_MBEL_MBE6_POS                                        RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBEL_MBE6_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE7 (RO) */
#define RBA_REG_STCU2_MBEL_MBE7_POS                                        RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBEL_MBE7_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE8 (RO) */
#define RBA_REG_STCU2_MBEL_MBE8_POS                                        RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBEL_MBE8_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE9 (RO) */
#define RBA_REG_STCU2_MBEL_MBE9_POS                                        RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBEL_MBE9_LEN                                        RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE10 (RO) */
#define RBA_REG_STCU2_MBEL_MBE10_POS                                       RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBEL_MBE10_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE11 (RO) */
#define RBA_REG_STCU2_MBEL_MBE11_POS                                       RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBEL_MBE11_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE12 (RO) */
#define RBA_REG_STCU2_MBEL_MBE12_POS                                       RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBEL_MBE12_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE13 (RO) */
#define RBA_REG_STCU2_MBEL_MBE13_POS                                       RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBEL_MBE13_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE14 (RO) */
#define RBA_REG_STCU2_MBEL_MBE14_POS                                       RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBEL_MBE14_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE15 (RO) */
#define RBA_REG_STCU2_MBEL_MBE15_POS                                       RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBEL_MBE15_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE16 (RO) */
#define RBA_REG_STCU2_MBEL_MBE16_POS                                       RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBEL_MBE16_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE17 (RO) */
#define RBA_REG_STCU2_MBEL_MBE17_POS                                       RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBEL_MBE17_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE18 (RO) */
#define RBA_REG_STCU2_MBEL_MBE18_POS                                       RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBEL_MBE18_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE19 (RO) */
#define RBA_REG_STCU2_MBEL_MBE19_POS                                       RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBEL_MBE19_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE20 (RO) */
#define RBA_REG_STCU2_MBEL_MBE20_POS                                       RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBEL_MBE20_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE21 (RO) */
#define RBA_REG_STCU2_MBEL_MBE21_POS                                       RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBEL_MBE21_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE22 (RO) */
#define RBA_REG_STCU2_MBEL_MBE22_POS                                       RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBEL_MBE22_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE23 (RO) */
#define RBA_REG_STCU2_MBEL_MBE23_POS                                       RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBEL_MBE23_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE24 (RO) */
#define RBA_REG_STCU2_MBEL_MBE24_POS                                       RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBEL_MBE24_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE25 (RO) */
#define RBA_REG_STCU2_MBEL_MBE25_POS                                       RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBEL_MBE25_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE26 (RO) */
#define RBA_REG_STCU2_MBEL_MBE26_POS                                       RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBEL_MBE26_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE27 (RO) */
#define RBA_REG_STCU2_MBEL_MBE27_POS                                       RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBEL_MBE27_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE28 (RO) */
#define RBA_REG_STCU2_MBEL_MBE28_POS                                       RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBEL_MBE28_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE29 (RO) */
#define RBA_REG_STCU2_MBEL_MBE29_POS                                       RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBEL_MBE29_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE30 (RO) */
#define RBA_REG_STCU2_MBEL_MBE30_POS                                       RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBEL_MBE30_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEL_MBE31 (RO) */
#define RBA_REG_STCU2_MBEL_MBE31_POS                                       RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBEL_MBE31_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE32 (RO) */
#define RBA_REG_STCU2_MBEM_MBE32_POS                                       RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBEM_MBE32_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE33 (RO) */
#define RBA_REG_STCU2_MBEM_MBE33_POS                                       RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBEM_MBE33_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE34 (RO) */
#define RBA_REG_STCU2_MBEM_MBE34_POS                                       RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBEM_MBE34_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE35 (RO) */
#define RBA_REG_STCU2_MBEM_MBE35_POS                                       RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBEM_MBE35_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE36 (RO) */
#define RBA_REG_STCU2_MBEM_MBE36_POS                                       RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBEM_MBE36_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE37 (RO) */
#define RBA_REG_STCU2_MBEM_MBE37_POS                                       RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBEM_MBE37_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE38 (RO) */
#define RBA_REG_STCU2_MBEM_MBE38_POS                                       RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBEM_MBE38_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE39 (RO) */
#define RBA_REG_STCU2_MBEM_MBE39_POS                                       RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBEM_MBE39_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE40 (RO) */
#define RBA_REG_STCU2_MBEM_MBE40_POS                                       RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBEM_MBE40_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE41 (RO) */
#define RBA_REG_STCU2_MBEM_MBE41_POS                                       RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBEM_MBE41_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE42 (RO) */
#define RBA_REG_STCU2_MBEM_MBE42_POS                                       RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBEM_MBE42_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE43 (RO) */
#define RBA_REG_STCU2_MBEM_MBE43_POS                                       RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBEM_MBE43_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE44 (RO) */
#define RBA_REG_STCU2_MBEM_MBE44_POS                                       RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBEM_MBE44_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE45 (RO) */
#define RBA_REG_STCU2_MBEM_MBE45_POS                                       RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBEM_MBE45_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE46 (RO) */
#define RBA_REG_STCU2_MBEM_MBE46_POS                                       RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBEM_MBE46_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE47 (RO) */
#define RBA_REG_STCU2_MBEM_MBE47_POS                                       RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBEM_MBE47_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE48 (RO) */
#define RBA_REG_STCU2_MBEM_MBE48_POS                                       RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBEM_MBE48_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE49 (RO) */
#define RBA_REG_STCU2_MBEM_MBE49_POS                                       RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBEM_MBE49_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE50 (RO) */
#define RBA_REG_STCU2_MBEM_MBE50_POS                                       RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBEM_MBE50_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE51 (RO) */
#define RBA_REG_STCU2_MBEM_MBE51_POS                                       RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBEM_MBE51_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE52 (RO) */
#define RBA_REG_STCU2_MBEM_MBE52_POS                                       RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBEM_MBE52_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE53 (RO) */
#define RBA_REG_STCU2_MBEM_MBE53_POS                                       RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBEM_MBE53_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE54 (RO) */
#define RBA_REG_STCU2_MBEM_MBE54_POS                                       RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBEM_MBE54_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE55 (RO) */
#define RBA_REG_STCU2_MBEM_MBE55_POS                                       RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBEM_MBE55_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE56 (RO) */
#define RBA_REG_STCU2_MBEM_MBE56_POS                                       RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBEM_MBE56_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE57 (RO) */
#define RBA_REG_STCU2_MBEM_MBE57_POS                                       RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBEM_MBE57_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE58 (RO) */
#define RBA_REG_STCU2_MBEM_MBE58_POS                                       RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBEM_MBE58_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE59 (RO) */
#define RBA_REG_STCU2_MBEM_MBE59_POS                                       RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBEM_MBE59_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE60 (RO) */
#define RBA_REG_STCU2_MBEM_MBE60_POS                                       RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBEM_MBE60_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE61 (RO) */
#define RBA_REG_STCU2_MBEM_MBE61_POS                                       RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBEM_MBE61_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE62 (RO) */
#define RBA_REG_STCU2_MBEM_MBE62_POS                                       RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBEM_MBE62_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEM_MBE63 (RO) */
#define RBA_REG_STCU2_MBEM_MBE63_POS                                       RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBEM_MBE63_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE64 (RO) */
#define RBA_REG_STCU2_MBEH_MBE64_POS                                       RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBEH_MBE64_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE65 (RO) */
#define RBA_REG_STCU2_MBEH_MBE65_POS                                       RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBEH_MBE65_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE66 (RO) */
#define RBA_REG_STCU2_MBEH_MBE66_POS                                       RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBEH_MBE66_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE67 (RO) */
#define RBA_REG_STCU2_MBEH_MBE67_POS                                       RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBEH_MBE67_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE68 (RO) */
#define RBA_REG_STCU2_MBEH_MBE68_POS                                       RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBEH_MBE68_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE69 (RO) */
#define RBA_REG_STCU2_MBEH_MBE69_POS                                       RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBEH_MBE69_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE70 (RO) */
#define RBA_REG_STCU2_MBEH_MBE70_POS                                       RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBEH_MBE70_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE71 (RO) */
#define RBA_REG_STCU2_MBEH_MBE71_POS                                       RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBEH_MBE71_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE72 (RO) */
#define RBA_REG_STCU2_MBEH_MBE72_POS                                       RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBEH_MBE72_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE73 (RO) */
#define RBA_REG_STCU2_MBEH_MBE73_POS                                       RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBEH_MBE73_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE74 (RO) */
#define RBA_REG_STCU2_MBEH_MBE74_POS                                       RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBEH_MBE74_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE75 (RO) */
#define RBA_REG_STCU2_MBEH_MBE75_POS                                       RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBEH_MBE75_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE76 (RO) */
#define RBA_REG_STCU2_MBEH_MBE76_POS                                       RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBEH_MBE76_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE77 (RO) */
#define RBA_REG_STCU2_MBEH_MBE77_POS                                       RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBEH_MBE77_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE78 (RO) */
#define RBA_REG_STCU2_MBEH_MBE78_POS                                       RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBEH_MBE78_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE79 (RO) */
#define RBA_REG_STCU2_MBEH_MBE79_POS                                       RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBEH_MBE79_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE80 (RO) */
#define RBA_REG_STCU2_MBEH_MBE80_POS                                       RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBEH_MBE80_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE81 (RO) */
#define RBA_REG_STCU2_MBEH_MBE81_POS                                       RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBEH_MBE81_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE82 (RO) */
#define RBA_REG_STCU2_MBEH_MBE82_POS                                       RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBEH_MBE82_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE83 (RO) */
#define RBA_REG_STCU2_MBEH_MBE83_POS                                       RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBEH_MBE83_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE84 (RO) */
#define RBA_REG_STCU2_MBEH_MBE84_POS                                       RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBEH_MBE84_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE85 (RO) */
#define RBA_REG_STCU2_MBEH_MBE85_POS                                       RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBEH_MBE85_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE86 (RO) */
#define RBA_REG_STCU2_MBEH_MBE86_POS                                       RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBEH_MBE86_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE87 (RO) */
#define RBA_REG_STCU2_MBEH_MBE87_POS                                       RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBEH_MBE87_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE88 (RO) */
#define RBA_REG_STCU2_MBEH_MBE88_POS                                       RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBEH_MBE88_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE89 (RO) */
#define RBA_REG_STCU2_MBEH_MBE89_POS                                       RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBEH_MBE89_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE90 (RO) */
#define RBA_REG_STCU2_MBEH_MBE90_POS                                       RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBEH_MBE90_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE91 (RO) */
#define RBA_REG_STCU2_MBEH_MBE91_POS                                       RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBEH_MBE91_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE92 (RO) */
#define RBA_REG_STCU2_MBEH_MBE92_POS                                       RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBEH_MBE92_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE93 (RO) */
#define RBA_REG_STCU2_MBEH_MBE93_POS                                       RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBEH_MBE93_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE94 (RO) */
#define RBA_REG_STCU2_MBEH_MBE94_POS                                       RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBEH_MBE94_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEH_MBE95 (RO) */
#define RBA_REG_STCU2_MBEH_MBE95_POS                                       RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBEH_MBE95_LEN                                       RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW0 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW0_POS                                    RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBSLSW_MBSSW0_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW1 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW1_POS                                    RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBSLSW_MBSSW1_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW2 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW2_POS                                    RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBSLSW_MBSSW2_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW3 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW3_POS                                    RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBSLSW_MBSSW3_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW4 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW4_POS                                    RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBSLSW_MBSSW4_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW5 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW5_POS                                    RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBSLSW_MBSSW5_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW6 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW6_POS                                    RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBSLSW_MBSSW6_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW7 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW7_POS                                    RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBSLSW_MBSSW7_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW8 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW8_POS                                    RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBSLSW_MBSSW8_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW9 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW9_POS                                    RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBSLSW_MBSSW9_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW10 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW10_POS                                   RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBSLSW_MBSSW10_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW11 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW11_POS                                   RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBSLSW_MBSSW11_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW12 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW12_POS                                   RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBSLSW_MBSSW12_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW13 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW13_POS                                   RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBSLSW_MBSSW13_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW14 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW14_POS                                   RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBSLSW_MBSSW14_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW15 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW15_POS                                   RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBSLSW_MBSSW15_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW16 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW16_POS                                   RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBSLSW_MBSSW16_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW17 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW17_POS                                   RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBSLSW_MBSSW17_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW18 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW18_POS                                   RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBSLSW_MBSSW18_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW19 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW19_POS                                   RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBSLSW_MBSSW19_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW20 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW20_POS                                   RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBSLSW_MBSSW20_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW21 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW21_POS                                   RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBSLSW_MBSSW21_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW22 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW22_POS                                   RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBSLSW_MBSSW22_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW23 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW23_POS                                   RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBSLSW_MBSSW23_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW24 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW24_POS                                   RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBSLSW_MBSSW24_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW25 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW25_POS                                   RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBSLSW_MBSSW25_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW26 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW26_POS                                   RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBSLSW_MBSSW26_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW27 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW27_POS                                   RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBSLSW_MBSSW27_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW28 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW28_POS                                   RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBSLSW_MBSSW28_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW29 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW29_POS                                   RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBSLSW_MBSSW29_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW30 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW30_POS                                   RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBSLSW_MBSSW30_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSLSW_MBSSW31 (RO) */
#define RBA_REG_STCU2_MBSLSW_MBSSW31_POS                                   RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBSLSW_MBSSW31_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW32 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW32_POS                                   RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBSMSW_MBSSW32_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW33 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW33_POS                                   RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBSMSW_MBSSW33_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW34 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW34_POS                                   RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBSMSW_MBSSW34_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW35 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW35_POS                                   RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBSMSW_MBSSW35_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW36 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW36_POS                                   RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBSMSW_MBSSW36_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW37 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW37_POS                                   RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBSMSW_MBSSW37_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW38 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW38_POS                                   RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBSMSW_MBSSW38_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW39 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW39_POS                                   RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBSMSW_MBSSW39_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW40 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW40_POS                                   RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBSMSW_MBSSW40_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW41 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW41_POS                                   RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBSMSW_MBSSW41_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW42 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW42_POS                                   RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBSMSW_MBSSW42_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW43 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW43_POS                                   RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBSMSW_MBSSW43_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW44 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW44_POS                                   RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBSMSW_MBSSW44_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW45 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW45_POS                                   RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBSMSW_MBSSW45_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW46 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW46_POS                                   RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBSMSW_MBSSW46_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW47 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW47_POS                                   RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBSMSW_MBSSW47_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW48 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW48_POS                                   RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBSMSW_MBSSW48_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW49 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW49_POS                                   RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBSMSW_MBSSW49_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW50 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW50_POS                                   RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBSMSW_MBSSW50_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW51 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW51_POS                                   RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBSMSW_MBSSW51_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW52 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW52_POS                                   RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBSMSW_MBSSW52_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW53 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW53_POS                                   RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBSMSW_MBSSW53_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW54 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW54_POS                                   RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBSMSW_MBSSW54_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW55 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW55_POS                                   RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBSMSW_MBSSW55_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW56 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW56_POS                                   RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBSMSW_MBSSW56_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW57 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW57_POS                                   RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBSMSW_MBSSW57_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW58 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW58_POS                                   RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBSMSW_MBSSW58_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW59 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW59_POS                                   RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBSMSW_MBSSW59_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW60 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW60_POS                                   RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBSMSW_MBSSW60_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW61 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW61_POS                                   RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBSMSW_MBSSW61_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW62 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW62_POS                                   RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBSMSW_MBSSW62_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSMSW_MBSSW63 (RO) */
#define RBA_REG_STCU2_MBSMSW_MBSSW63_POS                                   RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBSMSW_MBSSW63_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW64 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW64_POS                                   RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBSHSW_MBSSW64_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW65 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW65_POS                                   RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBSHSW_MBSSW65_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW66 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW66_POS                                   RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBSHSW_MBSSW66_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW67 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW67_POS                                   RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBSHSW_MBSSW67_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW68 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW68_POS                                   RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBSHSW_MBSSW68_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW69 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW69_POS                                   RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBSHSW_MBSSW69_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW70 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW70_POS                                   RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBSHSW_MBSSW70_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW71 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW71_POS                                   RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBSHSW_MBSSW71_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW72 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW72_POS                                   RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBSHSW_MBSSW72_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW73 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW73_POS                                   RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBSHSW_MBSSW73_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW74 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW74_POS                                   RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBSHSW_MBSSW74_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW75 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW75_POS                                   RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBSHSW_MBSSW75_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW76 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW76_POS                                   RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBSHSW_MBSSW76_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW77 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW77_POS                                   RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBSHSW_MBSSW77_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW78 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW78_POS                                   RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBSHSW_MBSSW78_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW79 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW79_POS                                   RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBSHSW_MBSSW79_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW80 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW80_POS                                   RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBSHSW_MBSSW80_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW81 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW81_POS                                   RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBSHSW_MBSSW81_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW82 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW82_POS                                   RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBSHSW_MBSSW82_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW83 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW83_POS                                   RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBSHSW_MBSSW83_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW84 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW84_POS                                   RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBSHSW_MBSSW84_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW85 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW85_POS                                   RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBSHSW_MBSSW85_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW86 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW86_POS                                   RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBSHSW_MBSSW86_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW87 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW87_POS                                   RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBSHSW_MBSSW87_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW88 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW88_POS                                   RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBSHSW_MBSSW88_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW89 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW89_POS                                   RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBSHSW_MBSSW89_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW90 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW90_POS                                   RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBSHSW_MBSSW90_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW91 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW91_POS                                   RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBSHSW_MBSSW91_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW92 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW92_POS                                   RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBSHSW_MBSSW92_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW93 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW93_POS                                   RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBSHSW_MBSSW93_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW94 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW94_POS                                   RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBSHSW_MBSSW94_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBSHSW_MBSSW95 (RO) */
#define RBA_REG_STCU2_MBSHSW_MBSSW95_POS                                   RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBSHSW_MBSSW95_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW0 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW0_POS                                    RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBELSW_MBESW0_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW1 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW1_POS                                    RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBELSW_MBESW1_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW2 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW2_POS                                    RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBELSW_MBESW2_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW3 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW3_POS                                    RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBELSW_MBESW3_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW4 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW4_POS                                    RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBELSW_MBESW4_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW5 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW5_POS                                    RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBELSW_MBESW5_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW6 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW6_POS                                    RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBELSW_MBESW6_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW7 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW7_POS                                    RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBELSW_MBESW7_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW8 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW8_POS                                    RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBELSW_MBESW8_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW9 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW9_POS                                    RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBELSW_MBESW9_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW10 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW10_POS                                   RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBELSW_MBESW10_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW11 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW11_POS                                   RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBELSW_MBESW11_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW12 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW12_POS                                   RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBELSW_MBESW12_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW13 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW13_POS                                   RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBELSW_MBESW13_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW14 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW14_POS                                   RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBELSW_MBESW14_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW15 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW15_POS                                   RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBELSW_MBESW15_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW16 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW16_POS                                   RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBELSW_MBESW16_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW17 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW17_POS                                   RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBELSW_MBESW17_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW18 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW18_POS                                   RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBELSW_MBESW18_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW19 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW19_POS                                   RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBELSW_MBESW19_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW20 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW20_POS                                   RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBELSW_MBESW20_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW21 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW21_POS                                   RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBELSW_MBESW21_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW22 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW22_POS                                   RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBELSW_MBESW22_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW23 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW23_POS                                   RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBELSW_MBESW23_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW24 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW24_POS                                   RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBELSW_MBESW24_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW25 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW25_POS                                   RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBELSW_MBESW25_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW26 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW26_POS                                   RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBELSW_MBESW26_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW27 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW27_POS                                   RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBELSW_MBESW27_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW28 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW28_POS                                   RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBELSW_MBESW28_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW29 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW29_POS                                   RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBELSW_MBESW29_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW30 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW30_POS                                   RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBELSW_MBESW30_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBELSW_MBESW31 (RO) */
#define RBA_REG_STCU2_MBELSW_MBESW31_POS                                   RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBELSW_MBESW31_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW32 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW32_POS                                   RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBEMSW_MBESW32_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW33 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW33_POS                                   RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBEMSW_MBESW33_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW34 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW34_POS                                   RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBEMSW_MBESW34_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW35 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW35_POS                                   RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBEMSW_MBESW35_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW36 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW36_POS                                   RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBEMSW_MBESW36_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW37 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW37_POS                                   RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBEMSW_MBESW37_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW38 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW38_POS                                   RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBEMSW_MBESW38_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW39 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW39_POS                                   RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBEMSW_MBESW39_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW40 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW40_POS                                   RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBEMSW_MBESW40_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW41 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW41_POS                                   RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBEMSW_MBESW41_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW42 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW42_POS                                   RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBEMSW_MBESW42_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW43 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW43_POS                                   RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBEMSW_MBESW43_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW44 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW44_POS                                   RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBEMSW_MBESW44_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW45 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW45_POS                                   RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBEMSW_MBESW45_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW46 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW46_POS                                   RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBEMSW_MBESW46_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW47 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW47_POS                                   RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBEMSW_MBESW47_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW48 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW48_POS                                   RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBEMSW_MBESW48_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW49 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW49_POS                                   RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBEMSW_MBESW49_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW50 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW50_POS                                   RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBEMSW_MBESW50_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW51 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW51_POS                                   RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBEMSW_MBESW51_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW52 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW52_POS                                   RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBEMSW_MBESW52_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW53 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW53_POS                                   RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBEMSW_MBESW53_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW54 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW54_POS                                   RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBEMSW_MBESW54_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW55 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW55_POS                                   RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBEMSW_MBESW55_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW56 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW56_POS                                   RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBEMSW_MBESW56_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW57 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW57_POS                                   RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBEMSW_MBESW57_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW58 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW58_POS                                   RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBEMSW_MBESW58_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW59 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW59_POS                                   RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBEMSW_MBESW59_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW60 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW60_POS                                   RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBEMSW_MBESW60_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW61 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW61_POS                                   RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBEMSW_MBESW61_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW62 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW62_POS                                   RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBEMSW_MBESW62_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEMSW_MBESW63 (RO) */
#define RBA_REG_STCU2_MBEMSW_MBESW63_POS                                   RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBEMSW_MBESW63_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW64 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW64_POS                                   RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBEHSW_MBESW64_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW65 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW65_POS                                   RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBEHSW_MBESW65_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW66 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW66_POS                                   RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBEHSW_MBESW66_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW67 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW67_POS                                   RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBEHSW_MBESW67_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW68 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW68_POS                                   RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBEHSW_MBESW68_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW69 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW69_POS                                   RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBEHSW_MBESW69_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW70 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW70_POS                                   RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBEHSW_MBESW70_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW71 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW71_POS                                   RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBEHSW_MBESW71_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW72 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW72_POS                                   RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBEHSW_MBESW72_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW73 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW73_POS                                   RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBEHSW_MBESW73_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW74 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW74_POS                                   RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBEHSW_MBESW74_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW75 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW75_POS                                   RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBEHSW_MBESW75_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW76 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW76_POS                                   RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBEHSW_MBESW76_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW77 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW77_POS                                   RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBEHSW_MBESW77_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW78 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW78_POS                                   RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBEHSW_MBESW78_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW79 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW79_POS                                   RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBEHSW_MBESW79_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW80 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW80_POS                                   RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBEHSW_MBESW80_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW81 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW81_POS                                   RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBEHSW_MBESW81_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW82 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW82_POS                                   RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBEHSW_MBESW82_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW83 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW83_POS                                   RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBEHSW_MBESW83_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW84 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW84_POS                                   RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBEHSW_MBESW84_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW85 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW85_POS                                   RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBEHSW_MBESW85_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW86 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW86_POS                                   RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBEHSW_MBESW86_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW87 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW87_POS                                   RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBEHSW_MBESW87_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW88 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW88_POS                                   RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBEHSW_MBESW88_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW89 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW89_POS                                   RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBEHSW_MBESW89_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW90 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW90_POS                                   RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBEHSW_MBESW90_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW91 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW91_POS                                   RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBEHSW_MBESW91_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW92 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW92_POS                                   RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBEHSW_MBESW92_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW93 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW93_POS                                   RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBEHSW_MBESW93_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW94 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW94_POS                                   RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBEHSW_MBESW94_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBEHSW_MBESW95 (RO) */
#define RBA_REG_STCU2_MBEHSW_MBESW95_POS                                   RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBEHSW_MBESW95_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM0 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM0_POS                                    RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBCFML_MBCFM0_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM1 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM1_POS                                    RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBCFML_MBCFM1_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM2 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM2_POS                                    RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBCFML_MBCFM2_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM3 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM3_POS                                    RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBCFML_MBCFM3_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM4 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM4_POS                                    RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBCFML_MBCFM4_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM5 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM5_POS                                    RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBCFML_MBCFM5_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM6 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM6_POS                                    RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBCFML_MBCFM6_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM7 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM7_POS                                    RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBCFML_MBCFM7_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM8 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM8_POS                                    RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBCFML_MBCFM8_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM9 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM9_POS                                    RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBCFML_MBCFM9_LEN                                    RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM10 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM10_POS                                   RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBCFML_MBCFM10_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM11 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM11_POS                                   RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBCFML_MBCFM11_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM12 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM12_POS                                   RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBCFML_MBCFM12_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM13 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM13_POS                                   RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBCFML_MBCFM13_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM14 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM14_POS                                   RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBCFML_MBCFM14_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM15 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM15_POS                                   RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBCFML_MBCFM15_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM16 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM16_POS                                   RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBCFML_MBCFM16_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM17 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM17_POS                                   RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBCFML_MBCFM17_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM18 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM18_POS                                   RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBCFML_MBCFM18_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM19 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM19_POS                                   RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBCFML_MBCFM19_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM20 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM20_POS                                   RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBCFML_MBCFM20_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM21 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM21_POS                                   RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBCFML_MBCFM21_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM22 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM22_POS                                   RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBCFML_MBCFM22_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM23 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM23_POS                                   RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBCFML_MBCFM23_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM24 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM24_POS                                   RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBCFML_MBCFM24_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM25 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM25_POS                                   RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBCFML_MBCFM25_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM26 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM26_POS                                   RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBCFML_MBCFM26_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM27 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM27_POS                                   RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBCFML_MBCFM27_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM28 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM28_POS                                   RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBCFML_MBCFM28_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM29 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM29_POS                                   RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBCFML_MBCFM29_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM30 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM30_POS                                   RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBCFML_MBCFM30_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFML_MBUFM31 (RO) */
#define RBA_REG_STCU2_MBCFML_MBCFM31_POS                                   RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBCFML_MBCFM31_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM32 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM32_POS                                   RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBCFMM_MBCFM32_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM33 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM33_POS                                   RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBCFMM_MBCFM33_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM34 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM34_POS                                   RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBCFMM_MBCFM34_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM35 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM35_POS                                   RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBCFMM_MBCFM35_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM36 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM36_POS                                   RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBCFMM_MBCFM36_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM37 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM37_POS                                   RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBCFMM_MBCFM37_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM38 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM38_POS                                   RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBCFMM_MBCFM38_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM39 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM39_POS                                   RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBCFMM_MBCFM39_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM40 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM40_POS                                   RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBCFMM_MBCFM40_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM41 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM41_POS                                   RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBCFMM_MBCFM41_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM42 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM42_POS                                   RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBCFMM_MBCFM42_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM43 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM43_POS                                   RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBCFMM_MBCFM43_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM44 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM44_POS                                   RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBCFMM_MBCFM44_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM45 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM45_POS                                   RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBCFMM_MBCFM45_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM46 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM46_POS                                   RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBCFMM_MBCFM46_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM47 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM47_POS                                   RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBCFMM_MBCFM47_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM48 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM48_POS                                   RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBCFMM_MBCFM48_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM49 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM49_POS                                   RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBCFMM_MBCFM49_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM50 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM50_POS                                   RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBCFMM_MBCFM50_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM51 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM51_POS                                   RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBCFMM_MBCFM51_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM52 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM52_POS                                   RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBCFMM_MBCFM52_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM53 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM53_POS                                   RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBCFMM_MBCFM53_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM54 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM54_POS                                   RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBCFMM_MBCFM54_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM55 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM55_POS                                   RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBCFMM_MBCFM55_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM56 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM56_POS                                   RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBCFMM_MBCFM56_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM57 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM57_POS                                   RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBCFMM_MBCFM57_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM58 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM58_POS                                   RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBCFMM_MBCFM58_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM59 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM59_POS                                   RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBCFMM_MBCFM59_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM60 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM60_POS                                   RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBCFMM_MBCFM60_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM61 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM61_POS                                   RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBCFMM_MBCFM61_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM62 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM62_POS                                   RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBCFMM_MBCFM62_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMM_MBUFM63 (RO) */
#define RBA_REG_STCU2_MBCFMM_MBCFM63_POS                                   RBA_REG_STCU2_UL(31)
#define RBA_REG_STCU2_MBCFMM_MBCFM63_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM64 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM64_POS                                   RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_MBCFMH_MBCFM64_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM65 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM65_POS                                   RBA_REG_STCU2_UL(1)
#define RBA_REG_STCU2_MBCFMH_MBCFM65_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM66 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM66_POS                                   RBA_REG_STCU2_UL(2)
#define RBA_REG_STCU2_MBCFMH_MBCFM66_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM67 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM67_POS                                   RBA_REG_STCU2_UL(3)
#define RBA_REG_STCU2_MBCFMH_MBCFM67_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM68 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM68_POS                                   RBA_REG_STCU2_UL(4)
#define RBA_REG_STCU2_MBCFMH_MBCFM68_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM69 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM69_POS                                   RBA_REG_STCU2_UL(5)
#define RBA_REG_STCU2_MBCFMH_MBCFM69_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM70 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM70_POS                                   RBA_REG_STCU2_UL(6)
#define RBA_REG_STCU2_MBCFMH_MBCFM70_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM71 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM71_POS                                   RBA_REG_STCU2_UL(7)
#define RBA_REG_STCU2_MBCFMH_MBCFM71_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM72 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM72_POS                                   RBA_REG_STCU2_UL(8)
#define RBA_REG_STCU2_MBCFMH_MBCFM72_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM73 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM73_POS                                   RBA_REG_STCU2_UL(9)
#define RBA_REG_STCU2_MBCFMH_MBCFM73_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM74 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM74_POS                                   RBA_REG_STCU2_UL(10)
#define RBA_REG_STCU2_MBCFMH_MBCFM74_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM75 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM75_POS                                   RBA_REG_STCU2_UL(11)
#define RBA_REG_STCU2_MBCFMH_MBCFM75_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM76 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM76_POS                                   RBA_REG_STCU2_UL(12)
#define RBA_REG_STCU2_MBCFMH_MBCFM76_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM77 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM77_POS                                   RBA_REG_STCU2_UL(13)
#define RBA_REG_STCU2_MBCFMH_MBCFM77_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM78 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM78_POS                                   RBA_REG_STCU2_UL(14)
#define RBA_REG_STCU2_MBCFMH_MBCFM78_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM79 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM79_POS                                   RBA_REG_STCU2_UL(15)
#define RBA_REG_STCU2_MBCFMH_MBCFM79_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM80 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM80_POS                                   RBA_REG_STCU2_UL(16)
#define RBA_REG_STCU2_MBCFMH_MBCFM80_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM81 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM81_POS                                   RBA_REG_STCU2_UL(17)
#define RBA_REG_STCU2_MBCFMH_MBCFM81_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM82 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM82_POS                                   RBA_REG_STCU2_UL(18)
#define RBA_REG_STCU2_MBCFMH_MBCFM82_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM83 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM83_POS                                   RBA_REG_STCU2_UL(19)
#define RBA_REG_STCU2_MBCFMH_MBCFM83_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM84 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM84_POS                                   RBA_REG_STCU2_UL(20)
#define RBA_REG_STCU2_MBCFMH_MBCFM84_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM85 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM85_POS                                   RBA_REG_STCU2_UL(21)
#define RBA_REG_STCU2_MBCFMH_MBCFM85_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM86 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM86_POS                                   RBA_REG_STCU2_UL(22)
#define RBA_REG_STCU2_MBCFMH_MBCFM86_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM87 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM87_POS                                   RBA_REG_STCU2_UL(23)
#define RBA_REG_STCU2_MBCFMH_MBCFM87_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM88 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM88_POS                                   RBA_REG_STCU2_UL(24)
#define RBA_REG_STCU2_MBCFMH_MBCFM88_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM89 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM89_POS                                   RBA_REG_STCU2_UL(25)
#define RBA_REG_STCU2_MBCFMH_MBCFM89_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM90 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM90_POS                                   RBA_REG_STCU2_UL(26)
#define RBA_REG_STCU2_MBCFMH_MBCFM90_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM91 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM91_POS                                   RBA_REG_STCU2_UL(27)
#define RBA_REG_STCU2_MBCFMH_MBCFM91_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM92 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM92_POS                                   RBA_REG_STCU2_UL(28)
#define RBA_REG_STCU2_MBCFMH_MBCFM92_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM93 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM93_POS                                   RBA_REG_STCU2_UL(29)
#define RBA_REG_STCU2_MBCFMH_MBCFM93_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM94 (RO) */
#define RBA_REG_STCU2_MBCFMH_MBCFM94_POS                                   RBA_REG_STCU2_UL(30)
#define RBA_REG_STCU2_MBCFMH_MBCFM94_LEN                                   RBA_REG_STCU2_UL(1)

/* RBA_REG_STCU2_MBUFMH_MBUFM95 (RO) */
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

/* RBA_REG_STCU2_LB_PRPGL_PRPGX (RW) */
#define RBA_REG_STCU2_LB_PRPGL_PRPGX_POS                                   RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LB_PRPGL_PRPGX_LEN                                   RBA_REG_STCU2_UL(32)

/* RBA_REG_STCU2_LB_PRPGH_PRPGX (RW) */
#define RBA_REG_STCU2_LB_PRPGH_PRPGX_POS                                   RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LB_PRPGH_PRPGX_LEN                                   RBA_REG_STCU2_UL(32)

/* RBA_REG_STCU2_LB_MISREL_MISREX (RW) */
#define RBA_REG_STCU2_LB_MISREL_MISREX_POS                                 RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LB_MISREL_MISREX_LEN                                 RBA_REG_STCU2_UL(32)

/* RBA_REG_STCU2_LB_MISREH_MISREX (RW) */
#define RBA_REG_STCU2_LB_MISREH_MISREX_POS                                 RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LB_MISREH_MISREX_LEN                                 RBA_REG_STCU2_UL(32)

/* RBA_REG_STCU2_LB_MISRRL_MISRRX (RO) */
#define RBA_REG_STCU2_LB_MISRRL_MISRRX_POS                                 RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LB_MISRRL_MISRRX_LEN                                 RBA_REG_STCU2_UL(32)

/* RBA_REG_STCU2_LB_MISRRH_MISRRX (RO) */
#define RBA_REG_STCU2_LB_MISRRH_MISRRX_POS                                 RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LB_MISRRH_MISRRX_LEN                                 RBA_REG_STCU2_UL(32)

/* RBA_REG_STCU2_LB_MISRELSW_MISRESWX (RW) */
#define RBA_REG_STCU2_LB_MISRELSW_MISRESWX_POS                             RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LB_MISRELSW_MISRESWX_LEN                             RBA_REG_STCU2_UL(32)

/* RBA_REG_STCU2_LB_MISREHSW_MISRESWX (RW) */
#define RBA_REG_STCU2_LB_MISREHSW_MISRESWX_POS                             RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LB_MISREHSW_MISRESWX_LEN                             RBA_REG_STCU2_UL(32)

/* RBA_REG_STCU2_LB_MISRRLSW_MISRRSWX (RO) */
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSWX_POS                             RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LB_MISRRLSW_MISRRSWX_LEN                             RBA_REG_STCU2_UL(32)

/* RBA_REG_STCU2_LB_MISRRHSW_MISRRSWX (RO) */
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSWX_POS                             RBA_REG_STCU2_UL(0)
#define RBA_REG_STCU2_LB_MISRRHSW_MISRRSWX_LEN                             RBA_REG_STCU2_UL(32)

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
