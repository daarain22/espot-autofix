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

#ifndef RBA_MCDS_IFX_DEV4_H
#define RBA_MCDS_IFX_DEV4_H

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
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module MCDS on tc29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 CLC;                                             //[0xF00E8000] : Clock Control Register
    volatile uint32 OCS;                                             //[0xF00E8004] : OCDS Control and Status
    volatile uint32 ID;                                              //[0xF00E8008] : Module Identification Register
    volatile uint32 RESERVED0[1];                                    //[0xF00E800C...0xF00E800F] : reserved space
    volatile uint32 CT;                                              //[0xF00E8010] : MCDS Control Register
    volatile uint32 MUX;                                             //[0xF00E8014] : MCDS Signal Source Control
    volatile uint32 RESERVED1[122];                                  //[0xF00E8018...0xF00E81FF] : reserved space
    volatile uint32 FIFONOW;                                         //[0xF00E8200] : Trace Buffer Write Pointer
    volatile uint32 FIFOBOT;                                         //[0xF00E8204] : Trace Buffer Bottom Register
    volatile uint32 FIFOPRE;                                         //[0xF00E8208] : Trace Buffer PRE/POST Register
    volatile uint32 FIFOTOP;                                         //[0xF00E820C] : Trace Buffer Top Register
    volatile uint32 FIFOCTL;                                         //[0xF00E8210] : Trace Buffer Control Register
    volatile uint32 FIFOWARN[2];                                     //[0xF00E8214...0xF00E8218] : Trace Buffer Comparator Register
    volatile uint32 RESERVED2[121];                                  //[0xF00E821C...0xF00E83FF] : reserved space
    volatile uint32 TSUREFCNT;                                       //[0xF00E8400] : Clock Counter Register
    volatile uint32 TSUPRSCL;                                        //[0xF00E8404] : Clock Prescaler Register
    volatile uint32 TSUEMUCNT;                                       //[0xF00E8408] : Clock Counter Register
    volatile uint32 RESERVED3[253];                                  //[0xF00E840C...0xF00E87FF] : reserved space
    volatile uint32 MCXEVT[16];                                      //[0xF00E8800...0xF00E883C] : Event Definition Register 0
    volatile uint32 RESERVED4[16];                                   //[0xF00E8840...0xF00E887F] : reserved space
    volatile uint32 MCXACT[45];                                      //[0xF00E8880...0xF00E8930] : Action Definition Register 0
    volatile uint32 RESERVED5[51];                                   //[0xF00E8934...0xF00E89FF] : reserved space
    rba_Reg_MCDS_Cntr_Ctrl_tst     MCX[8];
    volatile uint32 RESERVED6[1376];                                 //[0xF00E8A7C...0xF00E9FFF] : reserved space
    volatile uint32 TCXDCSTS;                                        //[0xF00EA000] : Debug Status Register
    volatile uint32 RESERVED14[1];                                   //[0xF00EA004...0xF00EA007] : reserved space
    volatile uint32 TCXCIP;                                          //[0xF00EA008] : Current Instruction Pointer
    volatile uint32 TCCFTREG;                                        //[0xF00EA00C] : Compact Function Trace Register
    volatile uint32 RESERVED15[252];                                 //[0xF00EA010...0xF00EA3FF] : reserved space
    volatile uint32 TCXEABND0;                                       //[0xF00EA400] : Comparator Bound Register 0
    volatile uint32 TCXEARNG0;                                       //[0xF00EA404] : Comparator Range Register 0
    volatile uint32 RESERVED16[2];                                   //[0xF00EA408...0xF00EA40F] : reserved space
    volatile uint32 TCXEABND1;                                       //[0xF00EA410] : Comparator Bound Register 1
    volatile uint32 TCXEARNG1;                                       //[0xF00EA414] : Comparator Range Register 1
    volatile uint32 RESERVED17[26];                                  //[0xF00EA418...0xF00EA47F] : reserved space
    volatile uint32 TCXWDBND0;                                       //[0xF00EA480] : Comparator Bound Register 0
    volatile uint32 RESERVED18[1];                                   //[0xF00EA484...0xF00EA487] : reserved space
    volatile uint32 TCXWDRNG0;                                       //[0xF00EA488] : Comparator Range Register 0
    volatile uint32 RESERVED19[1];                                   //[0xF00EA48C...0xF00EA48F] : reserved space
    volatile uint32 TCXWDMSK0;                                       //[0xF00EA490] : Comparator Mask Register 0
    volatile uint32 RESERVED20[2];                                   //[0xF00EA494...0xF00EA49B] : reserved space
    volatile uint32 TCXWDSGN0;                                       //[0xF00EA49C] : Comparator Sign Register 0
    volatile uint32 TCXWDBND1;                                       //[0xF00EA4A0] : Comparator Bound Register 1
    volatile uint32 RESERVED21[1];                                   //[0xF00EA4A4...0xF00EA4A7] : reserved space
    volatile uint32 TCXWDRNG1;                                       //[0xF00EA4A8] : Comparator Range Register 1
    volatile uint32 RESERVED22[1];                                   //[0xF00EA4AC...0xF00EA4AF] : reserved space
    volatile uint32 TCXWDMSK1;                                       //[0xF00EA4B0] : Comparator Mask Register 1
    volatile uint32 RESERVED23[2];                                   //[0xF00EA4B4...0xF00EA4BB] : reserved space
    volatile uint32 TCXWDSGN1;                                       //[0xF00EA4BC] : Comparator Sign Register 1
    volatile uint32 RESERVED24[720];                                 //[0xF00EA4C0...0xF00EAFFF] : reserved space
    volatile uint32 TCXIPBND0;                                       //[0xF00EB000] : Comparator Bound Register 0
    volatile uint32 TCXIPRNG0;                                       //[0xF00EB004] : Comparator Range Register 0
    volatile uint32 RESERVED25[2];                                   //[0xF00EB008...0xF00EB00F] : reserved space
    volatile uint32 TCXIPBND1;                                       //[0xF00EB010] : Comparator Bound Register 1
    volatile uint32 TCXIPRNG1;                                       //[0xF00EB014] : Comparator Range Register 1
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

/* RBA_REG_MCDS_CLC_DISR (RW) */
#define RBA_REG_MCDS_CLC_DISR_POS                                          RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_CLC_DISR_LEN                                          RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_CLC_DISS (RH) */
#define RBA_REG_MCDS_CLC_DISS_POS                                          RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_CLC_DISS_LEN                                          RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_OCS_SUS (RW) */
#define RBA_REG_MCDS_OCS_SUS_POS                                           RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_OCS_SUS_LEN                                           RBA_REG_MCDS_UL(4)

/* RBA_REG_MCDS_OCS_SUS_P (W) */
#define RBA_REG_MCDS_OCS_SUS_P_POS                                         RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_OCS_SUS_P_LEN                                         RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_OCS_SUSSTA (RH) */
#define RBA_REG_MCDS_OCS_SUSSTA_POS                                        RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_OCS_SUSSTA_LEN                                        RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_ID_MOD_REV (R) */
#define RBA_REG_MCDS_ID_MODREV_POS                                         RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_ID_MODREV_LEN                                         RBA_REG_MCDS_UL(8)

/* RBA_REG_MCDS_ID_MOD_TYPE (R) */
#define RBA_REG_MCDS_ID_MODTYPE_POS                                        RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_ID_MODTYPE_LEN                                        RBA_REG_MCDS_UL(8)

/* RBA_REG_MCDS_ID_MOD_NUMBER (R) */
#define RBA_REG_MCDS_ID_MODNUMBER_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_ID_MODNUMBER_LEN                                      RBA_REG_MCDS_UL(16)

/* RBA_REG_MCDS_CT_EN (RH) */
#define RBA_REG_MCDS_CT_EN_POS                                             RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_CT_EN_LEN                                             RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_CT_CLRE (W) */
#define RBA_REG_MCDS_CT_CLRE_POS                                           RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_CT_CLRE_LEN                                           RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_CT_SETE (W) */
#define RBA_REG_MCDS_CT_SETE_POS                                           RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_CT_SETE_LEN                                           RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_CT_BED (RW) */
#define RBA_REG_MCDS_CT_BED_POS                                            RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_CT_BED_LEN                                            RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_CT_BED_P (W) */
#define RBA_REG_MCDS_CT_BED_P_POS                                          RBA_REG_MCDS_UL(19)
#define RBA_REG_MCDS_CT_BED_P_LEN                                          RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_CT_IRA (RH) */
#define RBA_REG_MCDS_CT_IRA_POS                                            RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_CT_IRA_LEN                                            RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_CT_CLRI (W) */
#define RBA_REG_MCDS_CT_CLRI_POS                                           RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_CT_CLRI_LEN                                           RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_CT_IWA (RH) */
#define RBA_REG_MCDS_CT_IWA_POS                                            RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_CT_IWA_LEN                                            RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_CT_SETR (W) */
#define RBA_REG_MCDS_CT_SETR_POS                                           RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_CT_SETR_LEN                                           RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MUX_TMUX0 (RW) */
#define RBA_REG_MCDS_MUX_TMUX0_POS                                         RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_MUX_TMUX0_LEN                                         RBA_REG_MCDS_UL(4)

/* RBA_REG_MCDS_MUX_TM0_P (W) */
#define RBA_REG_MCDS_MUX_TM0_P_POS                                         RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_MUX_TM0_P_LEN                                         RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MUX_TMUX1 (RW) */
#define RBA_REG_MCDS_MUX_TMUX1_POS                                         RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_MUX_TMUX1_LEN                                         RBA_REG_MCDS_UL(4)

/* RBA_REG_MCDS_MUX_TM1_P (W) */
#define RBA_REG_MCDS_MUX_TM1_P_POS                                         RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_MUX_TM1_P_LEN                                         RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MUX_TMUX2 (RW) */
#define RBA_REG_MCDS_MUX_TMUX2_POS                                         RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_MUX_TMUX2_LEN                                         RBA_REG_MCDS_UL(3)

/* RBA_REG_MCDS_MUX_TM2_P (W) */
#define RBA_REG_MCDS_MUX_TM2_P_POS                                         RBA_REG_MCDS_UL(19)
#define RBA_REG_MCDS_MUX_TM2_P_LEN                                         RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MUX_TMUX3 (RW) */
#define RBA_REG_MCDS_MUX_TMUX3_POS                                         RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_MUX_TMUX3_LEN                                         RBA_REG_MCDS_UL(3)

/* RBA_REG_MCDS_MUX_TM3_P (W) */
#define RBA_REG_MCDS_MUX_TM3_P_POS                                         RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_MUX_TM3_P_LEN                                         RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MUX_RC (RW) */
#define RBA_REG_MCDS_MUX_RC_POS                                            RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_MUX_RC_LEN                                            RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MUX_RC_P (W) */
#define RBA_REG_MCDS_MUX_RC_P_POS                                          RBA_REG_MCDS_UL(27)
#define RBA_REG_MCDS_MUX_RC_P_LEN                                          RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_FIFONOW_NOW (RH) */
#define RBA_REG_MCDS_FIFONOW_NOW_POS                                       RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_FIFONOW_NOW_LEN                                       RBA_REG_MCDS_UL(15)

/* RBA_REG_MCDS_FIFOBOT_BOTTOM (RW) */
#define RBA_REG_MCDS_FIFOBOT_BOTTOM_POS                                    RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_FIFOBOT_BOTTOM_LEN                                    RBA_REG_MCDS_UL(8)

/* RBA_REG_MCDS_FIFOPRE_PRE (RW) */
#define RBA_REG_MCDS_FIFOPRE_PRE_POS                                       RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_FIFOPRE_PRE_LEN                                       RBA_REG_MCDS_UL(15)

/* RBA_REG_MCDS_FIFOTOP_TOP (RW) */
#define RBA_REG_MCDS_FIFOTOP_TOP_POS                                       RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_FIFOTOP_TOP_LEN                                       RBA_REG_MCDS_UL(15)

/* RBA_REG_MCDS_FIFOCTL_TRG (RH) */
#define RBA_REG_MCDS_FIFOCTL_TRG_POS                                       RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_FIFOCTL_TRG_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_FIFOCTL_FFE (RH) */
#define RBA_REG_MCDS_FIFOCTL_FFE_POS                                       RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_FIFOCTL_FFE_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_FIFOCTL_TRDIS (RH) */
#define RBA_REG_MCDS_FIFOCTL_TRDIS_POS                                     RBA_REG_MCDS_UL(9)
#define RBA_REG_MCDS_FIFOCTL_TRDIS_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_FIFOCTL_TRON (W) */
#define RBA_REG_MCDS_FIFOCTL_TRON_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_FIFOCTL_TRON_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_FIFOCTL_TROFF (W) */
#define RBA_REG_MCDS_FIFOCTL_TROFF_POS                                     RBA_REG_MCDS_UL(11)
#define RBA_REG_MCDS_FIFOCTL_TROFF_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_FIFOCTL_FLSH (RH) */
#define RBA_REG_MCDS_FIFOCTL_FLSH_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_FIFOCTL_FLSH_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_FIFOCTL_CLR (W) */
#define RBA_REG_MCDS_FIFOCTL_CLR_POS                                       RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_FIFOCTL_CLR_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_FIFOCTL_SET (W) */
#define RBA_REG_MCDS_FIFOCTL_SET_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_FIFOCTL_SET_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_FIFOWARNx_WARN (RW) */
#define RBA_REG_MCDS_FIFOWARNx_WARN_POS                                    RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_FIFOWARNx_WARN_LEN                                    RBA_REG_MCDS_UL(15)

/* RBA_REG_MCDS_FIFOWARNx_OCDEN (RW) */
#define RBA_REG_MCDS_FIFOWARNx_OCDEN_POS                                   RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_FIFOWARNx_OCDEN_LEN                                   RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_FIFOWARNx_EN (RW) */
#define RBA_REG_MCDS_FIFOWARNx_EN_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_FIFOWARNx_EN_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TSUREFCNT_COUNT (RH) */
#define RBA_REG_MCDS_TSUREFCNT_COUNT_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TSUREFCNT_COUNT_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TSUPRSCL_RELOAD (RW) */
#define RBA_REG_MCDS_TSUPRSCL_RELOAD_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TSUPRSCL_RELOAD_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TSUEMUCNT_COUNT (RH) */
#define RBA_REG_MCDS_TSUEMUCNT_COUNT_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TSUEMUCNT_COUNT_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_MCXEVTx_EIQ0 (RW) */
#define RBA_REG_MCDS_MCXEVTx_EIQ0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_MCXEVTx_EIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ1 (RW) */
#define RBA_REG_MCDS_MCXEVTx_EIQ1_POS                                      RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_MCXEVTx_EIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ2 (RW) */
#define RBA_REG_MCDS_MCXEVTx_EIQ2_POS                                      RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_MCXEVTx_EIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ3 (RW) */
#define RBA_REG_MCDS_MCXEVTx_EIQ3_POS                                      RBA_REG_MCDS_UL(6)
#define RBA_REG_MCDS_MCXEVTx_EIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ4 (RW) */
#define RBA_REG_MCDS_MCXEVTx_EIQ4_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_MCXEVTx_EIQ4_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ5 (RW) */
#define RBA_REG_MCDS_MCXEVTx_EIQ5_POS                                      RBA_REG_MCDS_UL(10)
#define RBA_REG_MCDS_MCXEVTx_EIQ5_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ6 (RW) */
#define RBA_REG_MCDS_MCXEVTx_EIQ6_POS                                      RBA_REG_MCDS_UL(12)
#define RBA_REG_MCDS_MCXEVTx_EIQ6_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ7 (RW) */
#define RBA_REG_MCDS_MCXEVTx_EIQ7_POS                                      RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_MCXEVTx_EIQ7_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ8 (RW) */
#define RBA_REG_MCDS_MCXEVTx_EIQ8_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_MCXEVTx_EIQ8_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ9 (RW) */
#define RBA_REG_MCDS_MCXEVTx_EIQ9_POS                                      RBA_REG_MCDS_UL(18)
#define RBA_REG_MCDS_MCXEVTx_EIQ9_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ10 (RW) */
#define RBA_REG_MCDS_MCXEVTx_EIQ10_POS                                     RBA_REG_MCDS_UL(20)
#define RBA_REG_MCDS_MCXEVTx_EIQ10_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ11 (RW) */
#define RBA_REG_MCDS_MCXEVTx_EIQ11_POS                                     RBA_REG_MCDS_UL(22)
#define RBA_REG_MCDS_MCXEVTx_EIQ11_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ12 (RW) */
#define RBA_REG_MCDS_MCXEVTx_EIQ12_POS                                     RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_MCXEVTx_EIQ12_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ13 (RW) */
#define RBA_REG_MCDS_MCXEVTx_EIQ13_POS                                     RBA_REG_MCDS_UL(26)
#define RBA_REG_MCDS_MCXEVTx_EIQ13_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ14 (RW) */
#define RBA_REG_MCDS_MCXEVTx_EIQ14_POS                                     RBA_REG_MCDS_UL(28)
#define RBA_REG_MCDS_MCXEVTx_EIQ14_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXEVTx_EIQ15 (RW) */
#define RBA_REG_MCDS_MCXEVTx_EIQ15_POS                                     RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_MCXEVTx_EIQ15_LEN                                     RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXACTx_AIS0 (RW) */
#define RBA_REG_MCDS_MCXACTx_AIS0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_MCXACTx_AIS0_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_MCXACTx_AIQ0 (RW) */
#define RBA_REG_MCDS_MCXACTx_AIQ0_POS                                      RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_MCXACTx_AIQ0_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXACTx_LV0 (RW) */
#define RBA_REG_MCDS_MCXACTx_LV0_POS                                       RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_MCXACTx_LV0_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MCXACTx_AIS1 (RW) */
#define RBA_REG_MCDS_MCXACTx_AIS1_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_MCXACTx_AIS1_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_MCXACTx_AIQ1 (RW) */
#define RBA_REG_MCDS_MCXACTx_AIQ1_POS                                      RBA_REG_MCDS_UL(13)
#define RBA_REG_MCDS_MCXACTx_AIQ1_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXACTx_LV1 (RW) */
#define RBA_REG_MCDS_MCXACTx_LV1_POS                                       RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_MCXACTx_LV1_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MCXACTx_AIS2 (RW) */
#define RBA_REG_MCDS_MCXACTx_AIS2_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_MCXACTx_AIS2_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_MCXACTx_AIQ2 (RW) */
#define RBA_REG_MCDS_MCXACTx_AIQ2_POS                                      RBA_REG_MCDS_UL(21)
#define RBA_REG_MCDS_MCXACTx_AIQ2_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXACTx_LV2 (RW) */
#define RBA_REG_MCDS_MCXACTx_LV2_POS                                       RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_MCXACTx_LV2_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MCXACTx_AIS3 (RW) */
#define RBA_REG_MCDS_MCXACTx_AIS3_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_MCXACTx_AIS3_LEN                                      RBA_REG_MCDS_UL(5)

/* RBA_REG_MCDS_MCXACTx_AIQ3 (RW) */
#define RBA_REG_MCDS_MCXACTx_AIQ3_POS                                      RBA_REG_MCDS_UL(29)
#define RBA_REG_MCDS_MCXACTx_AIQ3_LEN                                      RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_MCXACTx_LV3 (RW) */
#define RBA_REG_MCDS_MCXACTx_LV3_POS                                       RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_MCXACTx_LV3_LEN                                       RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MCXCCLx_INC0 (RW) */
#define RBA_REG_MCDS_MCXCCLx_INC0_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_MCXCCLx_INC0_LEN                                      RBA_REG_MCDS_UL(7)

/* RBA_REG_MCDS_MCXCCLx_ILV0 (RW) */
#define RBA_REG_MCDS_MCXCCLx_ILV0_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_MCXCCLx_ILV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MCXCCLx_CLR0 (RW) */
#define RBA_REG_MCDS_MCXCCLx_CLR0_POS                                      RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_MCXCCLx_CLR0_LEN                                      RBA_REG_MCDS_UL(6)

/* RBA_REG_MCDS_MCXCCLx_CLV0 (RW) */
#define RBA_REG_MCDS_MCXCCLx_CLV0_POS                                      RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_MCXCCLx_CLV0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MCXCCLx_INC1 (RW) */
#define RBA_REG_MCDS_MCXCCLx_INC1_POS                                      RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_MCXCCLx_INC1_LEN                                      RBA_REG_MCDS_UL(7)

/* RBA_REG_MCDS_MCXCCLx_ILV1 (RW) */
#define RBA_REG_MCDS_MCXCCLx_ILV1_POS                                      RBA_REG_MCDS_UL(23)
#define RBA_REG_MCDS_MCXCCLx_ILV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MCXCCLx_CLR1 (RW) */
#define RBA_REG_MCDS_MCXCCLx_CLR1_POS                                      RBA_REG_MCDS_UL(24)
#define RBA_REG_MCDS_MCXCCLx_CLR1_LEN                                      RBA_REG_MCDS_UL(6)

/* RBA_REG_MCDS_MCXCCLx_CLV1 (RW) */
#define RBA_REG_MCDS_MCXCCLx_CLV1_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_MCXCCLx_CLV1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MCXLMTx_LIMIT (RW) */
#define RBA_REG_MCDS_MCXLMTx_LIMIT_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_MCXLMTx_LIMIT_LEN                                     RBA_REG_MCDS_UL(16)

/* RBA_REG_MCDS_MCXLMTx_MOD0 (RW) */
#define RBA_REG_MCDS_MCXLMTx_MOD0_POS                                      RBA_REG_MCDS_UL(30)
#define RBA_REG_MCDS_MCXLMTx_MOD0_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MCXLMTx_MOD1 (RW) */
#define RBA_REG_MCDS_MCXLMTx_MOD1_POS                                      RBA_REG_MCDS_UL(31)
#define RBA_REG_MCDS_MCXLMTx_MOD1_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_MCXCNTx_COUNT (RH) */
#define RBA_REG_MCDS_MCXCNTx_COUNT_POS                                     RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_MCXCNTx_COUNT_LEN                                     RBA_REG_MCDS_UL(16)

/* RBA_REG_MCDS_TCXDCSTS_SUS (RH) */
#define RBA_REG_MCDS_TCXDCSTS_SUS_POS                                      RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXDCSTS_SUS_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXDCSTS_IDLE (RH) */
#define RBA_REG_MCDS_TCXDCSTS_IDLE_POS                                     RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCXDCSTS_IDLE_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXDCSTS_HALT (RH) */
#define RBA_REG_MCDS_TCXDCSTS_HALT_POS                                     RBA_REG_MCDS_UL(2)
#define RBA_REG_MCDS_TCXDCSTS_HALT_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXDCSTS_ISR (RH) */
#define RBA_REG_MCDS_TCXDCSTS_ISR_POS                                      RBA_REG_MCDS_UL(3)
#define RBA_REG_MCDS_TCXDCSTS_ISR_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXDCSTS_HBRK (RH) */
#define RBA_REG_MCDS_TCXDCSTS_HBRK_POS                                     RBA_REG_MCDS_UL(4)
#define RBA_REG_MCDS_TCXDCSTS_HBRK_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXDCSTS_SBRK (RH) */
#define RBA_REG_MCDS_TCXDCSTS_SBRK_POS                                     RBA_REG_MCDS_UL(5)
#define RBA_REG_MCDS_TCXDCSTS_SBRK_LEN                                     RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXDCSTS_IEN (RH) */
#define RBA_REG_MCDS_TCXDCSTS_IEN_POS                                      RBA_REG_MCDS_UL(7)
#define RBA_REG_MCDS_TCXDCSTS_IEN_LEN                                      RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXDCSTS_DBGEN (RH) */
#define RBA_REG_MCDS_TCXDCSTS_DBGEN_POS                                    RBA_REG_MCDS_UL(8)
#define RBA_REG_MCDS_TCXDCSTS_DBGEN_LEN                                    RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXDCSTS_CLKDIV (RH) */
#define RBA_REG_MCDS_TCXDCSTS_CLKDIV_POS                                   RBA_REG_MCDS_UL(9)
#define RBA_REG_MCDS_TCXDCSTS_CLKDIV_LEN                                   RBA_REG_MCDS_UL(2)

/* RBA_REG_MCDS_TCXCIP_CURRENT (RH) */
#define RBA_REG_MCDS_TCXCIP_CURRENT_POS                                    RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCXCIP_CURRENT_LEN                                    RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCCFTREG_VSHRT_FCT (RW) */
#define RBA_REG_MCDS_TCCFTREG_VSHRT_FCT_POS                                RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCCFTREG_VSHRT_FCT_LEN                                RBA_REG_MCDS_UL(8)

/* RBA_REG_MCDS_TCCFTREG_SHRT_FCT (RW) */
#define RBA_REG_MCDS_TCCFTREG_SHRT_FCT_POS                                 RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCCFTREG_SHRT_FCT_LEN                                 RBA_REG_MCDS_UL(8)

/* RBA_REG_MCDS_TCXEABND0_BOUND (RW) */
#define RBA_REG_MCDS_TCXEABND0_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEABND0_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXEARNG0_RANGE (RW) */
#define RBA_REG_MCDS_TCXEARNG0_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEARNG0_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXEABND1_BOUND (RW) */
#define RBA_REG_MCDS_TCXEABND1_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEABND1_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXEARNG1_RANGE (RW) */
#define RBA_REG_MCDS_TCXEARNG1_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXEARNG1_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDBND0_BOUND (RW) */
#define RBA_REG_MCDS_TCXWDBND0_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDBND0_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDRNG0_RANGE (RW) */
#define RBA_REG_MCDS_TCXWDRNG0_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDRNG0_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDMSK0_MASK (RW) */
#define RBA_REG_MCDS_TCXWDMSK0_MASK_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDMSK0_MASK_LEN                                    RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDSGN0_SIGN (RW) */
#define RBA_REG_MCDS_TCXWDSGN0_SIGN_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDSGN0_SIGN_LEN                                    RBA_REG_MCDS_UL(6)

/* RBA_REG_MCDS_TCXWDSGN0_EITHER (RW) */
#define RBA_REG_MCDS_TCXWDSGN0_EITHER_POS                                  RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCXWDSGN0_EITHER_LEN                                  RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXWDSGN0_BELOW (RW) */
#define RBA_REG_MCDS_TCXWDSGN0_BELOW_POS                                   RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXWDSGN0_BELOW_LEN                                   RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXWDSGN0_RELOAD (RW) */
#define RBA_REG_MCDS_TCXWDSGN0_RELOAD_POS                                  RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXWDSGN0_RELOAD_LEN                                  RBA_REG_MCDS_UL(4)

/* RBA_REG_MCDS_TCXWDBND1_BOUND (RW) */
#define RBA_REG_MCDS_TCXWDBND1_BOUND_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDBND1_BOUND_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDRNG1_RANGE (RW) */
#define RBA_REG_MCDS_TCXWDRNG1_RANGE_POS                                   RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDRNG1_RANGE_LEN                                   RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDMSK1_MASK (RW) */
#define RBA_REG_MCDS_TCXWDMSK1_MASK_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDMSK1_MASK_LEN                                    RBA_REG_MCDS_UL(32)

/* RBA_REG_MCDS_TCXWDSGN1_SIGN (RW) */
#define RBA_REG_MCDS_TCXWDSGN1_SIGN_POS                                    RBA_REG_MCDS_UL(0)
#define RBA_REG_MCDS_TCXWDSGN1_SIGN_LEN                                    RBA_REG_MCDS_UL(6)

/* RBA_REG_MCDS_TCXWDSGN1_EITHER (RW) */
#define RBA_REG_MCDS_TCXWDSGN1_EITHER_POS                                  RBA_REG_MCDS_UL(14)
#define RBA_REG_MCDS_TCXWDSGN1_EITHER_LEN                                  RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXWDSGN1_BELOW (RW) */
#define RBA_REG_MCDS_TCXWDSGN1_BELOW_POS                                   RBA_REG_MCDS_UL(15)
#define RBA_REG_MCDS_TCXWDSGN1_BELOW_LEN                                   RBA_REG_MCDS_UL(1)

/* RBA_REG_MCDS_TCXWDSGN1_RELOAD (RW) */
#define RBA_REG_MCDS_TCXWDSGN1_RELOAD_POS                                  RBA_REG_MCDS_UL(16)
#define RBA_REG_MCDS_TCXWDSGN1_RELOAD_LEN                                  RBA_REG_MCDS_UL(4)

/* RBA_REG_MCDS_TCXIPBND0_BOUND (RW) */
#define RBA_REG_MCDS_TCXIPBND0_BOUND_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCXIPBND0_BOUND_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCXIPRNG0_RANGE (RW) */
#define RBA_REG_MCDS_TCXIPRNG0_RANGE_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCXIPRNG0_RANGE_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCXIPBND1_BOUND (RW) */
#define RBA_REG_MCDS_TCXIPBND1_BOUND_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCXIPBND1_BOUND_LEN                                   RBA_REG_MCDS_UL(31)

/* RBA_REG_MCDS_TCXIPRNG1_RANGE (RW) */
#define RBA_REG_MCDS_TCXIPRNG1_RANGE_POS                                   RBA_REG_MCDS_UL(1)
#define RBA_REG_MCDS_TCXIPRNG1_RANGE_LEN                                   RBA_REG_MCDS_UL(31)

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
