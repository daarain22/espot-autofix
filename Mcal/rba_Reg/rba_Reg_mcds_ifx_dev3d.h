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

#ifndef RBA_MCDS_IFX_DEV3D_H
#define RBA_MCDS_IFX_DEV3D_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_MCDS_UL(x) x##UL

typedef struct
{
    volatile uint32 MCXCCL;
    volatile uint32 MCXLMT;
    volatile uint32 MCXCNT;
    volatile uint32 RESERVED[1];
} rba_Reg_MCDS_Cntr_Ctrl_tst;

typedef struct
{
    volatile uint32 BND;
    volatile uint32 RNG;
    volatile uint32 RESERVED[2];
} rba_Reg_MCDS_Comp_tst;

typedef struct
{
    volatile uint32 BND;
    volatile uint32 RNG;
    volatile uint32 MAP_MSK;
    volatile uint32 RESERVED[1];
} rba_Reg_MCDS_Lokptbl_tst;

typedef struct
{
    volatile uint32 BND;
    volatile uint32 HBND;
    volatile uint32 RNG;
    volatile uint32 HRNG;
    volatile uint32 MSK;
    volatile uint32 HMSK;
    volatile uint32 RESERVED[1];
    volatile uint32 SGN;
} rba_Reg_MCDS_Comp_Hbnd_tst;
typedef struct
{
    volatile uint32 BND;
    volatile uint32 RNG;
    volatile uint32 MSK;
    volatile uint32 SGN;
} rba_Reg_Comp_Brms_tst;

typedef struct
{
    volatile uint32 DCSTS;
    volatile uint32 CID;
    volatile uint32 CIP;
    volatile uint32 RESERVED0[125];
    volatile uint32 PALLUTD;
    volatile uint32 PALLUTA;
    volatile uint32 RESERVED1[2];
    rba_Reg_MCDS_Lokptbl_tst       PAL[4];
    volatile uint32 RESERVED2[108];
    rba_Reg_MCDS_Comp_tst          EA[8];
    rba_Reg_MCDS_Comp_Hbnd_tst     WD[4];
    volatile uint32 RESERVED3[192];
    volatile uint32 EVT[16];
    volatile uint32 RESERVED4[16];
    volatile uint32 ACT[23];
    volatile uint32 RESERVED5[201];
    rba_Reg_Comp_Brms_tst          ID[2];
    volatile uint32 RESERVED6[248];
    rba_Reg_MCDS_Comp_tst          IP[6];
    volatile uint32 RESERVED7[1000];
} rba_Reg_Tcx_Tci_tst;
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module MCDS on TC27x-DA
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 CLC;                                             // [0xF00E8000] : Clock Control Register
    volatile uint32 OCS;                                             // [0xF00E8004] : OCDS Control and Status
    volatile uint32 ID;                                              // [0xF00E8008] : Module Identification Register
    volatile uint32 RESERVED0[1];                                    // [0xF00E800C...0xF00E800F] : reserved space
    volatile uint32 CT;                                              // [0xF00E8010] : MCDS Control Register
    volatile uint32 MUX;                                             // [0xF00E8014] : MCDS Signal Source Control
    volatile uint32 SESSIDL;                                         // [0xF00E8018] : Session ID Low Register
    volatile uint32 SESSIDH;                                         // [0xF00E801C] : Session ID High Register
    volatile uint32 RESERVED1[120];                                  // [0xF00E8020...0xF00E81FF] : reserved space
    volatile uint32 FIFONOW;                                         // [0xF00E8200] : Trace Buffer Write Pointer
    volatile uint32 FIFOBOT;                                         // [0xF00E8204] : Trace Buffer Bottom Register
    volatile uint32 FIFOPRE;                                         // [0xF00E8208] : Trace Buffer PRE/POST Register
    volatile uint32 FIFOTOP;                                         // [0xF00E820C] : Trace Buffer Top Register
    volatile uint32 FIFOCTL;                                         // [0xF00E8210] : Trace Buffer Control Register
    volatile uint32 FIFOWARN[2];                                     //[0xF00E8214...0xF00E8218] : Trace Buffer Comparator Register
    volatile uint32 RESERVED2[121];                                  // [0xF00E821C...0xF00E83FF] : reserved space
    volatile uint32 TSUREFCNT;                                       // [0xF00E8400] : Clock Counter Register
    volatile uint32 TSUPRSCL;                                        // [0xF00E8404] : Clock Prescaler Register
    volatile uint32 TSUEMUCNT;                                       // [0xF00E8408] : Clock Counter Register
    volatile uint32 RESERVED3[253];                                  // [0xF00E840C...0xF00E87FF] : reserved space
    volatile uint32 MCXEVT[24];                                      // [0xF00E8800 - 0xF00E885C] : Event Definition Register 0
    volatile uint32 RESERVED4[8];                                    // [0xF00E8860...0xF00E887F] : reserved space
    volatile uint32 MCXACT[72];                                      // [0xF00E8880 - 0xF00E899C] : Action Definition Register 0
    volatile uint32 RESERVED5[24];                                   // [0xF00E89A0...0xF00E89FF] : reserved space
    rba_Reg_MCDS_Cntr_Ctrl_tst     MCX[32];
    volatile uint32 RESERVED6[1280];                                 // [0xF00E8BFC...0xF00E9FFF] : reserved space
    rba_Reg_Tcx_Tci_tst            TCX_TCY[2];
    volatile uint32 SPBDCSTS;
    volatile uint32 RESERVED7[255];
    rba_Reg_MCDS_Comp_tst          SPBEA[4];
    volatile uint32 RESERVED8[16];
    rba_Reg_Comp_Brms_tst          SPBWD[4];
    volatile uint32 RESERVED9[16];
    rba_Reg_MCDS_Lokptbl_tst       SPBAC[4];
    volatile uint32 RESERVED10[176];
    volatile uint32 SPBEVT[16];
    volatile uint32 RESERVED11[16];
    volatile uint32 SPBACT[15];
    volatile uint32 RESERVED12[465];                                 // [0xF00EE8BC...0xF00EEFFF] : reserved space
    volatile uint32 SRIDCSTS;                                        // [0xF00EF000] : Debug Status Register
    volatile uint32 RESERVED13[127];                                 // [0xF00EF004...0xF00EF1FF] : reserved space
    volatile uint32 SRI1BALLUTD;                                     // [0xF00EF200] : Lookup Table Data Register
    volatile uint32 SRI1BALLUTA;                                     // [0xF00EF204] : Lookup Table Address Register
    volatile uint32 RESERVED14[2];                                   // [0xF00EF208...0xF00EF20F] : reserved space
    rba_Reg_MCDS_Lokptbl_tst       SRI1BAL[4];
    volatile uint32 RESERVED15[44];                                  // [0xF00EF24C...0xF00EF2FF] : reserved space
    volatile uint32 SRI2BALLUTD;                                     // [0xF00EF300] : Lookup Table Data Register
    volatile uint32 SRI2BALLUTA;                                     // [0xF00EF304] : Lookup Table Address Register
    volatile uint32 RESERVED16[2];                                   // [0xF00EF308...0xF00EF30F] : reserved space
    rba_Reg_MCDS_Lokptbl_tst       SRI2BAL[4];
    volatile uint32 RESERVED17[44];                                  // [0xF00EF34C...0xF00EF3FF] : reserved space
    rba_Reg_MCDS_Comp_tst          SRI1EA[4];
    volatile uint32 RESERVED18[16];                                  // [0xF00EF438...0xF00EF47F] : reserved space
    rba_Reg_MCDS_Comp_Hbnd_tst     SRI1WD[4];
    rba_Reg_MCDS_Lokptbl_tst       SRI1AC[4];
    volatile uint32 RESERVED19[48];                                  // [0xF00EF53C...0xF00EF5FF] : reserved space
    rba_Reg_MCDS_Comp_tst          SRI2EA[4];
    volatile uint32 RESERVED20[16];                                  // [0xF00EF638...0xF00EF67F] : reserved space
    rba_Reg_MCDS_Comp_Hbnd_tst     SRI2WD[4];
    rba_Reg_MCDS_Lokptbl_tst       SRI2AC[4];
    volatile uint32 RESERVED21[48];                                  // [0xF00EF73C...0xF00EF7FF] : reserved space
    volatile uint32 SRIEVT[16];                                      // [0xF00EF800 - 0xF00EF83C] : Event Definition Register 0
    volatile uint32 RESERVED22[16];                                  // [0xF00EF840...0xF00EF87F] : reserved space
    volatile uint32 SRIACT[27];                                      // [0xF00EF880 - 0xF00EF8E8] : Action Definition Register 0
} rba_Reg_MCDS_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_MCDS_tst MCDS            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_MCDS_CLC_DISR (rw) */
#define RBA_REG_MCDS_CLC_DISR_POS                                          RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_CLC_DISR_LEN                                          RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_CLC_DISS (rh) */
#define RBA_REG_MCDS_CLC_DISS_POS                                          RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_CLC_DISS_LEN                                          RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_OCS_SUS (rw) */
#define RBA_REG_MCDS_OCS_SUS_POS                                           RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_OCS_SUS_LEN                                           RBA_REG_MCDS_UL(4)

/* RBA_REG_MCDS_OCS_SUS_P (w) */
#define RBA_REG_MCDS_OCS_SUS_P_POS                                         RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_OCS_SUS_P_LEN                                         RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_OCS_SUSSTA (rh) */
#define RBA_REG_MCDS_OCS_SUSSTA_POS                                        RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_OCS_SUSSTA_LEN                                        RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_ID_MODREV (r) */
#define RBA_REG_MCDS_ID_MODREV_POS                                         RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_ID_MODREV_LEN                                         RBA_REG_MCDS_UL(8)

/* RBA_REG_MCDS_ID_MODTYPE (r) */
#define RBA_REG_MCDS_ID_MODTYPE_POS                                        RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_ID_MODTYPE_LEN                                        RBA_REG_MCDS_UL(8)

/* RBA_REG_MCDS_ID_MODNUMBER (r) */
#define RBA_REG_MCDS_ID_MODNUMBER_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_ID_MODNUMBER_LEN                                      RBA_REG_MCDS_UL(16)

/* RBA_REG_MCDS_CT_KOK (rh) */
#define RBA_REG_MCDS_CT_KOK_POS                                            RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_CT_KOK_LEN                                            RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_CT_CLRK (w) */
#define RBA_REG_MCDS_CT_CLRK_POS                                           RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_CT_CLRK_LEN                                           RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_CT_KAV (rh) */
#define RBA_REG_MCDS_CT_KAV_POS                                            RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_CT_KAV_LEN                                            RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_CT_EN (rh) */
#define RBA_REG_MCDS_CT_EN_POS                                             RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_CT_EN_LEN                                             RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_CT_CLRE (w) */
#define RBA_REG_MCDS_CT_CLRE_POS                                           RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_CT_CLRE_LEN                                           RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_CT_SETE (w) */
#define RBA_REG_MCDS_CT_SETE_POS                                           RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_CT_SETE_LEN                                           RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_CT_BED (rw) */
#define RBA_REG_MCDS_CT_BED_POS                                            RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_CT_BED_LEN                                            RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_CT_BED_P (w) */
#define RBA_REG_MCDS_CT_BED_P_POS                                          RBA_REG_MCDS_UL(19)
#define RBA_REG_MCDS_CT_BED_P_LEN                                          RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_CT_IRA (rh) */
#define RBA_REG_MCDS_CT_IRA_POS                                            RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_CT_IRA_LEN                                            RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_CT_CLRI (w) */
#define RBA_REG_MCDS_CT_CLRI_POS                                           RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_CT_CLRI_LEN                                           RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_CT_IWA (rh) */
#define RBA_REG_MCDS_CT_IWA_POS                                            RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_CT_IWA_LEN                                            RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_CT_SETR (w) */
#define RBA_REG_MCDS_CT_SETR_POS                                           RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_CT_SETR_LEN                                           RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MUX_TMUX0 (rw) */
#define RBA_REG_MCDS_MUX_TMUX0_POS                                         RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_MUX_TMUX0_LEN                                         RBA_REG_MCDS_UL(4)

/* RBA_REG_MCDS_MUX_TM0_P (w) */
#define RBA_REG_MCDS_MUX_TM0_P_POS                                         RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_MUX_TM0_P_LEN                                         RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MUX_TM1_P (w) */
#define RBA_REG_MCDS_MUX_TM1_P_POS                                         RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_MUX_TM1_P_LEN                                         RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MUX_TMUX1 (rw) */
#define RBA_REG_MCDS_MUX_TMUX1_POS                                         RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_MUX_TMUX1_LEN                                         RBA_REG_MCDS_UL(4)

/* RBA_REG_MCDS_MUX_TMUX2 (rw) */
#define RBA_REG_MCDS_MUX_TMUX2_POS                                         RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_MUX_TMUX2_LEN                                         RBA_REG_MCDS_UL(3)

/* RBA_REG_MCDS_MUX_TM2_P (w) */
#define RBA_REG_MCDS_MUX_TM2_P_POS                                         RBA_REG_MCDS_UL(19)
#define RBA_REG_MCDS_MUX_TM2_P_LEN                                         RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MUX_TM3_P (w) */
#define RBA_REG_MCDS_MUX_TM3_P_POS                                         RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_MUX_TM3_P_LEN                                         RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MUX_TMUX3 (rw) */
#define RBA_REG_MCDS_MUX_TMUX3_POS                                         RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_MUX_TMUX3_LEN                                         RBA_REG_MCDS_UL(3)

/* RBA_REG_MCDS_MUX_RC (rw) */
#define RBA_REG_MCDS_MUX_RC_POS                                            RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_MUX_RC_LEN                                            RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MUX_RC_P (w) */
#define RBA_REG_MCDS_MUX_RC_P_POS                                          RBA_REG_MCDS_UL(27)
#define RBA_REG_MCDS_MUX_RC_P_LEN                                          RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SESSIDL_KEY (w) */
#define RBA_REG_MCDS_SESSIDL_KEY_POS                                       RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SESSIDL_KEY_LEN                                       RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SESSIDH_KEY (w) */
#define RBA_REG_MCDS_SESSIDH_KEY_POS                                       RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SESSIDH_KEY_LEN                                       RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_FIFONOW_NOW (rh) */
#define RBA_REG_MCDS_FIFONOW_NOW_POS                                       RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_FIFONOW_NOW_LEN                                       RBA_REG_MCDS_UL(15)

/* RBA_REG_MCDS_FIFOBOT_BOTTOM (rw) */
#define RBA_REG_MCDS_FIFOBOT_BOTTOM_POS                                    RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_FIFOBOT_BOTTOM_LEN                                    RBA_REG_MCDS_UL(8)

/* RBA_REG_MCDS_FIFOPRE_PRE (rw) */
#define RBA_REG_MCDS_FIFOPRE_PRE_POS                                       RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_FIFOPRE_PRE_LEN                                       RBA_REG_MCDS_UL(15)

/* RBA_REG_MCDS_FIFOTOP_TOP (rw) */
#define RBA_REG_MCDS_FIFOTOP_TOP_POS                                       RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_FIFOTOP_TOP_LEN                                       RBA_REG_MCDS_UL(15)

/* RBA_REG_MCDS_FIFOCTL_TRG (rh) */
#define RBA_REG_MCDS_FIFOCTL_TRG_POS                                       RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_FIFOCTL_TRG_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_FIFOCTL_FFE (rh) */
#define RBA_REG_MCDS_FIFOCTL_FFE_POS                                       RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_FIFOCTL_FFE_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_FIFOCTL_TME (rh) */
#define RBA_REG_MCDS_FIFOCTL_TME_POS                                       RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_FIFOCTL_TME_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_FIFOCTL_TRDIS (rh) */
#define RBA_REG_MCDS_FIFOCTL_TRDIS_POS                                     RBA_REG_MCDS_UL(9)
#define RBA_REG_MCDS_FIFOCTL_TRDIS_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_FIFOCTL_TRON (w) */
#define RBA_REG_MCDS_FIFOCTL_TRON_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_FIFOCTL_TRON_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_FIFOCTL_TROFF (w) */
#define RBA_REG_MCDS_FIFOCTL_TROFF_POS                                     RBA_REG_MCDS_UL(11)
#define RBA_REG_MCDS_FIFOCTL_TROFF_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_FIFOCTL_FLSH (rh) */
#define RBA_REG_MCDS_FIFOCTL_FLSH_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_FIFOCTL_FLSH_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_FIFOCTL_CLR (w) */
#define RBA_REG_MCDS_FIFOCTL_CLR_POS                                       RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_FIFOCTL_CLR_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_FIFOCTL_SET (w) */
#define RBA_REG_MCDS_FIFOCTL_SET_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_FIFOCTL_SET_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_FIFOCTL_NTN (w) */
#define RBA_REG_MCDS_FIFOCTL_NTN_POS                                       RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_FIFOCTL_NTN_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_FIFOCTL_CTTO (rw) */
#define RBA_REG_MCDS_FIFOCTL_CTTO_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_FIFOCTL_CTTO_LEN                                      RBA_REG_MCDS_UL(7)

/* RBA_REG_MCDS_FIFOCTL_CTTO_P (w) */
#define RBA_REG_MCDS_FIFOCTL_CTTO_P_POS                                    RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_FIFOCTL_CTTO_P_LEN                                    RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_FIFOWARNx_WARN (rw) */
#define RBA_REG_MCDS_FIFOWARNx_WARN_POS                                    RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_FIFOWARNx_WARN_LEN                                    RBA_REG_MCDS_UL(15)

/* RBA_REG_MCDS_FIFOWARNx_OCDEN (rw) */
#define RBA_REG_MCDS_FIFOWARNx_OCDEN_POS                                   RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_FIFOWARNx_OCDEN_LEN                                   RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_FIFOWARNx_EN (rw) */
#define RBA_REG_MCDS_FIFOWARNx_EN_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_FIFOWARNx_EN_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TSUREFCNT_COUNT (rh) */
#define RBA_REG_MCDS_TSUREFCNT_COUNT_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TSUREFCNT_COUNT_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TSUPRSCL_RELOAD (rw) */
#define RBA_REG_MCDS_TSUPRSCL_RELOAD_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TSUPRSCL_RELOAD_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TSUEMUCNT_COUNT (rh) */
#define RBA_REG_MCDS_TSUEMUCNT_COUNT_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TSUEMUCNT_COUNT_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_MCXEVTx_EIQ0 (rw) */
#define RBA_REG_MCDS_MCXEVTx_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_MCXEVTx_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ1 (rw) */
#define RBA_REG_MCDS_MCXEVTx_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_MCXEVTx_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ2 (rw) */
#define RBA_REG_MCDS_MCXEVTx_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_MCXEVTx_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ3 (rw) */
#define RBA_REG_MCDS_MCXEVTx_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_MCXEVTx_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ4 (rw) */
#define RBA_REG_MCDS_MCXEVTx_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_MCXEVTx_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ5 (rw) */
#define RBA_REG_MCDS_MCXEVTx_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_MCXEVTx_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ6 (rw) */
#define RBA_REG_MCDS_MCXEVTx_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_MCXEVTx_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ7 (rw) */
#define RBA_REG_MCDS_MCXEVTx_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_MCXEVTx_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ8 (rw) */
#define RBA_REG_MCDS_MCXEVTx_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_MCXEVTx_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ9 (rw) */
#define RBA_REG_MCDS_MCXEVTx_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_MCXEVTx_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ10 (rw) */
#define RBA_REG_MCDS_MCXEVTx_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_MCXEVTx_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ11 (rw) */
#define RBA_REG_MCDS_MCXEVTx_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_MCXEVTx_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ12 (rw) */
#define RBA_REG_MCDS_MCXEVTx_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_MCXEVTx_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ13 (rw) */
#define RBA_REG_MCDS_MCXEVTx_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_MCXEVTx_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ14 (rw) */
#define RBA_REG_MCDS_MCXEVTx_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_MCXEVTx_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ15 (rw) */
#define RBA_REG_MCDS_MCXEVTx_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_MCXEVTx_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXACTx_AIS0 (rw) */
#define RBA_REG_MCDS_MCXACTx_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_MCXACTx_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_MCXACTx_AIS1 (rw) */
#define RBA_REG_MCDS_MCXACTx_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_MCXACTx_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_MCXACTx_AIS2 (rw) */
#define RBA_REG_MCDS_MCXACTx_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_MCXACTx_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_MCXACTx_AIS3 (rw) */
#define RBA_REG_MCDS_MCXACTx_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_MCXACTx_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_MCXACTx_AIQ0 (rw) */
#define RBA_REG_MCDS_MCXACTx_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_MCXACTx_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXACTx_AIQ1 (rw) */
#define RBA_REG_MCDS_MCXACTx_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_MCXACTx_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXACTx_AIQ2 (rw) */
#define RBA_REG_MCDS_MCXACTx_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_MCXACTx_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXACTx_AIQ3 (rw) */
#define RBA_REG_MCDS_MCXACTx_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_MCXACTx_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXACTx_LV0 (rw) */
#define RBA_REG_MCDS_MCXACTx_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_MCXACTx_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MCXACTx_LV1 (rw) */
#define RBA_REG_MCDS_MCXACTx_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_MCXACTx_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MCXACTx_LV2 (rw) */
#define RBA_REG_MCDS_MCXACTx_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_MCXACTx_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MCXACTx_LV3 (rw) */
#define RBA_REG_MCDS_MCXACTx_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_MCXACTx_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MCXCCLx_INC0 (rw) */
#define RBA_REG_MCDS_MCXCCLx_INC0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_MCXCCLx_INC0_LEN                                      RBA_REG_MCDS_UL(7)

/* RBA_REG_MCDS_MCXCCLx_INC1 (rw) */
#define RBA_REG_MCDS_MCXCCLx_INC1_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_MCXCCLx_INC1_LEN                                      RBA_REG_MCDS_UL(7)

/* RBA_REG_MCDS_MCXCCLx_ILV0 (rw) */
#define RBA_REG_MCDS_MCXCCLx_ILV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_MCXCCLx_ILV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MCXCCLx_ILV1 (rw) */
#define RBA_REG_MCDS_MCXCCLx_ILV1_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_MCXCCLx_ILV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MCXCCLx_CLR0 (rw) */
#define RBA_REG_MCDS_MCXCCLx_CLR0_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_MCXCCLx_CLR0_LEN                                      RBA_REG_MCDS_UL(6)

/* RBA_REG_MCDS_MCXCCLx_CLR1 (rw) */
#define RBA_REG_MCDS_MCXCCLx_CLR1_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_MCXCCLx_CLR1_LEN                                      RBA_REG_MCDS_UL(6)

/* RBA_REG_MCDS_MCXCCLx_CLV0 (rw) */
#define RBA_REG_MCDS_MCXCCLx_CLV0_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_MCXCCLx_CLV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MCXCCLx_CLV1 (rw) */
#define RBA_REG_MCDS_MCXCCLx_CLV1_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_MCXCCLx_CLV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MCXLMTx_LIMIT (rw) */
#define RBA_REG_MCDS_MCXLMTx_LIMIT_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_MCXLMTx_LIMIT_LEN                                     RBA_REG_MCDS_UL(16)

/* RBA_REG_MCDS_MCXLMTx_MOD0 (rw) */
#define RBA_REG_MCDS_MCXLMTx_MOD0_POS                                      RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_MCXLMTx_MOD0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MCXLMTx_MOD1 (rw) */
#define RBA_REG_MCDS_MCXLMTx_MOD1_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_MCXLMTx_MOD1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MCXCNTx_COUNT (rh) */
#define RBA_REG_MCDS_MCXCNTx_COUNT_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_MCXCNTx_COUNT_LEN                                     RBA_REG_MCDS_UL(16)

/* RBA_REG_MCDS_TCXDCSTS_SUS (rh) */
#define RBA_REG_MCDS_TCXDCSTS_SUS_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXDCSTS_SUS_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXDCSTS_IDLE (rh) */
#define RBA_REG_MCDS_TCXDCSTS_IDLE_POS                                     RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCXDCSTS_IDLE_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXDCSTS_HALT (rh) */
#define RBA_REG_MCDS_TCXDCSTS_HALT_POS                                     RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCXDCSTS_HALT_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXDCSTS_ISR (rh) */
#define RBA_REG_MCDS_TCXDCSTS_ISR_POS                                      RBA_REG_MCDS_UL(3)
#define RBA_REG_MCDS_TCXDCSTS_ISR_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXDCSTS_HBRK (rh) */
#define RBA_REG_MCDS_TCXDCSTS_HBRK_POS                                     RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCXDCSTS_HBRK_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXDCSTS_SBRK (rh) */
#define RBA_REG_MCDS_TCXDCSTS_SBRK_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXDCSTS_SBRK_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXDCSTS_IEN (rh) */
#define RBA_REG_MCDS_TCXDCSTS_IEN_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXDCSTS_IEN_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXDCSTS_DBGEN (rh) */
#define RBA_REG_MCDS_TCXDCSTS_DBGEN_POS                                    RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXDCSTS_DBGEN_LEN                                    RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXDCSTS_CLKDIV (rh) */
#define RBA_REG_MCDS_TCXDCSTS_CLKDIV_POS                                   RBA_REG_MCDS_UL(9)
#define RBA_REG_MCDS_TCXDCSTS_CLKDIV_LEN                                   RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXCID_CURRENT (rh) */
#define RBA_REG_MCDS_TCXCID_CURRENT_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXCID_CURRENT_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXCIP_CURRENT (rh) */
#define RBA_REG_MCDS_TCXCIP_CURRENT_POS                                    RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCXCIP_CURRENT_LEN                                    RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCXPALLUTD_DATA (rw) */
#define RBA_REG_MCDS_TCXPALLUTD_DATA_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXPALLUTD_DATA_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXPALLUTA_ADDR (rw) */
#define RBA_REG_MCDS_TCXPALLUTA_ADDR_POS                                   RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCXPALLUTA_ADDR_LEN                                   RBA_REG_MCDS_UL(10)

/* RBA_REG_MCDS_TCXPALBND0_BOUND (rw) */
#define RBA_REG_MCDS_TCXPALBND0_BOUND_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXPALBND0_BOUND_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXPALRNG0_RANGE (rw) */
#define RBA_REG_MCDS_TCXPALRNG0_RANGE_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXPALRNG0_RANGE_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXPALMAP0_OFFSET (rw) */
#define RBA_REG_MCDS_TCXPALMAP0_OFFSET_POS                                 RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCXPALMAP0_OFFSET_LEN                                 RBA_REG_MCDS_UL(10)

/* RBA_REG_MCDS_TCXPALMAP0_GRAIN (rw) */
#define RBA_REG_MCDS_TCXPALMAP0_GRAIN_POS                                  RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCXPALMAP0_GRAIN_LEN                                  RBA_REG_MCDS_UL(3)

/* RBA_REG_MCDS_TCXPALMAP0_EN (rw) */
#define RBA_REG_MCDS_TCXPALMAP0_EN_POS                                     RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXPALMAP0_EN_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXPALBND1_BOUND (rw) */
#define RBA_REG_MCDS_TCXPALBND1_BOUND_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXPALBND1_BOUND_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXPALRNG1_RANGE (rw) */
#define RBA_REG_MCDS_TCXPALRNG1_RANGE_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXPALRNG1_RANGE_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXPALMAP1_OFFSET (rw) */
#define RBA_REG_MCDS_TCXPALMAP1_OFFSET_POS                                 RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCXPALMAP1_OFFSET_LEN                                 RBA_REG_MCDS_UL(10)

/* RBA_REG_MCDS_TCXPALMAP1_GRAIN (rw) */
#define RBA_REG_MCDS_TCXPALMAP1_GRAIN_POS                                  RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCXPALMAP1_GRAIN_LEN                                  RBA_REG_MCDS_UL(3)

/* RBA_REG_MCDS_TCXPALMAP1_EN (rw) */
#define RBA_REG_MCDS_TCXPALMAP1_EN_POS                                     RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXPALMAP1_EN_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXPALBND2_BOUND (rw) */
#define RBA_REG_MCDS_TCXPALBND2_BOUND_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXPALBND2_BOUND_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXPALRNG2_RANGE (rw) */
#define RBA_REG_MCDS_TCXPALRNG2_RANGE_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXPALRNG2_RANGE_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXPALMAP2_OFFSET (rw) */
#define RBA_REG_MCDS_TCXPALMAP2_OFFSET_POS                                 RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCXPALMAP2_OFFSET_LEN                                 RBA_REG_MCDS_UL(10)

/* RBA_REG_MCDS_TCXPALMAP2_GRAIN (rw) */
#define RBA_REG_MCDS_TCXPALMAP2_GRAIN_POS                                  RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCXPALMAP2_GRAIN_LEN                                  RBA_REG_MCDS_UL(3)

/* RBA_REG_MCDS_TCXPALMAP2_EN (rw) */
#define RBA_REG_MCDS_TCXPALMAP2_EN_POS                                     RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXPALMAP2_EN_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXPALBND3_BOUND (rw) */
#define RBA_REG_MCDS_TCXPALBND3_BOUND_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXPALBND3_BOUND_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXPALRNG3_RANGE (rw) */
#define RBA_REG_MCDS_TCXPALRNG3_RANGE_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXPALRNG3_RANGE_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXPALMAP3_OFFSET (rw) */
#define RBA_REG_MCDS_TCXPALMAP3_OFFSET_POS                                 RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCXPALMAP3_OFFSET_LEN                                 RBA_REG_MCDS_UL(10)

/* RBA_REG_MCDS_TCXPALMAP3_GRAIN (rw) */
#define RBA_REG_MCDS_TCXPALMAP3_GRAIN_POS                                  RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCXPALMAP3_GRAIN_LEN                                  RBA_REG_MCDS_UL(3)

/* RBA_REG_MCDS_TCXPALMAP3_EN (rw) */
#define RBA_REG_MCDS_TCXPALMAP3_EN_POS                                     RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXPALMAP3_EN_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXEABND0_BOUND (rw) */
#define RBA_REG_MCDS_TCXEABND0_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEABND0_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXEARNG0_RANGE (rw) */
#define RBA_REG_MCDS_TCXEARNG0_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEARNG0_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXEABND1_BOUND (rw) */
#define RBA_REG_MCDS_TCXEABND1_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEABND1_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXEARNG1_RANGE (rw) */
#define RBA_REG_MCDS_TCXEARNG1_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEARNG1_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXEABND2_BOUND (rw) */
#define RBA_REG_MCDS_TCXEABND2_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEABND2_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXEARNG2_RANGE (rw) */
#define RBA_REG_MCDS_TCXEARNG2_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEARNG2_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXEABND3_BOUND (rw) */
#define RBA_REG_MCDS_TCXEABND3_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEABND3_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXEARNG3_RANGE (rw) */
#define RBA_REG_MCDS_TCXEARNG3_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEARNG3_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXEABND4_BOUND (rw) */
#define RBA_REG_MCDS_TCXEABND4_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEABND4_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXEARNG4_RANGE (rw) */
#define RBA_REG_MCDS_TCXEARNG4_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEARNG4_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXEABND5_BOUND (rw) */
#define RBA_REG_MCDS_TCXEABND5_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEABND5_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXEARNG5_RANGE (rw) */
#define RBA_REG_MCDS_TCXEARNG5_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEARNG5_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXEABND6_BOUND (rw) */
#define RBA_REG_MCDS_TCXEABND6_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEABND6_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXEARNG6_RANGE (rw) */
#define RBA_REG_MCDS_TCXEARNG6_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEARNG6_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXEABND7_BOUND (rw) */
#define RBA_REG_MCDS_TCXEABND7_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEABND7_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXEARNG7_RANGE (rw) */
#define RBA_REG_MCDS_TCXEARNG7_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEARNG7_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDBND0_BOUND (rw) */
#define RBA_REG_MCDS_TCXWDBND0_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDBND0_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDHBND0_BOUND (rw) */
#define RBA_REG_MCDS_TCXWDHBND0_BOUND_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDHBND0_BOUND_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDRNG0_RANGE (rw) */
#define RBA_REG_MCDS_TCXWDRNG0_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDRNG0_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDHRNG0_RANGE (rw) */
#define RBA_REG_MCDS_TCXWDHRNG0_RANGE_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDHRNG0_RANGE_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDMSK0_MASK (rw) */
#define RBA_REG_MCDS_TCXWDMSK0_MASK_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDMSK0_MASK_LEN                                    RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDHMSK0_MASK (rw) */
#define RBA_REG_MCDS_TCXWDHMSK0_MASK_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDHMSK0_MASK_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDSGN0_SIGN (rw) */
#define RBA_REG_MCDS_TCXWDSGN0_SIGN_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDSGN0_SIGN_LEN                                    RBA_REG_MCDS_UL(6)

/* RBA_REG_MCDS_TCXWDSGN0_EITHER (rw) */
#define RBA_REG_MCDS_TCXWDSGN0_EITHER_POS                                  RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCXWDSGN0_EITHER_LEN                                  RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXWDSGN0_BELOW (rw) */
#define RBA_REG_MCDS_TCXWDSGN0_BELOW_POS                                   RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXWDSGN0_BELOW_LEN                                   RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXWDSGN0_RELOAD (rw) */
#define RBA_REG_MCDS_TCXWDSGN0_RELOAD_POS                                  RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXWDSGN0_RELOAD_LEN                                  RBA_REG_MCDS_UL(4)

/* RBA_REG_MCDS_TCXWDBND1_BOUND (rw) */
#define RBA_REG_MCDS_TCXWDBND1_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDBND1_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDHBND1_BOUND (rw) */
#define RBA_REG_MCDS_TCXWDHBND1_BOUND_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDHBND1_BOUND_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDRNG1_RANGE (rw) */
#define RBA_REG_MCDS_TCXWDRNG1_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDRNG1_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDHRNG1_RANGE (rw) */
#define RBA_REG_MCDS_TCXWDHRNG1_RANGE_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDHRNG1_RANGE_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDMSK1_MASK (rw) */
#define RBA_REG_MCDS_TCXWDMSK1_MASK_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDMSK1_MASK_LEN                                    RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDHMSK1_MASK (rw) */
#define RBA_REG_MCDS_TCXWDHMSK1_MASK_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDHMSK1_MASK_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDSGN1_SIGN (rw) */
#define RBA_REG_MCDS_TCXWDSGN1_SIGN_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDSGN1_SIGN_LEN                                    RBA_REG_MCDS_UL(6)

/* RBA_REG_MCDS_TCXWDSGN1_EITHER (rw) */
#define RBA_REG_MCDS_TCXWDSGN1_EITHER_POS                                  RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCXWDSGN1_EITHER_LEN                                  RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXWDSGN1_BELOW (rw) */
#define RBA_REG_MCDS_TCXWDSGN1_BELOW_POS                                   RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXWDSGN1_BELOW_LEN                                   RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXWDSGN1_RELOAD (rw) */
#define RBA_REG_MCDS_TCXWDSGN1_RELOAD_POS                                  RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXWDSGN1_RELOAD_LEN                                  RBA_REG_MCDS_UL(4)

/* RBA_REG_MCDS_TCXWDBND2_BOUND (rw) */
#define RBA_REG_MCDS_TCXWDBND2_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDBND2_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDHBND2_BOUND (rw) */
#define RBA_REG_MCDS_TCXWDHBND2_BOUND_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDHBND2_BOUND_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDRNG2_RANGE (rw) */
#define RBA_REG_MCDS_TCXWDRNG2_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDRNG2_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDHRNG2_RANGE (rw) */
#define RBA_REG_MCDS_TCXWDHRNG2_RANGE_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDHRNG2_RANGE_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDMSK2_MASK (rw) */
#define RBA_REG_MCDS_TCXWDMSK2_MASK_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDMSK2_MASK_LEN                                    RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDHMSK2_MASK (rw) */
#define RBA_REG_MCDS_TCXWDHMSK2_MASK_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDHMSK2_MASK_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDSGN2_SIGN (rw) */
#define RBA_REG_MCDS_TCXWDSGN2_SIGN_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDSGN2_SIGN_LEN                                    RBA_REG_MCDS_UL(6)

/* RBA_REG_MCDS_TCXWDSGN2_EITHER (rw) */
#define RBA_REG_MCDS_TCXWDSGN2_EITHER_POS                                  RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCXWDSGN2_EITHER_LEN                                  RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXWDSGN2_BELOW (rw) */
#define RBA_REG_MCDS_TCXWDSGN2_BELOW_POS                                   RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXWDSGN2_BELOW_LEN                                   RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXWDSGN2_RELOAD (rw) */
#define RBA_REG_MCDS_TCXWDSGN2_RELOAD_POS                                  RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXWDSGN2_RELOAD_LEN                                  RBA_REG_MCDS_UL(4)

/* RBA_REG_MCDS_TCXWDBND3_BOUND (rw) */
#define RBA_REG_MCDS_TCXWDBND3_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDBND3_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDHBND3_BOUND (rw) */
#define RBA_REG_MCDS_TCXWDHBND3_BOUND_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDHBND3_BOUND_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDRNG3_RANGE (rw) */
#define RBA_REG_MCDS_TCXWDRNG3_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDRNG3_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDHRNG3_RANGE (rw) */
#define RBA_REG_MCDS_TCXWDHRNG3_RANGE_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDHRNG3_RANGE_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDMSK3_MASK (rw) */
#define RBA_REG_MCDS_TCXWDMSK3_MASK_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDMSK3_MASK_LEN                                    RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDHMSK3_MASK (rw) */
#define RBA_REG_MCDS_TCXWDHMSK3_MASK_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDHMSK3_MASK_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDSGN3_SIGN (rw) */
#define RBA_REG_MCDS_TCXWDSGN3_SIGN_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDSGN3_SIGN_LEN                                    RBA_REG_MCDS_UL(6)

/* RBA_REG_MCDS_TCXWDSGN3_EITHER (rw) */
#define RBA_REG_MCDS_TCXWDSGN3_EITHER_POS                                  RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCXWDSGN3_EITHER_LEN                                  RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXWDSGN3_BELOW (rw) */
#define RBA_REG_MCDS_TCXWDSGN3_BELOW_POS                                   RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXWDSGN3_BELOW_LEN                                   RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXWDSGN3_RELOAD (rw) */
#define RBA_REG_MCDS_TCXWDSGN3_RELOAD_POS                                  RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXWDSGN3_RELOAD_LEN                                  RBA_REG_MCDS_UL(4)

/* RBA_REG_MCDS_TCXEVT0_EIQ0 (rw) */
#define RBA_REG_MCDS_TCXEVT0_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEVT0_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT0_EIQ1 (rw) */
#define RBA_REG_MCDS_TCXEVT0_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCXEVT0_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT0_EIQ2 (rw) */
#define RBA_REG_MCDS_TCXEVT0_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCXEVT0_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT0_EIQ3 (rw) */
#define RBA_REG_MCDS_TCXEVT0_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCXEVT0_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT0_EIQ4 (rw) */
#define RBA_REG_MCDS_TCXEVT0_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXEVT0_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT0_EIQ5 (rw) */
#define RBA_REG_MCDS_TCXEVT0_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCXEVT0_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT0_EIQ6 (rw) */
#define RBA_REG_MCDS_TCXEVT0_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCXEVT0_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT0_EIQ7 (rw) */
#define RBA_REG_MCDS_TCXEVT0_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCXEVT0_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT0_EIQ8 (rw) */
#define RBA_REG_MCDS_TCXEVT0_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXEVT0_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT0_EIQ9 (rw) */
#define RBA_REG_MCDS_TCXEVT0_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCXEVT0_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT0_EIQ10 (rw) */
#define RBA_REG_MCDS_TCXEVT0_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCXEVT0_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT0_EIQ11 (rw) */
#define RBA_REG_MCDS_TCXEVT0_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCXEVT0_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT0_EIQ12 (rw) */
#define RBA_REG_MCDS_TCXEVT0_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXEVT0_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT0_EIQ13 (rw) */
#define RBA_REG_MCDS_TCXEVT0_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCXEVT0_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT0_EIQ14 (rw) */
#define RBA_REG_MCDS_TCXEVT0_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCXEVT0_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT0_EIQ15 (rw) */
#define RBA_REG_MCDS_TCXEVT0_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCXEVT0_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT1_EIQ0 (rw) */
#define RBA_REG_MCDS_TCXEVT1_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEVT1_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT1_EIQ1 (rw) */
#define RBA_REG_MCDS_TCXEVT1_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCXEVT1_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT1_EIQ2 (rw) */
#define RBA_REG_MCDS_TCXEVT1_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCXEVT1_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT1_EIQ3 (rw) */
#define RBA_REG_MCDS_TCXEVT1_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCXEVT1_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT1_EIQ4 (rw) */
#define RBA_REG_MCDS_TCXEVT1_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXEVT1_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT1_EIQ5 (rw) */
#define RBA_REG_MCDS_TCXEVT1_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCXEVT1_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT1_EIQ6 (rw) */
#define RBA_REG_MCDS_TCXEVT1_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCXEVT1_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT1_EIQ7 (rw) */
#define RBA_REG_MCDS_TCXEVT1_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCXEVT1_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT1_EIQ8 (rw) */
#define RBA_REG_MCDS_TCXEVT1_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXEVT1_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT1_EIQ9 (rw) */
#define RBA_REG_MCDS_TCXEVT1_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCXEVT1_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT1_EIQ10 (rw) */
#define RBA_REG_MCDS_TCXEVT1_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCXEVT1_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT1_EIQ11 (rw) */
#define RBA_REG_MCDS_TCXEVT1_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCXEVT1_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT1_EIQ12 (rw) */
#define RBA_REG_MCDS_TCXEVT1_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXEVT1_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT1_EIQ13 (rw) */
#define RBA_REG_MCDS_TCXEVT1_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCXEVT1_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT1_EIQ14 (rw) */
#define RBA_REG_MCDS_TCXEVT1_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCXEVT1_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT1_EIQ15 (rw) */
#define RBA_REG_MCDS_TCXEVT1_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCXEVT1_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT2_EIQ0 (rw) */
#define RBA_REG_MCDS_TCXEVT2_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEVT2_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT2_EIQ1 (rw) */
#define RBA_REG_MCDS_TCXEVT2_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCXEVT2_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT2_EIQ2 (rw) */
#define RBA_REG_MCDS_TCXEVT2_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCXEVT2_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT2_EIQ3 (rw) */
#define RBA_REG_MCDS_TCXEVT2_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCXEVT2_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT2_EIQ4 (rw) */
#define RBA_REG_MCDS_TCXEVT2_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXEVT2_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT2_EIQ5 (rw) */
#define RBA_REG_MCDS_TCXEVT2_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCXEVT2_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT2_EIQ6 (rw) */
#define RBA_REG_MCDS_TCXEVT2_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCXEVT2_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT2_EIQ7 (rw) */
#define RBA_REG_MCDS_TCXEVT2_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCXEVT2_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT2_EIQ8 (rw) */
#define RBA_REG_MCDS_TCXEVT2_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXEVT2_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT2_EIQ9 (rw) */
#define RBA_REG_MCDS_TCXEVT2_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCXEVT2_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT2_EIQ10 (rw) */
#define RBA_REG_MCDS_TCXEVT2_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCXEVT2_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT2_EIQ11 (rw) */
#define RBA_REG_MCDS_TCXEVT2_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCXEVT2_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT2_EIQ12 (rw) */
#define RBA_REG_MCDS_TCXEVT2_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXEVT2_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT2_EIQ13 (rw) */
#define RBA_REG_MCDS_TCXEVT2_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCXEVT2_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT2_EIQ14 (rw) */
#define RBA_REG_MCDS_TCXEVT2_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCXEVT2_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT2_EIQ15 (rw) */
#define RBA_REG_MCDS_TCXEVT2_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCXEVT2_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT3_EIQ0 (rw) */
#define RBA_REG_MCDS_TCXEVT3_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEVT3_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT3_EIQ1 (rw) */
#define RBA_REG_MCDS_TCXEVT3_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCXEVT3_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT3_EIQ2 (rw) */
#define RBA_REG_MCDS_TCXEVT3_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCXEVT3_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT3_EIQ3 (rw) */
#define RBA_REG_MCDS_TCXEVT3_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCXEVT3_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT3_EIQ4 (rw) */
#define RBA_REG_MCDS_TCXEVT3_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXEVT3_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT3_EIQ5 (rw) */
#define RBA_REG_MCDS_TCXEVT3_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCXEVT3_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT3_EIQ6 (rw) */
#define RBA_REG_MCDS_TCXEVT3_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCXEVT3_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT3_EIQ7 (rw) */
#define RBA_REG_MCDS_TCXEVT3_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCXEVT3_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT3_EIQ8 (rw) */
#define RBA_REG_MCDS_TCXEVT3_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXEVT3_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT3_EIQ9 (rw) */
#define RBA_REG_MCDS_TCXEVT3_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCXEVT3_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT3_EIQ10 (rw) */
#define RBA_REG_MCDS_TCXEVT3_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCXEVT3_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT3_EIQ11 (rw) */
#define RBA_REG_MCDS_TCXEVT3_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCXEVT3_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT3_EIQ12 (rw) */
#define RBA_REG_MCDS_TCXEVT3_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXEVT3_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT3_EIQ13 (rw) */
#define RBA_REG_MCDS_TCXEVT3_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCXEVT3_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT3_EIQ14 (rw) */
#define RBA_REG_MCDS_TCXEVT3_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCXEVT3_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT3_EIQ15 (rw) */
#define RBA_REG_MCDS_TCXEVT3_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCXEVT3_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT4_EIQ0 (rw) */
#define RBA_REG_MCDS_TCXEVT4_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEVT4_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT4_EIQ1 (rw) */
#define RBA_REG_MCDS_TCXEVT4_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCXEVT4_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT4_EIQ2 (rw) */
#define RBA_REG_MCDS_TCXEVT4_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCXEVT4_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT4_EIQ3 (rw) */
#define RBA_REG_MCDS_TCXEVT4_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCXEVT4_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT4_EIQ4 (rw) */
#define RBA_REG_MCDS_TCXEVT4_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXEVT4_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT4_EIQ5 (rw) */
#define RBA_REG_MCDS_TCXEVT4_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCXEVT4_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT4_EIQ6 (rw) */
#define RBA_REG_MCDS_TCXEVT4_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCXEVT4_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT4_EIQ7 (rw) */
#define RBA_REG_MCDS_TCXEVT4_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCXEVT4_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT4_EIQ8 (rw) */
#define RBA_REG_MCDS_TCXEVT4_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXEVT4_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT4_EIQ9 (rw) */
#define RBA_REG_MCDS_TCXEVT4_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCXEVT4_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT4_EIQ10 (rw) */
#define RBA_REG_MCDS_TCXEVT4_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCXEVT4_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT4_EIQ11 (rw) */
#define RBA_REG_MCDS_TCXEVT4_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCXEVT4_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT4_EIQ12 (rw) */
#define RBA_REG_MCDS_TCXEVT4_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXEVT4_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT4_EIQ13 (rw) */
#define RBA_REG_MCDS_TCXEVT4_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCXEVT4_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT4_EIQ14 (rw) */
#define RBA_REG_MCDS_TCXEVT4_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCXEVT4_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT4_EIQ15 (rw) */
#define RBA_REG_MCDS_TCXEVT4_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCXEVT4_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT5_EIQ0 (rw) */
#define RBA_REG_MCDS_TCXEVT5_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEVT5_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT5_EIQ1 (rw) */
#define RBA_REG_MCDS_TCXEVT5_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCXEVT5_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT5_EIQ2 (rw) */
#define RBA_REG_MCDS_TCXEVT5_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCXEVT5_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT5_EIQ3 (rw) */
#define RBA_REG_MCDS_TCXEVT5_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCXEVT5_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT5_EIQ4 (rw) */
#define RBA_REG_MCDS_TCXEVT5_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXEVT5_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT5_EIQ5 (rw) */
#define RBA_REG_MCDS_TCXEVT5_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCXEVT5_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT5_EIQ6 (rw) */
#define RBA_REG_MCDS_TCXEVT5_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCXEVT5_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT5_EIQ7 (rw) */
#define RBA_REG_MCDS_TCXEVT5_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCXEVT5_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT5_EIQ8 (rw) */
#define RBA_REG_MCDS_TCXEVT5_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXEVT5_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT5_EIQ9 (rw) */
#define RBA_REG_MCDS_TCXEVT5_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCXEVT5_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT5_EIQ10 (rw) */
#define RBA_REG_MCDS_TCXEVT5_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCXEVT5_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT5_EIQ11 (rw) */
#define RBA_REG_MCDS_TCXEVT5_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCXEVT5_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT5_EIQ12 (rw) */
#define RBA_REG_MCDS_TCXEVT5_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXEVT5_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT5_EIQ13 (rw) */
#define RBA_REG_MCDS_TCXEVT5_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCXEVT5_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT5_EIQ14 (rw) */
#define RBA_REG_MCDS_TCXEVT5_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCXEVT5_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT5_EIQ15 (rw) */
#define RBA_REG_MCDS_TCXEVT5_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCXEVT5_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT6_EIQ0 (rw) */
#define RBA_REG_MCDS_TCXEVT6_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEVT6_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT6_EIQ1 (rw) */
#define RBA_REG_MCDS_TCXEVT6_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCXEVT6_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT6_EIQ2 (rw) */
#define RBA_REG_MCDS_TCXEVT6_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCXEVT6_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT6_EIQ3 (rw) */
#define RBA_REG_MCDS_TCXEVT6_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCXEVT6_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT6_EIQ4 (rw) */
#define RBA_REG_MCDS_TCXEVT6_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXEVT6_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT6_EIQ5 (rw) */
#define RBA_REG_MCDS_TCXEVT6_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCXEVT6_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT6_EIQ6 (rw) */
#define RBA_REG_MCDS_TCXEVT6_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCXEVT6_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT6_EIQ7 (rw) */
#define RBA_REG_MCDS_TCXEVT6_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCXEVT6_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT6_EIQ8 (rw) */
#define RBA_REG_MCDS_TCXEVT6_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXEVT6_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT6_EIQ9 (rw) */
#define RBA_REG_MCDS_TCXEVT6_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCXEVT6_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT6_EIQ10 (rw) */
#define RBA_REG_MCDS_TCXEVT6_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCXEVT6_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT6_EIQ11 (rw) */
#define RBA_REG_MCDS_TCXEVT6_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCXEVT6_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT6_EIQ12 (rw) */
#define RBA_REG_MCDS_TCXEVT6_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXEVT6_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT6_EIQ13 (rw) */
#define RBA_REG_MCDS_TCXEVT6_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCXEVT6_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT6_EIQ14 (rw) */
#define RBA_REG_MCDS_TCXEVT6_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCXEVT6_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT6_EIQ15 (rw) */
#define RBA_REG_MCDS_TCXEVT6_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCXEVT6_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT7_EIQ0 (rw) */
#define RBA_REG_MCDS_TCXEVT7_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEVT7_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT7_EIQ1 (rw) */
#define RBA_REG_MCDS_TCXEVT7_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCXEVT7_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT7_EIQ2 (rw) */
#define RBA_REG_MCDS_TCXEVT7_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCXEVT7_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT7_EIQ3 (rw) */
#define RBA_REG_MCDS_TCXEVT7_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCXEVT7_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT7_EIQ4 (rw) */
#define RBA_REG_MCDS_TCXEVT7_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXEVT7_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT7_EIQ5 (rw) */
#define RBA_REG_MCDS_TCXEVT7_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCXEVT7_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT7_EIQ6 (rw) */
#define RBA_REG_MCDS_TCXEVT7_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCXEVT7_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT7_EIQ7 (rw) */
#define RBA_REG_MCDS_TCXEVT7_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCXEVT7_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT7_EIQ8 (rw) */
#define RBA_REG_MCDS_TCXEVT7_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXEVT7_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT7_EIQ9 (rw) */
#define RBA_REG_MCDS_TCXEVT7_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCXEVT7_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT7_EIQ10 (rw) */
#define RBA_REG_MCDS_TCXEVT7_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCXEVT7_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT7_EIQ11 (rw) */
#define RBA_REG_MCDS_TCXEVT7_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCXEVT7_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT7_EIQ12 (rw) */
#define RBA_REG_MCDS_TCXEVT7_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXEVT7_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT7_EIQ13 (rw) */
#define RBA_REG_MCDS_TCXEVT7_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCXEVT7_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT7_EIQ14 (rw) */
#define RBA_REG_MCDS_TCXEVT7_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCXEVT7_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT7_EIQ15 (rw) */
#define RBA_REG_MCDS_TCXEVT7_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCXEVT7_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT8_EIQ0 (rw) */
#define RBA_REG_MCDS_TCXEVT8_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEVT8_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT8_EIQ1 (rw) */
#define RBA_REG_MCDS_TCXEVT8_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCXEVT8_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT8_EIQ2 (rw) */
#define RBA_REG_MCDS_TCXEVT8_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCXEVT8_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT8_EIQ3 (rw) */
#define RBA_REG_MCDS_TCXEVT8_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCXEVT8_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT8_EIQ4 (rw) */
#define RBA_REG_MCDS_TCXEVT8_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXEVT8_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT8_EIQ5 (rw) */
#define RBA_REG_MCDS_TCXEVT8_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCXEVT8_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT8_EIQ6 (rw) */
#define RBA_REG_MCDS_TCXEVT8_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCXEVT8_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT8_EIQ7 (rw) */
#define RBA_REG_MCDS_TCXEVT8_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCXEVT8_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT8_EIQ8 (rw) */
#define RBA_REG_MCDS_TCXEVT8_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXEVT8_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT8_EIQ9 (rw) */
#define RBA_REG_MCDS_TCXEVT8_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCXEVT8_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT8_EIQ10 (rw) */
#define RBA_REG_MCDS_TCXEVT8_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCXEVT8_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT8_EIQ11 (rw) */
#define RBA_REG_MCDS_TCXEVT8_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCXEVT8_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT8_EIQ12 (rw) */
#define RBA_REG_MCDS_TCXEVT8_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXEVT8_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT8_EIQ13 (rw) */
#define RBA_REG_MCDS_TCXEVT8_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCXEVT8_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT8_EIQ14 (rw) */
#define RBA_REG_MCDS_TCXEVT8_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCXEVT8_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT8_EIQ15 (rw) */
#define RBA_REG_MCDS_TCXEVT8_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCXEVT8_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT9_EIQ0 (rw) */
#define RBA_REG_MCDS_TCXEVT9_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEVT9_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT9_EIQ1 (rw) */
#define RBA_REG_MCDS_TCXEVT9_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCXEVT9_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT9_EIQ2 (rw) */
#define RBA_REG_MCDS_TCXEVT9_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCXEVT9_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT9_EIQ3 (rw) */
#define RBA_REG_MCDS_TCXEVT9_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCXEVT9_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT9_EIQ4 (rw) */
#define RBA_REG_MCDS_TCXEVT9_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXEVT9_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT9_EIQ5 (rw) */
#define RBA_REG_MCDS_TCXEVT9_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCXEVT9_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT9_EIQ6 (rw) */
#define RBA_REG_MCDS_TCXEVT9_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCXEVT9_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT9_EIQ7 (rw) */
#define RBA_REG_MCDS_TCXEVT9_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCXEVT9_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT9_EIQ8 (rw) */
#define RBA_REG_MCDS_TCXEVT9_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXEVT9_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT9_EIQ9 (rw) */
#define RBA_REG_MCDS_TCXEVT9_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCXEVT9_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT9_EIQ10 (rw) */
#define RBA_REG_MCDS_TCXEVT9_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCXEVT9_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT9_EIQ11 (rw) */
#define RBA_REG_MCDS_TCXEVT9_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCXEVT9_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT9_EIQ12 (rw) */
#define RBA_REG_MCDS_TCXEVT9_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXEVT9_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT9_EIQ13 (rw) */
#define RBA_REG_MCDS_TCXEVT9_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCXEVT9_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT9_EIQ14 (rw) */
#define RBA_REG_MCDS_TCXEVT9_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCXEVT9_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT9_EIQ15 (rw) */
#define RBA_REG_MCDS_TCXEVT9_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCXEVT9_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT10_EIQ0 (rw) */
#define RBA_REG_MCDS_TCXEVT10_EIQ0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEVT10_EIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT10_EIQ1 (rw) */
#define RBA_REG_MCDS_TCXEVT10_EIQ1_POS                                     RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCXEVT10_EIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT10_EIQ2 (rw) */
#define RBA_REG_MCDS_TCXEVT10_EIQ2_POS                                     RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCXEVT10_EIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT10_EIQ3 (rw) */
#define RBA_REG_MCDS_TCXEVT10_EIQ3_POS                                     RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCXEVT10_EIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT10_EIQ4 (rw) */
#define RBA_REG_MCDS_TCXEVT10_EIQ4_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXEVT10_EIQ4_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT10_EIQ5 (rw) */
#define RBA_REG_MCDS_TCXEVT10_EIQ5_POS                                     RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCXEVT10_EIQ5_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT10_EIQ6 (rw) */
#define RBA_REG_MCDS_TCXEVT10_EIQ6_POS                                     RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCXEVT10_EIQ6_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT10_EIQ7 (rw) */
#define RBA_REG_MCDS_TCXEVT10_EIQ7_POS                                     RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCXEVT10_EIQ7_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT10_EIQ8 (rw) */
#define RBA_REG_MCDS_TCXEVT10_EIQ8_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXEVT10_EIQ8_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT10_EIQ9 (rw) */
#define RBA_REG_MCDS_TCXEVT10_EIQ9_POS                                     RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCXEVT10_EIQ9_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT10_EIQ10 (rw) */
#define RBA_REG_MCDS_TCXEVT10_EIQ10_POS                                    RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCXEVT10_EIQ10_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT10_EIQ11 (rw) */
#define RBA_REG_MCDS_TCXEVT10_EIQ11_POS                                    RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCXEVT10_EIQ11_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT10_EIQ12 (rw) */
#define RBA_REG_MCDS_TCXEVT10_EIQ12_POS                                    RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXEVT10_EIQ12_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT10_EIQ13 (rw) */
#define RBA_REG_MCDS_TCXEVT10_EIQ13_POS                                    RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCXEVT10_EIQ13_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT10_EIQ14 (rw) */
#define RBA_REG_MCDS_TCXEVT10_EIQ14_POS                                    RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCXEVT10_EIQ14_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT10_EIQ15 (rw) */
#define RBA_REG_MCDS_TCXEVT10_EIQ15_POS                                    RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCXEVT10_EIQ15_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT11_EIQ0 (rw) */
#define RBA_REG_MCDS_TCXEVT11_EIQ0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEVT11_EIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT11_EIQ1 (rw) */
#define RBA_REG_MCDS_TCXEVT11_EIQ1_POS                                     RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCXEVT11_EIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT11_EIQ2 (rw) */
#define RBA_REG_MCDS_TCXEVT11_EIQ2_POS                                     RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCXEVT11_EIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT11_EIQ3 (rw) */
#define RBA_REG_MCDS_TCXEVT11_EIQ3_POS                                     RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCXEVT11_EIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT11_EIQ4 (rw) */
#define RBA_REG_MCDS_TCXEVT11_EIQ4_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXEVT11_EIQ4_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT11_EIQ5 (rw) */
#define RBA_REG_MCDS_TCXEVT11_EIQ5_POS                                     RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCXEVT11_EIQ5_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT11_EIQ6 (rw) */
#define RBA_REG_MCDS_TCXEVT11_EIQ6_POS                                     RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCXEVT11_EIQ6_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT11_EIQ7 (rw) */
#define RBA_REG_MCDS_TCXEVT11_EIQ7_POS                                     RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCXEVT11_EIQ7_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT11_EIQ8 (rw) */
#define RBA_REG_MCDS_TCXEVT11_EIQ8_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXEVT11_EIQ8_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT11_EIQ9 (rw) */
#define RBA_REG_MCDS_TCXEVT11_EIQ9_POS                                     RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCXEVT11_EIQ9_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT11_EIQ10 (rw) */
#define RBA_REG_MCDS_TCXEVT11_EIQ10_POS                                    RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCXEVT11_EIQ10_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT11_EIQ11 (rw) */
#define RBA_REG_MCDS_TCXEVT11_EIQ11_POS                                    RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCXEVT11_EIQ11_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT11_EIQ12 (rw) */
#define RBA_REG_MCDS_TCXEVT11_EIQ12_POS                                    RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXEVT11_EIQ12_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT11_EIQ13 (rw) */
#define RBA_REG_MCDS_TCXEVT11_EIQ13_POS                                    RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCXEVT11_EIQ13_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT11_EIQ14 (rw) */
#define RBA_REG_MCDS_TCXEVT11_EIQ14_POS                                    RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCXEVT11_EIQ14_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT11_EIQ15 (rw) */
#define RBA_REG_MCDS_TCXEVT11_EIQ15_POS                                    RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCXEVT11_EIQ15_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT12_EIQ0 (rw) */
#define RBA_REG_MCDS_TCXEVT12_EIQ0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEVT12_EIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT12_EIQ1 (rw) */
#define RBA_REG_MCDS_TCXEVT12_EIQ1_POS                                     RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCXEVT12_EIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT12_EIQ2 (rw) */
#define RBA_REG_MCDS_TCXEVT12_EIQ2_POS                                     RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCXEVT12_EIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT12_EIQ3 (rw) */
#define RBA_REG_MCDS_TCXEVT12_EIQ3_POS                                     RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCXEVT12_EIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT12_EIQ4 (rw) */
#define RBA_REG_MCDS_TCXEVT12_EIQ4_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXEVT12_EIQ4_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT12_EIQ5 (rw) */
#define RBA_REG_MCDS_TCXEVT12_EIQ5_POS                                     RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCXEVT12_EIQ5_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT12_EIQ6 (rw) */
#define RBA_REG_MCDS_TCXEVT12_EIQ6_POS                                     RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCXEVT12_EIQ6_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT12_EIQ7 (rw) */
#define RBA_REG_MCDS_TCXEVT12_EIQ7_POS                                     RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCXEVT12_EIQ7_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT12_EIQ8 (rw) */
#define RBA_REG_MCDS_TCXEVT12_EIQ8_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXEVT12_EIQ8_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT12_EIQ9 (rw) */
#define RBA_REG_MCDS_TCXEVT12_EIQ9_POS                                     RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCXEVT12_EIQ9_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT12_EIQ10 (rw) */
#define RBA_REG_MCDS_TCXEVT12_EIQ10_POS                                    RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCXEVT12_EIQ10_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT12_EIQ11 (rw) */
#define RBA_REG_MCDS_TCXEVT12_EIQ11_POS                                    RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCXEVT12_EIQ11_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT12_EIQ12 (rw) */
#define RBA_REG_MCDS_TCXEVT12_EIQ12_POS                                    RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXEVT12_EIQ12_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT12_EIQ13 (rw) */
#define RBA_REG_MCDS_TCXEVT12_EIQ13_POS                                    RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCXEVT12_EIQ13_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT12_EIQ14 (rw) */
#define RBA_REG_MCDS_TCXEVT12_EIQ14_POS                                    RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCXEVT12_EIQ14_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT12_EIQ15 (rw) */
#define RBA_REG_MCDS_TCXEVT12_EIQ15_POS                                    RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCXEVT12_EIQ15_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT13_EIQ0 (rw) */
#define RBA_REG_MCDS_TCXEVT13_EIQ0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEVT13_EIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT13_EIQ1 (rw) */
#define RBA_REG_MCDS_TCXEVT13_EIQ1_POS                                     RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCXEVT13_EIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT13_EIQ2 (rw) */
#define RBA_REG_MCDS_TCXEVT13_EIQ2_POS                                     RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCXEVT13_EIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT13_EIQ3 (rw) */
#define RBA_REG_MCDS_TCXEVT13_EIQ3_POS                                     RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCXEVT13_EIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT13_EIQ4 (rw) */
#define RBA_REG_MCDS_TCXEVT13_EIQ4_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXEVT13_EIQ4_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT13_EIQ5 (rw) */
#define RBA_REG_MCDS_TCXEVT13_EIQ5_POS                                     RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCXEVT13_EIQ5_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT13_EIQ6 (rw) */
#define RBA_REG_MCDS_TCXEVT13_EIQ6_POS                                     RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCXEVT13_EIQ6_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT13_EIQ7 (rw) */
#define RBA_REG_MCDS_TCXEVT13_EIQ7_POS                                     RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCXEVT13_EIQ7_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT13_EIQ8 (rw) */
#define RBA_REG_MCDS_TCXEVT13_EIQ8_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXEVT13_EIQ8_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT13_EIQ9 (rw) */
#define RBA_REG_MCDS_TCXEVT13_EIQ9_POS                                     RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCXEVT13_EIQ9_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT13_EIQ10 (rw) */
#define RBA_REG_MCDS_TCXEVT13_EIQ10_POS                                    RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCXEVT13_EIQ10_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT13_EIQ11 (rw) */
#define RBA_REG_MCDS_TCXEVT13_EIQ11_POS                                    RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCXEVT13_EIQ11_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT13_EIQ12 (rw) */
#define RBA_REG_MCDS_TCXEVT13_EIQ12_POS                                    RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXEVT13_EIQ12_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT13_EIQ13 (rw) */
#define RBA_REG_MCDS_TCXEVT13_EIQ13_POS                                    RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCXEVT13_EIQ13_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT13_EIQ14 (rw) */
#define RBA_REG_MCDS_TCXEVT13_EIQ14_POS                                    RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCXEVT13_EIQ14_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT13_EIQ15 (rw) */
#define RBA_REG_MCDS_TCXEVT13_EIQ15_POS                                    RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCXEVT13_EIQ15_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT14_EIQ0 (rw) */
#define RBA_REG_MCDS_TCXEVT14_EIQ0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEVT14_EIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT14_EIQ1 (rw) */
#define RBA_REG_MCDS_TCXEVT14_EIQ1_POS                                     RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCXEVT14_EIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT14_EIQ2 (rw) */
#define RBA_REG_MCDS_TCXEVT14_EIQ2_POS                                     RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCXEVT14_EIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT14_EIQ3 (rw) */
#define RBA_REG_MCDS_TCXEVT14_EIQ3_POS                                     RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCXEVT14_EIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT14_EIQ4 (rw) */
#define RBA_REG_MCDS_TCXEVT14_EIQ4_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXEVT14_EIQ4_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT14_EIQ5 (rw) */
#define RBA_REG_MCDS_TCXEVT14_EIQ5_POS                                     RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCXEVT14_EIQ5_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT14_EIQ6 (rw) */
#define RBA_REG_MCDS_TCXEVT14_EIQ6_POS                                     RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCXEVT14_EIQ6_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT14_EIQ7 (rw) */
#define RBA_REG_MCDS_TCXEVT14_EIQ7_POS                                     RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCXEVT14_EIQ7_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT14_EIQ8 (rw) */
#define RBA_REG_MCDS_TCXEVT14_EIQ8_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXEVT14_EIQ8_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT14_EIQ9 (rw) */
#define RBA_REG_MCDS_TCXEVT14_EIQ9_POS                                     RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCXEVT14_EIQ9_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT14_EIQ10 (rw) */
#define RBA_REG_MCDS_TCXEVT14_EIQ10_POS                                    RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCXEVT14_EIQ10_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT14_EIQ11 (rw) */
#define RBA_REG_MCDS_TCXEVT14_EIQ11_POS                                    RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCXEVT14_EIQ11_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT14_EIQ12 (rw) */
#define RBA_REG_MCDS_TCXEVT14_EIQ12_POS                                    RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXEVT14_EIQ12_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT14_EIQ13 (rw) */
#define RBA_REG_MCDS_TCXEVT14_EIQ13_POS                                    RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCXEVT14_EIQ13_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT14_EIQ14 (rw) */
#define RBA_REG_MCDS_TCXEVT14_EIQ14_POS                                    RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCXEVT14_EIQ14_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT14_EIQ15 (rw) */
#define RBA_REG_MCDS_TCXEVT14_EIQ15_POS                                    RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCXEVT14_EIQ15_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT15_EIQ0 (rw) */
#define RBA_REG_MCDS_TCXEVT15_EIQ0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEVT15_EIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT15_EIQ1 (rw) */
#define RBA_REG_MCDS_TCXEVT15_EIQ1_POS                                     RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCXEVT15_EIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT15_EIQ2 (rw) */
#define RBA_REG_MCDS_TCXEVT15_EIQ2_POS                                     RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCXEVT15_EIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT15_EIQ3 (rw) */
#define RBA_REG_MCDS_TCXEVT15_EIQ3_POS                                     RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCXEVT15_EIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT15_EIQ4 (rw) */
#define RBA_REG_MCDS_TCXEVT15_EIQ4_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXEVT15_EIQ4_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT15_EIQ5 (rw) */
#define RBA_REG_MCDS_TCXEVT15_EIQ5_POS                                     RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCXEVT15_EIQ5_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT15_EIQ6 (rw) */
#define RBA_REG_MCDS_TCXEVT15_EIQ6_POS                                     RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCXEVT15_EIQ6_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT15_EIQ7 (rw) */
#define RBA_REG_MCDS_TCXEVT15_EIQ7_POS                                     RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCXEVT15_EIQ7_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT15_EIQ8 (rw) */
#define RBA_REG_MCDS_TCXEVT15_EIQ8_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXEVT15_EIQ8_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT15_EIQ9 (rw) */
#define RBA_REG_MCDS_TCXEVT15_EIQ9_POS                                     RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCXEVT15_EIQ9_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT15_EIQ10 (rw) */
#define RBA_REG_MCDS_TCXEVT15_EIQ10_POS                                    RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCXEVT15_EIQ10_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT15_EIQ11 (rw) */
#define RBA_REG_MCDS_TCXEVT15_EIQ11_POS                                    RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCXEVT15_EIQ11_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT15_EIQ12 (rw) */
#define RBA_REG_MCDS_TCXEVT15_EIQ12_POS                                    RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXEVT15_EIQ12_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT15_EIQ13 (rw) */
#define RBA_REG_MCDS_TCXEVT15_EIQ13_POS                                    RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCXEVT15_EIQ13_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT15_EIQ14 (rw) */
#define RBA_REG_MCDS_TCXEVT15_EIQ14_POS                                    RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCXEVT15_EIQ14_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXEVT15_EIQ15 (rw) */
#define RBA_REG_MCDS_TCXEVT15_EIQ15_POS                                    RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCXEVT15_EIQ15_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT0_AIS0 (rw) */
#define RBA_REG_MCDS_TCXACT0_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXACT0_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT0_AIS1 (rw) */
#define RBA_REG_MCDS_TCXACT0_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXACT0_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT0_AIS2 (rw) */
#define RBA_REG_MCDS_TCXACT0_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXACT0_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT0_AIS3 (rw) */
#define RBA_REG_MCDS_TCXACT0_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXACT0_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT0_AIQ0 (rw) */
#define RBA_REG_MCDS_TCXACT0_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXACT0_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT0_AIQ1 (rw) */
#define RBA_REG_MCDS_TCXACT0_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCXACT0_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT0_AIQ2 (rw) */
#define RBA_REG_MCDS_TCXACT0_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCXACT0_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT0_AIQ3 (rw) */
#define RBA_REG_MCDS_TCXACT0_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCXACT0_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT0_LV0 (rw) */
#define RBA_REG_MCDS_TCXACT0_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXACT0_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT0_LV1 (rw) */
#define RBA_REG_MCDS_TCXACT0_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXACT0_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT0_LV2 (rw) */
#define RBA_REG_MCDS_TCXACT0_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCXACT0_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT0_LV3 (rw) */
#define RBA_REG_MCDS_TCXACT0_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXACT0_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT1_AIS0 (rw) */
#define RBA_REG_MCDS_TCXACT1_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXACT1_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT1_AIS1 (rw) */
#define RBA_REG_MCDS_TCXACT1_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXACT1_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT1_AIS2 (rw) */
#define RBA_REG_MCDS_TCXACT1_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXACT1_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT1_AIS3 (rw) */
#define RBA_REG_MCDS_TCXACT1_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXACT1_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT1_AIQ0 (rw) */
#define RBA_REG_MCDS_TCXACT1_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXACT1_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT1_AIQ1 (rw) */
#define RBA_REG_MCDS_TCXACT1_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCXACT1_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT1_AIQ2 (rw) */
#define RBA_REG_MCDS_TCXACT1_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCXACT1_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT1_AIQ3 (rw) */
#define RBA_REG_MCDS_TCXACT1_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCXACT1_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT1_LV0 (rw) */
#define RBA_REG_MCDS_TCXACT1_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXACT1_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT1_LV1 (rw) */
#define RBA_REG_MCDS_TCXACT1_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXACT1_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT1_LV2 (rw) */
#define RBA_REG_MCDS_TCXACT1_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCXACT1_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT1_LV3 (rw) */
#define RBA_REG_MCDS_TCXACT1_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXACT1_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT2_AIS0 (rw) */
#define RBA_REG_MCDS_TCXACT2_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXACT2_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT2_AIS1 (rw) */
#define RBA_REG_MCDS_TCXACT2_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXACT2_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT2_AIS2 (rw) */
#define RBA_REG_MCDS_TCXACT2_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXACT2_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT2_AIS3 (rw) */
#define RBA_REG_MCDS_TCXACT2_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXACT2_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT2_AIQ0 (rw) */
#define RBA_REG_MCDS_TCXACT2_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXACT2_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT2_AIQ1 (rw) */
#define RBA_REG_MCDS_TCXACT2_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCXACT2_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT2_AIQ2 (rw) */
#define RBA_REG_MCDS_TCXACT2_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCXACT2_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT2_AIQ3 (rw) */
#define RBA_REG_MCDS_TCXACT2_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCXACT2_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT2_LV0 (rw) */
#define RBA_REG_MCDS_TCXACT2_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXACT2_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT2_LV1 (rw) */
#define RBA_REG_MCDS_TCXACT2_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXACT2_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT2_LV2 (rw) */
#define RBA_REG_MCDS_TCXACT2_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCXACT2_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT2_LV3 (rw) */
#define RBA_REG_MCDS_TCXACT2_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXACT2_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT3_AIS0 (rw) */
#define RBA_REG_MCDS_TCXACT3_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXACT3_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT3_AIS1 (rw) */
#define RBA_REG_MCDS_TCXACT3_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXACT3_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT3_AIS2 (rw) */
#define RBA_REG_MCDS_TCXACT3_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXACT3_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT3_AIS3 (rw) */
#define RBA_REG_MCDS_TCXACT3_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXACT3_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT3_AIQ0 (rw) */
#define RBA_REG_MCDS_TCXACT3_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXACT3_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT3_AIQ1 (rw) */
#define RBA_REG_MCDS_TCXACT3_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCXACT3_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT3_AIQ2 (rw) */
#define RBA_REG_MCDS_TCXACT3_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCXACT3_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT3_AIQ3 (rw) */
#define RBA_REG_MCDS_TCXACT3_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCXACT3_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT3_LV0 (rw) */
#define RBA_REG_MCDS_TCXACT3_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXACT3_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT3_LV1 (rw) */
#define RBA_REG_MCDS_TCXACT3_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXACT3_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT3_LV2 (rw) */
#define RBA_REG_MCDS_TCXACT3_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCXACT3_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT3_LV3 (rw) */
#define RBA_REG_MCDS_TCXACT3_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXACT3_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT4_AIS0 (rw) */
#define RBA_REG_MCDS_TCXACT4_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXACT4_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT4_AIS1 (rw) */
#define RBA_REG_MCDS_TCXACT4_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXACT4_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT4_AIS2 (rw) */
#define RBA_REG_MCDS_TCXACT4_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXACT4_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT4_AIS3 (rw) */
#define RBA_REG_MCDS_TCXACT4_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXACT4_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT4_AIQ0 (rw) */
#define RBA_REG_MCDS_TCXACT4_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXACT4_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT4_AIQ1 (rw) */
#define RBA_REG_MCDS_TCXACT4_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCXACT4_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT4_AIQ2 (rw) */
#define RBA_REG_MCDS_TCXACT4_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCXACT4_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT4_AIQ3 (rw) */
#define RBA_REG_MCDS_TCXACT4_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCXACT4_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT4_LV0 (rw) */
#define RBA_REG_MCDS_TCXACT4_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXACT4_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT4_LV1 (rw) */
#define RBA_REG_MCDS_TCXACT4_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXACT4_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT4_LV2 (rw) */
#define RBA_REG_MCDS_TCXACT4_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCXACT4_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT4_LV3 (rw) */
#define RBA_REG_MCDS_TCXACT4_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXACT4_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT5_AIS0 (rw) */
#define RBA_REG_MCDS_TCXACT5_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXACT5_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT5_AIS1 (rw) */
#define RBA_REG_MCDS_TCXACT5_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXACT5_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT5_AIS2 (rw) */
#define RBA_REG_MCDS_TCXACT5_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXACT5_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT5_AIS3 (rw) */
#define RBA_REG_MCDS_TCXACT5_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXACT5_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT5_AIQ0 (rw) */
#define RBA_REG_MCDS_TCXACT5_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXACT5_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT5_AIQ1 (rw) */
#define RBA_REG_MCDS_TCXACT5_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCXACT5_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT5_AIQ2 (rw) */
#define RBA_REG_MCDS_TCXACT5_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCXACT5_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT5_AIQ3 (rw) */
#define RBA_REG_MCDS_TCXACT5_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCXACT5_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT5_LV0 (rw) */
#define RBA_REG_MCDS_TCXACT5_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXACT5_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT5_LV1 (rw) */
#define RBA_REG_MCDS_TCXACT5_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXACT5_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT5_LV2 (rw) */
#define RBA_REG_MCDS_TCXACT5_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCXACT5_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT5_LV3 (rw) */
#define RBA_REG_MCDS_TCXACT5_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXACT5_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT6_AIS0 (rw) */
#define RBA_REG_MCDS_TCXACT6_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXACT6_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT6_AIS1 (rw) */
#define RBA_REG_MCDS_TCXACT6_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXACT6_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT6_AIS2 (rw) */
#define RBA_REG_MCDS_TCXACT6_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXACT6_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT6_AIS3 (rw) */
#define RBA_REG_MCDS_TCXACT6_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXACT6_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT6_AIQ0 (rw) */
#define RBA_REG_MCDS_TCXACT6_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXACT6_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT6_AIQ1 (rw) */
#define RBA_REG_MCDS_TCXACT6_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCXACT6_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT6_AIQ2 (rw) */
#define RBA_REG_MCDS_TCXACT6_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCXACT6_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT6_AIQ3 (rw) */
#define RBA_REG_MCDS_TCXACT6_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCXACT6_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT6_LV0 (rw) */
#define RBA_REG_MCDS_TCXACT6_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXACT6_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT6_LV1 (rw) */
#define RBA_REG_MCDS_TCXACT6_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXACT6_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT6_LV2 (rw) */
#define RBA_REG_MCDS_TCXACT6_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCXACT6_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT6_LV3 (rw) */
#define RBA_REG_MCDS_TCXACT6_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXACT6_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT7_AIS0 (rw) */
#define RBA_REG_MCDS_TCXACT7_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXACT7_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT7_AIS1 (rw) */
#define RBA_REG_MCDS_TCXACT7_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXACT7_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT7_AIS2 (rw) */
#define RBA_REG_MCDS_TCXACT7_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXACT7_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT7_AIS3 (rw) */
#define RBA_REG_MCDS_TCXACT7_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXACT7_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT7_AIQ0 (rw) */
#define RBA_REG_MCDS_TCXACT7_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXACT7_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT7_AIQ1 (rw) */
#define RBA_REG_MCDS_TCXACT7_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCXACT7_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT7_AIQ2 (rw) */
#define RBA_REG_MCDS_TCXACT7_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCXACT7_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT7_AIQ3 (rw) */
#define RBA_REG_MCDS_TCXACT7_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCXACT7_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT7_LV0 (rw) */
#define RBA_REG_MCDS_TCXACT7_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXACT7_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT7_LV1 (rw) */
#define RBA_REG_MCDS_TCXACT7_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXACT7_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT7_LV2 (rw) */
#define RBA_REG_MCDS_TCXACT7_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCXACT7_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT7_LV3 (rw) */
#define RBA_REG_MCDS_TCXACT7_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXACT7_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT8_AIS0 (rw) */
#define RBA_REG_MCDS_TCXACT8_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXACT8_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT8_AIS1 (rw) */
#define RBA_REG_MCDS_TCXACT8_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXACT8_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT8_AIS2 (rw) */
#define RBA_REG_MCDS_TCXACT8_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXACT8_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT8_AIS3 (rw) */
#define RBA_REG_MCDS_TCXACT8_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXACT8_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT8_AIQ0 (rw) */
#define RBA_REG_MCDS_TCXACT8_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXACT8_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT8_AIQ1 (rw) */
#define RBA_REG_MCDS_TCXACT8_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCXACT8_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT8_AIQ2 (rw) */
#define RBA_REG_MCDS_TCXACT8_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCXACT8_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT8_AIQ3 (rw) */
#define RBA_REG_MCDS_TCXACT8_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCXACT8_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT8_LV0 (rw) */
#define RBA_REG_MCDS_TCXACT8_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXACT8_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT8_LV1 (rw) */
#define RBA_REG_MCDS_TCXACT8_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXACT8_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT8_LV2 (rw) */
#define RBA_REG_MCDS_TCXACT8_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCXACT8_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT8_LV3 (rw) */
#define RBA_REG_MCDS_TCXACT8_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXACT8_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT9_AIS0 (rw) */
#define RBA_REG_MCDS_TCXACT9_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXACT9_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT9_AIS1 (rw) */
#define RBA_REG_MCDS_TCXACT9_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXACT9_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT9_AIS2 (rw) */
#define RBA_REG_MCDS_TCXACT9_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXACT9_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT9_AIS3 (rw) */
#define RBA_REG_MCDS_TCXACT9_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXACT9_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT9_AIQ0 (rw) */
#define RBA_REG_MCDS_TCXACT9_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXACT9_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT9_AIQ1 (rw) */
#define RBA_REG_MCDS_TCXACT9_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCXACT9_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT9_AIQ2 (rw) */
#define RBA_REG_MCDS_TCXACT9_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCXACT9_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT9_AIQ3 (rw) */
#define RBA_REG_MCDS_TCXACT9_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCXACT9_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT9_LV0 (rw) */
#define RBA_REG_MCDS_TCXACT9_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXACT9_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT9_LV1 (rw) */
#define RBA_REG_MCDS_TCXACT9_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXACT9_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT9_LV2 (rw) */
#define RBA_REG_MCDS_TCXACT9_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCXACT9_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT9_LV3 (rw) */
#define RBA_REG_MCDS_TCXACT9_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXACT9_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT10_AIS0 (rw) */
#define RBA_REG_MCDS_TCXACT10_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXACT10_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT10_AIS1 (rw) */
#define RBA_REG_MCDS_TCXACT10_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXACT10_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT10_AIS2 (rw) */
#define RBA_REG_MCDS_TCXACT10_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXACT10_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT10_AIS3 (rw) */
#define RBA_REG_MCDS_TCXACT10_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXACT10_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT10_AIQ0 (rw) */
#define RBA_REG_MCDS_TCXACT10_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXACT10_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT10_AIQ1 (rw) */
#define RBA_REG_MCDS_TCXACT10_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCXACT10_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT10_AIQ2 (rw) */
#define RBA_REG_MCDS_TCXACT10_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCXACT10_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT10_AIQ3 (rw) */
#define RBA_REG_MCDS_TCXACT10_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCXACT10_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT10_LV0 (rw) */
#define RBA_REG_MCDS_TCXACT10_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXACT10_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT10_LV1 (rw) */
#define RBA_REG_MCDS_TCXACT10_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXACT10_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT10_LV2 (rw) */
#define RBA_REG_MCDS_TCXACT10_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCXACT10_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT10_LV3 (rw) */
#define RBA_REG_MCDS_TCXACT10_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXACT10_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT11_AIS0 (rw) */
#define RBA_REG_MCDS_TCXACT11_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXACT11_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT11_AIS1 (rw) */
#define RBA_REG_MCDS_TCXACT11_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXACT11_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT11_AIS2 (rw) */
#define RBA_REG_MCDS_TCXACT11_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXACT11_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT11_AIS3 (rw) */
#define RBA_REG_MCDS_TCXACT11_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXACT11_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT11_AIQ0 (rw) */
#define RBA_REG_MCDS_TCXACT11_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXACT11_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT11_AIQ1 (rw) */
#define RBA_REG_MCDS_TCXACT11_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCXACT11_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT11_AIQ2 (rw) */
#define RBA_REG_MCDS_TCXACT11_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCXACT11_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT11_AIQ3 (rw) */
#define RBA_REG_MCDS_TCXACT11_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCXACT11_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT11_LV0 (rw) */
#define RBA_REG_MCDS_TCXACT11_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXACT11_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT11_LV1 (rw) */
#define RBA_REG_MCDS_TCXACT11_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXACT11_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT11_LV2 (rw) */
#define RBA_REG_MCDS_TCXACT11_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCXACT11_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT11_LV3 (rw) */
#define RBA_REG_MCDS_TCXACT11_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXACT11_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT12_AIS0 (rw) */
#define RBA_REG_MCDS_TCXACT12_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXACT12_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT12_AIS1 (rw) */
#define RBA_REG_MCDS_TCXACT12_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXACT12_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT12_AIS2 (rw) */
#define RBA_REG_MCDS_TCXACT12_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXACT12_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT12_AIS3 (rw) */
#define RBA_REG_MCDS_TCXACT12_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXACT12_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT12_AIQ0 (rw) */
#define RBA_REG_MCDS_TCXACT12_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXACT12_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT12_AIQ1 (rw) */
#define RBA_REG_MCDS_TCXACT12_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCXACT12_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT12_AIQ2 (rw) */
#define RBA_REG_MCDS_TCXACT12_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCXACT12_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT12_AIQ3 (rw) */
#define RBA_REG_MCDS_TCXACT12_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCXACT12_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT12_LV0 (rw) */
#define RBA_REG_MCDS_TCXACT12_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXACT12_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT12_LV1 (rw) */
#define RBA_REG_MCDS_TCXACT12_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXACT12_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT12_LV2 (rw) */
#define RBA_REG_MCDS_TCXACT12_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCXACT12_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT12_LV3 (rw) */
#define RBA_REG_MCDS_TCXACT12_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXACT12_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT13_AIS0 (rw) */
#define RBA_REG_MCDS_TCXACT13_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXACT13_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT13_AIS1 (rw) */
#define RBA_REG_MCDS_TCXACT13_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXACT13_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT13_AIS2 (rw) */
#define RBA_REG_MCDS_TCXACT13_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXACT13_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT13_AIS3 (rw) */
#define RBA_REG_MCDS_TCXACT13_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXACT13_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT13_AIQ0 (rw) */
#define RBA_REG_MCDS_TCXACT13_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXACT13_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT13_AIQ1 (rw) */
#define RBA_REG_MCDS_TCXACT13_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCXACT13_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT13_AIQ2 (rw) */
#define RBA_REG_MCDS_TCXACT13_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCXACT13_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT13_AIQ3 (rw) */
#define RBA_REG_MCDS_TCXACT13_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCXACT13_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT13_LV0 (rw) */
#define RBA_REG_MCDS_TCXACT13_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXACT13_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT13_LV1 (rw) */
#define RBA_REG_MCDS_TCXACT13_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXACT13_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT13_LV2 (rw) */
#define RBA_REG_MCDS_TCXACT13_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCXACT13_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT13_LV3 (rw) */
#define RBA_REG_MCDS_TCXACT13_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXACT13_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT14_AIS0 (rw) */
#define RBA_REG_MCDS_TCXACT14_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXACT14_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT14_AIS1 (rw) */
#define RBA_REG_MCDS_TCXACT14_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXACT14_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT14_AIS2 (rw) */
#define RBA_REG_MCDS_TCXACT14_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXACT14_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT14_AIS3 (rw) */
#define RBA_REG_MCDS_TCXACT14_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXACT14_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT14_AIQ0 (rw) */
#define RBA_REG_MCDS_TCXACT14_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXACT14_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT14_AIQ1 (rw) */
#define RBA_REG_MCDS_TCXACT14_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCXACT14_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT14_AIQ2 (rw) */
#define RBA_REG_MCDS_TCXACT14_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCXACT14_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT14_AIQ3 (rw) */
#define RBA_REG_MCDS_TCXACT14_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCXACT14_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT14_LV0 (rw) */
#define RBA_REG_MCDS_TCXACT14_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXACT14_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT14_LV1 (rw) */
#define RBA_REG_MCDS_TCXACT14_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXACT14_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT14_LV2 (rw) */
#define RBA_REG_MCDS_TCXACT14_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCXACT14_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT14_LV3 (rw) */
#define RBA_REG_MCDS_TCXACT14_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXACT14_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT15_AIS0 (rw) */
#define RBA_REG_MCDS_TCXACT15_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXACT15_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT15_AIS1 (rw) */
#define RBA_REG_MCDS_TCXACT15_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXACT15_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT15_AIS2 (rw) */
#define RBA_REG_MCDS_TCXACT15_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXACT15_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT15_AIS3 (rw) */
#define RBA_REG_MCDS_TCXACT15_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXACT15_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT15_AIQ0 (rw) */
#define RBA_REG_MCDS_TCXACT15_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXACT15_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT15_AIQ1 (rw) */
#define RBA_REG_MCDS_TCXACT15_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCXACT15_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT15_AIQ2 (rw) */
#define RBA_REG_MCDS_TCXACT15_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCXACT15_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT15_AIQ3 (rw) */
#define RBA_REG_MCDS_TCXACT15_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCXACT15_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT15_LV0 (rw) */
#define RBA_REG_MCDS_TCXACT15_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXACT15_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT15_LV1 (rw) */
#define RBA_REG_MCDS_TCXACT15_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXACT15_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT15_LV2 (rw) */
#define RBA_REG_MCDS_TCXACT15_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCXACT15_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT15_LV3 (rw) */
#define RBA_REG_MCDS_TCXACT15_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXACT15_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT16_AIS0 (rw) */
#define RBA_REG_MCDS_TCXACT16_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXACT16_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT16_AIS1 (rw) */
#define RBA_REG_MCDS_TCXACT16_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXACT16_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT16_AIS2 (rw) */
#define RBA_REG_MCDS_TCXACT16_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXACT16_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT16_AIS3 (rw) */
#define RBA_REG_MCDS_TCXACT16_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXACT16_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT16_AIQ0 (rw) */
#define RBA_REG_MCDS_TCXACT16_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXACT16_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT16_AIQ1 (rw) */
#define RBA_REG_MCDS_TCXACT16_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCXACT16_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT16_AIQ2 (rw) */
#define RBA_REG_MCDS_TCXACT16_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCXACT16_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT16_AIQ3 (rw) */
#define RBA_REG_MCDS_TCXACT16_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCXACT16_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT16_LV0 (rw) */
#define RBA_REG_MCDS_TCXACT16_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXACT16_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT16_LV1 (rw) */
#define RBA_REG_MCDS_TCXACT16_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXACT16_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT16_LV2 (rw) */
#define RBA_REG_MCDS_TCXACT16_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCXACT16_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT16_LV3 (rw) */
#define RBA_REG_MCDS_TCXACT16_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXACT16_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT17_AIS0 (rw) */
#define RBA_REG_MCDS_TCXACT17_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXACT17_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT17_AIS1 (rw) */
#define RBA_REG_MCDS_TCXACT17_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXACT17_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT17_AIS2 (rw) */
#define RBA_REG_MCDS_TCXACT17_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXACT17_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT17_AIS3 (rw) */
#define RBA_REG_MCDS_TCXACT17_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXACT17_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT17_AIQ0 (rw) */
#define RBA_REG_MCDS_TCXACT17_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXACT17_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT17_AIQ1 (rw) */
#define RBA_REG_MCDS_TCXACT17_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCXACT17_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT17_AIQ2 (rw) */
#define RBA_REG_MCDS_TCXACT17_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCXACT17_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT17_AIQ3 (rw) */
#define RBA_REG_MCDS_TCXACT17_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCXACT17_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT17_LV0 (rw) */
#define RBA_REG_MCDS_TCXACT17_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXACT17_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT17_LV1 (rw) */
#define RBA_REG_MCDS_TCXACT17_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXACT17_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT17_LV2 (rw) */
#define RBA_REG_MCDS_TCXACT17_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCXACT17_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT17_LV3 (rw) */
#define RBA_REG_MCDS_TCXACT17_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXACT17_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT18_AIS0 (rw) */
#define RBA_REG_MCDS_TCXACT18_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXACT18_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT18_AIS1 (rw) */
#define RBA_REG_MCDS_TCXACT18_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXACT18_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT18_AIS2 (rw) */
#define RBA_REG_MCDS_TCXACT18_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXACT18_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT18_AIS3 (rw) */
#define RBA_REG_MCDS_TCXACT18_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXACT18_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT18_AIQ0 (rw) */
#define RBA_REG_MCDS_TCXACT18_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXACT18_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT18_AIQ1 (rw) */
#define RBA_REG_MCDS_TCXACT18_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCXACT18_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT18_AIQ2 (rw) */
#define RBA_REG_MCDS_TCXACT18_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCXACT18_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT18_AIQ3 (rw) */
#define RBA_REG_MCDS_TCXACT18_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCXACT18_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT18_LV0 (rw) */
#define RBA_REG_MCDS_TCXACT18_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXACT18_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT18_LV1 (rw) */
#define RBA_REG_MCDS_TCXACT18_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXACT18_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT18_LV2 (rw) */
#define RBA_REG_MCDS_TCXACT18_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCXACT18_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT18_LV3 (rw) */
#define RBA_REG_MCDS_TCXACT18_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXACT18_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT19_AIS0 (rw) */
#define RBA_REG_MCDS_TCXACT19_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXACT19_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT19_AIS1 (rw) */
#define RBA_REG_MCDS_TCXACT19_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXACT19_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT19_AIS2 (rw) */
#define RBA_REG_MCDS_TCXACT19_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXACT19_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT19_AIS3 (rw) */
#define RBA_REG_MCDS_TCXACT19_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXACT19_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT19_AIQ0 (rw) */
#define RBA_REG_MCDS_TCXACT19_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXACT19_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT19_AIQ1 (rw) */
#define RBA_REG_MCDS_TCXACT19_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCXACT19_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT19_AIQ2 (rw) */
#define RBA_REG_MCDS_TCXACT19_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCXACT19_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT19_AIQ3 (rw) */
#define RBA_REG_MCDS_TCXACT19_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCXACT19_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT19_LV0 (rw) */
#define RBA_REG_MCDS_TCXACT19_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXACT19_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT19_LV1 (rw) */
#define RBA_REG_MCDS_TCXACT19_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXACT19_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT19_LV2 (rw) */
#define RBA_REG_MCDS_TCXACT19_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCXACT19_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT19_LV3 (rw) */
#define RBA_REG_MCDS_TCXACT19_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXACT19_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT20_AIS0 (rw) */
#define RBA_REG_MCDS_TCXACT20_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXACT20_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT20_AIS1 (rw) */
#define RBA_REG_MCDS_TCXACT20_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXACT20_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT20_AIS2 (rw) */
#define RBA_REG_MCDS_TCXACT20_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXACT20_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT20_AIS3 (rw) */
#define RBA_REG_MCDS_TCXACT20_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXACT20_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT20_AIQ0 (rw) */
#define RBA_REG_MCDS_TCXACT20_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXACT20_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT20_AIQ1 (rw) */
#define RBA_REG_MCDS_TCXACT20_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCXACT20_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT20_AIQ2 (rw) */
#define RBA_REG_MCDS_TCXACT20_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCXACT20_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT20_AIQ3 (rw) */
#define RBA_REG_MCDS_TCXACT20_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCXACT20_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT20_LV0 (rw) */
#define RBA_REG_MCDS_TCXACT20_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXACT20_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT20_LV1 (rw) */
#define RBA_REG_MCDS_TCXACT20_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXACT20_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT20_LV2 (rw) */
#define RBA_REG_MCDS_TCXACT20_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCXACT20_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT20_LV3 (rw) */
#define RBA_REG_MCDS_TCXACT20_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXACT20_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT21_AIS0 (rw) */
#define RBA_REG_MCDS_TCXACT21_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXACT21_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT21_AIS1 (rw) */
#define RBA_REG_MCDS_TCXACT21_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXACT21_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT21_AIS2 (rw) */
#define RBA_REG_MCDS_TCXACT21_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXACT21_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT21_AIS3 (rw) */
#define RBA_REG_MCDS_TCXACT21_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXACT21_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT21_AIQ0 (rw) */
#define RBA_REG_MCDS_TCXACT21_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXACT21_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT21_AIQ1 (rw) */
#define RBA_REG_MCDS_TCXACT21_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCXACT21_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT21_AIQ2 (rw) */
#define RBA_REG_MCDS_TCXACT21_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCXACT21_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT21_AIQ3 (rw) */
#define RBA_REG_MCDS_TCXACT21_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCXACT21_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT21_LV0 (rw) */
#define RBA_REG_MCDS_TCXACT21_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXACT21_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT21_LV1 (rw) */
#define RBA_REG_MCDS_TCXACT21_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXACT21_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT21_LV2 (rw) */
#define RBA_REG_MCDS_TCXACT21_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCXACT21_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT21_LV3 (rw) */
#define RBA_REG_MCDS_TCXACT21_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXACT21_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT22_AIS0 (rw) */
#define RBA_REG_MCDS_TCXACT22_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXACT22_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT22_AIS1 (rw) */
#define RBA_REG_MCDS_TCXACT22_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXACT22_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT22_AIS2 (rw) */
#define RBA_REG_MCDS_TCXACT22_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXACT22_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT22_AIS3 (rw) */
#define RBA_REG_MCDS_TCXACT22_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCXACT22_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCXACT22_AIQ0 (rw) */
#define RBA_REG_MCDS_TCXACT22_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXACT22_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT22_AIQ1 (rw) */
#define RBA_REG_MCDS_TCXACT22_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCXACT22_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT22_AIQ2 (rw) */
#define RBA_REG_MCDS_TCXACT22_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCXACT22_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT22_AIQ3 (rw) */
#define RBA_REG_MCDS_TCXACT22_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCXACT22_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXACT22_LV0 (rw) */
#define RBA_REG_MCDS_TCXACT22_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXACT22_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT22_LV1 (rw) */
#define RBA_REG_MCDS_TCXACT22_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXACT22_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT22_LV2 (rw) */
#define RBA_REG_MCDS_TCXACT22_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCXACT22_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXACT22_LV3 (rw) */
#define RBA_REG_MCDS_TCXACT22_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCXACT22_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXIDBND0_BOUND (rw) */
#define RBA_REG_MCDS_TCXIDBND0_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXIDBND0_BOUND_LEN                                   RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXIDRNG0_RANGE (rw) */
#define RBA_REG_MCDS_TCXIDRNG0_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXIDRNG0_RANGE_LEN                                   RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXIDMSK0_MASK (rw) */
#define RBA_REG_MCDS_TCXIDMSK0_MASK_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXIDMSK0_MASK_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXIDSGN0_SIGN (rw) */
#define RBA_REG_MCDS_TCXIDSGN0_SIGN_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXIDSGN0_SIGN_LEN                                    RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXIDBND1_BOUND (rw) */
#define RBA_REG_MCDS_TCXIDBND1_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXIDBND1_BOUND_LEN                                   RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXIDRNG1_RANGE (rw) */
#define RBA_REG_MCDS_TCXIDRNG1_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXIDRNG1_RANGE_LEN                                   RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXIDMSK1_MASK (rw) */
#define RBA_REG_MCDS_TCXIDMSK1_MASK_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXIDMSK1_MASK_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXIDSGN1_SIGN (rw) */
#define RBA_REG_MCDS_TCXIDSGN1_SIGN_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXIDSGN1_SIGN_LEN                                    RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXIPBND0_BOUND (rw) */
#define RBA_REG_MCDS_TCXIPBND0_BOUND_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCXIPBND0_BOUND_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCXIPRNG0_RANGE (rw) */
#define RBA_REG_MCDS_TCXIPRNG0_RANGE_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCXIPRNG0_RANGE_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCXIPBND1_BOUND (rw) */
#define RBA_REG_MCDS_TCXIPBND1_BOUND_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCXIPBND1_BOUND_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCXIPRNG1_RANGE (rw) */
#define RBA_REG_MCDS_TCXIPRNG1_RANGE_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCXIPRNG1_RANGE_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCXIPBND2_BOUND (rw) */
#define RBA_REG_MCDS_TCXIPBND2_BOUND_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCXIPBND2_BOUND_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCXIPRNG2_RANGE (rw) */
#define RBA_REG_MCDS_TCXIPRNG2_RANGE_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCXIPRNG2_RANGE_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCXIPBND3_BOUND (rw) */
#define RBA_REG_MCDS_TCXIPBND3_BOUND_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCXIPBND3_BOUND_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCXIPRNG3_RANGE (rw) */
#define RBA_REG_MCDS_TCXIPRNG3_RANGE_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCXIPRNG3_RANGE_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCXIPBND4_BOUND (rw) */
#define RBA_REG_MCDS_TCXIPBND4_BOUND_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCXIPBND4_BOUND_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCXIPRNG4_RANGE (rw) */
#define RBA_REG_MCDS_TCXIPRNG4_RANGE_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCXIPRNG4_RANGE_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCXIPBND5_BOUND (rw) */
#define RBA_REG_MCDS_TCXIPBND5_BOUND_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCXIPBND5_BOUND_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCXIPRNG5_RANGE (rw) */
#define RBA_REG_MCDS_TCXIPRNG5_RANGE_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCXIPRNG5_RANGE_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCYDCSTS_SUS (rh) */
#define RBA_REG_MCDS_TCYDCSTS_SUS_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYDCSTS_SUS_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYDCSTS_IDLE (rh) */
#define RBA_REG_MCDS_TCYDCSTS_IDLE_POS                                     RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCYDCSTS_IDLE_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYDCSTS_HALT (rh) */
#define RBA_REG_MCDS_TCYDCSTS_HALT_POS                                     RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCYDCSTS_HALT_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYDCSTS_ISR (rh) */
#define RBA_REG_MCDS_TCYDCSTS_ISR_POS                                      RBA_REG_MCDS_UL(3)
#define RBA_REG_MCDS_TCYDCSTS_ISR_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYDCSTS_HBRK (rh) */
#define RBA_REG_MCDS_TCYDCSTS_HBRK_POS                                     RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCYDCSTS_HBRK_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYDCSTS_SBRK (rh) */
#define RBA_REG_MCDS_TCYDCSTS_SBRK_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCYDCSTS_SBRK_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYDCSTS_IEN (rh) */
#define RBA_REG_MCDS_TCYDCSTS_IEN_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCYDCSTS_IEN_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYDCSTS_DBGEN (rh) */
#define RBA_REG_MCDS_TCYDCSTS_DBGEN_POS                                    RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYDCSTS_DBGEN_LEN                                    RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYDCSTS_CLKDIV (rh) */
#define RBA_REG_MCDS_TCYDCSTS_CLKDIV_POS                                   RBA_REG_MCDS_UL(9)
#define RBA_REG_MCDS_TCYDCSTS_CLKDIV_LEN                                   RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYCID_CURRENT (rh) */
#define RBA_REG_MCDS_TCYCID_CURRENT_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYCID_CURRENT_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYCIP_CURRENT (rh) */
#define RBA_REG_MCDS_TCYCIP_CURRENT_POS                                    RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCYCIP_CURRENT_LEN                                    RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCYPALLUTD_DATA (rw) */
#define RBA_REG_MCDS_TCYPALLUTD_DATA_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYPALLUTD_DATA_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYPALLUTA_ADDR (rw) */
#define RBA_REG_MCDS_TCYPALLUTA_ADDR_POS                                   RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCYPALLUTA_ADDR_LEN                                   RBA_REG_MCDS_UL(10)

/* RBA_REG_MCDS_TCYPALBND0_BOUND (rw) */
#define RBA_REG_MCDS_TCYPALBND0_BOUND_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYPALBND0_BOUND_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYPALRNG0_RANGE (rw) */
#define RBA_REG_MCDS_TCYPALRNG0_RANGE_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYPALRNG0_RANGE_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYPALMAP0_OFFSET (rw) */
#define RBA_REG_MCDS_TCYPALMAP0_OFFSET_POS                                 RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCYPALMAP0_OFFSET_LEN                                 RBA_REG_MCDS_UL(10)

/* RBA_REG_MCDS_TCYPALMAP0_GRAIN (rw) */
#define RBA_REG_MCDS_TCYPALMAP0_GRAIN_POS                                  RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCYPALMAP0_GRAIN_LEN                                  RBA_REG_MCDS_UL(3)

/* RBA_REG_MCDS_TCYPALMAP0_EN (rw) */
#define RBA_REG_MCDS_TCYPALMAP0_EN_POS                                     RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYPALMAP0_EN_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYPALBND1_BOUND (rw) */
#define RBA_REG_MCDS_TCYPALBND1_BOUND_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYPALBND1_BOUND_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYPALRNG1_RANGE (rw) */
#define RBA_REG_MCDS_TCYPALRNG1_RANGE_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYPALRNG1_RANGE_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYPALMAP1_OFFSET (rw) */
#define RBA_REG_MCDS_TCYPALMAP1_OFFSET_POS                                 RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCYPALMAP1_OFFSET_LEN                                 RBA_REG_MCDS_UL(10)

/* RBA_REG_MCDS_TCYPALMAP1_GRAIN (rw) */
#define RBA_REG_MCDS_TCYPALMAP1_GRAIN_POS                                  RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCYPALMAP1_GRAIN_LEN                                  RBA_REG_MCDS_UL(3)

/* RBA_REG_MCDS_TCYPALMAP1_EN (rw) */
#define RBA_REG_MCDS_TCYPALMAP1_EN_POS                                     RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYPALMAP1_EN_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYPALBND2_BOUND (rw) */
#define RBA_REG_MCDS_TCYPALBND2_BOUND_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYPALBND2_BOUND_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYPALRNG2_RANGE (rw) */
#define RBA_REG_MCDS_TCYPALRNG2_RANGE_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYPALRNG2_RANGE_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYPALMAP2_OFFSET (rw) */
#define RBA_REG_MCDS_TCYPALMAP2_OFFSET_POS                                 RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCYPALMAP2_OFFSET_LEN                                 RBA_REG_MCDS_UL(10)

/* RBA_REG_MCDS_TCYPALMAP2_GRAIN (rw) */
#define RBA_REG_MCDS_TCYPALMAP2_GRAIN_POS                                  RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCYPALMAP2_GRAIN_LEN                                  RBA_REG_MCDS_UL(3)

/* RBA_REG_MCDS_TCYPALMAP2_EN (rw) */
#define RBA_REG_MCDS_TCYPALMAP2_EN_POS                                     RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYPALMAP2_EN_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYPALBND3_BOUND (rw) */
#define RBA_REG_MCDS_TCYPALBND3_BOUND_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYPALBND3_BOUND_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYPALRNG3_RANGE (rw) */
#define RBA_REG_MCDS_TCYPALRNG3_RANGE_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYPALRNG3_RANGE_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYPALMAP3_OFFSET (rw) */
#define RBA_REG_MCDS_TCYPALMAP3_OFFSET_POS                                 RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCYPALMAP3_OFFSET_LEN                                 RBA_REG_MCDS_UL(10)

/* RBA_REG_MCDS_TCYPALMAP3_GRAIN (rw) */
#define RBA_REG_MCDS_TCYPALMAP3_GRAIN_POS                                  RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCYPALMAP3_GRAIN_LEN                                  RBA_REG_MCDS_UL(3)

/* RBA_REG_MCDS_TCYPALMAP3_EN (rw) */
#define RBA_REG_MCDS_TCYPALMAP3_EN_POS                                     RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYPALMAP3_EN_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYEABND0_BOUND (rw) */
#define RBA_REG_MCDS_TCYEABND0_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEABND0_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYEARNG0_RANGE (rw) */
#define RBA_REG_MCDS_TCYEARNG0_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEARNG0_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYEABND1_BOUND (rw) */
#define RBA_REG_MCDS_TCYEABND1_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEABND1_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYEARNG1_RANGE (rw) */
#define RBA_REG_MCDS_TCYEARNG1_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEARNG1_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYEABND2_BOUND (rw) */
#define RBA_REG_MCDS_TCYEABND2_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEABND2_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYEARNG2_RANGE (rw) */
#define RBA_REG_MCDS_TCYEARNG2_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEARNG2_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYEABND3_BOUND (rw) */
#define RBA_REG_MCDS_TCYEABND3_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEABND3_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYEARNG3_RANGE (rw) */
#define RBA_REG_MCDS_TCYEARNG3_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEARNG3_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYEABND4_BOUND (rw) */
#define RBA_REG_MCDS_TCYEABND4_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEABND4_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYEARNG4_RANGE (rw) */
#define RBA_REG_MCDS_TCYEARNG4_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEARNG4_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYEABND5_BOUND (rw) */
#define RBA_REG_MCDS_TCYEABND5_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEABND5_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYEARNG5_RANGE (rw) */
#define RBA_REG_MCDS_TCYEARNG5_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEARNG5_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYEABND6_BOUND (rw) */
#define RBA_REG_MCDS_TCYEABND6_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEABND6_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYEARNG6_RANGE (rw) */
#define RBA_REG_MCDS_TCYEARNG6_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEARNG6_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYEABND7_BOUND (rw) */
#define RBA_REG_MCDS_TCYEABND7_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEABND7_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYEARNG7_RANGE (rw) */
#define RBA_REG_MCDS_TCYEARNG7_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEARNG7_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDBND0_BOUND (rw) */
#define RBA_REG_MCDS_TCYWDBND0_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDBND0_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDHBND0_BOUND (rw) */
#define RBA_REG_MCDS_TCYWDHBND0_BOUND_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDHBND0_BOUND_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDRNG0_RANGE (rw) */
#define RBA_REG_MCDS_TCYWDRNG0_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDRNG0_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDHRNG0_RANGE (rw) */
#define RBA_REG_MCDS_TCYWDHRNG0_RANGE_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDHRNG0_RANGE_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDMSK0_MASK (rw) */
#define RBA_REG_MCDS_TCYWDMSK0_MASK_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDMSK0_MASK_LEN                                    RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDHMSK0_MASK (rw) */
#define RBA_REG_MCDS_TCYWDHMSK0_MASK_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDHMSK0_MASK_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDSGN0_SIGN (rw) */
#define RBA_REG_MCDS_TCYWDSGN0_SIGN_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDSGN0_SIGN_LEN                                    RBA_REG_MCDS_UL(6)

/* RBA_REG_MCDS_TCYWDSGN0_EITHER (rw) */
#define RBA_REG_MCDS_TCYWDSGN0_EITHER_POS                                  RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCYWDSGN0_EITHER_LEN                                  RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYWDSGN0_BELOW (rw) */
#define RBA_REG_MCDS_TCYWDSGN0_BELOW_POS                                   RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYWDSGN0_BELOW_LEN                                   RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYWDSGN0_RELOAD (rw) */
#define RBA_REG_MCDS_TCYWDSGN0_RELOAD_POS                                  RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYWDSGN0_RELOAD_LEN                                  RBA_REG_MCDS_UL(4)

/* RBA_REG_MCDS_TCYWDBND1_BOUND (rw) */
#define RBA_REG_MCDS_TCYWDBND1_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDBND1_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDHBND1_BOUND (rw) */
#define RBA_REG_MCDS_TCYWDHBND1_BOUND_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDHBND1_BOUND_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDRNG1_RANGE (rw) */
#define RBA_REG_MCDS_TCYWDRNG1_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDRNG1_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDHRNG1_RANGE (rw) */
#define RBA_REG_MCDS_TCYWDHRNG1_RANGE_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDHRNG1_RANGE_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDMSK1_MASK (rw) */
#define RBA_REG_MCDS_TCYWDMSK1_MASK_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDMSK1_MASK_LEN                                    RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDHMSK1_MASK (rw) */
#define RBA_REG_MCDS_TCYWDHMSK1_MASK_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDHMSK1_MASK_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDSGN1_SIGN (rw) */
#define RBA_REG_MCDS_TCYWDSGN1_SIGN_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDSGN1_SIGN_LEN                                    RBA_REG_MCDS_UL(6)

/* RBA_REG_MCDS_TCYWDSGN1_EITHER (rw) */
#define RBA_REG_MCDS_TCYWDSGN1_EITHER_POS                                  RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCYWDSGN1_EITHER_LEN                                  RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYWDSGN1_BELOW (rw) */
#define RBA_REG_MCDS_TCYWDSGN1_BELOW_POS                                   RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYWDSGN1_BELOW_LEN                                   RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYWDSGN1_RELOAD (rw) */
#define RBA_REG_MCDS_TCYWDSGN1_RELOAD_POS                                  RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYWDSGN1_RELOAD_LEN                                  RBA_REG_MCDS_UL(4)

/* RBA_REG_MCDS_TCYWDBND2_BOUND (rw) */
#define RBA_REG_MCDS_TCYWDBND2_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDBND2_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDHBND2_BOUND (rw) */
#define RBA_REG_MCDS_TCYWDHBND2_BOUND_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDHBND2_BOUND_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDRNG2_RANGE (rw) */
#define RBA_REG_MCDS_TCYWDRNG2_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDRNG2_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDHRNG2_RANGE (rw) */
#define RBA_REG_MCDS_TCYWDHRNG2_RANGE_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDHRNG2_RANGE_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDMSK2_MASK (rw) */
#define RBA_REG_MCDS_TCYWDMSK2_MASK_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDMSK2_MASK_LEN                                    RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDHMSK2_MASK (rw) */
#define RBA_REG_MCDS_TCYWDHMSK2_MASK_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDHMSK2_MASK_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDSGN2_SIGN (rw) */
#define RBA_REG_MCDS_TCYWDSGN2_SIGN_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDSGN2_SIGN_LEN                                    RBA_REG_MCDS_UL(6)

/* RBA_REG_MCDS_TCYWDSGN2_EITHER (rw) */
#define RBA_REG_MCDS_TCYWDSGN2_EITHER_POS                                  RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCYWDSGN2_EITHER_LEN                                  RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYWDSGN2_BELOW (rw) */
#define RBA_REG_MCDS_TCYWDSGN2_BELOW_POS                                   RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYWDSGN2_BELOW_LEN                                   RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYWDSGN2_RELOAD (rw) */
#define RBA_REG_MCDS_TCYWDSGN2_RELOAD_POS                                  RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYWDSGN2_RELOAD_LEN                                  RBA_REG_MCDS_UL(4)

/* RBA_REG_MCDS_TCYWDBND3_BOUND (rw) */
#define RBA_REG_MCDS_TCYWDBND3_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDBND3_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDHBND3_BOUND (rw) */
#define RBA_REG_MCDS_TCYWDHBND3_BOUND_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDHBND3_BOUND_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDRNG3_RANGE (rw) */
#define RBA_REG_MCDS_TCYWDRNG3_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDRNG3_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDHRNG3_RANGE (rw) */
#define RBA_REG_MCDS_TCYWDHRNG3_RANGE_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDHRNG3_RANGE_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDMSK3_MASK (rw) */
#define RBA_REG_MCDS_TCYWDMSK3_MASK_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDMSK3_MASK_LEN                                    RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDHMSK3_MASK (rw) */
#define RBA_REG_MCDS_TCYWDHMSK3_MASK_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDHMSK3_MASK_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCYWDSGN3_SIGN (rw) */
#define RBA_REG_MCDS_TCYWDSGN3_SIGN_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYWDSGN3_SIGN_LEN                                    RBA_REG_MCDS_UL(6)

/* RBA_REG_MCDS_TCYWDSGN3_EITHER (rw) */
#define RBA_REG_MCDS_TCYWDSGN3_EITHER_POS                                  RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCYWDSGN3_EITHER_LEN                                  RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYWDSGN3_BELOW (rw) */
#define RBA_REG_MCDS_TCYWDSGN3_BELOW_POS                                   RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYWDSGN3_BELOW_LEN                                   RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYWDSGN3_RELOAD (rw) */
#define RBA_REG_MCDS_TCYWDSGN3_RELOAD_POS                                  RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYWDSGN3_RELOAD_LEN                                  RBA_REG_MCDS_UL(4)

/* RBA_REG_MCDS_TCYEVT0_EIQ0 (rw) */
#define RBA_REG_MCDS_TCYEVT0_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEVT0_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT0_EIQ1 (rw) */
#define RBA_REG_MCDS_TCYEVT0_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCYEVT0_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT0_EIQ2 (rw) */
#define RBA_REG_MCDS_TCYEVT0_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCYEVT0_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT0_EIQ3 (rw) */
#define RBA_REG_MCDS_TCYEVT0_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCYEVT0_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT0_EIQ4 (rw) */
#define RBA_REG_MCDS_TCYEVT0_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYEVT0_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT0_EIQ5 (rw) */
#define RBA_REG_MCDS_TCYEVT0_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCYEVT0_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT0_EIQ6 (rw) */
#define RBA_REG_MCDS_TCYEVT0_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCYEVT0_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT0_EIQ7 (rw) */
#define RBA_REG_MCDS_TCYEVT0_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCYEVT0_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT0_EIQ8 (rw) */
#define RBA_REG_MCDS_TCYEVT0_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYEVT0_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT0_EIQ9 (rw) */
#define RBA_REG_MCDS_TCYEVT0_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCYEVT0_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT0_EIQ10 (rw) */
#define RBA_REG_MCDS_TCYEVT0_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCYEVT0_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT0_EIQ11 (rw) */
#define RBA_REG_MCDS_TCYEVT0_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCYEVT0_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT0_EIQ12 (rw) */
#define RBA_REG_MCDS_TCYEVT0_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYEVT0_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT0_EIQ13 (rw) */
#define RBA_REG_MCDS_TCYEVT0_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCYEVT0_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT0_EIQ14 (rw) */
#define RBA_REG_MCDS_TCYEVT0_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCYEVT0_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT0_EIQ15 (rw) */
#define RBA_REG_MCDS_TCYEVT0_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCYEVT0_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT1_EIQ0 (rw) */
#define RBA_REG_MCDS_TCYEVT1_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEVT1_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT1_EIQ1 (rw) */
#define RBA_REG_MCDS_TCYEVT1_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCYEVT1_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT1_EIQ2 (rw) */
#define RBA_REG_MCDS_TCYEVT1_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCYEVT1_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT1_EIQ3 (rw) */
#define RBA_REG_MCDS_TCYEVT1_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCYEVT1_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT1_EIQ4 (rw) */
#define RBA_REG_MCDS_TCYEVT1_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYEVT1_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT1_EIQ5 (rw) */
#define RBA_REG_MCDS_TCYEVT1_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCYEVT1_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT1_EIQ6 (rw) */
#define RBA_REG_MCDS_TCYEVT1_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCYEVT1_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT1_EIQ7 (rw) */
#define RBA_REG_MCDS_TCYEVT1_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCYEVT1_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT1_EIQ8 (rw) */
#define RBA_REG_MCDS_TCYEVT1_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYEVT1_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT1_EIQ9 (rw) */
#define RBA_REG_MCDS_TCYEVT1_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCYEVT1_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT1_EIQ10 (rw) */
#define RBA_REG_MCDS_TCYEVT1_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCYEVT1_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT1_EIQ11 (rw) */
#define RBA_REG_MCDS_TCYEVT1_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCYEVT1_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT1_EIQ12 (rw) */
#define RBA_REG_MCDS_TCYEVT1_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYEVT1_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT1_EIQ13 (rw) */
#define RBA_REG_MCDS_TCYEVT1_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCYEVT1_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT1_EIQ14 (rw) */
#define RBA_REG_MCDS_TCYEVT1_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCYEVT1_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT1_EIQ15 (rw) */
#define RBA_REG_MCDS_TCYEVT1_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCYEVT1_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT2_EIQ0 (rw) */
#define RBA_REG_MCDS_TCYEVT2_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEVT2_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT2_EIQ1 (rw) */
#define RBA_REG_MCDS_TCYEVT2_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCYEVT2_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT2_EIQ2 (rw) */
#define RBA_REG_MCDS_TCYEVT2_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCYEVT2_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT2_EIQ3 (rw) */
#define RBA_REG_MCDS_TCYEVT2_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCYEVT2_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT2_EIQ4 (rw) */
#define RBA_REG_MCDS_TCYEVT2_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYEVT2_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT2_EIQ5 (rw) */
#define RBA_REG_MCDS_TCYEVT2_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCYEVT2_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT2_EIQ6 (rw) */
#define RBA_REG_MCDS_TCYEVT2_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCYEVT2_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT2_EIQ7 (rw) */
#define RBA_REG_MCDS_TCYEVT2_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCYEVT2_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT2_EIQ8 (rw) */
#define RBA_REG_MCDS_TCYEVT2_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYEVT2_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT2_EIQ9 (rw) */
#define RBA_REG_MCDS_TCYEVT2_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCYEVT2_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT2_EIQ10 (rw) */
#define RBA_REG_MCDS_TCYEVT2_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCYEVT2_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT2_EIQ11 (rw) */
#define RBA_REG_MCDS_TCYEVT2_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCYEVT2_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT2_EIQ12 (rw) */
#define RBA_REG_MCDS_TCYEVT2_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYEVT2_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT2_EIQ13 (rw) */
#define RBA_REG_MCDS_TCYEVT2_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCYEVT2_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT2_EIQ14 (rw) */
#define RBA_REG_MCDS_TCYEVT2_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCYEVT2_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT2_EIQ15 (rw) */
#define RBA_REG_MCDS_TCYEVT2_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCYEVT2_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT3_EIQ0 (rw) */
#define RBA_REG_MCDS_TCYEVT3_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEVT3_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT3_EIQ1 (rw) */
#define RBA_REG_MCDS_TCYEVT3_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCYEVT3_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT3_EIQ2 (rw) */
#define RBA_REG_MCDS_TCYEVT3_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCYEVT3_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT3_EIQ3 (rw) */
#define RBA_REG_MCDS_TCYEVT3_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCYEVT3_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT3_EIQ4 (rw) */
#define RBA_REG_MCDS_TCYEVT3_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYEVT3_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT3_EIQ5 (rw) */
#define RBA_REG_MCDS_TCYEVT3_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCYEVT3_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT3_EIQ6 (rw) */
#define RBA_REG_MCDS_TCYEVT3_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCYEVT3_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT3_EIQ7 (rw) */
#define RBA_REG_MCDS_TCYEVT3_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCYEVT3_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT3_EIQ8 (rw) */
#define RBA_REG_MCDS_TCYEVT3_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYEVT3_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT3_EIQ9 (rw) */
#define RBA_REG_MCDS_TCYEVT3_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCYEVT3_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT3_EIQ10 (rw) */
#define RBA_REG_MCDS_TCYEVT3_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCYEVT3_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT3_EIQ11 (rw) */
#define RBA_REG_MCDS_TCYEVT3_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCYEVT3_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT3_EIQ12 (rw) */
#define RBA_REG_MCDS_TCYEVT3_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYEVT3_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT3_EIQ13 (rw) */
#define RBA_REG_MCDS_TCYEVT3_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCYEVT3_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT3_EIQ14 (rw) */
#define RBA_REG_MCDS_TCYEVT3_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCYEVT3_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT3_EIQ15 (rw) */
#define RBA_REG_MCDS_TCYEVT3_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCYEVT3_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT4_EIQ0 (rw) */
#define RBA_REG_MCDS_TCYEVT4_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEVT4_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT4_EIQ1 (rw) */
#define RBA_REG_MCDS_TCYEVT4_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCYEVT4_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT4_EIQ2 (rw) */
#define RBA_REG_MCDS_TCYEVT4_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCYEVT4_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT4_EIQ3 (rw) */
#define RBA_REG_MCDS_TCYEVT4_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCYEVT4_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT4_EIQ4 (rw) */
#define RBA_REG_MCDS_TCYEVT4_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYEVT4_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT4_EIQ5 (rw) */
#define RBA_REG_MCDS_TCYEVT4_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCYEVT4_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT4_EIQ6 (rw) */
#define RBA_REG_MCDS_TCYEVT4_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCYEVT4_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT4_EIQ7 (rw) */
#define RBA_REG_MCDS_TCYEVT4_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCYEVT4_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT4_EIQ8 (rw) */
#define RBA_REG_MCDS_TCYEVT4_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYEVT4_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT4_EIQ9 (rw) */
#define RBA_REG_MCDS_TCYEVT4_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCYEVT4_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT4_EIQ10 (rw) */
#define RBA_REG_MCDS_TCYEVT4_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCYEVT4_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT4_EIQ11 (rw) */
#define RBA_REG_MCDS_TCYEVT4_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCYEVT4_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT4_EIQ12 (rw) */
#define RBA_REG_MCDS_TCYEVT4_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYEVT4_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT4_EIQ13 (rw) */
#define RBA_REG_MCDS_TCYEVT4_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCYEVT4_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT4_EIQ14 (rw) */
#define RBA_REG_MCDS_TCYEVT4_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCYEVT4_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT4_EIQ15 (rw) */
#define RBA_REG_MCDS_TCYEVT4_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCYEVT4_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT5_EIQ0 (rw) */
#define RBA_REG_MCDS_TCYEVT5_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEVT5_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT5_EIQ1 (rw) */
#define RBA_REG_MCDS_TCYEVT5_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCYEVT5_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT5_EIQ2 (rw) */
#define RBA_REG_MCDS_TCYEVT5_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCYEVT5_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT5_EIQ3 (rw) */
#define RBA_REG_MCDS_TCYEVT5_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCYEVT5_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT5_EIQ4 (rw) */
#define RBA_REG_MCDS_TCYEVT5_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYEVT5_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT5_EIQ5 (rw) */
#define RBA_REG_MCDS_TCYEVT5_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCYEVT5_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT5_EIQ6 (rw) */
#define RBA_REG_MCDS_TCYEVT5_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCYEVT5_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT5_EIQ7 (rw) */
#define RBA_REG_MCDS_TCYEVT5_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCYEVT5_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT5_EIQ8 (rw) */
#define RBA_REG_MCDS_TCYEVT5_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYEVT5_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT5_EIQ9 (rw) */
#define RBA_REG_MCDS_TCYEVT5_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCYEVT5_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT5_EIQ10 (rw) */
#define RBA_REG_MCDS_TCYEVT5_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCYEVT5_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT5_EIQ11 (rw) */
#define RBA_REG_MCDS_TCYEVT5_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCYEVT5_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT5_EIQ12 (rw) */
#define RBA_REG_MCDS_TCYEVT5_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYEVT5_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT5_EIQ13 (rw) */
#define RBA_REG_MCDS_TCYEVT5_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCYEVT5_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT5_EIQ14 (rw) */
#define RBA_REG_MCDS_TCYEVT5_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCYEVT5_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT5_EIQ15 (rw) */
#define RBA_REG_MCDS_TCYEVT5_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCYEVT5_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT6_EIQ0 (rw) */
#define RBA_REG_MCDS_TCYEVT6_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEVT6_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT6_EIQ1 (rw) */
#define RBA_REG_MCDS_TCYEVT6_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCYEVT6_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT6_EIQ2 (rw) */
#define RBA_REG_MCDS_TCYEVT6_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCYEVT6_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT6_EIQ3 (rw) */
#define RBA_REG_MCDS_TCYEVT6_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCYEVT6_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT6_EIQ4 (rw) */
#define RBA_REG_MCDS_TCYEVT6_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYEVT6_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT6_EIQ5 (rw) */
#define RBA_REG_MCDS_TCYEVT6_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCYEVT6_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT6_EIQ6 (rw) */
#define RBA_REG_MCDS_TCYEVT6_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCYEVT6_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT6_EIQ7 (rw) */
#define RBA_REG_MCDS_TCYEVT6_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCYEVT6_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT6_EIQ8 (rw) */
#define RBA_REG_MCDS_TCYEVT6_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYEVT6_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT6_EIQ9 (rw) */
#define RBA_REG_MCDS_TCYEVT6_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCYEVT6_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT6_EIQ10 (rw) */
#define RBA_REG_MCDS_TCYEVT6_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCYEVT6_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT6_EIQ11 (rw) */
#define RBA_REG_MCDS_TCYEVT6_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCYEVT6_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT6_EIQ12 (rw) */
#define RBA_REG_MCDS_TCYEVT6_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYEVT6_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT6_EIQ13 (rw) */
#define RBA_REG_MCDS_TCYEVT6_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCYEVT6_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT6_EIQ14 (rw) */
#define RBA_REG_MCDS_TCYEVT6_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCYEVT6_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT6_EIQ15 (rw) */
#define RBA_REG_MCDS_TCYEVT6_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCYEVT6_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT7_EIQ0 (rw) */
#define RBA_REG_MCDS_TCYEVT7_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEVT7_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT7_EIQ1 (rw) */
#define RBA_REG_MCDS_TCYEVT7_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCYEVT7_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT7_EIQ2 (rw) */
#define RBA_REG_MCDS_TCYEVT7_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCYEVT7_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT7_EIQ3 (rw) */
#define RBA_REG_MCDS_TCYEVT7_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCYEVT7_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT7_EIQ4 (rw) */
#define RBA_REG_MCDS_TCYEVT7_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYEVT7_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT7_EIQ5 (rw) */
#define RBA_REG_MCDS_TCYEVT7_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCYEVT7_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT7_EIQ6 (rw) */
#define RBA_REG_MCDS_TCYEVT7_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCYEVT7_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT7_EIQ7 (rw) */
#define RBA_REG_MCDS_TCYEVT7_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCYEVT7_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT7_EIQ8 (rw) */
#define RBA_REG_MCDS_TCYEVT7_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYEVT7_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT7_EIQ9 (rw) */
#define RBA_REG_MCDS_TCYEVT7_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCYEVT7_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT7_EIQ10 (rw) */
#define RBA_REG_MCDS_TCYEVT7_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCYEVT7_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT7_EIQ11 (rw) */
#define RBA_REG_MCDS_TCYEVT7_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCYEVT7_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT7_EIQ12 (rw) */
#define RBA_REG_MCDS_TCYEVT7_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYEVT7_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT7_EIQ13 (rw) */
#define RBA_REG_MCDS_TCYEVT7_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCYEVT7_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT7_EIQ14 (rw) */
#define RBA_REG_MCDS_TCYEVT7_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCYEVT7_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT7_EIQ15 (rw) */
#define RBA_REG_MCDS_TCYEVT7_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCYEVT7_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT8_EIQ0 (rw) */
#define RBA_REG_MCDS_TCYEVT8_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEVT8_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT8_EIQ1 (rw) */
#define RBA_REG_MCDS_TCYEVT8_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCYEVT8_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT8_EIQ2 (rw) */
#define RBA_REG_MCDS_TCYEVT8_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCYEVT8_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT8_EIQ3 (rw) */
#define RBA_REG_MCDS_TCYEVT8_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCYEVT8_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT8_EIQ4 (rw) */
#define RBA_REG_MCDS_TCYEVT8_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYEVT8_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT8_EIQ5 (rw) */
#define RBA_REG_MCDS_TCYEVT8_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCYEVT8_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT8_EIQ6 (rw) */
#define RBA_REG_MCDS_TCYEVT8_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCYEVT8_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT8_EIQ7 (rw) */
#define RBA_REG_MCDS_TCYEVT8_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCYEVT8_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT8_EIQ8 (rw) */
#define RBA_REG_MCDS_TCYEVT8_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYEVT8_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT8_EIQ9 (rw) */
#define RBA_REG_MCDS_TCYEVT8_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCYEVT8_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT8_EIQ10 (rw) */
#define RBA_REG_MCDS_TCYEVT8_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCYEVT8_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT8_EIQ11 (rw) */
#define RBA_REG_MCDS_TCYEVT8_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCYEVT8_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT8_EIQ12 (rw) */
#define RBA_REG_MCDS_TCYEVT8_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYEVT8_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT8_EIQ13 (rw) */
#define RBA_REG_MCDS_TCYEVT8_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCYEVT8_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT8_EIQ14 (rw) */
#define RBA_REG_MCDS_TCYEVT8_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCYEVT8_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT8_EIQ15 (rw) */
#define RBA_REG_MCDS_TCYEVT8_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCYEVT8_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT9_EIQ0 (rw) */
#define RBA_REG_MCDS_TCYEVT9_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEVT9_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT9_EIQ1 (rw) */
#define RBA_REG_MCDS_TCYEVT9_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCYEVT9_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT9_EIQ2 (rw) */
#define RBA_REG_MCDS_TCYEVT9_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCYEVT9_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT9_EIQ3 (rw) */
#define RBA_REG_MCDS_TCYEVT9_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCYEVT9_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT9_EIQ4 (rw) */
#define RBA_REG_MCDS_TCYEVT9_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYEVT9_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT9_EIQ5 (rw) */
#define RBA_REG_MCDS_TCYEVT9_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCYEVT9_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT9_EIQ6 (rw) */
#define RBA_REG_MCDS_TCYEVT9_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCYEVT9_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT9_EIQ7 (rw) */
#define RBA_REG_MCDS_TCYEVT9_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCYEVT9_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT9_EIQ8 (rw) */
#define RBA_REG_MCDS_TCYEVT9_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYEVT9_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT9_EIQ9 (rw) */
#define RBA_REG_MCDS_TCYEVT9_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCYEVT9_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT9_EIQ10 (rw) */
#define RBA_REG_MCDS_TCYEVT9_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCYEVT9_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT9_EIQ11 (rw) */
#define RBA_REG_MCDS_TCYEVT9_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCYEVT9_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT9_EIQ12 (rw) */
#define RBA_REG_MCDS_TCYEVT9_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYEVT9_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT9_EIQ13 (rw) */
#define RBA_REG_MCDS_TCYEVT9_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCYEVT9_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT9_EIQ14 (rw) */
#define RBA_REG_MCDS_TCYEVT9_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCYEVT9_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT9_EIQ15 (rw) */
#define RBA_REG_MCDS_TCYEVT9_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCYEVT9_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT10_EIQ0 (rw) */
#define RBA_REG_MCDS_TCYEVT10_EIQ0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEVT10_EIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT10_EIQ1 (rw) */
#define RBA_REG_MCDS_TCYEVT10_EIQ1_POS                                     RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCYEVT10_EIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT10_EIQ2 (rw) */
#define RBA_REG_MCDS_TCYEVT10_EIQ2_POS                                     RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCYEVT10_EIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT10_EIQ3 (rw) */
#define RBA_REG_MCDS_TCYEVT10_EIQ3_POS                                     RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCYEVT10_EIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT10_EIQ4 (rw) */
#define RBA_REG_MCDS_TCYEVT10_EIQ4_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYEVT10_EIQ4_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT10_EIQ5 (rw) */
#define RBA_REG_MCDS_TCYEVT10_EIQ5_POS                                     RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCYEVT10_EIQ5_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT10_EIQ6 (rw) */
#define RBA_REG_MCDS_TCYEVT10_EIQ6_POS                                     RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCYEVT10_EIQ6_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT10_EIQ7 (rw) */
#define RBA_REG_MCDS_TCYEVT10_EIQ7_POS                                     RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCYEVT10_EIQ7_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT10_EIQ8 (rw) */
#define RBA_REG_MCDS_TCYEVT10_EIQ8_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYEVT10_EIQ8_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT10_EIQ9 (rw) */
#define RBA_REG_MCDS_TCYEVT10_EIQ9_POS                                     RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCYEVT10_EIQ9_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT10_EIQ10 (rw) */
#define RBA_REG_MCDS_TCYEVT10_EIQ10_POS                                    RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCYEVT10_EIQ10_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT10_EIQ11 (rw) */
#define RBA_REG_MCDS_TCYEVT10_EIQ11_POS                                    RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCYEVT10_EIQ11_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT10_EIQ12 (rw) */
#define RBA_REG_MCDS_TCYEVT10_EIQ12_POS                                    RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYEVT10_EIQ12_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT10_EIQ13 (rw) */
#define RBA_REG_MCDS_TCYEVT10_EIQ13_POS                                    RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCYEVT10_EIQ13_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT10_EIQ14 (rw) */
#define RBA_REG_MCDS_TCYEVT10_EIQ14_POS                                    RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCYEVT10_EIQ14_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT10_EIQ15 (rw) */
#define RBA_REG_MCDS_TCYEVT10_EIQ15_POS                                    RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCYEVT10_EIQ15_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT11_EIQ0 (rw) */
#define RBA_REG_MCDS_TCYEVT11_EIQ0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEVT11_EIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT11_EIQ1 (rw) */
#define RBA_REG_MCDS_TCYEVT11_EIQ1_POS                                     RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCYEVT11_EIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT11_EIQ2 (rw) */
#define RBA_REG_MCDS_TCYEVT11_EIQ2_POS                                     RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCYEVT11_EIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT11_EIQ3 (rw) */
#define RBA_REG_MCDS_TCYEVT11_EIQ3_POS                                     RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCYEVT11_EIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT11_EIQ4 (rw) */
#define RBA_REG_MCDS_TCYEVT11_EIQ4_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYEVT11_EIQ4_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT11_EIQ5 (rw) */
#define RBA_REG_MCDS_TCYEVT11_EIQ5_POS                                     RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCYEVT11_EIQ5_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT11_EIQ6 (rw) */
#define RBA_REG_MCDS_TCYEVT11_EIQ6_POS                                     RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCYEVT11_EIQ6_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT11_EIQ7 (rw) */
#define RBA_REG_MCDS_TCYEVT11_EIQ7_POS                                     RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCYEVT11_EIQ7_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT11_EIQ8 (rw) */
#define RBA_REG_MCDS_TCYEVT11_EIQ8_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYEVT11_EIQ8_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT11_EIQ9 (rw) */
#define RBA_REG_MCDS_TCYEVT11_EIQ9_POS                                     RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCYEVT11_EIQ9_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT11_EIQ10 (rw) */
#define RBA_REG_MCDS_TCYEVT11_EIQ10_POS                                    RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCYEVT11_EIQ10_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT11_EIQ11 (rw) */
#define RBA_REG_MCDS_TCYEVT11_EIQ11_POS                                    RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCYEVT11_EIQ11_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT11_EIQ12 (rw) */
#define RBA_REG_MCDS_TCYEVT11_EIQ12_POS                                    RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYEVT11_EIQ12_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT11_EIQ13 (rw) */
#define RBA_REG_MCDS_TCYEVT11_EIQ13_POS                                    RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCYEVT11_EIQ13_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT11_EIQ14 (rw) */
#define RBA_REG_MCDS_TCYEVT11_EIQ14_POS                                    RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCYEVT11_EIQ14_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT11_EIQ15 (rw) */
#define RBA_REG_MCDS_TCYEVT11_EIQ15_POS                                    RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCYEVT11_EIQ15_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT12_EIQ0 (rw) */
#define RBA_REG_MCDS_TCYEVT12_EIQ0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEVT12_EIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT12_EIQ1 (rw) */
#define RBA_REG_MCDS_TCYEVT12_EIQ1_POS                                     RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCYEVT12_EIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT12_EIQ2 (rw) */
#define RBA_REG_MCDS_TCYEVT12_EIQ2_POS                                     RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCYEVT12_EIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT12_EIQ3 (rw) */
#define RBA_REG_MCDS_TCYEVT12_EIQ3_POS                                     RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCYEVT12_EIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT12_EIQ4 (rw) */
#define RBA_REG_MCDS_TCYEVT12_EIQ4_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYEVT12_EIQ4_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT12_EIQ5 (rw) */
#define RBA_REG_MCDS_TCYEVT12_EIQ5_POS                                     RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCYEVT12_EIQ5_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT12_EIQ6 (rw) */
#define RBA_REG_MCDS_TCYEVT12_EIQ6_POS                                     RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCYEVT12_EIQ6_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT12_EIQ7 (rw) */
#define RBA_REG_MCDS_TCYEVT12_EIQ7_POS                                     RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCYEVT12_EIQ7_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT12_EIQ8 (rw) */
#define RBA_REG_MCDS_TCYEVT12_EIQ8_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYEVT12_EIQ8_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT12_EIQ9 (rw) */
#define RBA_REG_MCDS_TCYEVT12_EIQ9_POS                                     RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCYEVT12_EIQ9_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT12_EIQ10 (rw) */
#define RBA_REG_MCDS_TCYEVT12_EIQ10_POS                                    RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCYEVT12_EIQ10_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT12_EIQ11 (rw) */
#define RBA_REG_MCDS_TCYEVT12_EIQ11_POS                                    RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCYEVT12_EIQ11_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT12_EIQ12 (rw) */
#define RBA_REG_MCDS_TCYEVT12_EIQ12_POS                                    RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYEVT12_EIQ12_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT12_EIQ13 (rw) */
#define RBA_REG_MCDS_TCYEVT12_EIQ13_POS                                    RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCYEVT12_EIQ13_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT12_EIQ14 (rw) */
#define RBA_REG_MCDS_TCYEVT12_EIQ14_POS                                    RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCYEVT12_EIQ14_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT12_EIQ15 (rw) */
#define RBA_REG_MCDS_TCYEVT12_EIQ15_POS                                    RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCYEVT12_EIQ15_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT13_EIQ0 (rw) */
#define RBA_REG_MCDS_TCYEVT13_EIQ0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEVT13_EIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT13_EIQ1 (rw) */
#define RBA_REG_MCDS_TCYEVT13_EIQ1_POS                                     RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCYEVT13_EIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT13_EIQ2 (rw) */
#define RBA_REG_MCDS_TCYEVT13_EIQ2_POS                                     RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCYEVT13_EIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT13_EIQ3 (rw) */
#define RBA_REG_MCDS_TCYEVT13_EIQ3_POS                                     RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCYEVT13_EIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT13_EIQ4 (rw) */
#define RBA_REG_MCDS_TCYEVT13_EIQ4_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYEVT13_EIQ4_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT13_EIQ5 (rw) */
#define RBA_REG_MCDS_TCYEVT13_EIQ5_POS                                     RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCYEVT13_EIQ5_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT13_EIQ6 (rw) */
#define RBA_REG_MCDS_TCYEVT13_EIQ6_POS                                     RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCYEVT13_EIQ6_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT13_EIQ7 (rw) */
#define RBA_REG_MCDS_TCYEVT13_EIQ7_POS                                     RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCYEVT13_EIQ7_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT13_EIQ8 (rw) */
#define RBA_REG_MCDS_TCYEVT13_EIQ8_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYEVT13_EIQ8_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT13_EIQ9 (rw) */
#define RBA_REG_MCDS_TCYEVT13_EIQ9_POS                                     RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCYEVT13_EIQ9_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT13_EIQ10 (rw) */
#define RBA_REG_MCDS_TCYEVT13_EIQ10_POS                                    RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCYEVT13_EIQ10_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT13_EIQ11 (rw) */
#define RBA_REG_MCDS_TCYEVT13_EIQ11_POS                                    RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCYEVT13_EIQ11_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT13_EIQ12 (rw) */
#define RBA_REG_MCDS_TCYEVT13_EIQ12_POS                                    RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYEVT13_EIQ12_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT13_EIQ13 (rw) */
#define RBA_REG_MCDS_TCYEVT13_EIQ13_POS                                    RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCYEVT13_EIQ13_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT13_EIQ14 (rw) */
#define RBA_REG_MCDS_TCYEVT13_EIQ14_POS                                    RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCYEVT13_EIQ14_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT13_EIQ15 (rw) */
#define RBA_REG_MCDS_TCYEVT13_EIQ15_POS                                    RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCYEVT13_EIQ15_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT14_EIQ0 (rw) */
#define RBA_REG_MCDS_TCYEVT14_EIQ0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEVT14_EIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT14_EIQ1 (rw) */
#define RBA_REG_MCDS_TCYEVT14_EIQ1_POS                                     RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCYEVT14_EIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT14_EIQ2 (rw) */
#define RBA_REG_MCDS_TCYEVT14_EIQ2_POS                                     RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCYEVT14_EIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT14_EIQ3 (rw) */
#define RBA_REG_MCDS_TCYEVT14_EIQ3_POS                                     RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCYEVT14_EIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT14_EIQ4 (rw) */
#define RBA_REG_MCDS_TCYEVT14_EIQ4_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYEVT14_EIQ4_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT14_EIQ5 (rw) */
#define RBA_REG_MCDS_TCYEVT14_EIQ5_POS                                     RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCYEVT14_EIQ5_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT14_EIQ6 (rw) */
#define RBA_REG_MCDS_TCYEVT14_EIQ6_POS                                     RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCYEVT14_EIQ6_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT14_EIQ7 (rw) */
#define RBA_REG_MCDS_TCYEVT14_EIQ7_POS                                     RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCYEVT14_EIQ7_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT14_EIQ8 (rw) */
#define RBA_REG_MCDS_TCYEVT14_EIQ8_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYEVT14_EIQ8_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT14_EIQ9 (rw) */
#define RBA_REG_MCDS_TCYEVT14_EIQ9_POS                                     RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCYEVT14_EIQ9_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT14_EIQ10 (rw) */
#define RBA_REG_MCDS_TCYEVT14_EIQ10_POS                                    RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCYEVT14_EIQ10_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT14_EIQ11 (rw) */
#define RBA_REG_MCDS_TCYEVT14_EIQ11_POS                                    RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCYEVT14_EIQ11_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT14_EIQ12 (rw) */
#define RBA_REG_MCDS_TCYEVT14_EIQ12_POS                                    RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYEVT14_EIQ12_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT14_EIQ13 (rw) */
#define RBA_REG_MCDS_TCYEVT14_EIQ13_POS                                    RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCYEVT14_EIQ13_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT14_EIQ14 (rw) */
#define RBA_REG_MCDS_TCYEVT14_EIQ14_POS                                    RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCYEVT14_EIQ14_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT14_EIQ15 (rw) */
#define RBA_REG_MCDS_TCYEVT14_EIQ15_POS                                    RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCYEVT14_EIQ15_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT15_EIQ0 (rw) */
#define RBA_REG_MCDS_TCYEVT15_EIQ0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYEVT15_EIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT15_EIQ1 (rw) */
#define RBA_REG_MCDS_TCYEVT15_EIQ1_POS                                     RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCYEVT15_EIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT15_EIQ2 (rw) */
#define RBA_REG_MCDS_TCYEVT15_EIQ2_POS                                     RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCYEVT15_EIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT15_EIQ3 (rw) */
#define RBA_REG_MCDS_TCYEVT15_EIQ3_POS                                     RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_TCYEVT15_EIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT15_EIQ4 (rw) */
#define RBA_REG_MCDS_TCYEVT15_EIQ4_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYEVT15_EIQ4_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT15_EIQ5 (rw) */
#define RBA_REG_MCDS_TCYEVT15_EIQ5_POS                                     RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_TCYEVT15_EIQ5_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT15_EIQ6 (rw) */
#define RBA_REG_MCDS_TCYEVT15_EIQ6_POS                                     RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_TCYEVT15_EIQ6_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT15_EIQ7 (rw) */
#define RBA_REG_MCDS_TCYEVT15_EIQ7_POS                                     RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCYEVT15_EIQ7_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT15_EIQ8 (rw) */
#define RBA_REG_MCDS_TCYEVT15_EIQ8_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYEVT15_EIQ8_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT15_EIQ9 (rw) */
#define RBA_REG_MCDS_TCYEVT15_EIQ9_POS                                     RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_TCYEVT15_EIQ9_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT15_EIQ10 (rw) */
#define RBA_REG_MCDS_TCYEVT15_EIQ10_POS                                    RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_TCYEVT15_EIQ10_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT15_EIQ11 (rw) */
#define RBA_REG_MCDS_TCYEVT15_EIQ11_POS                                    RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_TCYEVT15_EIQ11_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT15_EIQ12 (rw) */
#define RBA_REG_MCDS_TCYEVT15_EIQ12_POS                                    RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYEVT15_EIQ12_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT15_EIQ13 (rw) */
#define RBA_REG_MCDS_TCYEVT15_EIQ13_POS                                    RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_TCYEVT15_EIQ13_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT15_EIQ14 (rw) */
#define RBA_REG_MCDS_TCYEVT15_EIQ14_POS                                    RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_TCYEVT15_EIQ14_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYEVT15_EIQ15 (rw) */
#define RBA_REG_MCDS_TCYEVT15_EIQ15_POS                                    RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_TCYEVT15_EIQ15_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT0_AIS0 (rw) */
#define RBA_REG_MCDS_TCYACT0_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYACT0_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT0_AIS1 (rw) */
#define RBA_REG_MCDS_TCYACT0_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYACT0_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT0_AIS2 (rw) */
#define RBA_REG_MCDS_TCYACT0_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYACT0_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT0_AIS3 (rw) */
#define RBA_REG_MCDS_TCYACT0_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYACT0_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT0_AIQ0 (rw) */
#define RBA_REG_MCDS_TCYACT0_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCYACT0_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT0_AIQ1 (rw) */
#define RBA_REG_MCDS_TCYACT0_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCYACT0_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT0_AIQ2 (rw) */
#define RBA_REG_MCDS_TCYACT0_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCYACT0_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT0_AIQ3 (rw) */
#define RBA_REG_MCDS_TCYACT0_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCYACT0_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT0_LV0 (rw) */
#define RBA_REG_MCDS_TCYACT0_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCYACT0_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT0_LV1 (rw) */
#define RBA_REG_MCDS_TCYACT0_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYACT0_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT0_LV2 (rw) */
#define RBA_REG_MCDS_TCYACT0_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCYACT0_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT0_LV3 (rw) */
#define RBA_REG_MCDS_TCYACT0_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYACT0_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT1_AIS0 (rw) */
#define RBA_REG_MCDS_TCYACT1_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYACT1_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT1_AIS1 (rw) */
#define RBA_REG_MCDS_TCYACT1_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYACT1_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT1_AIS2 (rw) */
#define RBA_REG_MCDS_TCYACT1_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYACT1_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT1_AIS3 (rw) */
#define RBA_REG_MCDS_TCYACT1_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYACT1_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT1_AIQ0 (rw) */
#define RBA_REG_MCDS_TCYACT1_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCYACT1_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT1_AIQ1 (rw) */
#define RBA_REG_MCDS_TCYACT1_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCYACT1_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT1_AIQ2 (rw) */
#define RBA_REG_MCDS_TCYACT1_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCYACT1_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT1_AIQ3 (rw) */
#define RBA_REG_MCDS_TCYACT1_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCYACT1_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT1_LV0 (rw) */
#define RBA_REG_MCDS_TCYACT1_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCYACT1_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT1_LV1 (rw) */
#define RBA_REG_MCDS_TCYACT1_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYACT1_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT1_LV2 (rw) */
#define RBA_REG_MCDS_TCYACT1_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCYACT1_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT1_LV3 (rw) */
#define RBA_REG_MCDS_TCYACT1_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYACT1_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT2_AIS0 (rw) */
#define RBA_REG_MCDS_TCYACT2_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYACT2_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT2_AIS1 (rw) */
#define RBA_REG_MCDS_TCYACT2_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYACT2_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT2_AIS2 (rw) */
#define RBA_REG_MCDS_TCYACT2_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYACT2_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT2_AIS3 (rw) */
#define RBA_REG_MCDS_TCYACT2_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYACT2_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT2_AIQ0 (rw) */
#define RBA_REG_MCDS_TCYACT2_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCYACT2_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT2_AIQ1 (rw) */
#define RBA_REG_MCDS_TCYACT2_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCYACT2_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT2_AIQ2 (rw) */
#define RBA_REG_MCDS_TCYACT2_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCYACT2_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT2_AIQ3 (rw) */
#define RBA_REG_MCDS_TCYACT2_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCYACT2_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT2_LV0 (rw) */
#define RBA_REG_MCDS_TCYACT2_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCYACT2_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT2_LV1 (rw) */
#define RBA_REG_MCDS_TCYACT2_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYACT2_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT2_LV2 (rw) */
#define RBA_REG_MCDS_TCYACT2_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCYACT2_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT2_LV3 (rw) */
#define RBA_REG_MCDS_TCYACT2_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYACT2_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT3_AIS0 (rw) */
#define RBA_REG_MCDS_TCYACT3_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYACT3_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT3_AIS1 (rw) */
#define RBA_REG_MCDS_TCYACT3_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYACT3_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT3_AIS2 (rw) */
#define RBA_REG_MCDS_TCYACT3_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYACT3_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT3_AIS3 (rw) */
#define RBA_REG_MCDS_TCYACT3_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYACT3_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT3_AIQ0 (rw) */
#define RBA_REG_MCDS_TCYACT3_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCYACT3_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT3_AIQ1 (rw) */
#define RBA_REG_MCDS_TCYACT3_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCYACT3_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT3_AIQ2 (rw) */
#define RBA_REG_MCDS_TCYACT3_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCYACT3_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT3_AIQ3 (rw) */
#define RBA_REG_MCDS_TCYACT3_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCYACT3_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT3_LV0 (rw) */
#define RBA_REG_MCDS_TCYACT3_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCYACT3_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT3_LV1 (rw) */
#define RBA_REG_MCDS_TCYACT3_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYACT3_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT3_LV2 (rw) */
#define RBA_REG_MCDS_TCYACT3_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCYACT3_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT3_LV3 (rw) */
#define RBA_REG_MCDS_TCYACT3_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYACT3_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT4_AIS0 (rw) */
#define RBA_REG_MCDS_TCYACT4_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYACT4_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT4_AIS1 (rw) */
#define RBA_REG_MCDS_TCYACT4_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYACT4_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT4_AIS2 (rw) */
#define RBA_REG_MCDS_TCYACT4_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYACT4_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT4_AIS3 (rw) */
#define RBA_REG_MCDS_TCYACT4_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYACT4_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT4_AIQ0 (rw) */
#define RBA_REG_MCDS_TCYACT4_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCYACT4_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT4_AIQ1 (rw) */
#define RBA_REG_MCDS_TCYACT4_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCYACT4_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT4_AIQ2 (rw) */
#define RBA_REG_MCDS_TCYACT4_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCYACT4_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT4_AIQ3 (rw) */
#define RBA_REG_MCDS_TCYACT4_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCYACT4_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT4_LV0 (rw) */
#define RBA_REG_MCDS_TCYACT4_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCYACT4_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT4_LV1 (rw) */
#define RBA_REG_MCDS_TCYACT4_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYACT4_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT4_LV2 (rw) */
#define RBA_REG_MCDS_TCYACT4_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCYACT4_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT4_LV3 (rw) */
#define RBA_REG_MCDS_TCYACT4_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYACT4_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT5_AIS0 (rw) */
#define RBA_REG_MCDS_TCYACT5_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYACT5_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT5_AIS1 (rw) */
#define RBA_REG_MCDS_TCYACT5_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYACT5_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT5_AIS2 (rw) */
#define RBA_REG_MCDS_TCYACT5_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYACT5_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT5_AIS3 (rw) */
#define RBA_REG_MCDS_TCYACT5_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYACT5_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT5_AIQ0 (rw) */
#define RBA_REG_MCDS_TCYACT5_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCYACT5_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT5_AIQ1 (rw) */
#define RBA_REG_MCDS_TCYACT5_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCYACT5_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT5_AIQ2 (rw) */
#define RBA_REG_MCDS_TCYACT5_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCYACT5_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT5_AIQ3 (rw) */
#define RBA_REG_MCDS_TCYACT5_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCYACT5_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT5_LV0 (rw) */
#define RBA_REG_MCDS_TCYACT5_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCYACT5_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT5_LV1 (rw) */
#define RBA_REG_MCDS_TCYACT5_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYACT5_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT5_LV2 (rw) */
#define RBA_REG_MCDS_TCYACT5_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCYACT5_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT5_LV3 (rw) */
#define RBA_REG_MCDS_TCYACT5_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYACT5_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT6_AIS0 (rw) */
#define RBA_REG_MCDS_TCYACT6_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYACT6_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT6_AIS1 (rw) */
#define RBA_REG_MCDS_TCYACT6_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYACT6_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT6_AIS2 (rw) */
#define RBA_REG_MCDS_TCYACT6_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYACT6_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT6_AIS3 (rw) */
#define RBA_REG_MCDS_TCYACT6_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYACT6_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT6_AIQ0 (rw) */
#define RBA_REG_MCDS_TCYACT6_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCYACT6_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT6_AIQ1 (rw) */
#define RBA_REG_MCDS_TCYACT6_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCYACT6_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT6_AIQ2 (rw) */
#define RBA_REG_MCDS_TCYACT6_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCYACT6_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT6_AIQ3 (rw) */
#define RBA_REG_MCDS_TCYACT6_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCYACT6_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT6_LV0 (rw) */
#define RBA_REG_MCDS_TCYACT6_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCYACT6_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT6_LV1 (rw) */
#define RBA_REG_MCDS_TCYACT6_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYACT6_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT6_LV2 (rw) */
#define RBA_REG_MCDS_TCYACT6_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCYACT6_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT6_LV3 (rw) */
#define RBA_REG_MCDS_TCYACT6_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYACT6_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT7_AIS0 (rw) */
#define RBA_REG_MCDS_TCYACT7_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYACT7_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT7_AIS1 (rw) */
#define RBA_REG_MCDS_TCYACT7_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYACT7_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT7_AIS2 (rw) */
#define RBA_REG_MCDS_TCYACT7_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYACT7_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT7_AIS3 (rw) */
#define RBA_REG_MCDS_TCYACT7_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYACT7_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT7_AIQ0 (rw) */
#define RBA_REG_MCDS_TCYACT7_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCYACT7_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT7_AIQ1 (rw) */
#define RBA_REG_MCDS_TCYACT7_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCYACT7_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT7_AIQ2 (rw) */
#define RBA_REG_MCDS_TCYACT7_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCYACT7_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT7_AIQ3 (rw) */
#define RBA_REG_MCDS_TCYACT7_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCYACT7_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT7_LV0 (rw) */
#define RBA_REG_MCDS_TCYACT7_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCYACT7_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT7_LV1 (rw) */
#define RBA_REG_MCDS_TCYACT7_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYACT7_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT7_LV2 (rw) */
#define RBA_REG_MCDS_TCYACT7_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCYACT7_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT7_LV3 (rw) */
#define RBA_REG_MCDS_TCYACT7_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYACT7_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT8_AIS0 (rw) */
#define RBA_REG_MCDS_TCYACT8_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYACT8_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT8_AIS1 (rw) */
#define RBA_REG_MCDS_TCYACT8_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYACT8_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT8_AIS2 (rw) */
#define RBA_REG_MCDS_TCYACT8_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYACT8_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT8_AIS3 (rw) */
#define RBA_REG_MCDS_TCYACT8_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYACT8_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT8_AIQ0 (rw) */
#define RBA_REG_MCDS_TCYACT8_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCYACT8_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT8_AIQ1 (rw) */
#define RBA_REG_MCDS_TCYACT8_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCYACT8_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT8_AIQ2 (rw) */
#define RBA_REG_MCDS_TCYACT8_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCYACT8_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT8_AIQ3 (rw) */
#define RBA_REG_MCDS_TCYACT8_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCYACT8_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT8_LV0 (rw) */
#define RBA_REG_MCDS_TCYACT8_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCYACT8_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT8_LV1 (rw) */
#define RBA_REG_MCDS_TCYACT8_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYACT8_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT8_LV2 (rw) */
#define RBA_REG_MCDS_TCYACT8_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCYACT8_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT8_LV3 (rw) */
#define RBA_REG_MCDS_TCYACT8_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYACT8_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT9_AIS0 (rw) */
#define RBA_REG_MCDS_TCYACT9_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYACT9_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT9_AIS1 (rw) */
#define RBA_REG_MCDS_TCYACT9_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYACT9_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT9_AIS2 (rw) */
#define RBA_REG_MCDS_TCYACT9_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYACT9_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT9_AIS3 (rw) */
#define RBA_REG_MCDS_TCYACT9_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYACT9_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT9_AIQ0 (rw) */
#define RBA_REG_MCDS_TCYACT9_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCYACT9_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT9_AIQ1 (rw) */
#define RBA_REG_MCDS_TCYACT9_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCYACT9_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT9_AIQ2 (rw) */
#define RBA_REG_MCDS_TCYACT9_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCYACT9_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT9_AIQ3 (rw) */
#define RBA_REG_MCDS_TCYACT9_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCYACT9_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT9_LV0 (rw) */
#define RBA_REG_MCDS_TCYACT9_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCYACT9_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT9_LV1 (rw) */
#define RBA_REG_MCDS_TCYACT9_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYACT9_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT9_LV2 (rw) */
#define RBA_REG_MCDS_TCYACT9_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCYACT9_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT9_LV3 (rw) */
#define RBA_REG_MCDS_TCYACT9_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYACT9_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT10_AIS0 (rw) */
#define RBA_REG_MCDS_TCYACT10_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYACT10_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT10_AIS1 (rw) */
#define RBA_REG_MCDS_TCYACT10_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYACT10_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT10_AIS2 (rw) */
#define RBA_REG_MCDS_TCYACT10_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYACT10_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT10_AIS3 (rw) */
#define RBA_REG_MCDS_TCYACT10_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYACT10_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT10_AIQ0 (rw) */
#define RBA_REG_MCDS_TCYACT10_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCYACT10_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT10_AIQ1 (rw) */
#define RBA_REG_MCDS_TCYACT10_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCYACT10_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT10_AIQ2 (rw) */
#define RBA_REG_MCDS_TCYACT10_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCYACT10_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT10_AIQ3 (rw) */
#define RBA_REG_MCDS_TCYACT10_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCYACT10_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT10_LV0 (rw) */
#define RBA_REG_MCDS_TCYACT10_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCYACT10_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT10_LV1 (rw) */
#define RBA_REG_MCDS_TCYACT10_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYACT10_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT10_LV2 (rw) */
#define RBA_REG_MCDS_TCYACT10_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCYACT10_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT10_LV3 (rw) */
#define RBA_REG_MCDS_TCYACT10_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYACT10_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT11_AIS0 (rw) */
#define RBA_REG_MCDS_TCYACT11_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYACT11_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT11_AIS1 (rw) */
#define RBA_REG_MCDS_TCYACT11_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYACT11_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT11_AIS2 (rw) */
#define RBA_REG_MCDS_TCYACT11_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYACT11_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT11_AIS3 (rw) */
#define RBA_REG_MCDS_TCYACT11_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYACT11_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT11_AIQ0 (rw) */
#define RBA_REG_MCDS_TCYACT11_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCYACT11_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT11_AIQ1 (rw) */
#define RBA_REG_MCDS_TCYACT11_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCYACT11_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT11_AIQ2 (rw) */
#define RBA_REG_MCDS_TCYACT11_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCYACT11_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT11_AIQ3 (rw) */
#define RBA_REG_MCDS_TCYACT11_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCYACT11_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT11_LV0 (rw) */
#define RBA_REG_MCDS_TCYACT11_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCYACT11_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT11_LV1 (rw) */
#define RBA_REG_MCDS_TCYACT11_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYACT11_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT11_LV2 (rw) */
#define RBA_REG_MCDS_TCYACT11_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCYACT11_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT11_LV3 (rw) */
#define RBA_REG_MCDS_TCYACT11_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYACT11_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT12_AIS0 (rw) */
#define RBA_REG_MCDS_TCYACT12_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYACT12_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT12_AIS1 (rw) */
#define RBA_REG_MCDS_TCYACT12_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYACT12_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT12_AIS2 (rw) */
#define RBA_REG_MCDS_TCYACT12_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYACT12_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT12_AIS3 (rw) */
#define RBA_REG_MCDS_TCYACT12_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYACT12_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT12_AIQ0 (rw) */
#define RBA_REG_MCDS_TCYACT12_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCYACT12_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT12_AIQ1 (rw) */
#define RBA_REG_MCDS_TCYACT12_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCYACT12_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT12_AIQ2 (rw) */
#define RBA_REG_MCDS_TCYACT12_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCYACT12_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT12_AIQ3 (rw) */
#define RBA_REG_MCDS_TCYACT12_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCYACT12_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT12_LV0 (rw) */
#define RBA_REG_MCDS_TCYACT12_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCYACT12_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT12_LV1 (rw) */
#define RBA_REG_MCDS_TCYACT12_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYACT12_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT12_LV2 (rw) */
#define RBA_REG_MCDS_TCYACT12_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCYACT12_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT12_LV3 (rw) */
#define RBA_REG_MCDS_TCYACT12_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYACT12_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT13_AIS0 (rw) */
#define RBA_REG_MCDS_TCYACT13_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYACT13_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT13_AIS1 (rw) */
#define RBA_REG_MCDS_TCYACT13_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYACT13_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT13_AIS2 (rw) */
#define RBA_REG_MCDS_TCYACT13_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYACT13_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT13_AIS3 (rw) */
#define RBA_REG_MCDS_TCYACT13_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYACT13_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT13_AIQ0 (rw) */
#define RBA_REG_MCDS_TCYACT13_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCYACT13_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT13_AIQ1 (rw) */
#define RBA_REG_MCDS_TCYACT13_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCYACT13_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT13_AIQ2 (rw) */
#define RBA_REG_MCDS_TCYACT13_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCYACT13_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT13_AIQ3 (rw) */
#define RBA_REG_MCDS_TCYACT13_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCYACT13_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT13_LV0 (rw) */
#define RBA_REG_MCDS_TCYACT13_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCYACT13_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT13_LV1 (rw) */
#define RBA_REG_MCDS_TCYACT13_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYACT13_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT13_LV2 (rw) */
#define RBA_REG_MCDS_TCYACT13_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCYACT13_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT13_LV3 (rw) */
#define RBA_REG_MCDS_TCYACT13_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYACT13_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT14_AIS0 (rw) */
#define RBA_REG_MCDS_TCYACT14_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYACT14_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT14_AIS1 (rw) */
#define RBA_REG_MCDS_TCYACT14_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYACT14_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT14_AIS2 (rw) */
#define RBA_REG_MCDS_TCYACT14_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYACT14_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT14_AIS3 (rw) */
#define RBA_REG_MCDS_TCYACT14_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYACT14_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT14_AIQ0 (rw) */
#define RBA_REG_MCDS_TCYACT14_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCYACT14_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT14_AIQ1 (rw) */
#define RBA_REG_MCDS_TCYACT14_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCYACT14_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT14_AIQ2 (rw) */
#define RBA_REG_MCDS_TCYACT14_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCYACT14_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT14_AIQ3 (rw) */
#define RBA_REG_MCDS_TCYACT14_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCYACT14_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT14_LV0 (rw) */
#define RBA_REG_MCDS_TCYACT14_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCYACT14_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT14_LV1 (rw) */
#define RBA_REG_MCDS_TCYACT14_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYACT14_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT14_LV2 (rw) */
#define RBA_REG_MCDS_TCYACT14_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCYACT14_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT14_LV3 (rw) */
#define RBA_REG_MCDS_TCYACT14_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYACT14_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT15_AIS0 (rw) */
#define RBA_REG_MCDS_TCYACT15_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYACT15_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT15_AIS1 (rw) */
#define RBA_REG_MCDS_TCYACT15_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYACT15_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT15_AIS2 (rw) */
#define RBA_REG_MCDS_TCYACT15_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYACT15_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT15_AIS3 (rw) */
#define RBA_REG_MCDS_TCYACT15_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYACT15_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT15_AIQ0 (rw) */
#define RBA_REG_MCDS_TCYACT15_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCYACT15_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT15_AIQ1 (rw) */
#define RBA_REG_MCDS_TCYACT15_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCYACT15_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT15_AIQ2 (rw) */
#define RBA_REG_MCDS_TCYACT15_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCYACT15_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT15_AIQ3 (rw) */
#define RBA_REG_MCDS_TCYACT15_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCYACT15_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT15_LV0 (rw) */
#define RBA_REG_MCDS_TCYACT15_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCYACT15_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT15_LV1 (rw) */
#define RBA_REG_MCDS_TCYACT15_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYACT15_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT15_LV2 (rw) */
#define RBA_REG_MCDS_TCYACT15_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCYACT15_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT15_LV3 (rw) */
#define RBA_REG_MCDS_TCYACT15_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYACT15_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT16_AIS0 (rw) */
#define RBA_REG_MCDS_TCYACT16_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYACT16_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT16_AIS1 (rw) */
#define RBA_REG_MCDS_TCYACT16_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYACT16_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT16_AIS2 (rw) */
#define RBA_REG_MCDS_TCYACT16_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYACT16_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT16_AIS3 (rw) */
#define RBA_REG_MCDS_TCYACT16_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYACT16_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT16_AIQ0 (rw) */
#define RBA_REG_MCDS_TCYACT16_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCYACT16_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT16_AIQ1 (rw) */
#define RBA_REG_MCDS_TCYACT16_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCYACT16_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT16_AIQ2 (rw) */
#define RBA_REG_MCDS_TCYACT16_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCYACT16_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT16_AIQ3 (rw) */
#define RBA_REG_MCDS_TCYACT16_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCYACT16_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT16_LV0 (rw) */
#define RBA_REG_MCDS_TCYACT16_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCYACT16_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT16_LV1 (rw) */
#define RBA_REG_MCDS_TCYACT16_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYACT16_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT16_LV2 (rw) */
#define RBA_REG_MCDS_TCYACT16_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCYACT16_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT16_LV3 (rw) */
#define RBA_REG_MCDS_TCYACT16_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYACT16_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT17_AIS0 (rw) */
#define RBA_REG_MCDS_TCYACT17_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYACT17_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT17_AIS1 (rw) */
#define RBA_REG_MCDS_TCYACT17_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYACT17_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT17_AIS2 (rw) */
#define RBA_REG_MCDS_TCYACT17_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYACT17_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT17_AIS3 (rw) */
#define RBA_REG_MCDS_TCYACT17_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYACT17_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT17_AIQ0 (rw) */
#define RBA_REG_MCDS_TCYACT17_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCYACT17_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT17_AIQ1 (rw) */
#define RBA_REG_MCDS_TCYACT17_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCYACT17_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT17_AIQ2 (rw) */
#define RBA_REG_MCDS_TCYACT17_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCYACT17_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT17_AIQ3 (rw) */
#define RBA_REG_MCDS_TCYACT17_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCYACT17_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT17_LV0 (rw) */
#define RBA_REG_MCDS_TCYACT17_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCYACT17_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT17_LV1 (rw) */
#define RBA_REG_MCDS_TCYACT17_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYACT17_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT17_LV2 (rw) */
#define RBA_REG_MCDS_TCYACT17_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCYACT17_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT17_LV3 (rw) */
#define RBA_REG_MCDS_TCYACT17_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYACT17_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT18_AIS0 (rw) */
#define RBA_REG_MCDS_TCYACT18_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYACT18_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT18_AIS1 (rw) */
#define RBA_REG_MCDS_TCYACT18_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYACT18_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT18_AIS2 (rw) */
#define RBA_REG_MCDS_TCYACT18_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYACT18_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT18_AIS3 (rw) */
#define RBA_REG_MCDS_TCYACT18_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYACT18_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT18_AIQ0 (rw) */
#define RBA_REG_MCDS_TCYACT18_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCYACT18_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT18_AIQ1 (rw) */
#define RBA_REG_MCDS_TCYACT18_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCYACT18_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT18_AIQ2 (rw) */
#define RBA_REG_MCDS_TCYACT18_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCYACT18_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT18_AIQ3 (rw) */
#define RBA_REG_MCDS_TCYACT18_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCYACT18_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT18_LV0 (rw) */
#define RBA_REG_MCDS_TCYACT18_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCYACT18_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT18_LV1 (rw) */
#define RBA_REG_MCDS_TCYACT18_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYACT18_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT18_LV2 (rw) */
#define RBA_REG_MCDS_TCYACT18_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCYACT18_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT18_LV3 (rw) */
#define RBA_REG_MCDS_TCYACT18_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYACT18_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT19_AIS0 (rw) */
#define RBA_REG_MCDS_TCYACT19_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYACT19_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT19_AIS1 (rw) */
#define RBA_REG_MCDS_TCYACT19_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYACT19_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT19_AIS2 (rw) */
#define RBA_REG_MCDS_TCYACT19_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYACT19_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT19_AIS3 (rw) */
#define RBA_REG_MCDS_TCYACT19_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYACT19_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT19_AIQ0 (rw) */
#define RBA_REG_MCDS_TCYACT19_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCYACT19_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT19_AIQ1 (rw) */
#define RBA_REG_MCDS_TCYACT19_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCYACT19_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT19_AIQ2 (rw) */
#define RBA_REG_MCDS_TCYACT19_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCYACT19_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT19_AIQ3 (rw) */
#define RBA_REG_MCDS_TCYACT19_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCYACT19_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT19_LV0 (rw) */
#define RBA_REG_MCDS_TCYACT19_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCYACT19_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT19_LV1 (rw) */
#define RBA_REG_MCDS_TCYACT19_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYACT19_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT19_LV2 (rw) */
#define RBA_REG_MCDS_TCYACT19_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCYACT19_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT19_LV3 (rw) */
#define RBA_REG_MCDS_TCYACT19_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYACT19_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT20_AIS0 (rw) */
#define RBA_REG_MCDS_TCYACT20_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYACT20_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT20_AIS1 (rw) */
#define RBA_REG_MCDS_TCYACT20_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYACT20_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT20_AIS2 (rw) */
#define RBA_REG_MCDS_TCYACT20_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYACT20_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT20_AIS3 (rw) */
#define RBA_REG_MCDS_TCYACT20_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYACT20_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT20_AIQ0 (rw) */
#define RBA_REG_MCDS_TCYACT20_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCYACT20_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT20_AIQ1 (rw) */
#define RBA_REG_MCDS_TCYACT20_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCYACT20_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT20_AIQ2 (rw) */
#define RBA_REG_MCDS_TCYACT20_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCYACT20_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT20_AIQ3 (rw) */
#define RBA_REG_MCDS_TCYACT20_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCYACT20_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT20_LV0 (rw) */
#define RBA_REG_MCDS_TCYACT20_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCYACT20_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT20_LV1 (rw) */
#define RBA_REG_MCDS_TCYACT20_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYACT20_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT20_LV2 (rw) */
#define RBA_REG_MCDS_TCYACT20_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCYACT20_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT20_LV3 (rw) */
#define RBA_REG_MCDS_TCYACT20_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYACT20_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT21_AIS0 (rw) */
#define RBA_REG_MCDS_TCYACT21_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYACT21_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT21_AIS1 (rw) */
#define RBA_REG_MCDS_TCYACT21_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYACT21_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT21_AIS2 (rw) */
#define RBA_REG_MCDS_TCYACT21_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYACT21_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT21_AIS3 (rw) */
#define RBA_REG_MCDS_TCYACT21_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYACT21_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT21_AIQ0 (rw) */
#define RBA_REG_MCDS_TCYACT21_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCYACT21_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT21_AIQ1 (rw) */
#define RBA_REG_MCDS_TCYACT21_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCYACT21_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT21_AIQ2 (rw) */
#define RBA_REG_MCDS_TCYACT21_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCYACT21_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT21_AIQ3 (rw) */
#define RBA_REG_MCDS_TCYACT21_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCYACT21_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT21_LV0 (rw) */
#define RBA_REG_MCDS_TCYACT21_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCYACT21_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT21_LV1 (rw) */
#define RBA_REG_MCDS_TCYACT21_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYACT21_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT21_LV2 (rw) */
#define RBA_REG_MCDS_TCYACT21_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCYACT21_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT21_LV3 (rw) */
#define RBA_REG_MCDS_TCYACT21_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYACT21_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT22_AIS0 (rw) */
#define RBA_REG_MCDS_TCYACT22_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYACT22_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT22_AIS1 (rw) */
#define RBA_REG_MCDS_TCYACT22_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCYACT22_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT22_AIS2 (rw) */
#define RBA_REG_MCDS_TCYACT22_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCYACT22_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT22_AIS3 (rw) */
#define RBA_REG_MCDS_TCYACT22_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_TCYACT22_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_TCYACT22_AIQ0 (rw) */
#define RBA_REG_MCDS_TCYACT22_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCYACT22_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT22_AIQ1 (rw) */
#define RBA_REG_MCDS_TCYACT22_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_TCYACT22_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT22_AIQ2 (rw) */
#define RBA_REG_MCDS_TCYACT22_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_TCYACT22_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT22_AIQ3 (rw) */
#define RBA_REG_MCDS_TCYACT22_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_TCYACT22_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYACT22_LV0 (rw) */
#define RBA_REG_MCDS_TCYACT22_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCYACT22_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT22_LV1 (rw) */
#define RBA_REG_MCDS_TCYACT22_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCYACT22_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT22_LV2 (rw) */
#define RBA_REG_MCDS_TCYACT22_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_TCYACT22_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYACT22_LV3 (rw) */
#define RBA_REG_MCDS_TCYACT22_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_TCYACT22_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYIDBND0_BOUND (rw) */
#define RBA_REG_MCDS_TCYIDBND0_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYIDBND0_BOUND_LEN                                   RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYIDRNG0_RANGE (rw) */
#define RBA_REG_MCDS_TCYIDRNG0_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYIDRNG0_RANGE_LEN                                   RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYIDMSK0_MASK (rw) */
#define RBA_REG_MCDS_TCYIDMSK0_MASK_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYIDMSK0_MASK_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYIDSGN0_SIGN (rw) */
#define RBA_REG_MCDS_TCYIDSGN0_SIGN_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYIDSGN0_SIGN_LEN                                    RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYIDBND1_BOUND (rw) */
#define RBA_REG_MCDS_TCYIDBND1_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYIDBND1_BOUND_LEN                                   RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYIDRNG1_RANGE (rw) */
#define RBA_REG_MCDS_TCYIDRNG1_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYIDRNG1_RANGE_LEN                                   RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYIDMSK1_MASK (rw) */
#define RBA_REG_MCDS_TCYIDMSK1_MASK_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYIDMSK1_MASK_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCYIDSGN1_SIGN (rw) */
#define RBA_REG_MCDS_TCYIDSGN1_SIGN_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCYIDSGN1_SIGN_LEN                                    RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCYIPBND0_BOUND (rw) */
#define RBA_REG_MCDS_TCYIPBND0_BOUND_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCYIPBND0_BOUND_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCYIPRNG0_RANGE (rw) */
#define RBA_REG_MCDS_TCYIPRNG0_RANGE_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCYIPRNG0_RANGE_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCYIPBND1_BOUND (rw) */
#define RBA_REG_MCDS_TCYIPBND1_BOUND_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCYIPBND1_BOUND_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCYIPRNG1_RANGE (rw) */
#define RBA_REG_MCDS_TCYIPRNG1_RANGE_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCYIPRNG1_RANGE_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCYIPBND2_BOUND (rw) */
#define RBA_REG_MCDS_TCYIPBND2_BOUND_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCYIPBND2_BOUND_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCYIPRNG2_RANGE (rw) */
#define RBA_REG_MCDS_TCYIPRNG2_RANGE_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCYIPRNG2_RANGE_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCYIPBND3_BOUND (rw) */
#define RBA_REG_MCDS_TCYIPBND3_BOUND_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCYIPBND3_BOUND_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCYIPRNG3_RANGE (rw) */
#define RBA_REG_MCDS_TCYIPRNG3_RANGE_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCYIPRNG3_RANGE_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCYIPBND4_BOUND (rw) */
#define RBA_REG_MCDS_TCYIPBND4_BOUND_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCYIPBND4_BOUND_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCYIPRNG4_RANGE (rw) */
#define RBA_REG_MCDS_TCYIPRNG4_RANGE_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCYIPRNG4_RANGE_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCYIPBND5_BOUND (rw) */
#define RBA_REG_MCDS_TCYIPBND5_BOUND_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCYIPBND5_BOUND_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCYIPRNG5_RANGE (rw) */
#define RBA_REG_MCDS_TCYIPRNG5_RANGE_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCYIPRNG5_RANGE_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_SPBDCSTS_EI (rh) */
#define RBA_REG_MCDS_SPBDCSTS_EI_POS                                       RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBDCSTS_EI_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBDCSTS_SUS (rh) */
#define RBA_REG_MCDS_SPBDCSTS_SUS_POS                                      RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_SPBDCSTS_SUS_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBDCSTS_ERR (rh) */
#define RBA_REG_MCDS_SPBDCSTS_ERR_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_SPBDCSTS_ERR_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBDCSTS_RTY (rh) */
#define RBA_REG_MCDS_SPBDCSTS_RTY_POS                                      RBA_REG_MCDS_UL(3)
#define RBA_REG_MCDS_SPBDCSTS_RTY_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBDCSTS_SYSRES (rh) */
#define RBA_REG_MCDS_SPBDCSTS_SYSRES_POS                                   RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_SPBDCSTS_SYSRES_LEN                                   RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBDCSTS_APPRES (rh) */
#define RBA_REG_MCDS_SPBDCSTS_APPRES_POS                                   RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_SPBDCSTS_APPRES_LEN                                   RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBDCSTS_CLKDIV (rh) */
#define RBA_REG_MCDS_SPBDCSTS_CLKDIV_POS                                   RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_SPBDCSTS_CLKDIV_LEN                                   RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEABNDSPBEABNDx_BOUND (rw) */
#define RBA_REG_MCDS_SPBEABNDx_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBEABNDx_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SPBEARNGx_RANGE (rw) */
#define RBA_REG_MCDS_SPBEARNGx_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBEARNGx_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SPBWDBNDx_BOUND (rw) */
#define RBA_REG_MCDS_SPBWDBNDx_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBWDBNDx_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SPBWDRNGx_RANGE (rw) */
#define RBA_REG_MCDS_SPBWDRNGx_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBWDRNGx_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SPBWDMSKx_MASK (rw) */
#define RBA_REG_MCDS_SPBWDMSKx_MASK_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBWDMSKx_MASK_LEN                                    RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SPBWDSGNx_SIGN (rw) */
#define RBA_REG_MCDS_SPBWDSGNx_SIGN_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBWDSGNx_SIGN_LEN                                    RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBWDSGNx_EITHER (rw) */
#define RBA_REG_MCDS_SPBWDSGNx_EITHER_POS                                  RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_SPBWDSGNx_EITHER_LEN                                  RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBWDSGNx_BELOW (rw) */
#define RBA_REG_MCDS_SPBWDSGNx_BELOW_POS                                   RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_SPBWDSGNx_BELOW_LEN                                   RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBWDSGNx_RELOAD (rw) */
#define RBA_REG_MCDS_SPBWDSGNx_RELOAD_POS                                  RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBWDSGNx_RELOAD_LEN                                  RBA_REG_MCDS_UL(4)

/* RBA_REG_MCDS_SPBACBNDx_BOUND (rw) */
#define RBA_REG_MCDS_SPBACBNDx_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBACBNDx_BOUND_LEN                                   RBA_REG_MCDS_UL(12)

/* RBA_REG_MCDS_SPBACRNGx_RANGE (rw) */
#define RBA_REG_MCDS_SPBACRNGx_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBACRNGx_RANGE_LEN                                   RBA_REG_MCDS_UL(12)

/* RBA_REG_MCDS_SPBACMSKx_SVM (rw) */
#define RBA_REG_MCDS_SPBACMSKx_SVM_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBACMSKx_SVM_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACMSKx_MASTER (rw) */
#define RBA_REG_MCDS_SPBACMSKx_MASTER_POS                                  RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_SPBACMSKx_MASTER_LEN                                  RBA_REG_MCDS_UL(4)

/* RBA_REG_MCDS_SPBACMSKx_SUBCHANNEL (rw) */
#define RBA_REG_MCDS_SPBACMSKx_SUBCHANNEL_POS                              RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_SPBACMSKx_SUBCHANNEL_LEN                              RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACMSKx_WR (rw) */
#define RBA_REG_MCDS_SPBACMSKx_WR_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_SPBACMSKx_WR_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACMSKx_RD (rw) */
#define RBA_REG_MCDS_SPBACMSKx_RD_POS                                      RBA_REG_MCDS_UL(11)
#define RBA_REG_MCDS_SPBACMSKx_RD_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBEVT0_EIQ0 (rw) */
#define RBA_REG_MCDS_SPBEVT0_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBEVT0_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT0_EIQ1 (rw) */
#define RBA_REG_MCDS_SPBEVT0_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_SPBEVT0_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT0_EIQ2 (rw) */
#define RBA_REG_MCDS_SPBEVT0_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_SPBEVT0_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT0_EIQ3 (rw) */
#define RBA_REG_MCDS_SPBEVT0_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_SPBEVT0_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT0_EIQ4 (rw) */
#define RBA_REG_MCDS_SPBEVT0_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBEVT0_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT0_EIQ5 (rw) */
#define RBA_REG_MCDS_SPBEVT0_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_SPBEVT0_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT0_EIQ6 (rw) */
#define RBA_REG_MCDS_SPBEVT0_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_SPBEVT0_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT0_EIQ7 (rw) */
#define RBA_REG_MCDS_SPBEVT0_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_SPBEVT0_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT0_EIQ8 (rw) */
#define RBA_REG_MCDS_SPBEVT0_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBEVT0_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT0_EIQ9 (rw) */
#define RBA_REG_MCDS_SPBEVT0_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_SPBEVT0_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT0_EIQ10 (rw) */
#define RBA_REG_MCDS_SPBEVT0_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_SPBEVT0_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT0_EIQ11 (rw) */
#define RBA_REG_MCDS_SPBEVT0_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_SPBEVT0_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT0_EIQ12 (rw) */
#define RBA_REG_MCDS_SPBEVT0_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBEVT0_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT0_EIQ13 (rw) */
#define RBA_REG_MCDS_SPBEVT0_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_SPBEVT0_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT0_EIQ14 (rw) */
#define RBA_REG_MCDS_SPBEVT0_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_SPBEVT0_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT0_EIQ15 (rw) */
#define RBA_REG_MCDS_SPBEVT0_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_SPBEVT0_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT1_EIQ0 (rw) */
#define RBA_REG_MCDS_SPBEVT1_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBEVT1_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT1_EIQ1 (rw) */
#define RBA_REG_MCDS_SPBEVT1_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_SPBEVT1_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT1_EIQ2 (rw) */
#define RBA_REG_MCDS_SPBEVT1_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_SPBEVT1_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT1_EIQ3 (rw) */
#define RBA_REG_MCDS_SPBEVT1_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_SPBEVT1_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT1_EIQ4 (rw) */
#define RBA_REG_MCDS_SPBEVT1_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBEVT1_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT1_EIQ5 (rw) */
#define RBA_REG_MCDS_SPBEVT1_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_SPBEVT1_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT1_EIQ6 (rw) */
#define RBA_REG_MCDS_SPBEVT1_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_SPBEVT1_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT1_EIQ7 (rw) */
#define RBA_REG_MCDS_SPBEVT1_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_SPBEVT1_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT1_EIQ8 (rw) */
#define RBA_REG_MCDS_SPBEVT1_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBEVT1_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT1_EIQ9 (rw) */
#define RBA_REG_MCDS_SPBEVT1_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_SPBEVT1_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT1_EIQ10 (rw) */
#define RBA_REG_MCDS_SPBEVT1_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_SPBEVT1_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT1_EIQ11 (rw) */
#define RBA_REG_MCDS_SPBEVT1_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_SPBEVT1_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT1_EIQ12 (rw) */
#define RBA_REG_MCDS_SPBEVT1_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBEVT1_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT1_EIQ13 (rw) */
#define RBA_REG_MCDS_SPBEVT1_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_SPBEVT1_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT1_EIQ14 (rw) */
#define RBA_REG_MCDS_SPBEVT1_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_SPBEVT1_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT1_EIQ15 (rw) */
#define RBA_REG_MCDS_SPBEVT1_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_SPBEVT1_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT2_EIQ0 (rw) */
#define RBA_REG_MCDS_SPBEVT2_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBEVT2_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT2_EIQ1 (rw) */
#define RBA_REG_MCDS_SPBEVT2_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_SPBEVT2_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT2_EIQ2 (rw) */
#define RBA_REG_MCDS_SPBEVT2_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_SPBEVT2_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT2_EIQ3 (rw) */
#define RBA_REG_MCDS_SPBEVT2_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_SPBEVT2_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT2_EIQ4 (rw) */
#define RBA_REG_MCDS_SPBEVT2_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBEVT2_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT2_EIQ5 (rw) */
#define RBA_REG_MCDS_SPBEVT2_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_SPBEVT2_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT2_EIQ6 (rw) */
#define RBA_REG_MCDS_SPBEVT2_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_SPBEVT2_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT2_EIQ7 (rw) */
#define RBA_REG_MCDS_SPBEVT2_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_SPBEVT2_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT2_EIQ8 (rw) */
#define RBA_REG_MCDS_SPBEVT2_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBEVT2_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT2_EIQ9 (rw) */
#define RBA_REG_MCDS_SPBEVT2_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_SPBEVT2_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT2_EIQ10 (rw) */
#define RBA_REG_MCDS_SPBEVT2_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_SPBEVT2_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT2_EIQ11 (rw) */
#define RBA_REG_MCDS_SPBEVT2_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_SPBEVT2_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT2_EIQ12 (rw) */
#define RBA_REG_MCDS_SPBEVT2_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBEVT2_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT2_EIQ13 (rw) */
#define RBA_REG_MCDS_SPBEVT2_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_SPBEVT2_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT2_EIQ14 (rw) */
#define RBA_REG_MCDS_SPBEVT2_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_SPBEVT2_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT2_EIQ15 (rw) */
#define RBA_REG_MCDS_SPBEVT2_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_SPBEVT2_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT3_EIQ0 (rw) */
#define RBA_REG_MCDS_SPBEVT3_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBEVT3_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT3_EIQ1 (rw) */
#define RBA_REG_MCDS_SPBEVT3_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_SPBEVT3_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT3_EIQ2 (rw) */
#define RBA_REG_MCDS_SPBEVT3_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_SPBEVT3_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT3_EIQ3 (rw) */
#define RBA_REG_MCDS_SPBEVT3_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_SPBEVT3_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT3_EIQ4 (rw) */
#define RBA_REG_MCDS_SPBEVT3_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBEVT3_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT3_EIQ5 (rw) */
#define RBA_REG_MCDS_SPBEVT3_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_SPBEVT3_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT3_EIQ6 (rw) */
#define RBA_REG_MCDS_SPBEVT3_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_SPBEVT3_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT3_EIQ7 (rw) */
#define RBA_REG_MCDS_SPBEVT3_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_SPBEVT3_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT3_EIQ8 (rw) */
#define RBA_REG_MCDS_SPBEVT3_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBEVT3_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT3_EIQ9 (rw) */
#define RBA_REG_MCDS_SPBEVT3_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_SPBEVT3_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT3_EIQ10 (rw) */
#define RBA_REG_MCDS_SPBEVT3_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_SPBEVT3_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT3_EIQ11 (rw) */
#define RBA_REG_MCDS_SPBEVT3_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_SPBEVT3_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT3_EIQ12 (rw) */
#define RBA_REG_MCDS_SPBEVT3_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBEVT3_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT3_EIQ13 (rw) */
#define RBA_REG_MCDS_SPBEVT3_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_SPBEVT3_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT3_EIQ14 (rw) */
#define RBA_REG_MCDS_SPBEVT3_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_SPBEVT3_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT3_EIQ15 (rw) */
#define RBA_REG_MCDS_SPBEVT3_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_SPBEVT3_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT4_EIQ0 (rw) */
#define RBA_REG_MCDS_SPBEVT4_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBEVT4_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT4_EIQ1 (rw) */
#define RBA_REG_MCDS_SPBEVT4_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_SPBEVT4_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT4_EIQ2 (rw) */
#define RBA_REG_MCDS_SPBEVT4_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_SPBEVT4_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT4_EIQ3 (rw) */
#define RBA_REG_MCDS_SPBEVT4_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_SPBEVT4_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT4_EIQ4 (rw) */
#define RBA_REG_MCDS_SPBEVT4_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBEVT4_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT4_EIQ5 (rw) */
#define RBA_REG_MCDS_SPBEVT4_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_SPBEVT4_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT4_EIQ6 (rw) */
#define RBA_REG_MCDS_SPBEVT4_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_SPBEVT4_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT4_EIQ7 (rw) */
#define RBA_REG_MCDS_SPBEVT4_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_SPBEVT4_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT4_EIQ8 (rw) */
#define RBA_REG_MCDS_SPBEVT4_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBEVT4_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT4_EIQ9 (rw) */
#define RBA_REG_MCDS_SPBEVT4_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_SPBEVT4_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT4_EIQ10 (rw) */
#define RBA_REG_MCDS_SPBEVT4_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_SPBEVT4_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT4_EIQ11 (rw) */
#define RBA_REG_MCDS_SPBEVT4_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_SPBEVT4_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT4_EIQ12 (rw) */
#define RBA_REG_MCDS_SPBEVT4_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBEVT4_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT4_EIQ13 (rw) */
#define RBA_REG_MCDS_SPBEVT4_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_SPBEVT4_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT4_EIQ14 (rw) */
#define RBA_REG_MCDS_SPBEVT4_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_SPBEVT4_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT4_EIQ15 (rw) */
#define RBA_REG_MCDS_SPBEVT4_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_SPBEVT4_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT5_EIQ0 (rw) */
#define RBA_REG_MCDS_SPBEVT5_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBEVT5_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT5_EIQ1 (rw) */
#define RBA_REG_MCDS_SPBEVT5_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_SPBEVT5_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT5_EIQ2 (rw) */
#define RBA_REG_MCDS_SPBEVT5_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_SPBEVT5_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT5_EIQ3 (rw) */
#define RBA_REG_MCDS_SPBEVT5_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_SPBEVT5_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT5_EIQ4 (rw) */
#define RBA_REG_MCDS_SPBEVT5_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBEVT5_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT5_EIQ5 (rw) */
#define RBA_REG_MCDS_SPBEVT5_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_SPBEVT5_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT5_EIQ6 (rw) */
#define RBA_REG_MCDS_SPBEVT5_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_SPBEVT5_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT5_EIQ7 (rw) */
#define RBA_REG_MCDS_SPBEVT5_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_SPBEVT5_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT5_EIQ8 (rw) */
#define RBA_REG_MCDS_SPBEVT5_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBEVT5_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT5_EIQ9 (rw) */
#define RBA_REG_MCDS_SPBEVT5_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_SPBEVT5_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT5_EIQ10 (rw) */
#define RBA_REG_MCDS_SPBEVT5_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_SPBEVT5_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT5_EIQ11 (rw) */
#define RBA_REG_MCDS_SPBEVT5_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_SPBEVT5_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT5_EIQ12 (rw) */
#define RBA_REG_MCDS_SPBEVT5_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBEVT5_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT5_EIQ13 (rw) */
#define RBA_REG_MCDS_SPBEVT5_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_SPBEVT5_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT5_EIQ14 (rw) */
#define RBA_REG_MCDS_SPBEVT5_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_SPBEVT5_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT5_EIQ15 (rw) */
#define RBA_REG_MCDS_SPBEVT5_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_SPBEVT5_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT6_EIQ0 (rw) */
#define RBA_REG_MCDS_SPBEVT6_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBEVT6_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT6_EIQ1 (rw) */
#define RBA_REG_MCDS_SPBEVT6_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_SPBEVT6_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT6_EIQ2 (rw) */
#define RBA_REG_MCDS_SPBEVT6_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_SPBEVT6_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT6_EIQ3 (rw) */
#define RBA_REG_MCDS_SPBEVT6_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_SPBEVT6_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT6_EIQ4 (rw) */
#define RBA_REG_MCDS_SPBEVT6_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBEVT6_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT6_EIQ5 (rw) */
#define RBA_REG_MCDS_SPBEVT6_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_SPBEVT6_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT6_EIQ6 (rw) */
#define RBA_REG_MCDS_SPBEVT6_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_SPBEVT6_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT6_EIQ7 (rw) */
#define RBA_REG_MCDS_SPBEVT6_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_SPBEVT6_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT6_EIQ8 (rw) */
#define RBA_REG_MCDS_SPBEVT6_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBEVT6_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT6_EIQ9 (rw) */
#define RBA_REG_MCDS_SPBEVT6_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_SPBEVT6_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT6_EIQ10 (rw) */
#define RBA_REG_MCDS_SPBEVT6_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_SPBEVT6_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT6_EIQ11 (rw) */
#define RBA_REG_MCDS_SPBEVT6_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_SPBEVT6_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT6_EIQ12 (rw) */
#define RBA_REG_MCDS_SPBEVT6_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBEVT6_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT6_EIQ13 (rw) */
#define RBA_REG_MCDS_SPBEVT6_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_SPBEVT6_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT6_EIQ14 (rw) */
#define RBA_REG_MCDS_SPBEVT6_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_SPBEVT6_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT6_EIQ15 (rw) */
#define RBA_REG_MCDS_SPBEVT6_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_SPBEVT6_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT7_EIQ0 (rw) */
#define RBA_REG_MCDS_SPBEVT7_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBEVT7_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT7_EIQ1 (rw) */
#define RBA_REG_MCDS_SPBEVT7_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_SPBEVT7_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT7_EIQ2 (rw) */
#define RBA_REG_MCDS_SPBEVT7_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_SPBEVT7_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT7_EIQ3 (rw) */
#define RBA_REG_MCDS_SPBEVT7_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_SPBEVT7_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT7_EIQ4 (rw) */
#define RBA_REG_MCDS_SPBEVT7_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBEVT7_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT7_EIQ5 (rw) */
#define RBA_REG_MCDS_SPBEVT7_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_SPBEVT7_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT7_EIQ6 (rw) */
#define RBA_REG_MCDS_SPBEVT7_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_SPBEVT7_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT7_EIQ7 (rw) */
#define RBA_REG_MCDS_SPBEVT7_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_SPBEVT7_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT7_EIQ8 (rw) */
#define RBA_REG_MCDS_SPBEVT7_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBEVT7_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT7_EIQ9 (rw) */
#define RBA_REG_MCDS_SPBEVT7_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_SPBEVT7_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT7_EIQ10 (rw) */
#define RBA_REG_MCDS_SPBEVT7_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_SPBEVT7_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT7_EIQ11 (rw) */
#define RBA_REG_MCDS_SPBEVT7_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_SPBEVT7_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT7_EIQ12 (rw) */
#define RBA_REG_MCDS_SPBEVT7_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBEVT7_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT7_EIQ13 (rw) */
#define RBA_REG_MCDS_SPBEVT7_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_SPBEVT7_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT7_EIQ14 (rw) */
#define RBA_REG_MCDS_SPBEVT7_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_SPBEVT7_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT7_EIQ15 (rw) */
#define RBA_REG_MCDS_SPBEVT7_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_SPBEVT7_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT8_EIQ0 (rw) */
#define RBA_REG_MCDS_SPBEVT8_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBEVT8_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT8_EIQ1 (rw) */
#define RBA_REG_MCDS_SPBEVT8_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_SPBEVT8_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT8_EIQ2 (rw) */
#define RBA_REG_MCDS_SPBEVT8_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_SPBEVT8_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT8_EIQ3 (rw) */
#define RBA_REG_MCDS_SPBEVT8_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_SPBEVT8_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT8_EIQ4 (rw) */
#define RBA_REG_MCDS_SPBEVT8_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBEVT8_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT8_EIQ5 (rw) */
#define RBA_REG_MCDS_SPBEVT8_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_SPBEVT8_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT8_EIQ6 (rw) */
#define RBA_REG_MCDS_SPBEVT8_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_SPBEVT8_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT8_EIQ7 (rw) */
#define RBA_REG_MCDS_SPBEVT8_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_SPBEVT8_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT8_EIQ8 (rw) */
#define RBA_REG_MCDS_SPBEVT8_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBEVT8_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT8_EIQ9 (rw) */
#define RBA_REG_MCDS_SPBEVT8_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_SPBEVT8_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT8_EIQ10 (rw) */
#define RBA_REG_MCDS_SPBEVT8_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_SPBEVT8_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT8_EIQ11 (rw) */
#define RBA_REG_MCDS_SPBEVT8_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_SPBEVT8_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT8_EIQ12 (rw) */
#define RBA_REG_MCDS_SPBEVT8_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBEVT8_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT8_EIQ13 (rw) */
#define RBA_REG_MCDS_SPBEVT8_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_SPBEVT8_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT8_EIQ14 (rw) */
#define RBA_REG_MCDS_SPBEVT8_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_SPBEVT8_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT8_EIQ15 (rw) */
#define RBA_REG_MCDS_SPBEVT8_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_SPBEVT8_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT9_EIQ0 (rw) */
#define RBA_REG_MCDS_SPBEVT9_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBEVT9_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT9_EIQ1 (rw) */
#define RBA_REG_MCDS_SPBEVT9_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_SPBEVT9_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT9_EIQ2 (rw) */
#define RBA_REG_MCDS_SPBEVT9_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_SPBEVT9_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT9_EIQ3 (rw) */
#define RBA_REG_MCDS_SPBEVT9_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_SPBEVT9_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT9_EIQ4 (rw) */
#define RBA_REG_MCDS_SPBEVT9_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBEVT9_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT9_EIQ5 (rw) */
#define RBA_REG_MCDS_SPBEVT9_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_SPBEVT9_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT9_EIQ6 (rw) */
#define RBA_REG_MCDS_SPBEVT9_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_SPBEVT9_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT9_EIQ7 (rw) */
#define RBA_REG_MCDS_SPBEVT9_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_SPBEVT9_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT9_EIQ8 (rw) */
#define RBA_REG_MCDS_SPBEVT9_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBEVT9_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT9_EIQ9 (rw) */
#define RBA_REG_MCDS_SPBEVT9_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_SPBEVT9_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT9_EIQ10 (rw) */
#define RBA_REG_MCDS_SPBEVT9_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_SPBEVT9_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT9_EIQ11 (rw) */
#define RBA_REG_MCDS_SPBEVT9_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_SPBEVT9_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT9_EIQ12 (rw) */
#define RBA_REG_MCDS_SPBEVT9_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBEVT9_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT9_EIQ13 (rw) */
#define RBA_REG_MCDS_SPBEVT9_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_SPBEVT9_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT9_EIQ14 (rw) */
#define RBA_REG_MCDS_SPBEVT9_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_SPBEVT9_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT9_EIQ15 (rw) */
#define RBA_REG_MCDS_SPBEVT9_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_SPBEVT9_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT10_EIQ0 (rw) */
#define RBA_REG_MCDS_SPBEVT10_EIQ0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBEVT10_EIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT10_EIQ1 (rw) */
#define RBA_REG_MCDS_SPBEVT10_EIQ1_POS                                     RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_SPBEVT10_EIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT10_EIQ2 (rw) */
#define RBA_REG_MCDS_SPBEVT10_EIQ2_POS                                     RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_SPBEVT10_EIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT10_EIQ3 (rw) */
#define RBA_REG_MCDS_SPBEVT10_EIQ3_POS                                     RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_SPBEVT10_EIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT10_EIQ4 (rw) */
#define RBA_REG_MCDS_SPBEVT10_EIQ4_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBEVT10_EIQ4_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT10_EIQ5 (rw) */
#define RBA_REG_MCDS_SPBEVT10_EIQ5_POS                                     RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_SPBEVT10_EIQ5_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT10_EIQ6 (rw) */
#define RBA_REG_MCDS_SPBEVT10_EIQ6_POS                                     RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_SPBEVT10_EIQ6_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT10_EIQ7 (rw) */
#define RBA_REG_MCDS_SPBEVT10_EIQ7_POS                                     RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_SPBEVT10_EIQ7_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT10_EIQ8 (rw) */
#define RBA_REG_MCDS_SPBEVT10_EIQ8_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBEVT10_EIQ8_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT10_EIQ9 (rw) */
#define RBA_REG_MCDS_SPBEVT10_EIQ9_POS                                     RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_SPBEVT10_EIQ9_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT10_EIQ10 (rw) */
#define RBA_REG_MCDS_SPBEVT10_EIQ10_POS                                    RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_SPBEVT10_EIQ10_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT10_EIQ11 (rw) */
#define RBA_REG_MCDS_SPBEVT10_EIQ11_POS                                    RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_SPBEVT10_EIQ11_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT10_EIQ12 (rw) */
#define RBA_REG_MCDS_SPBEVT10_EIQ12_POS                                    RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBEVT10_EIQ12_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT10_EIQ13 (rw) */
#define RBA_REG_MCDS_SPBEVT10_EIQ13_POS                                    RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_SPBEVT10_EIQ13_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT10_EIQ14 (rw) */
#define RBA_REG_MCDS_SPBEVT10_EIQ14_POS                                    RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_SPBEVT10_EIQ14_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT10_EIQ15 (rw) */
#define RBA_REG_MCDS_SPBEVT10_EIQ15_POS                                    RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_SPBEVT10_EIQ15_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT11_EIQ0 (rw) */
#define RBA_REG_MCDS_SPBEVT11_EIQ0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBEVT11_EIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT11_EIQ1 (rw) */
#define RBA_REG_MCDS_SPBEVT11_EIQ1_POS                                     RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_SPBEVT11_EIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT11_EIQ2 (rw) */
#define RBA_REG_MCDS_SPBEVT11_EIQ2_POS                                     RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_SPBEVT11_EIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT11_EIQ3 (rw) */
#define RBA_REG_MCDS_SPBEVT11_EIQ3_POS                                     RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_SPBEVT11_EIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT11_EIQ4 (rw) */
#define RBA_REG_MCDS_SPBEVT11_EIQ4_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBEVT11_EIQ4_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT11_EIQ5 (rw) */
#define RBA_REG_MCDS_SPBEVT11_EIQ5_POS                                     RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_SPBEVT11_EIQ5_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT11_EIQ6 (rw) */
#define RBA_REG_MCDS_SPBEVT11_EIQ6_POS                                     RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_SPBEVT11_EIQ6_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT11_EIQ7 (rw) */
#define RBA_REG_MCDS_SPBEVT11_EIQ7_POS                                     RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_SPBEVT11_EIQ7_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT11_EIQ8 (rw) */
#define RBA_REG_MCDS_SPBEVT11_EIQ8_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBEVT11_EIQ8_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT11_EIQ9 (rw) */
#define RBA_REG_MCDS_SPBEVT11_EIQ9_POS                                     RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_SPBEVT11_EIQ9_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT11_EIQ10 (rw) */
#define RBA_REG_MCDS_SPBEVT11_EIQ10_POS                                    RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_SPBEVT11_EIQ10_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT11_EIQ11 (rw) */
#define RBA_REG_MCDS_SPBEVT11_EIQ11_POS                                    RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_SPBEVT11_EIQ11_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT11_EIQ12 (rw) */
#define RBA_REG_MCDS_SPBEVT11_EIQ12_POS                                    RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBEVT11_EIQ12_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT11_EIQ13 (rw) */
#define RBA_REG_MCDS_SPBEVT11_EIQ13_POS                                    RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_SPBEVT11_EIQ13_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT11_EIQ14 (rw) */
#define RBA_REG_MCDS_SPBEVT11_EIQ14_POS                                    RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_SPBEVT11_EIQ14_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT11_EIQ15 (rw) */
#define RBA_REG_MCDS_SPBEVT11_EIQ15_POS                                    RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_SPBEVT11_EIQ15_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT12_EIQ0 (rw) */
#define RBA_REG_MCDS_SPBEVT12_EIQ0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBEVT12_EIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT12_EIQ1 (rw) */
#define RBA_REG_MCDS_SPBEVT12_EIQ1_POS                                     RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_SPBEVT12_EIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT12_EIQ2 (rw) */
#define RBA_REG_MCDS_SPBEVT12_EIQ2_POS                                     RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_SPBEVT12_EIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT12_EIQ3 (rw) */
#define RBA_REG_MCDS_SPBEVT12_EIQ3_POS                                     RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_SPBEVT12_EIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT12_EIQ4 (rw) */
#define RBA_REG_MCDS_SPBEVT12_EIQ4_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBEVT12_EIQ4_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT12_EIQ5 (rw) */
#define RBA_REG_MCDS_SPBEVT12_EIQ5_POS                                     RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_SPBEVT12_EIQ5_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT12_EIQ6 (rw) */
#define RBA_REG_MCDS_SPBEVT12_EIQ6_POS                                     RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_SPBEVT12_EIQ6_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT12_EIQ7 (rw) */
#define RBA_REG_MCDS_SPBEVT12_EIQ7_POS                                     RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_SPBEVT12_EIQ7_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT12_EIQ8 (rw) */
#define RBA_REG_MCDS_SPBEVT12_EIQ8_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBEVT12_EIQ8_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT12_EIQ9 (rw) */
#define RBA_REG_MCDS_SPBEVT12_EIQ9_POS                                     RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_SPBEVT12_EIQ9_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT12_EIQ10 (rw) */
#define RBA_REG_MCDS_SPBEVT12_EIQ10_POS                                    RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_SPBEVT12_EIQ10_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT12_EIQ11 (rw) */
#define RBA_REG_MCDS_SPBEVT12_EIQ11_POS                                    RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_SPBEVT12_EIQ11_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT12_EIQ12 (rw) */
#define RBA_REG_MCDS_SPBEVT12_EIQ12_POS                                    RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBEVT12_EIQ12_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT12_EIQ13 (rw) */
#define RBA_REG_MCDS_SPBEVT12_EIQ13_POS                                    RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_SPBEVT12_EIQ13_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT12_EIQ14 (rw) */
#define RBA_REG_MCDS_SPBEVT12_EIQ14_POS                                    RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_SPBEVT12_EIQ14_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT12_EIQ15 (rw) */
#define RBA_REG_MCDS_SPBEVT12_EIQ15_POS                                    RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_SPBEVT12_EIQ15_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT13_EIQ0 (rw) */
#define RBA_REG_MCDS_SPBEVT13_EIQ0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBEVT13_EIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT13_EIQ1 (rw) */
#define RBA_REG_MCDS_SPBEVT13_EIQ1_POS                                     RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_SPBEVT13_EIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT13_EIQ2 (rw) */
#define RBA_REG_MCDS_SPBEVT13_EIQ2_POS                                     RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_SPBEVT13_EIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT13_EIQ3 (rw) */
#define RBA_REG_MCDS_SPBEVT13_EIQ3_POS                                     RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_SPBEVT13_EIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT13_EIQ4 (rw) */
#define RBA_REG_MCDS_SPBEVT13_EIQ4_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBEVT13_EIQ4_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT13_EIQ5 (rw) */
#define RBA_REG_MCDS_SPBEVT13_EIQ5_POS                                     RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_SPBEVT13_EIQ5_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT13_EIQ6 (rw) */
#define RBA_REG_MCDS_SPBEVT13_EIQ6_POS                                     RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_SPBEVT13_EIQ6_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT13_EIQ7 (rw) */
#define RBA_REG_MCDS_SPBEVT13_EIQ7_POS                                     RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_SPBEVT13_EIQ7_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT13_EIQ8 (rw) */
#define RBA_REG_MCDS_SPBEVT13_EIQ8_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBEVT13_EIQ8_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT13_EIQ9 (rw) */
#define RBA_REG_MCDS_SPBEVT13_EIQ9_POS                                     RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_SPBEVT13_EIQ9_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT13_EIQ10 (rw) */
#define RBA_REG_MCDS_SPBEVT13_EIQ10_POS                                    RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_SPBEVT13_EIQ10_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT13_EIQ11 (rw) */
#define RBA_REG_MCDS_SPBEVT13_EIQ11_POS                                    RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_SPBEVT13_EIQ11_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT13_EIQ12 (rw) */
#define RBA_REG_MCDS_SPBEVT13_EIQ12_POS                                    RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBEVT13_EIQ12_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT13_EIQ13 (rw) */
#define RBA_REG_MCDS_SPBEVT13_EIQ13_POS                                    RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_SPBEVT13_EIQ13_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT13_EIQ14 (rw) */
#define RBA_REG_MCDS_SPBEVT13_EIQ14_POS                                    RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_SPBEVT13_EIQ14_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT13_EIQ15 (rw) */
#define RBA_REG_MCDS_SPBEVT13_EIQ15_POS                                    RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_SPBEVT13_EIQ15_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT14_EIQ0 (rw) */
#define RBA_REG_MCDS_SPBEVT14_EIQ0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBEVT14_EIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT14_EIQ1 (rw) */
#define RBA_REG_MCDS_SPBEVT14_EIQ1_POS                                     RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_SPBEVT14_EIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT14_EIQ2 (rw) */
#define RBA_REG_MCDS_SPBEVT14_EIQ2_POS                                     RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_SPBEVT14_EIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT14_EIQ3 (rw) */
#define RBA_REG_MCDS_SPBEVT14_EIQ3_POS                                     RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_SPBEVT14_EIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT14_EIQ4 (rw) */
#define RBA_REG_MCDS_SPBEVT14_EIQ4_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBEVT14_EIQ4_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT14_EIQ5 (rw) */
#define RBA_REG_MCDS_SPBEVT14_EIQ5_POS                                     RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_SPBEVT14_EIQ5_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT14_EIQ6 (rw) */
#define RBA_REG_MCDS_SPBEVT14_EIQ6_POS                                     RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_SPBEVT14_EIQ6_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT14_EIQ7 (rw) */
#define RBA_REG_MCDS_SPBEVT14_EIQ7_POS                                     RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_SPBEVT14_EIQ7_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT14_EIQ8 (rw) */
#define RBA_REG_MCDS_SPBEVT14_EIQ8_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBEVT14_EIQ8_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT14_EIQ9 (rw) */
#define RBA_REG_MCDS_SPBEVT14_EIQ9_POS                                     RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_SPBEVT14_EIQ9_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT14_EIQ10 (rw) */
#define RBA_REG_MCDS_SPBEVT14_EIQ10_POS                                    RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_SPBEVT14_EIQ10_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT14_EIQ11 (rw) */
#define RBA_REG_MCDS_SPBEVT14_EIQ11_POS                                    RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_SPBEVT14_EIQ11_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT14_EIQ12 (rw) */
#define RBA_REG_MCDS_SPBEVT14_EIQ12_POS                                    RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBEVT14_EIQ12_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT14_EIQ13 (rw) */
#define RBA_REG_MCDS_SPBEVT14_EIQ13_POS                                    RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_SPBEVT14_EIQ13_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT14_EIQ14 (rw) */
#define RBA_REG_MCDS_SPBEVT14_EIQ14_POS                                    RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_SPBEVT14_EIQ14_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT14_EIQ15 (rw) */
#define RBA_REG_MCDS_SPBEVT14_EIQ15_POS                                    RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_SPBEVT14_EIQ15_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT15_EIQ0 (rw) */
#define RBA_REG_MCDS_SPBEVT15_EIQ0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBEVT15_EIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT15_EIQ1 (rw) */
#define RBA_REG_MCDS_SPBEVT15_EIQ1_POS                                     RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_SPBEVT15_EIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT15_EIQ2 (rw) */
#define RBA_REG_MCDS_SPBEVT15_EIQ2_POS                                     RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_SPBEVT15_EIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT15_EIQ3 (rw) */
#define RBA_REG_MCDS_SPBEVT15_EIQ3_POS                                     RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_SPBEVT15_EIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT15_EIQ4 (rw) */
#define RBA_REG_MCDS_SPBEVT15_EIQ4_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBEVT15_EIQ4_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT15_EIQ5 (rw) */
#define RBA_REG_MCDS_SPBEVT15_EIQ5_POS                                     RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_SPBEVT15_EIQ5_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT15_EIQ6 (rw) */
#define RBA_REG_MCDS_SPBEVT15_EIQ6_POS                                     RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_SPBEVT15_EIQ6_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT15_EIQ7 (rw) */
#define RBA_REG_MCDS_SPBEVT15_EIQ7_POS                                     RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_SPBEVT15_EIQ7_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT15_EIQ8 (rw) */
#define RBA_REG_MCDS_SPBEVT15_EIQ8_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBEVT15_EIQ8_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT15_EIQ9 (rw) */
#define RBA_REG_MCDS_SPBEVT15_EIQ9_POS                                     RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_SPBEVT15_EIQ9_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT15_EIQ10 (rw) */
#define RBA_REG_MCDS_SPBEVT15_EIQ10_POS                                    RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_SPBEVT15_EIQ10_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT15_EIQ11 (rw) */
#define RBA_REG_MCDS_SPBEVT15_EIQ11_POS                                    RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_SPBEVT15_EIQ11_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT15_EIQ12 (rw) */
#define RBA_REG_MCDS_SPBEVT15_EIQ12_POS                                    RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBEVT15_EIQ12_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT15_EIQ13 (rw) */
#define RBA_REG_MCDS_SPBEVT15_EIQ13_POS                                    RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_SPBEVT15_EIQ13_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT15_EIQ14 (rw) */
#define RBA_REG_MCDS_SPBEVT15_EIQ14_POS                                    RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_SPBEVT15_EIQ14_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBEVT15_EIQ15 (rw) */
#define RBA_REG_MCDS_SPBEVT15_EIQ15_POS                                    RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_SPBEVT15_EIQ15_LEN                                    RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT0_AIS0 (rw) */
#define RBA_REG_MCDS_SPBACT0_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBACT0_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT0_AIS1 (rw) */
#define RBA_REG_MCDS_SPBACT0_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBACT0_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT0_AIS2 (rw) */
#define RBA_REG_MCDS_SPBACT0_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBACT0_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT0_AIS3 (rw) */
#define RBA_REG_MCDS_SPBACT0_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBACT0_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT0_AIQ0 (rw) */
#define RBA_REG_MCDS_SPBACT0_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_SPBACT0_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT0_AIQ1 (rw) */
#define RBA_REG_MCDS_SPBACT0_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_SPBACT0_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT0_AIQ2 (rw) */
#define RBA_REG_MCDS_SPBACT0_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_SPBACT0_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT0_AIQ3 (rw) */
#define RBA_REG_MCDS_SPBACT0_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_SPBACT0_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT0_LV0 (rw) */
#define RBA_REG_MCDS_SPBACT0_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_SPBACT0_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT0_LV1 (rw) */
#define RBA_REG_MCDS_SPBACT0_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_SPBACT0_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT0_LV2 (rw) */
#define RBA_REG_MCDS_SPBACT0_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_SPBACT0_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT0_LV3 (rw) */
#define RBA_REG_MCDS_SPBACT0_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_SPBACT0_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT1_AIS0 (rw) */
#define RBA_REG_MCDS_SPBACT1_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBACT1_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT1_AIS1 (rw) */
#define RBA_REG_MCDS_SPBACT1_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBACT1_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT1_AIS2 (rw) */
#define RBA_REG_MCDS_SPBACT1_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBACT1_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT1_AIS3 (rw) */
#define RBA_REG_MCDS_SPBACT1_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBACT1_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT1_AIQ0 (rw) */
#define RBA_REG_MCDS_SPBACT1_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_SPBACT1_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT1_AIQ1 (rw) */
#define RBA_REG_MCDS_SPBACT1_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_SPBACT1_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT1_AIQ2 (rw) */
#define RBA_REG_MCDS_SPBACT1_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_SPBACT1_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT1_AIQ3 (rw) */
#define RBA_REG_MCDS_SPBACT1_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_SPBACT1_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT1_LV0 (rw) */
#define RBA_REG_MCDS_SPBACT1_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_SPBACT1_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT1_LV1 (rw) */
#define RBA_REG_MCDS_SPBACT1_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_SPBACT1_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT1_LV2 (rw) */
#define RBA_REG_MCDS_SPBACT1_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_SPBACT1_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT1_LV3 (rw) */
#define RBA_REG_MCDS_SPBACT1_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_SPBACT1_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT2_AIS0 (rw) */
#define RBA_REG_MCDS_SPBACT2_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBACT2_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT2_AIS1 (rw) */
#define RBA_REG_MCDS_SPBACT2_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBACT2_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT2_AIS2 (rw) */
#define RBA_REG_MCDS_SPBACT2_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBACT2_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT2_AIS3 (rw) */
#define RBA_REG_MCDS_SPBACT2_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBACT2_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT2_AIQ0 (rw) */
#define RBA_REG_MCDS_SPBACT2_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_SPBACT2_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT2_AIQ1 (rw) */
#define RBA_REG_MCDS_SPBACT2_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_SPBACT2_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT2_AIQ2 (rw) */
#define RBA_REG_MCDS_SPBACT2_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_SPBACT2_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT2_AIQ3 (rw) */
#define RBA_REG_MCDS_SPBACT2_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_SPBACT2_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT2_LV0 (rw) */
#define RBA_REG_MCDS_SPBACT2_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_SPBACT2_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT2_LV1 (rw) */
#define RBA_REG_MCDS_SPBACT2_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_SPBACT2_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT2_LV2 (rw) */
#define RBA_REG_MCDS_SPBACT2_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_SPBACT2_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT2_LV3 (rw) */
#define RBA_REG_MCDS_SPBACT2_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_SPBACT2_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT3_AIS0 (rw) */
#define RBA_REG_MCDS_SPBACT3_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBACT3_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT3_AIS1 (rw) */
#define RBA_REG_MCDS_SPBACT3_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBACT3_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT3_AIS2 (rw) */
#define RBA_REG_MCDS_SPBACT3_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBACT3_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT3_AIS3 (rw) */
#define RBA_REG_MCDS_SPBACT3_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBACT3_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT3_AIQ0 (rw) */
#define RBA_REG_MCDS_SPBACT3_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_SPBACT3_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT3_AIQ1 (rw) */
#define RBA_REG_MCDS_SPBACT3_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_SPBACT3_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT3_AIQ2 (rw) */
#define RBA_REG_MCDS_SPBACT3_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_SPBACT3_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT3_AIQ3 (rw) */
#define RBA_REG_MCDS_SPBACT3_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_SPBACT3_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT3_LV0 (rw) */
#define RBA_REG_MCDS_SPBACT3_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_SPBACT3_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT3_LV1 (rw) */
#define RBA_REG_MCDS_SPBACT3_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_SPBACT3_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT3_LV2 (rw) */
#define RBA_REG_MCDS_SPBACT3_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_SPBACT3_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT3_LV3 (rw) */
#define RBA_REG_MCDS_SPBACT3_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_SPBACT3_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT4_AIS0 (rw) */
#define RBA_REG_MCDS_SPBACT4_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBACT4_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT4_AIS1 (rw) */
#define RBA_REG_MCDS_SPBACT4_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBACT4_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT4_AIS2 (rw) */
#define RBA_REG_MCDS_SPBACT4_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBACT4_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT4_AIS3 (rw) */
#define RBA_REG_MCDS_SPBACT4_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBACT4_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT4_AIQ0 (rw) */
#define RBA_REG_MCDS_SPBACT4_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_SPBACT4_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT4_AIQ1 (rw) */
#define RBA_REG_MCDS_SPBACT4_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_SPBACT4_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT4_AIQ2 (rw) */
#define RBA_REG_MCDS_SPBACT4_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_SPBACT4_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT4_AIQ3 (rw) */
#define RBA_REG_MCDS_SPBACT4_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_SPBACT4_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT4_LV0 (rw) */
#define RBA_REG_MCDS_SPBACT4_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_SPBACT4_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT4_LV1 (rw) */
#define RBA_REG_MCDS_SPBACT4_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_SPBACT4_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT4_LV2 (rw) */
#define RBA_REG_MCDS_SPBACT4_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_SPBACT4_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT4_LV3 (rw) */
#define RBA_REG_MCDS_SPBACT4_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_SPBACT4_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT5_AIS0 (rw) */
#define RBA_REG_MCDS_SPBACT5_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBACT5_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT5_AIS1 (rw) */
#define RBA_REG_MCDS_SPBACT5_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBACT5_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT5_AIS2 (rw) */
#define RBA_REG_MCDS_SPBACT5_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBACT5_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT5_AIS3 (rw) */
#define RBA_REG_MCDS_SPBACT5_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBACT5_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT5_AIQ0 (rw) */
#define RBA_REG_MCDS_SPBACT5_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_SPBACT5_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT5_AIQ1 (rw) */
#define RBA_REG_MCDS_SPBACT5_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_SPBACT5_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT5_AIQ2 (rw) */
#define RBA_REG_MCDS_SPBACT5_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_SPBACT5_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT5_AIQ3 (rw) */
#define RBA_REG_MCDS_SPBACT5_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_SPBACT5_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT5_LV0 (rw) */
#define RBA_REG_MCDS_SPBACT5_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_SPBACT5_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT5_LV1 (rw) */
#define RBA_REG_MCDS_SPBACT5_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_SPBACT5_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT5_LV2 (rw) */
#define RBA_REG_MCDS_SPBACT5_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_SPBACT5_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT5_LV3 (rw) */
#define RBA_REG_MCDS_SPBACT5_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_SPBACT5_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT6_AIS0 (rw) */
#define RBA_REG_MCDS_SPBACT6_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBACT6_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT6_AIS1 (rw) */
#define RBA_REG_MCDS_SPBACT6_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBACT6_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT6_AIS2 (rw) */
#define RBA_REG_MCDS_SPBACT6_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBACT6_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT6_AIS3 (rw) */
#define RBA_REG_MCDS_SPBACT6_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBACT6_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT6_AIQ0 (rw) */
#define RBA_REG_MCDS_SPBACT6_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_SPBACT6_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT6_AIQ1 (rw) */
#define RBA_REG_MCDS_SPBACT6_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_SPBACT6_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT6_AIQ2 (rw) */
#define RBA_REG_MCDS_SPBACT6_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_SPBACT6_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT6_AIQ3 (rw) */
#define RBA_REG_MCDS_SPBACT6_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_SPBACT6_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT6_LV0 (rw) */
#define RBA_REG_MCDS_SPBACT6_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_SPBACT6_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT6_LV1 (rw) */
#define RBA_REG_MCDS_SPBACT6_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_SPBACT6_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT6_LV2 (rw) */
#define RBA_REG_MCDS_SPBACT6_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_SPBACT6_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT6_LV3 (rw) */
#define RBA_REG_MCDS_SPBACT6_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_SPBACT6_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT7_AIS0 (rw) */
#define RBA_REG_MCDS_SPBACT7_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBACT7_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT7_AIS1 (rw) */
#define RBA_REG_MCDS_SPBACT7_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBACT7_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT7_AIS2 (rw) */
#define RBA_REG_MCDS_SPBACT7_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBACT7_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT7_AIS3 (rw) */
#define RBA_REG_MCDS_SPBACT7_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBACT7_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT7_AIQ0 (rw) */
#define RBA_REG_MCDS_SPBACT7_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_SPBACT7_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT7_AIQ1 (rw) */
#define RBA_REG_MCDS_SPBACT7_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_SPBACT7_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT7_AIQ2 (rw) */
#define RBA_REG_MCDS_SPBACT7_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_SPBACT7_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT7_AIQ3 (rw) */
#define RBA_REG_MCDS_SPBACT7_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_SPBACT7_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT7_LV0 (rw) */
#define RBA_REG_MCDS_SPBACT7_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_SPBACT7_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT7_LV1 (rw) */
#define RBA_REG_MCDS_SPBACT7_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_SPBACT7_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT7_LV2 (rw) */
#define RBA_REG_MCDS_SPBACT7_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_SPBACT7_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT7_LV3 (rw) */
#define RBA_REG_MCDS_SPBACT7_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_SPBACT7_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT8_AIS0 (rw) */
#define RBA_REG_MCDS_SPBACT8_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBACT8_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT8_AIS1 (rw) */
#define RBA_REG_MCDS_SPBACT8_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBACT8_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT8_AIS2 (rw) */
#define RBA_REG_MCDS_SPBACT8_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBACT8_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT8_AIS3 (rw) */
#define RBA_REG_MCDS_SPBACT8_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBACT8_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT8_AIQ0 (rw) */
#define RBA_REG_MCDS_SPBACT8_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_SPBACT8_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT8_AIQ1 (rw) */
#define RBA_REG_MCDS_SPBACT8_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_SPBACT8_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT8_AIQ2 (rw) */
#define RBA_REG_MCDS_SPBACT8_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_SPBACT8_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT8_AIQ3 (rw) */
#define RBA_REG_MCDS_SPBACT8_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_SPBACT8_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT8_LV0 (rw) */
#define RBA_REG_MCDS_SPBACT8_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_SPBACT8_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT8_LV1 (rw) */
#define RBA_REG_MCDS_SPBACT8_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_SPBACT8_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT8_LV2 (rw) */
#define RBA_REG_MCDS_SPBACT8_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_SPBACT8_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT8_LV3 (rw) */
#define RBA_REG_MCDS_SPBACT8_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_SPBACT8_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT9_AIS0 (rw) */
#define RBA_REG_MCDS_SPBACT9_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBACT9_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT9_AIS1 (rw) */
#define RBA_REG_MCDS_SPBACT9_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBACT9_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT9_AIS2 (rw) */
#define RBA_REG_MCDS_SPBACT9_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBACT9_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT9_AIS3 (rw) */
#define RBA_REG_MCDS_SPBACT9_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBACT9_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT9_AIQ0 (rw) */
#define RBA_REG_MCDS_SPBACT9_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_SPBACT9_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT9_AIQ1 (rw) */
#define RBA_REG_MCDS_SPBACT9_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_SPBACT9_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT9_AIQ2 (rw) */
#define RBA_REG_MCDS_SPBACT9_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_SPBACT9_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT9_AIQ3 (rw) */
#define RBA_REG_MCDS_SPBACT9_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_SPBACT9_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT9_LV0 (rw) */
#define RBA_REG_MCDS_SPBACT9_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_SPBACT9_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT9_LV1 (rw) */
#define RBA_REG_MCDS_SPBACT9_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_SPBACT9_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT9_LV2 (rw) */
#define RBA_REG_MCDS_SPBACT9_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_SPBACT9_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT9_LV3 (rw) */
#define RBA_REG_MCDS_SPBACT9_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_SPBACT9_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT10_AIS0 (rw) */
#define RBA_REG_MCDS_SPBACT10_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBACT10_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT10_AIS1 (rw) */
#define RBA_REG_MCDS_SPBACT10_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBACT10_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT10_AIS2 (rw) */
#define RBA_REG_MCDS_SPBACT10_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBACT10_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT10_AIS3 (rw) */
#define RBA_REG_MCDS_SPBACT10_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBACT10_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT10_AIQ0 (rw) */
#define RBA_REG_MCDS_SPBACT10_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_SPBACT10_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT10_AIQ1 (rw) */
#define RBA_REG_MCDS_SPBACT10_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_SPBACT10_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT10_AIQ2 (rw) */
#define RBA_REG_MCDS_SPBACT10_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_SPBACT10_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT10_AIQ3 (rw) */
#define RBA_REG_MCDS_SPBACT10_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_SPBACT10_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT10_LV0 (rw) */
#define RBA_REG_MCDS_SPBACT10_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_SPBACT10_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT10_LV1 (rw) */
#define RBA_REG_MCDS_SPBACT10_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_SPBACT10_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT10_LV2 (rw) */
#define RBA_REG_MCDS_SPBACT10_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_SPBACT10_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT10_LV3 (rw) */
#define RBA_REG_MCDS_SPBACT10_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_SPBACT10_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT11_AIS0 (rw) */
#define RBA_REG_MCDS_SPBACT11_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBACT11_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT11_AIS1 (rw) */
#define RBA_REG_MCDS_SPBACT11_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBACT11_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT11_AIS2 (rw) */
#define RBA_REG_MCDS_SPBACT11_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBACT11_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT11_AIS3 (rw) */
#define RBA_REG_MCDS_SPBACT11_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBACT11_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT11_AIQ0 (rw) */
#define RBA_REG_MCDS_SPBACT11_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_SPBACT11_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT11_AIQ1 (rw) */
#define RBA_REG_MCDS_SPBACT11_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_SPBACT11_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT11_AIQ2 (rw) */
#define RBA_REG_MCDS_SPBACT11_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_SPBACT11_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT11_AIQ3 (rw) */
#define RBA_REG_MCDS_SPBACT11_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_SPBACT11_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT11_LV0 (rw) */
#define RBA_REG_MCDS_SPBACT11_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_SPBACT11_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT11_LV1 (rw) */
#define RBA_REG_MCDS_SPBACT11_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_SPBACT11_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT11_LV2 (rw) */
#define RBA_REG_MCDS_SPBACT11_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_SPBACT11_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT11_LV3 (rw) */
#define RBA_REG_MCDS_SPBACT11_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_SPBACT11_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT12_AIS0 (rw) */
#define RBA_REG_MCDS_SPBACT12_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBACT12_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT12_AIS1 (rw) */
#define RBA_REG_MCDS_SPBACT12_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBACT12_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT12_AIS2 (rw) */
#define RBA_REG_MCDS_SPBACT12_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBACT12_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT12_AIS3 (rw) */
#define RBA_REG_MCDS_SPBACT12_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBACT12_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT12_AIQ0 (rw) */
#define RBA_REG_MCDS_SPBACT12_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_SPBACT12_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT12_AIQ1 (rw) */
#define RBA_REG_MCDS_SPBACT12_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_SPBACT12_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT12_AIQ2 (rw) */
#define RBA_REG_MCDS_SPBACT12_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_SPBACT12_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT12_AIQ3 (rw) */
#define RBA_REG_MCDS_SPBACT12_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_SPBACT12_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT12_LV0 (rw) */
#define RBA_REG_MCDS_SPBACT12_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_SPBACT12_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT12_LV1 (rw) */
#define RBA_REG_MCDS_SPBACT12_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_SPBACT12_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT12_LV2 (rw) */
#define RBA_REG_MCDS_SPBACT12_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_SPBACT12_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT12_LV3 (rw) */
#define RBA_REG_MCDS_SPBACT12_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_SPBACT12_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT13_AIS0 (rw) */
#define RBA_REG_MCDS_SPBACT13_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBACT13_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT13_AIS1 (rw) */
#define RBA_REG_MCDS_SPBACT13_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBACT13_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT13_AIS2 (rw) */
#define RBA_REG_MCDS_SPBACT13_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBACT13_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT13_AIS3 (rw) */
#define RBA_REG_MCDS_SPBACT13_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBACT13_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT13_AIQ0 (rw) */
#define RBA_REG_MCDS_SPBACT13_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_SPBACT13_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT13_AIQ1 (rw) */
#define RBA_REG_MCDS_SPBACT13_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_SPBACT13_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT13_AIQ2 (rw) */
#define RBA_REG_MCDS_SPBACT13_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_SPBACT13_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT13_AIQ3 (rw) */
#define RBA_REG_MCDS_SPBACT13_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_SPBACT13_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT13_LV0 (rw) */
#define RBA_REG_MCDS_SPBACT13_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_SPBACT13_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT13_LV1 (rw) */
#define RBA_REG_MCDS_SPBACT13_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_SPBACT13_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT13_LV2 (rw) */
#define RBA_REG_MCDS_SPBACT13_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_SPBACT13_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT13_LV3 (rw) */
#define RBA_REG_MCDS_SPBACT13_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_SPBACT13_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT14_AIS0 (rw) */
#define RBA_REG_MCDS_SPBACT14_AIS0_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SPBACT14_AIS0_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT14_AIS1 (rw) */
#define RBA_REG_MCDS_SPBACT14_AIS1_POS                                     RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SPBACT14_AIS1_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT14_AIS2 (rw) */
#define RBA_REG_MCDS_SPBACT14_AIS2_POS                                     RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SPBACT14_AIS2_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT14_AIS3 (rw) */
#define RBA_REG_MCDS_SPBACT14_AIS3_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SPBACT14_AIS3_LEN                                     RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SPBACT14_AIQ0 (rw) */
#define RBA_REG_MCDS_SPBACT14_AIQ0_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_SPBACT14_AIQ0_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT14_AIQ1 (rw) */
#define RBA_REG_MCDS_SPBACT14_AIQ1_POS                                     RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_SPBACT14_AIQ1_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT14_AIQ2 (rw) */
#define RBA_REG_MCDS_SPBACT14_AIQ2_POS                                     RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_SPBACT14_AIQ2_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT14_AIQ3 (rw) */
#define RBA_REG_MCDS_SPBACT14_AIQ3_POS                                     RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_SPBACT14_AIQ3_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SPBACT14_LV0 (rw) */
#define RBA_REG_MCDS_SPBACT14_LV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_SPBACT14_LV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT14_LV1 (rw) */
#define RBA_REG_MCDS_SPBACT14_LV1_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_SPBACT14_LV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT14_LV2 (rw) */
#define RBA_REG_MCDS_SPBACT14_LV2_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_SPBACT14_LV2_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SPBACT14_LV3 (rw) */
#define RBA_REG_MCDS_SPBACT14_LV3_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_SPBACT14_LV3_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SRIDCSTS_EI (rh) */
#define RBA_REG_MCDS_SRIDCSTS_EI_POS                                       RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRIDCSTS_EI_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SRIDCSTS_SUS (rh) */
#define RBA_REG_MCDS_SRIDCSTS_SUS_POS                                      RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_SRIDCSTS_SUS_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SRIDCSTS_ERR (rh) */
#define RBA_REG_MCDS_SRIDCSTS_ERR_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_SRIDCSTS_ERR_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SRIDCSTS_SYSRES (rh) */
#define RBA_REG_MCDS_SRIDCSTS_SYSRES_POS                                   RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_SRIDCSTS_SYSRES_LEN                                   RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SRIDCSTS_APPRES (rh) */
#define RBA_REG_MCDS_SRIDCSTS_APPRES_POS                                   RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_SRIDCSTS_APPRES_LEN                                   RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SRIDCSTS_CLKDIV (rh) */
#define RBA_REG_MCDS_SRIDCSTS_CLKDIV_POS                                   RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_SRIDCSTS_CLKDIV_LEN                                   RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SRI1BALLUTD_DATA (rw) */
#define RBA_REG_MCDS_SRI1BALLUTD_DATA_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI1BALLUTD_DATA_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SRI1BALLUTA_ADDR (rw) */
#define RBA_REG_MCDS_SRI1BALLUTA_ADDR_POS                                  RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_SRI1BALLUTA_ADDR_LEN                                  RBA_REG_MCDS_UL(10)

/* RBA_REG_MCDS_SRI1BALBNDx_BOUND (rw) */
#define RBA_REG_MCDS_SRI1BALBNDx_BOUND_POS                                 RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI1BALBNDx_BOUND_LEN                                 RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SRI1BALRNGx_RANGE (rw) */
#define RBA_REG_MCDS_SRI1BALRNG0_RANGE_POS                                 RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI1BALRNG0_RANGE_LEN                                 RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SRI1BALMAPx_OFFSET (rw) */
#define RBA_REG_MCDS_SRI1BALMAPx_OFFSET_POS                                RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_SRI1BALMAPx_OFFSET_LEN                                RBA_REG_MCDS_UL(10)

/* RBA_REG_MCDS_SRI1BALMAPx_GRAIN (rw) */
#define RBA_REG_MCDS_SRI1BALMAPx_GRAIN_POS                                 RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_SRI1BALMAPx_GRAIN_LEN                                 RBA_REG_MCDS_UL(3)

/* RBA_REG_MCDS_SRI1BALMAPx_EN (rw) */
#define RBA_REG_MCDS_SRI1BALMAPx_EN_POS                                    RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_SRI1BALMAPx_EN_LEN                                    RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SRI2BALLUTD_DATA (rw) */
#define RBA_REG_MCDS_SRI2BALLUTD_DATA_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI2BALLUTD_DATA_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SRI2BALLUTA_ADDR (rw) */
#define RBA_REG_MCDS_SRI2BALLUTA_ADDR_POS                                  RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_SRI2BALLUTA_ADDR_LEN                                  RBA_REG_MCDS_UL(10)

/* RBA_REG_MCDS_SRI2BALBNDx_BOUND (rw) */
#define RBA_REG_MCDS_SRI2BALBNDx_BOUND_POS                                 RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI2BALBNDx_BOUND_LEN                                 RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SRI2BALRNGx_RANGE (rw) */
#define RBA_REG_MCDS_SRI2BALRNGx_RANGE_POS                                 RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI2BALRNGx_RANGE_LEN                                 RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SRI2BALMAPx_OFFSET (rw) */
#define RBA_REG_MCDS_SRI2BALMAPx_OFFSET_POS                                RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_SRI2BALMAPx_OFFSET_LEN                                RBA_REG_MCDS_UL(10)

/* RBA_REG_MCDS_SRI2BALMAPx_GRAIN (rw) */
#define RBA_REG_MCDS_SRI2BALMAPx_GRAIN_POS                                 RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_SRI2BALMAPx_GRAIN_LEN                                 RBA_REG_MCDS_UL(3)

/* RBA_REG_MCDS_SRI2BALMAPx_EN (rw) */
#define RBA_REG_MCDS_SRI2BALMAPx_EN_POS                                    RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_SRI2BALMAPx_EN_LEN                                    RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SRI1EABNDx_BOUND (rw) */
#define RBA_REG_MCDS_SRI1EABNDx_BOUND_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI1EABNDx_BOUND_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SRI1EARNGx_RANGE (rw) */
#define RBA_REG_MCDS_SRI1EARNGx_RANGE_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI1EARNGx_RANGE_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SRI1WDBNDx_BOUND (rw) */
#define RBA_REG_MCDS_SRI1WDBNDx_BOUND_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI1WDBNDx_BOUND_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SRI1WDHBNDx_BOUND (rw) */
#define RBA_REG_MCDS_SRI1WDHBNDx_BOUND_POS                                 RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI1WDHBNDx_BOUND_LEN                                 RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SRI1WDRNGx_RANGE (rw) */
#define RBA_REG_MCDS_SRI1WDRNGx_RANGE_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI1WDRNGx_RANGE_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SRI1WDHRNGx_RANGE (rw) */
#define RBA_REG_MCDS_SRI1WDHRNGx_RANGE_POS                                 RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI1WDHRNGx_RANGE_LEN                                 RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SRI1WDMSKx_MASK (rw) */
#define RBA_REG_MCDS_SRI1WDMSKx_MASK_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI1WDMSKx_MASK_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SRI1WDHMSKx_MASK (rw) */
#define RBA_REG_MCDS_SRI1WDHMSKx_MASK_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI1WDHMSKx_MASK_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SRI1WDSGNx_SIGN (rw) */
#define RBA_REG_MCDS_SRI1WDSGNx_SIGN_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI1WDSGNx_SIGN_LEN                                   RBA_REG_MCDS_UL(6)

/* RBA_REG_MCDS_SRI1WDSGNx_EITHER (rw) */
#define RBA_REG_MCDS_SRI1WDSGNx_EITHER_POS                                 RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_SRI1WDSGNx_EITHER_LEN                                 RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SRI1WDSGNx_BELOW (rw) */
#define RBA_REG_MCDS_SRI1WDSGNx_BELOW_POS                                  RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_SRI1WDSGNx_BELOW_LEN                                  RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SRI1WDSGNx_RELOAD (rw) */
#define RBA_REG_MCDS_SRI1WDSGNx_RELOAD_POS                                 RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SRI1WDSGNx_RELOAD_LEN                                 RBA_REG_MCDS_UL(4)

/* RBA_REG_MCDS_SRI1ACBNDx_BOUND (rw) */
#define RBA_REG_MCDS_SRI1ACBNDx_BOUND_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI1ACBNDx_BOUND_LEN                                  RBA_REG_MCDS_UL(12)

/* RBA_REG_MCDS_SRI1ACRNGx_RANGE (rw) */
#define RBA_REG_MCDS_SRI1ACRNGx_RANGE_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI1ACRNGx_RANGE_LEN                                  RBA_REG_MCDS_UL(12)

/* RBA_REG_MCDS_SRI1ACMSKx_SVM (rw) */
#define RBA_REG_MCDS_SRI1ACMSKx_SVM_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI1ACMSKx_SVM_LEN                                    RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SRI1ACMSKx_MASTER (rw) */
#define RBA_REG_MCDS_SRI1ACMSKx_MASTER_POS                                 RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_SRI1ACMSKx_MASTER_LEN                                 RBA_REG_MCDS_UL(4)

/* RBA_REG_MCDS_SRI1ACMSKx_SUBCHANNEL (rw) */
#define RBA_REG_MCDS_SRI1ACMSKx_SUBCHANNEL_POS                             RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_SRI1ACMSKx_SUBCHANNEL_LEN                             RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SRI1ACMSKx_WR (rw) */
#define RBA_REG_MCDS_SRI1ACMSKx_WR_POS                                     RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_SRI1ACMSKx_WR_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SRI1ACMSKx_RD (rw) */
#define RBA_REG_MCDS_SRI1ACMSKx_RD_POS                                     RBA_REG_MCDS_UL(11)
#define RBA_REG_MCDS_SRI1ACMSKx_RD_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SRI2EABNDx_BOUND (rw) */
#define RBA_REG_MCDS_SRI2EABNDx_BOUND_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI2EABNDx_BOUND_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SRI2EARNGx_RANGE (rw) */
#define RBA_REG_MCDS_SRI2EARNGx_RANGE_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI2EARNGx_RANGE_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SRI2WDBNDx_BOUND (rw) */
#define RBA_REG_MCDS_SRI2WDBNDx_BOUND_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI2WDBNDx_BOUND_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SRI2WDHBNDx_BOUND (rw) */
#define RBA_REG_MCDS_SRI2WDHBNDx_BOUND_POS                                 RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI2WDHBNDx_BOUND_LEN                                 RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SRI2WDRNGx_RANGE (rw) */
#define RBA_REG_MCDS_SRI2WDRNGx_RANGE_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI2WDRNGx_RANGE_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SRI2WDHRNGx_RANGE (rw) */
#define RBA_REG_MCDS_SRI2WDHRNGx_RANGE_POS                                 RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI2WDHRNGx_RANGE_LEN                                 RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SRI2WDMSKx_MASK (rw) */
#define RBA_REG_MCDS_SRI2WDMSKx_MASK_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI2WDMSKx_MASK_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SRI2WDHMSKx_MASK (rw) */
#define RBA_REG_MCDS_SRI2WDHMSKx_MASK_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI2WDHMSKx_MASK_LEN                                  RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_SRI2WDSGNx_SIGN (rw) */
#define RBA_REG_MCDS_SRI2WDSGNx_SIGN_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI2WDSGNx_SIGN_LEN                                   RBA_REG_MCDS_UL(6)

/* RBA_REG_MCDS_SRI2WDSGNx_EITHER (rw) */
#define RBA_REG_MCDS_SRI2WDSGNx_EITHER_POS                                 RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_SRI2WDSGNx_EITHER_LEN                                 RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SRI2WDSGNx_BELOW (rw) */
#define RBA_REG_MCDS_SRI2WDSGNx_BELOW_POS                                  RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_SRI2WDSGNx_BELOW_LEN                                  RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SRI2WDSGNx_RELOAD (rw) */
#define RBA_REG_MCDS_SRI2WDSGNx_RELOAD_POS                                 RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SRI2WDSGNx_RELOAD_LEN                                 RBA_REG_MCDS_UL(4)

/* RBA_REG_MCDS_SRI2ACBNDx_BOUND (rw) */
#define RBA_REG_MCDS_SRI2ACBNDx_BOUND_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI2ACBNDx_BOUND_LEN                                  RBA_REG_MCDS_UL(12)

/* RBA_REG_MCDS_SRI2ACRNGx_RANGE (rw) */
#define RBA_REG_MCDS_SRI2ACRNGx_RANGE_POS                                  RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI2ACRNGx_RANGE_LEN                                  RBA_REG_MCDS_UL(12)

/* RBA_REG_MCDS_SRI2ACMSKx_SVM (rw) */
#define RBA_REG_MCDS_SRI2ACMSKx_SVM_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRI2ACMSKx_SVM_LEN                                    RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SRI2ACMSKx_MASTER (rw) */
#define RBA_REG_MCDS_SRI2ACMSKx_MASTER_POS                                 RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_SRI2ACMSKx_MASTER_LEN                                 RBA_REG_MCDS_UL(4)

/* RBA_REG_MCDS_SRI2ACMSKx_SUBCHANNEL (rw) */
#define RBA_REG_MCDS_SRI2ACMSKx_SUBCHANNEL_POS                             RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_SRI2ACMSKx_SUBCHANNEL_LEN                             RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SRI2ACMSKx_WR (rw) */
#define RBA_REG_MCDS_SRI2ACMSKx_WR_POS                                     RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_SRI2ACMSKx_WR_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SRI2ACMSKx_RD (rw) */
#define RBA_REG_MCDS_SRI2ACMSKx_RD_POS                                     RBA_REG_MCDS_UL(11)
#define RBA_REG_MCDS_SRI2ACMSKx_RD_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SRIEVTx_EIQ0 (rw) */
#define RBA_REG_MCDS_SRIEVTx_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRIEVTx_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SRIEVTx_EIQ1 (rw) */
#define RBA_REG_MCDS_SRIEVTx_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_SRIEVTx_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SRIEVTx_EIQ2 (rw) */
#define RBA_REG_MCDS_SRIEVTx_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_SRIEVTx_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SRIEVTx_EIQ3 (rw) */
#define RBA_REG_MCDS_SRIEVTx_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_SRIEVTx_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SRIEVTx_EIQ4 (rw) */
#define RBA_REG_MCDS_SRIEVTx_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SRIEVTx_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SRIEVTx_EIQ5 (rw) */
#define RBA_REG_MCDS_SRIEVTx_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_SRIEVTx_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SRIEVTx_EIQ6 (rw) */
#define RBA_REG_MCDS_SRIEVTx_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_SRIEVTx_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SRIEVTx_EIQ7 (rw) */
#define RBA_REG_MCDS_SRIEVTx_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_SRIEVTx_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SRIEVTx_EIQ8 (rw) */
#define RBA_REG_MCDS_SRIEVTx_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SRIEVTx_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SRIEVTx_EIQ9 (rw) */
#define RBA_REG_MCDS_SRIEVTx_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_SRIEVTx_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SRIEVTx_EIQ10 (rw) */
#define RBA_REG_MCDS_SRIEVTx_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_SRIEVTx_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SRIEVTx_EIQ11 (rw) */
#define RBA_REG_MCDS_SRIEVTx_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_SRIEVTx_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SRIEVTx_EIQ12 (rw) */
#define RBA_REG_MCDS_SRIEVTx_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SRIEVTx_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SRIEVTx_EIQ13 (rw) */
#define RBA_REG_MCDS_SRIEVTx_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_SRIEVTx_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SRIEVTx_EIQ14 (rw) */
#define RBA_REG_MCDS_SRIEVTx_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_SRIEVTx_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SRIEVTx_EIQ15 (rw) */
#define RBA_REG_MCDS_SRIEVTx_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_SRIEVTx_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SRIACTx_AIS0 (rw) */
#define RBA_REG_MCDS_SRIACTx_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_SRIACTx_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SRIACTx_AIS1 (rw) */
#define RBA_REG_MCDS_SRIACTx_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_SRIACTx_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SRIACTx_AIS2 (rw) */
#define RBA_REG_MCDS_SRIACTx_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_SRIACTx_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SRIACTx_AIS3 (rw) */
#define RBA_REG_MCDS_SRIACTx_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_SRIACTx_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_SRIACTx_AIQ0 (rw) */
#define RBA_REG_MCDS_SRIACTx_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_SRIACTx_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SRIACTx_AIQ1 (rw) */
#define RBA_REG_MCDS_SRIACTx_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_SRIACTx_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SRIACTx_AIQ2 (rw) */
#define RBA_REG_MCDS_SRIACTx_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_SRIACTx_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SRIACTx_AIQ3 (rw) */
#define RBA_REG_MCDS_SRIACTx_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_SRIACTx_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_SRIACTx_LV0 (rw) */
#define RBA_REG_MCDS_SRIACTx_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_SRIACTx_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SRIACTx_LV1 (rw) */
#define RBA_REG_MCDS_SRIACTx_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_SRIACTx_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SRIACTx_LV2 (rw) */
#define RBA_REG_MCDS_SRIACTx_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_SRIACTx_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_SRIACTx_LV3 (rw) */
#define RBA_REG_MCDS_SRIACTx_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_SRIACTx_LV3_LEN                                       RBA_REG_MCDS_UL(1)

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
