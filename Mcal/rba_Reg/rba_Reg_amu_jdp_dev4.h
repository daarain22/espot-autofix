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

#ifndef RBA_AMU_JDP_DEV4_H
#define RBA_AMU_JDP_DEV4_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_AMU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module AMU on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 VCH0;                                            //[0xFC0D0000] : V Pointer Channel n register
    volatile uint32 UCH0;                                            //[0xFC0D0004] : U Pointer Channel n register
    volatile uint32 P1CH0;                                           //[0xFC0D0008] : P1 Pointer Channel n register
    volatile uint32 P2CH0;                                           //[0xFC0D000C] : P2 Pointer Channel n register
    volatile uint32 P3CH0;                                           //[0xFC0D0010] : P3 Pointer Channel n register
    volatile uint32 P8CH0;                                           //[0xFC0D0014] : P8 Pointer Channel n register
    volatile uint32 P6CH0;                                           //[0xFC0D0018] : P6 Pointer Channel n register
    volatile uint32 NCH0;                                            //[0xFC0D001C] : Ncrossing Channel n register
    volatile uint32 P7CH0;                                           //[0xFC0D0020] : P7 Pointer Channel n register
    volatile uint32 P4CH0;                                           //[0xFC0D0024] : P4 Pointer Channel n register
    volatile uint32 P5CH0;                                           //[0xFC0D0028] : P5 Pointer Channel n register
    volatile uint32 RESCH0;                                          //[0xFC0D002C] : Result Channel n register
    volatile uint32 V32_0;                                           //[0xFC0D0030] : 32-bit V vector Channel n register
    volatile uint32 V64L_0;                                          //[0xFC0D0034] : 64-bit V Vector Least Significant Bytes Channel n register
    volatile uint32 V64M_0;                                          //[0xFC0D0038] : 64-bit V Vector Most Significant Bytes Channel n register
    volatile uint32 DSACH0;                                          //[0xFC0D003C] : DMA Source Address Channel n register
    volatile uint32 DDACH0;                                          //[0xFC0D0040] : DMA Destination Address Channel n register
    volatile uint32 DCNTCH0;                                         //[0xFC0D0044] : DMA Transfer Count Channel n register
    volatile uint32 DCTLCH0;                                         //[0xFC0D0048] : DMA Transfer Control Channel n register
    volatile uint32 STCFG0;                                          //[0xFC0D004C] : Status and Configuration register
    volatile uint32 ERR0S;                                           //[0xFC0D0050] : Channel n error register, autoclear on read
    volatile uint32 ERR0NS;                                          //[0xFC0D0054] : Channel n error register n, no autoclear on read
    volatile uint32 DVHCH0;                                          //[0xFC0D0058] : DMA V Vector Holdoff Count Channel n register
    volatile uint32 RESERVED0[9];                                    //[0xFC0D005C...0xFC0D007F] : reserved space
    volatile uint32 VCH1;                                            //[0xFC0D0080] : V Pointer Channel n register
    volatile uint32 UCH1;                                            //[0xFC0D0084] : U Pointer Channel n register
    volatile uint32 P1CH1;                                           //[0xFC0D0088] : P1 Pointer Channel n register
    volatile uint32 P2CH1;                                           //[0xFC0D008C] : P2 Pointer Channel n register
    volatile uint32 P3CH1;                                           //[0xFC0D0090] : P3 Pointer Channel n register
    volatile uint32 P8CH1;                                           //[0xFC0D0094] : P8 Pointer Channel n register
    volatile uint32 P6CH1;                                           //[0xFC0D0098] : P6 Pointer Channel n register
    volatile uint32 NCH1;                                            //[0xFC0D009C] : Ncrossing Channel n register
    volatile uint32 P7CH1;                                           //[0xFC0D00A0] : P7 Pointer Channel n register
    volatile uint32 P4CH1;                                           //[0xFC0D00A4] : P4 Pointer Channel n register
    volatile uint32 P5CH1;                                           //[0xFC0D00A8] : P5 Pointer Channel n register
    volatile uint32 RESCH1;                                          //[0xFC0D00AC] : Result Channel n register
    volatile uint32 V32_1;                                           //[0xFC0D00B0] : 32-bit V vector Channel n register
    volatile uint32 V64L_1;                                          //[0xFC0D00B4] : 64-bit V Vector Least Significant Bytes Channel n register
    volatile uint32 V64M_1;                                          //[0xFC0D00B8] : 64-bit V Vector Most Significant Bytes Channel n register
    volatile uint32 DSACH1;                                          //[0xFC0D00BC] : DMA Source Address Channel n register
    volatile uint32 DDACH1;                                          //[0xFC0D00C0] : DMA Destination Address Channel n register
    volatile uint32 DCNTCH1;                                         //[0xFC0D00C4] : DMA Transfer Count Channel n register
    volatile uint32 DCTLCH1;                                         //[0xFC0D00C8] : DMA Transfer Control Channel n register
    volatile uint32 STCFG1;                                          //[0xFC0D00CC] : Status and Configuration register
    volatile uint32 ERR1S;                                           //[0xFC0D00D0] : Channel n error register, autoclear on read
    volatile uint32 ERR1NS;                                          //[0xFC0D00D4] : Channel n error register n, no autoclear on read
    volatile uint32 DVHCH1;                                          //[0xFC0D00D8] : DMA V Vector Holdoff Count Channel n register
} rba_Reg_AMU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_AMU_tst AMU              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_AMU_VCH0_CADDR (RW) */
#define RBA_REG_AMU_VCH0_CADDR_POS                                         RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_VCH0_CADDR_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_VCH0_V16 (RW) */
#define RBA_REG_AMU_VCH0_V16_POS                                           RBA_REG_AMU_UL(1)
#define RBA_REG_AMU_VCH0_V16_LEN                                           RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_VCH0_P (RW) */
#define RBA_REG_AMU_VCH0_P_POS                                             RBA_REG_AMU_UL(2)
#define RBA_REG_AMU_VCH0_P_LEN                                             RBA_REG_AMU_UL(14)

/* RBA_REG_AMU_UCH0_P (RW) */
#define RBA_REG_AMU_UCH0_P_POS                                             RBA_REG_AMU_UL(2)
#define RBA_REG_AMU_UCH0_P_LEN                                             RBA_REG_AMU_UL(14)

/* RBA_REG_AMU_P1CH0_P (RW) */
#define RBA_REG_AMU_P1CH0_P_POS                                            RBA_REG_AMU_UL(2)
#define RBA_REG_AMU_P1CH0_P_LEN                                            RBA_REG_AMU_UL(14)

/* RBA_REG_AMU_P2CH0_P (RW) */
#define RBA_REG_AMU_P2CH0_P_POS                                            RBA_REG_AMU_UL(2)
#define RBA_REG_AMU_P2CH0_P_LEN                                            RBA_REG_AMU_UL(14)

/* RBA_REG_AMU_P3CH0_P3 (RW) */
#define RBA_REG_AMU_P3CH0_P3_POS                                           RBA_REG_AMU_UL(2)
#define RBA_REG_AMU_P3CH0_P3_LEN                                           RBA_REG_AMU_UL(14)

/* RBA_REG_AMU_P8CH0_P8 (RW) */
#define RBA_REG_AMU_P8CH0_P8_POS                                           RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P8CH0_P8_LEN                                           RBA_REG_AMU_UL(16)

/* RBA_REG_AMU_P6CH0_P6 (RW) */
#define RBA_REG_AMU_P6CH0_P6_POS                                           RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P6CH0_P6_LEN                                           RBA_REG_AMU_UL(16)

/* RBA_REG_AMU_NCH0_NCRS (RW) */
#define RBA_REG_AMU_NCH0_NCRS_POS                                          RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_NCH0_NCRS_LEN                                          RBA_REG_AMU_UL(16)

/* RBA_REG_AMU_P7CH0_P7 (RW) */
#define RBA_REG_AMU_P7CH0_P7_POS                                           RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P7CH0_P7_LEN                                           RBA_REG_AMU_UL(5)

/* RBA_REG_AMU_P4CH0_P (RW) */
#define RBA_REG_AMU_P4CH0_P_POS                                            RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P4CH0_P_LEN                                            RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_P5CH0_P (RW) */
#define RBA_REG_AMU_P5CH0_P_POS                                            RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P5CH0_P_LEN                                            RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_RESCH0_RESULT (RW) */
#define RBA_REG_AMU_RESCH0_RESULT_POS                                      RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_RESCH0_RESULT_LEN                                      RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_V32_0_V32 (RW) */
#define RBA_REG_AMU_V32_0_V32_POS                                          RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_V32_0_V32_LEN                                          RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_V64L_0_V64 (RW) */
#define RBA_REG_AMU_V64L_0_V64_POS                                         RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_V64L_0_V64_LEN                                         RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_V64M_0_V64 (RW) */
#define RBA_REG_AMU_V64M_0_V64_POS                                         RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_V64M_0_V64_LEN                                         RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_DSACH0_SADDR (RW) */
#define RBA_REG_AMU_DSACH0_SADDR_POS                                       RBA_REG_AMU_UL(3)
#define RBA_REG_AMU_DSACH0_SADDR_LEN                                       RBA_REG_AMU_UL(29)

/* RBA_REG_AMU_DDACH0_CADDR (RW) */
#define RBA_REG_AMU_DDACH0_CADDR_POS                                       RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_DDACH0_CADDR_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_DDACH0_DADDR (RW) */
#define RBA_REG_AMU_DDACH0_DADDR_POS                                       RBA_REG_AMU_UL(3)
#define RBA_REG_AMU_DDACH0_DADDR_LEN                                       RBA_REG_AMU_UL(13)

/* RBA_REG_AMU_DCNTCH0_COUNT (RW) */
#define RBA_REG_AMU_DCNTCH0_COUNT_POS                                      RBA_REG_AMU_UL(3)
#define RBA_REG_AMU_DCNTCH0_COUNT_LEN                                      RBA_REG_AMU_UL(13)

/* RBA_REG_AMU_DCTLCH0_MAX (RW) */
#define RBA_REG_AMU_DCTLCH0_MAX_POS                                        RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_DCTLCH0_MAX_LEN                                        RBA_REG_AMU_UL(8)

/* RBA_REG_AMU_DCTLCH0_MIN (RW) */
#define RBA_REG_AMU_DCTLCH0_MIN_POS                                        RBA_REG_AMU_UL(8)
#define RBA_REG_AMU_DCTLCH0_MIN_LEN                                        RBA_REG_AMU_UL(8)

/* RBA_REG_AMU_DCTLCH0_AP (RW) */
#define RBA_REG_AMU_DCTLCH0_AP_POS                                         RBA_REG_AMU_UL(16)
#define RBA_REG_AMU_DCTLCH0_AP_LEN                                         RBA_REG_AMU_UL(8)

/* RBA_REG_AMU_DCTLCH0_DFA (RW) */
#define RBA_REG_AMU_DCTLCH0_DFA_POS                                        RBA_REG_AMU_UL(24)
#define RBA_REG_AMU_DCTLCH0_DFA_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_DCTLCH0_SKIP (RW) */
#define RBA_REG_AMU_DCTLCH0_SKIP_POS                                       RBA_REG_AMU_UL(25)
#define RBA_REG_AMU_DCTLCH0_SKIP_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_DCTLCH0_DIE (RW) */
#define RBA_REG_AMU_DCTLCH0_DIE_POS                                        RBA_REG_AMU_UL(26)
#define RBA_REG_AMU_DCTLCH0_DIE_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_DCTLCH0_DINT (RW) */
#define RBA_REG_AMU_DCTLCH0_DINT_POS                                       RBA_REG_AMU_UL(27)
#define RBA_REG_AMU_DCTLCH0_DINT_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_DCTLCH0_WVC (WORZ) */
#define RBA_REG_AMU_DCTLCH0_WVC_POS                                        RBA_REG_AMU_UL(28)
#define RBA_REG_AMU_DCTLCH0_WVC_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_DCTLCH0_WVS (RW) */
#define RBA_REG_AMU_DCTLCH0_WVS_POS                                        RBA_REG_AMU_UL(29)
#define RBA_REG_AMU_DCTLCH0_WVS_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_DCTLCH0_STP (RW) */
#define RBA_REG_AMU_DCTLCH0_STP_POS                                        RBA_REG_AMU_UL(30)
#define RBA_REG_AMU_DCTLCH0_STP_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_DCTLCH0_SRT (RW) */
#define RBA_REG_AMU_DCTLCH0_SRT_POS                                        RBA_REG_AMU_UL(31)
#define RBA_REG_AMU_DCTLCH0_SRT_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG0_VSN (RW) */
#define RBA_REG_AMU_STCFG0_VSN_POS                                         RBA_REG_AMU_UL(1)
#define RBA_REG_AMU_STCFG0_VSN_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG0_VSO (RW) */
#define RBA_REG_AMU_STCFG0_VSO_POS                                         RBA_REG_AMU_UL(2)
#define RBA_REG_AMU_STCFG0_VSO_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG0_VOOE (RW) */
#define RBA_REG_AMU_STCFG0_VOOE_POS                                        RBA_REG_AMU_UL(3)
#define RBA_REG_AMU_STCFG0_VOOE_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG0_EON (RW) */
#define RBA_REG_AMU_STCFG0_EON_POS                                         RBA_REG_AMU_UL(4)
#define RBA_REG_AMU_STCFG0_EON_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG0_ASTOP (RW) */
#define RBA_REG_AMU_STCFG0_ASTOP_POS                                       RBA_REG_AMU_UL(5)
#define RBA_REG_AMU_STCFG0_ASTOP_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG0_NIE (RW) */
#define RBA_REG_AMU_STCFG0_NIE_POS                                         RBA_REG_AMU_UL(7)
#define RBA_REG_AMU_STCFG0_NIE_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG0_EIE (RW) */
#define RBA_REG_AMU_STCFG0_EIE_POS                                         RBA_REG_AMU_UL(8)
#define RBA_REG_AMU_STCFG0_EIE_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG0_OIE (RW) */
#define RBA_REG_AMU_STCFG0_OIE_POS                                         RBA_REG_AMU_UL(9)
#define RBA_REG_AMU_STCFG0_OIE_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG0_VIE (RW) */
#define RBA_REG_AMU_STCFG0_VIE_POS                                         RBA_REG_AMU_UL(10)
#define RBA_REG_AMU_STCFG0_VIE_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG0_DFA (RW) */
#define RBA_REG_AMU_STCFG0_DFA_POS                                         RBA_REG_AMU_UL(16)
#define RBA_REG_AMU_STCFG0_DFA_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG0_NINT (RW) */
#define RBA_REG_AMU_STCFG0_NINT_POS                                        RBA_REG_AMU_UL(23)
#define RBA_REG_AMU_STCFG0_NINT_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG0_EINT (RW) */
#define RBA_REG_AMU_STCFG0_EINT_POS                                        RBA_REG_AMU_UL(24)
#define RBA_REG_AMU_STCFG0_EINT_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG0_OINT (RW) */
#define RBA_REG_AMU_STCFG0_OINT_POS                                        RBA_REG_AMU_UL(25)
#define RBA_REG_AMU_STCFG0_OINT_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG0_VINT (RW) */
#define RBA_REG_AMU_STCFG0_VINT_POS                                        RBA_REG_AMU_UL(26)
#define RBA_REG_AMU_STCFG0_VINT_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG0_WDMA (WORZ) */
#define RBA_REG_AMU_STCFG0_WDMA_POS                                        RBA_REG_AMU_UL(27)
#define RBA_REG_AMU_STCFG0_WDMA_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG0_VWDS (RW) */
#define RBA_REG_AMU_STCFG0_VWDS_POS                                        RBA_REG_AMU_UL(28)
#define RBA_REG_AMU_STCFG0_VWDS_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG0_VSTP (RW) */
#define RBA_REG_AMU_STCFG0_VSTP_POS                                        RBA_REG_AMU_UL(29)
#define RBA_REG_AMU_STCFG0_VSTP_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG0_VSRT (RW) */
#define RBA_REG_AMU_STCFG0_VSRT_POS                                        RBA_REG_AMU_UL(30)
#define RBA_REG_AMU_STCFG0_VSRT_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG0_USRT (RW) */
#define RBA_REG_AMU_STCFG0_USRT_POS                                        RBA_REG_AMU_UL(31)
#define RBA_REG_AMU_STCFG0_USRT_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERR0S_FOV (RO) */
#define RBA_REG_AMU_ERR0S_FOV_POS                                          RBA_REG_AMU_UL(28)
#define RBA_REG_AMU_ERR0S_FOV_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERR0S_VOV (RO) */
#define RBA_REG_AMU_ERR0S_VOV_POS                                          RBA_REG_AMU_UL(29)
#define RBA_REG_AMU_ERR0S_VOV_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERR0S_REGCF (RO) */
#define RBA_REG_AMU_ERR0S_REGCF_POS                                        RBA_REG_AMU_UL(30)
#define RBA_REG_AMU_ERR0S_REGCF_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERR0S_ADER (RO) */
#define RBA_REG_AMU_ERR0S_ADER_POS                                         RBA_REG_AMU_UL(31)
#define RBA_REG_AMU_ERR0S_ADER_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERR0NS_FOV (RO) */
#define RBA_REG_AMU_ERR0NS_FOV_POS                                         RBA_REG_AMU_UL(28)
#define RBA_REG_AMU_ERR0NS_FOV_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERR0NS_VOV (RO) */
#define RBA_REG_AMU_ERR0NS_VOV_POS                                         RBA_REG_AMU_UL(29)
#define RBA_REG_AMU_ERR0NS_VOV_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERR0NS_REGCF (RO) */
#define RBA_REG_AMU_ERR0NS_REGCF_POS                                       RBA_REG_AMU_UL(30)
#define RBA_REG_AMU_ERR0NS_REGCF_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERR0NS_ADER (RO) */
#define RBA_REG_AMU_ERR0NS_ADER_POS                                        RBA_REG_AMU_UL(31)
#define RBA_REG_AMU_ERR0NS_ADER_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_DVHCH0_VOFF (RO) */
#define RBA_REG_AMU_DVHCH0_VOFF_POS                                        RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_DVHCH0_VOFF_LEN                                        RBA_REG_AMU_UL(14)

/* RBA_REG_AMU_VCH1_CADDR (RW) */
#define RBA_REG_AMU_VCH1_CADDR_POS                                         RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_VCH1_CADDR_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_VCH1_V16 (RW) */
#define RBA_REG_AMU_VCH1_V16_POS                                           RBA_REG_AMU_UL(1)
#define RBA_REG_AMU_VCH1_V16_LEN                                           RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_VCH1_P (RW) */
#define RBA_REG_AMU_VCH1_P_POS                                             RBA_REG_AMU_UL(2)
#define RBA_REG_AMU_VCH1_P_LEN                                             RBA_REG_AMU_UL(14)

/* RBA_REG_AMU_UCH1_P (RW) */
#define RBA_REG_AMU_UCH1_P_POS                                             RBA_REG_AMU_UL(2)
#define RBA_REG_AMU_UCH1_P_LEN                                             RBA_REG_AMU_UL(14)

/* RBA_REG_AMU_P1CH1_P (RW) */
#define RBA_REG_AMU_P1CH1_P_POS                                            RBA_REG_AMU_UL(2)
#define RBA_REG_AMU_P1CH1_P_LEN                                            RBA_REG_AMU_UL(14)

/* RBA_REG_AMU_P2CH1_P (RW) */
#define RBA_REG_AMU_P2CH1_P_POS                                            RBA_REG_AMU_UL(2)
#define RBA_REG_AMU_P2CH1_P_LEN                                            RBA_REG_AMU_UL(14)

/* RBA_REG_AMU_P3CH1_P3 (RW) */
#define RBA_REG_AMU_P3CH1_P3_POS                                           RBA_REG_AMU_UL(2)
#define RBA_REG_AMU_P3CH1_P3_LEN                                           RBA_REG_AMU_UL(14)

/* RBA_REG_AMU_P8CH1_P8 (RW) */
#define RBA_REG_AMU_P8CH1_P8_POS                                           RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P8CH1_P8_LEN                                           RBA_REG_AMU_UL(16)

/* RBA_REG_AMU_P6CH1_P6 (RW) */
#define RBA_REG_AMU_P6CH1_P6_POS                                           RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P6CH1_P6_LEN                                           RBA_REG_AMU_UL(16)

/* RBA_REG_AMU_NCH1_NCRS (RW) */
#define RBA_REG_AMU_NCH1_NCRS_POS                                          RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_NCH1_NCRS_LEN                                          RBA_REG_AMU_UL(16)

/* RBA_REG_AMU_P7CH1_P7 (RW) */
#define RBA_REG_AMU_P7CH1_P7_POS                                           RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P7CH1_P7_LEN                                           RBA_REG_AMU_UL(5)

/* RBA_REG_AMU_P4CH1_P (RW) */
#define RBA_REG_AMU_P4CH1_P_POS                                            RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P4CH1_P_LEN                                            RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_P5CH1_P (RW) */
#define RBA_REG_AMU_P5CH1_P_POS                                            RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P5CH1_P_LEN                                            RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_RESCH1_RESULT (RW) */
#define RBA_REG_AMU_RESCH1_RESULT_POS                                      RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_RESCH1_RESULT_LEN                                      RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_V32_1_V32 (RW) */
#define RBA_REG_AMU_V32_1_V32_POS                                          RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_V32_1_V32_LEN                                          RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_V64L_1_V64 (RW) */
#define RBA_REG_AMU_V64L_1_V64_POS                                         RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_V64L_1_V64_LEN                                         RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_V64M_1_V64 (RW) */
#define RBA_REG_AMU_V64M_1_V64_POS                                         RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_V64M_1_V64_LEN                                         RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_DSACH1_SADDR (RW) */
#define RBA_REG_AMU_DSACH1_SADDR_POS                                       RBA_REG_AMU_UL(3)
#define RBA_REG_AMU_DSACH1_SADDR_LEN                                       RBA_REG_AMU_UL(29)

/* RBA_REG_AMU_DDACH1_CADDR (RW) */
#define RBA_REG_AMU_DDACH1_CADDR_POS                                       RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_DDACH1_CADDR_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_DDACH1_DADDR (RW) */
#define RBA_REG_AMU_DDACH1_DADDR_POS                                       RBA_REG_AMU_UL(3)
#define RBA_REG_AMU_DDACH1_DADDR_LEN                                       RBA_REG_AMU_UL(13)

/* RBA_REG_AMU_DCNTCH1_COUNT (RW) */
#define RBA_REG_AMU_DCNTCH1_COUNT_POS                                      RBA_REG_AMU_UL(3)
#define RBA_REG_AMU_DCNTCH1_COUNT_LEN                                      RBA_REG_AMU_UL(13)

/* RBA_REG_AMU_DCTLCH1_MAX (RW) */
#define RBA_REG_AMU_DCTLCH1_MAX_POS                                        RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_DCTLCH1_MAX_LEN                                        RBA_REG_AMU_UL(8)

/* RBA_REG_AMU_DCTLCH1_MIN (RW) */
#define RBA_REG_AMU_DCTLCH1_MIN_POS                                        RBA_REG_AMU_UL(8)
#define RBA_REG_AMU_DCTLCH1_MIN_LEN                                        RBA_REG_AMU_UL(8)

/* RBA_REG_AMU_DCTLCH1_AP (RW) */
#define RBA_REG_AMU_DCTLCH1_AP_POS                                         RBA_REG_AMU_UL(16)
#define RBA_REG_AMU_DCTLCH1_AP_LEN                                         RBA_REG_AMU_UL(8)

/* RBA_REG_AMU_DCTLCH1_DFA (RW) */
#define RBA_REG_AMU_DCTLCH1_DFA_POS                                        RBA_REG_AMU_UL(24)
#define RBA_REG_AMU_DCTLCH1_DFA_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_DCTLCH1_SKIP (RW) */
#define RBA_REG_AMU_DCTLCH1_SKIP_POS                                       RBA_REG_AMU_UL(25)
#define RBA_REG_AMU_DCTLCH1_SKIP_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_DCTLCH1_DIE (RW) */
#define RBA_REG_AMU_DCTLCH1_DIE_POS                                        RBA_REG_AMU_UL(26)
#define RBA_REG_AMU_DCTLCH1_DIE_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_DCTLCH1_DINT (RW) */
#define RBA_REG_AMU_DCTLCH1_DINT_POS                                       RBA_REG_AMU_UL(27)
#define RBA_REG_AMU_DCTLCH1_DINT_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_DCTLCH1_WVC (WORZ) */
#define RBA_REG_AMU_DCTLCH1_WVC_POS                                        RBA_REG_AMU_UL(28)
#define RBA_REG_AMU_DCTLCH1_WVC_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_DCTLCH1_WVS (RW) */
#define RBA_REG_AMU_DCTLCH1_WVS_POS                                        RBA_REG_AMU_UL(29)
#define RBA_REG_AMU_DCTLCH1_WVS_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_DCTLCH1_STP (RW) */
#define RBA_REG_AMU_DCTLCH1_STP_POS                                        RBA_REG_AMU_UL(30)
#define RBA_REG_AMU_DCTLCH1_STP_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_DCTLCH1_SRT (RW) */
#define RBA_REG_AMU_DCTLCH1_SRT_POS                                        RBA_REG_AMU_UL(31)
#define RBA_REG_AMU_DCTLCH1_SRT_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG1_VSN (RW) */
#define RBA_REG_AMU_STCFG1_VSN_POS                                         RBA_REG_AMU_UL(1)
#define RBA_REG_AMU_STCFG1_VSN_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG1_VSO (RW) */
#define RBA_REG_AMU_STCFG1_VSO_POS                                         RBA_REG_AMU_UL(2)
#define RBA_REG_AMU_STCFG1_VSO_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG1_VOOE (RW) */
#define RBA_REG_AMU_STCFG1_VOOE_POS                                        RBA_REG_AMU_UL(3)
#define RBA_REG_AMU_STCFG1_VOOE_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG1_EON (RW) */
#define RBA_REG_AMU_STCFG1_EON_POS                                         RBA_REG_AMU_UL(4)
#define RBA_REG_AMU_STCFG1_EON_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG1_ASTOP (RW) */
#define RBA_REG_AMU_STCFG1_ASTOP_POS                                       RBA_REG_AMU_UL(5)
#define RBA_REG_AMU_STCFG1_ASTOP_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG1_NIE (RW) */
#define RBA_REG_AMU_STCFG1_NIE_POS                                         RBA_REG_AMU_UL(7)
#define RBA_REG_AMU_STCFG1_NIE_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG1_EIE (RW) */
#define RBA_REG_AMU_STCFG1_EIE_POS                                         RBA_REG_AMU_UL(8)
#define RBA_REG_AMU_STCFG1_EIE_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG1_OIE (RW) */
#define RBA_REG_AMU_STCFG1_OIE_POS                                         RBA_REG_AMU_UL(9)
#define RBA_REG_AMU_STCFG1_OIE_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG1_VIE (RW) */
#define RBA_REG_AMU_STCFG1_VIE_POS                                         RBA_REG_AMU_UL(10)
#define RBA_REG_AMU_STCFG1_VIE_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG1_DFA (RW) */
#define RBA_REG_AMU_STCFG1_DFA_POS                                         RBA_REG_AMU_UL(16)
#define RBA_REG_AMU_STCFG1_DFA_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG1_NINT (RW) */
#define RBA_REG_AMU_STCFG1_NINT_POS                                        RBA_REG_AMU_UL(23)
#define RBA_REG_AMU_STCFG1_NINT_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG1_EINT (RW) */
#define RBA_REG_AMU_STCFG1_EINT_POS                                        RBA_REG_AMU_UL(24)
#define RBA_REG_AMU_STCFG1_EINT_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG1_OINT (RW) */
#define RBA_REG_AMU_STCFG1_OINT_POS                                        RBA_REG_AMU_UL(25)
#define RBA_REG_AMU_STCFG1_OINT_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG1_VINT (RW) */
#define RBA_REG_AMU_STCFG1_VINT_POS                                        RBA_REG_AMU_UL(26)
#define RBA_REG_AMU_STCFG1_VINT_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG1_WDMA (WORZ) */
#define RBA_REG_AMU_STCFG1_WDMA_POS                                        RBA_REG_AMU_UL(27)
#define RBA_REG_AMU_STCFG1_WDMA_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG1_VWDS(RW) */
#define RBA_REG_AMU_STCFG1_VWDS_POS                                        RBA_REG_AMU_UL(28)
#define RBA_REG_AMU_STCFG1_VWDS_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG1_VSTP (RW) */
#define RBA_REG_AMU_STCFG1_VSTP_POS                                        RBA_REG_AMU_UL(29)
#define RBA_REG_AMU_STCFG1_VSTP_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG1_VSRT (RW) */
#define RBA_REG_AMU_STCFG1_VSRT_POS                                        RBA_REG_AMU_UL(30)
#define RBA_REG_AMU_STCFG1_VSRT_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_STCFG1_USRT (RW) */
#define RBA_REG_AMU_STCFG1_USRT_POS                                        RBA_REG_AMU_UL(31)
#define RBA_REG_AMU_STCFG1_USRT_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERR1S_FOV (RO) */
#define RBA_REG_AMU_ERR1S_FOV_POS                                          RBA_REG_AMU_UL(28)
#define RBA_REG_AMU_ERR1S_FOV_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERR1S_VOV (RO) */
#define RBA_REG_AMU_ERR1S_VOV_POS                                          RBA_REG_AMU_UL(29)
#define RBA_REG_AMU_ERR1S_VOV_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERR1S_REGCF (RO) */
#define RBA_REG_AMU_ERR1S_REGCF_POS                                        RBA_REG_AMU_UL(30)
#define RBA_REG_AMU_ERR1S_REGCF_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERR1S_ADER (RO) */
#define RBA_REG_AMU_ERR1S_ADER_POS                                         RBA_REG_AMU_UL(31)
#define RBA_REG_AMU_ERR1S_ADER_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERR1NS_FOV (RO) */
#define RBA_REG_AMU_ERR1NS_FOV_POS                                         RBA_REG_AMU_UL(28)
#define RBA_REG_AMU_ERR1NS_FOV_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERR1NS_VOV (RO) */
#define RBA_REG_AMU_ERR1NS_VOV_POS                                         RBA_REG_AMU_UL(29)
#define RBA_REG_AMU_ERR1NS_VOV_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERR1NS_REGCF (RO) */
#define RBA_REG_AMU_ERR1NS_REGCF_POS                                       RBA_REG_AMU_UL(30)
#define RBA_REG_AMU_ERR1NS_REGCF_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERR1NS_ADER (RO) */
#define RBA_REG_AMU_ERR1NS_ADER_POS                                        RBA_REG_AMU_UL(31)
#define RBA_REG_AMU_ERR1NS_ADER_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_DVHCH1_VOFF (RO) */
#define RBA_REG_AMU_DVHCH1_VOFF_POS                                        RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_DVHCH1_VOFF_LEN                                        RBA_REG_AMU_UL(14)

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
