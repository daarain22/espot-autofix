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

#ifndef RBA_AMU_ST_DEV3PLUS_C1_H
#define RBA_AMU_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_AMU2_UL(x) x##UL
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
    volatile uint32 IDVCH;                                           //[0xFC0E0000] : AMU ID and Version Channel n Register
    volatile uint32 RESERVED[2];                                     //[0xFC0E0004...0xFC0E000B] : reserved space
    volatile uint32 NCH;                                             //[0xFC0E000C] : AMU N crossing Channel n Register
    volatile const float32* P1PTRCH;                                 //[0xFC0E0010] : AMU P1 Pointer Channel n Register
    volatile const float32* P2PTRCH;                                 //[0xFC0E0014] : AMU P2 Pointer Channel n Register
    volatile const float32* P3PTRCH;                                 //[0xFC0E0018] : AMU P3 Pointer Channel n Register
    volatile float32 P4CH;                                           //[0xFC0E001C] : AMU P4 Channel n Register
    volatile float32 P5CH;                                           //[0xFC0E0020] : AMU P5 Channel n Register
    volatile uint32 P6CH;                                            //[0xFC0E0024] : AMU P6 Channel n Register
    volatile uint32 P7CH;                                            //[0xFC0E0028] : AMU P7 Channel n Register
    volatile uint32 P8CH;                                            //[0xFC0E002C] : AMU P8 Channel n Register
    volatile uint32 P9MCH;                                           //[0xFC0E0030] : AMU P9M Channel n Register
    volatile uint32 P9LCH;                                           //[0xFC0E0034] : AMU P9L Channel n Register
    volatile const float32* VPTRCH;                                  //[0xFC0E0038] : AMU V Pointer Channel n Register
    volatile const float32* LPTRCH;                                  //[0xFC0E003C] : AMU L Pointer Channel n Register
    volatile const float32* UPTRCH;                                  //[0xFC0E0040] : AMU U Pointer Channel n Register
    volatile uint32 DSACH;                                           //[0xFC0E0044] : AMU DMA Source Address Channel n Register
    volatile uint32 DDACH;                                           //[0xFC0E0048] : AMU DMA Destination Address Channel n Register
    volatile uint32 DCNTCH;                                          //[0xFC0E004C] : AMU DMA Transfer Count Channel n Register
    volatile uint32 DCKSCH;                                          //[0xFC0E0050] : AMU DMA Checksum Channel n Register
    volatile uint32 DCCRCH;                                          //[0xFC0E0054] : AMU DMA Control & Configuration Channel n Register
    volatile uint32 CCR1CH;                                          //[0xFC0E0058] : AMU Control & Configuration 1 Channel n Register
    volatile uint32 CCR2CH;                                          //[0xFC0E005C] : AMU Control & Configuration 2 Channel n Register
    volatile uint32 RESERVED1[8];                                    //[0xFC0E0060...0xFC0E007F] : reserved space
    volatile uint32 RES64MCH;                                        //[0xFC0E0080] : AMU RES64M Channel n Register
    volatile uint32 RES64LCH;                                        //[0xFC0E0084] : AMU RES64L Channel n Register
    volatile uint32 SEIRCH;                                          //[0xFC0E0088] : AMU Status, Error & Interrupt Channel n Register
    volatile uint32 ACKSCH;                                          //[0xFC0E008C] : AMU Actual Checksum Channel n Register
    volatile float32 RES32CH;                                        //[0xFC0E0090] : AMU RES32 Channel n Register
    volatile uint32 ASEIRCH;                                         //[0xFC0E0094] : Aliased Copy of AMU Status, Error & Interrupt Channel n Register
    volatile uint32 AACKSCH;                                         //[0xFC0E0098] : Aliased copy of AMU Actual Checksum Channel n Register
    volatile uint32 RESERVED2[1];                                    //[0xFC0E009C...0xFC0E009F] : reserved space
    volatile uint32 Y64MCH;                                          //[0xFC0E00A0] : AMU Y64M Channel n Register
    volatile uint32 Y64LCH;                                          //[0xFC0E00A4] : AMU Y64L Channel n Register
    volatile uint32 AP8CH;                                           //[0xFC0E00A8] : AMU P8 Channel n Register
    volatile uint32 SEINCCH;                                         //[0xFC0E00AC] : AMU Status, Error & Interrupt No Clear Channel n Register
    volatile float32 Y32CH;                                          //[0xFC0E00B0] : AMU Y32 Channel n Register
    volatile uint32 RESERVED3[19];
} rba_Reg_AMU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_AMU_tst AMU0             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_AMU_tst AMU1             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_AMU_tst AMU[2]           RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_AMU2_IDVCH0_VER (RO) */
#define RBA_REG_AMU2_IDVCH0_VER_POS                                        RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_IDVCH0_VER_LEN                                        RBA_REG_AMU2_UL(4)

/* RBA_REG_AMU2_IDVCH0_CH (RO) */
#define RBA_REG_AMU2_IDVCH0_CH_POS                                         RBA_REG_AMU2_UL(16)
#define RBA_REG_AMU2_IDVCH0_CH_LEN                                         RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_NCH0_NCRS (RW) */
#define RBA_REG_AMU2_NCH0_NCRS_POS                                         RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_NCH0_NCRS_LEN                                         RBA_REG_AMU2_UL(16)

/* RBA_REG_AMU2_NCH0_NMSK (RW) */
#define RBA_REG_AMU2_NCH0_NMSK_POS                                         RBA_REG_AMU2_UL(16)
#define RBA_REG_AMU2_NCH0_NMSK_LEN                                         RBA_REG_AMU2_UL(16)

/* RBA_REG_AMU2_P1PTRCH0_PTR (RW) */
#define RBA_REG_AMU2_P1PTRCH0_PTR_POS                                      RBA_REG_AMU2_UL(2)
#define RBA_REG_AMU2_P1PTRCH0_PTR_LEN                                      RBA_REG_AMU2_UL(13)

/* RBA_REG_AMU2_P2PTRCH0_PTR (RW) */
#define RBA_REG_AMU2_P2PTRCH0_PTR_POS                                      RBA_REG_AMU2_UL(2)
#define RBA_REG_AMU2_P2PTRCH0_PTR_LEN                                      RBA_REG_AMU2_UL(13)

/* RBA_REG_AMU2_P3PTRCH0_PTR (RO) */
#define RBA_REG_AMU2_P3PTRCH0_PTR_POS                                      RBA_REG_AMU2_UL(2)
#define RBA_REG_AMU2_P3PTRCH0_PTR_LEN                                      RBA_REG_AMU2_UL(30)

/* RBA_REG_AMU2_P4CH0_IEEE32 (RW) */
#define RBA_REG_AMU2_P4CH0_IEEE32_POS                                      RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_P4CH0_IEEE32_LEN                                      RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_P5CH0_IEEE32 (RW) */
#define RBA_REG_AMU2_P5CH0_IEEE32_POS                                      RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_P5CH0_IEEE32_LEN                                      RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_P6CH0_UINT (RW) */
#define RBA_REG_AMU2_P6CH0_UINT_POS                                        RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_P6CH0_UINT_LEN                                        RBA_REG_AMU2_UL(16)

/* RBA_REG_AMU2_P7CH0_UINT (RW) */
#define RBA_REG_AMU2_P7CH0_UINT_POS                                        RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_P7CH0_UINT_LEN                                        RBA_REG_AMU2_UL(5)

/* RBA_REG_AMU2_P8CH0_UINT (RW) */
#define RBA_REG_AMU2_P8CH0_UINT_POS                                        RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_P8CH0_UINT_LEN                                        RBA_REG_AMU2_UL(16)

/* RBA_REG_AMU2_P8CH0_THRHC (RW) */
#define RBA_REG_AMU2_P8CH0_THRHC_POS                                       RBA_REG_AMU2_UL(16)
#define RBA_REG_AMU2_P8CH0_THRHC_LEN                                       RBA_REG_AMU2_UL(16)

/* RBA_REG_AMU2_P9MCH0_IEEE64 (RW) */
#define RBA_REG_AMU2_P9MCH0_IEEE64_POS                                     RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_P9MCH0_IEEE64_LEN                                     RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_P9LCH0_IEEE64 (RW) */
#define RBA_REG_AMU2_P9LCH0_IEEE64_POS                                     RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_P9LCH0_IEEE64_LEN                                     RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_VPTRCH0_PTR (RO) */
#define RBA_REG_AMU2_VPTRCH0_PTR_POS                                       RBA_REG_AMU2_UL(2)
#define RBA_REG_AMU2_VPTRCH0_PTR_LEN                                       RBA_REG_AMU2_UL(30)

/* RBA_REG_AMU2_LPTRCH0_PTR (RW) */
#define RBA_REG_AMU2_LPTRCH0_PTR_POS                                       RBA_REG_AMU2_UL(2)
#define RBA_REG_AMU2_LPTRCH0_PTR_LEN                                       RBA_REG_AMU2_UL(13)

/* RBA_REG_AMU2_UPTRCH0_PTR (RW) */
#define RBA_REG_AMU2_UPTRCH0_PTR_POS                                       RBA_REG_AMU2_UL(2)
#define RBA_REG_AMU2_UPTRCH0_PTR_LEN                                       RBA_REG_AMU2_UL(13)

/* RBA_REG_AMU2_DSACH0_PTR (RW) */
#define RBA_REG_AMU2_DSACH0_PTR_POS                                        RBA_REG_AMU2_UL(3)
#define RBA_REG_AMU2_DSACH0_PTR_LEN                                        RBA_REG_AMU2_UL(29)

/* RBA_REG_AMU2_DDACH0_PTR (RW) */
#define RBA_REG_AMU2_DDACH0_PTR_POS                                        RBA_REG_AMU2_UL(3)
#define RBA_REG_AMU2_DDACH0_PTR_LEN                                        RBA_REG_AMU2_UL(12)

/* RBA_REG_AMU2_DCNTCH0_BCNT (RW) */
#define RBA_REG_AMU2_DCNTCH0_BCNT_POS                                      RBA_REG_AMU2_UL(3)
#define RBA_REG_AMU2_DCNTCH0_BCNT_LEN                                      RBA_REG_AMU2_UL(13)

/* RBA_REG_AMU2_DCNTCH0_THRHC (RW) */
#define RBA_REG_AMU2_DCNTCH0_THRHC_POS                                     RBA_REG_AMU2_UL(21)
#define RBA_REG_AMU2_DCNTCH0_THRHC_LEN                                     RBA_REG_AMU2_UL(11)

/* RBA_REG_AMU2_DCKSCH0_UINT (RW) */
#define RBA_REG_AMU2_DCKSCH0_UINT_POS                                      RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_DCKSCH0_UINT_LEN                                      RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_DCCRCH0_SRT (RW) */
#define RBA_REG_AMU2_DCCRCH0_SRT_POS                                       RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_DCCRCH0_SRT_LEN                                       RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH0_FARZ (RW) */
#define RBA_REG_AMU2_DCCRCH0_FARZ_POS                                      RBA_REG_AMU2_UL(1)
#define RBA_REG_AMU2_DCCRCH0_FARZ_LEN                                      RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH0_RSM (RW) */
#define RBA_REG_AMU2_DCCRCH0_RSM_POS                                       RBA_REG_AMU2_UL(3)
#define RBA_REG_AMU2_DCCRCH0_RSM_LEN                                       RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH0_WFS1D (RW) */
#define RBA_REG_AMU2_DCCRCH0_WFS1D_POS                                     RBA_REG_AMU2_UL(4)
#define RBA_REG_AMU2_DCCRCH0_WFS1D_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH0_WFS23D (RW) */
#define RBA_REG_AMU2_DCCRCH0_WFS23D_POS                                    RBA_REG_AMU2_UL(5)
#define RBA_REG_AMU2_DCCRCH0_WFS23D_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH0_WFDNI (RW) */
#define RBA_REG_AMU2_DCCRCH0_WFDNI_POS                                     RBA_REG_AMU2_UL(6)
#define RBA_REG_AMU2_DCCRCH0_WFDNI_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH0_DEICFG (RW) */
#define RBA_REG_AMU2_DCCRCH0_DEICFG_POS                                    RBA_REG_AMU2_UL(7)
#define RBA_REG_AMU2_DCCRCH0_DEICFG_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH0_STP (RW) */
#define RBA_REG_AMU2_DCCRCH0_STP_POS                                       RBA_REG_AMU2_UL(8)
#define RBA_REG_AMU2_DCCRCH0_STP_LEN                                       RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH0_DSAS (RW) */
#define RBA_REG_AMU2_DCCRCH0_DSAS_POS                                      RBA_REG_AMU2_UL(9)
#define RBA_REG_AMU2_DCCRCH0_DSAS_LEN                                      RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH0_EHP (RW) */
#define RBA_REG_AMU2_DCCRCH0_EHP_POS                                       RBA_REG_AMU2_UL(10)
#define RBA_REG_AMU2_DCCRCH0_EHP_LEN                                       RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH0_STMV16 (RW) */
#define RBA_REG_AMU2_DCCRCH0_STMV16_POS                                    RBA_REG_AMU2_UL(11)
#define RBA_REG_AMU2_DCCRCH0_STMV16_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH0_STMV32 (RW) */
#define RBA_REG_AMU2_DCCRCH0_STMV32_POS                                    RBA_REG_AMU2_UL(12)
#define RBA_REG_AMU2_DCCRCH0_STMV32_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH0_STMP3 (RW) */
#define RBA_REG_AMU2_DCCRCH0_STMP3_POS                                     RBA_REG_AMU2_UL(13)
#define RBA_REG_AMU2_DCCRCH0_STMP3_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH0_DECC (RW) */
#define RBA_REG_AMU2_DCCRCH0_DECC_POS                                      RBA_REG_AMU2_UL(14)
#define RBA_REG_AMU2_DCCRCH0_DECC_LEN                                      RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH0_CADS (WORZ) */
#define RBA_REG_AMU2_DCCRCH0_CADS_POS                                      RBA_REG_AMU2_UL(15)
#define RBA_REG_AMU2_DCCRCH0_CADS_LEN                                      RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH0_ECRC (RW) */
#define RBA_REG_AMU2_DCCRCH0_ECRC_POS                                      RBA_REG_AMU2_UL(16)
#define RBA_REG_AMU2_DCCRCH0_ECRC_LEN                                      RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH0_HCRCE (RW) */
#define RBA_REG_AMU2_DCCRCH0_HCRCE_POS                                     RBA_REG_AMU2_UL(17)
#define RBA_REG_AMU2_DCCRCH0_HCRCE_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH0_DARU (RW) */
#define RBA_REG_AMU2_DCCRCH0_DARU_POS                                      RBA_REG_AMU2_UL(18)
#define RBA_REG_AMU2_DCCRCH0_DARU_LEN                                      RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_DCCRCH0_SARU (RW) */
#define RBA_REG_AMU2_DCCRCH0_SARU_POS                                      RBA_REG_AMU2_UL(20)
#define RBA_REG_AMU2_DCCRCH0_SARU_LEN                                      RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_DCCRCH0_ADICFG (RW) */
#define RBA_REG_AMU2_DCCRCH0_ADICFG_POS                                    RBA_REG_AMU2_UL(22)
#define RBA_REG_AMU2_DCCRCH0_ADICFG_LEN                                    RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_DCCRCH0_MAXSP (RW) */
#define RBA_REG_AMU2_DCCRCH0_MAXSP_POS                                     RBA_REG_AMU2_UL(24)
#define RBA_REG_AMU2_DCCRCH0_MAXSP_LEN                                     RBA_REG_AMU2_UL(3)

/* RBA_REG_AMU2_DCCRCH0_SRTSP (RW) */
#define RBA_REG_AMU2_DCCRCH0_SRTSP_POS                                     RBA_REG_AMU2_UL(28)
#define RBA_REG_AMU2_DCCRCH0_SRTSP_LEN                                     RBA_REG_AMU2_UL(3)

/* RBA_REG_AMU2_CCR1CH0_CMEXP (RW) */
#define RBA_REG_AMU2_CCR1CH0_CMEXP_POS                                     RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_CCR1CH0_CMEXP_LEN                                     RBA_REG_AMU2_UL(7)

/* RBA_REG_AMU2_CCR1CH0_VFH (RW) */
#define RBA_REG_AMU2_CCR1CH0_VFH_POS                                       RBA_REG_AMU2_UL(7)
#define RBA_REG_AMU2_CCR1CH0_VFH_LEN                                       RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR1CH0_V16 (RW) */
#define RBA_REG_AMU2_CCR1CH0_V16_POS                                       RBA_REG_AMU2_UL(8)
#define RBA_REG_AMU2_CCR1CH0_V16_LEN                                       RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR1CH0_ESTZC (RW) */
#define RBA_REG_AMU2_CCR1CH0_ESTZC_POS                                     RBA_REG_AMU2_UL(11)
#define RBA_REG_AMU2_CCR1CH0_ESTZC_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR1CH0_SETZ (RW) */
#define RBA_REG_AMU2_CCR1CH0_SETZ_POS                                      RBA_REG_AMU2_UL(12)
#define RBA_REG_AMU2_CCR1CH0_SETZ_LEN                                      RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR1CH0_DDSL (RW) */
#define RBA_REG_AMU2_CCR1CH0_DDSL_POS                                      RBA_REG_AMU2_UL(13)
#define RBA_REG_AMU2_CCR1CH0_DDSL_LEN                                      RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR1CH0_EECC (RW) */
#define RBA_REG_AMU2_CCR1CH0_EECC_POS                                      RBA_REG_AMU2_UL(14)
#define RBA_REG_AMU2_CCR1CH0_EECC_LEN                                      RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR1CH0_BPRI (RW) */
#define RBA_REG_AMU2_CCR1CH0_BPRI_POS                                      RBA_REG_AMU2_UL(15)
#define RBA_REG_AMU2_CCR1CH0_BPRI_LEN                                      RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR1CH0_DNICFG (RW) */
#define RBA_REG_AMU2_CCR1CH0_DNICFG_POS                                    RBA_REG_AMU2_UL(16)
#define RBA_REG_AMU2_CCR1CH0_DNICFG_LEN                                    RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_CCR1CH0_NCICFG (RW) */
#define RBA_REG_AMU2_CCR1CH0_NCICFG_POS                                    RBA_REG_AMU2_UL(18)
#define RBA_REG_AMU2_CCR1CH0_NCICFG_LEN                                    RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_CCR1CH0_OVICFG (RW) */
#define RBA_REG_AMU2_CCR1CH0_OVICFG_POS                                    RBA_REG_AMU2_UL(20)
#define RBA_REG_AMU2_CCR1CH0_OVICFG_LEN                                    RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_CCR1CH0_AEICFG (RW) */
#define RBA_REG_AMU2_CCR1CH0_AEICFG_POS                                    RBA_REG_AMU2_UL(22)
#define RBA_REG_AMU2_CCR1CH0_AEICFG_LEN                                    RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_CCR1CH0_MAXSP (RW) */
#define RBA_REG_AMU2_CCR1CH0_MAXSP_POS                                     RBA_REG_AMU2_UL(24)
#define RBA_REG_AMU2_CCR1CH0_MAXSP_LEN                                     RBA_REG_AMU2_UL(3)

/* RBA_REG_AMU2_CCR1CH0_SRTSP (RW) */
#define RBA_REG_AMU2_CCR1CH0_SRTSP_POS                                     RBA_REG_AMU2_UL(28)
#define RBA_REG_AMU2_CCR1CH0_SRTSP_LEN                                     RBA_REG_AMU2_UL(3)

/* RBA_REG_AMU2_CCR2CH0_S1SRT (RW) */
#define RBA_REG_AMU2_CCR2CH0_S1SRT_POS                                     RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_CCR2CH0_S1SRT_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH0_S23SRT (RW) */
#define RBA_REG_AMU2_CCR2CH0_S23SRT_POS                                    RBA_REG_AMU2_UL(1)
#define RBA_REG_AMU2_CCR2CH0_S23SRT_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH0_S23RSM (RW) */
#define RBA_REG_AMU2_CCR2CH0_S23RSM_POS                                    RBA_REG_AMU2_UL(3)
#define RBA_REG_AMU2_CCR2CH0_S23RSM_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH0_WFDS1 (RW) */
#define RBA_REG_AMU2_CCR2CH0_WFDS1_POS                                     RBA_REG_AMU2_UL(4)
#define RBA_REG_AMU2_CCR2CH0_WFDS1_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH0_WFDS23 (RW) */
#define RBA_REG_AMU2_CCR2CH0_WFDS23_POS                                    RBA_REG_AMU2_UL(5)
#define RBA_REG_AMU2_CCR2CH0_WFDS23_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH0_WFSS23 (RW) */
#define RBA_REG_AMU2_CCR2CH0_WFSS23_POS                                    RBA_REG_AMU2_UL(6)
#define RBA_REG_AMU2_CCR2CH0_WFSS23_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH0_S23STP (RW) */
#define RBA_REG_AMU2_CCR2CH0_S23STP_POS                                    RBA_REG_AMU2_UL(8)
#define RBA_REG_AMU2_CCR2CH0_S23STP_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH0_CSXXS (WORZ) */
#define RBA_REG_AMU2_CCR2CH0_CSXXS_POS                                     RBA_REG_AMU2_UL(15)
#define RBA_REG_AMU2_CCR2CH0_CSXXS_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH0_SNCRS (RW) */
#define RBA_REG_AMU2_CCR2CH0_SNCRS_POS                                     RBA_REG_AMU2_UL(16)
#define RBA_REG_AMU2_CCR2CH0_SNCRS_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH0_ENCRS (RW) */
#define RBA_REG_AMU2_CCR2CH0_ENCRS_POS                                     RBA_REG_AMU2_UL(17)
#define RBA_REG_AMU2_CCR2CH0_ENCRS_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH0_ADCCR31 (RW) */
#define RBA_REG_AMU2_CCR2CH0_ADCCR31_POS                                   RBA_REG_AMU2_UL(19)
#define RBA_REG_AMU2_CCR2CH0_ADCCR31_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH0_ADCCR27 (RW) */
#define RBA_REG_AMU2_CCR2CH0_ADCCR27_POS                                   RBA_REG_AMU2_UL(20)
#define RBA_REG_AMU2_CCR2CH0_ADCCR27_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH0_ADCCR26 (RW) */
#define RBA_REG_AMU2_CCR2CH0_ADCCR26_POS                                   RBA_REG_AMU2_UL(21)
#define RBA_REG_AMU2_CCR2CH0_ADCCR26_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH0_ADCCR25 (RW) */
#define RBA_REG_AMU2_CCR2CH0_ADCCR25_POS                                   RBA_REG_AMU2_UL(22)
#define RBA_REG_AMU2_CCR2CH0_ADCCR25_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH0_ADCCR20 (RW) */
#define RBA_REG_AMU2_CCR2CH0_ADCCR20_POS                                   RBA_REG_AMU2_UL(27)
#define RBA_REG_AMU2_CCR2CH0_ADCCR20_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH0_ADCCR19 (RW) */
#define RBA_REG_AMU2_CCR2CH0_ADCCR19_POS                                   RBA_REG_AMU2_UL(28)
#define RBA_REG_AMU2_CCR2CH0_ADCCR19_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH0_ADCCR18 (RW) */
#define RBA_REG_AMU2_CCR2CH0_ADCCR18_POS                                   RBA_REG_AMU2_UL(29)
#define RBA_REG_AMU2_CCR2CH0_ADCCR18_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH0_ADCCRE (WORZ) */
#define RBA_REG_AMU2_CCR2CH0_ADCCRE_POS                                    RBA_REG_AMU2_UL(30)
#define RBA_REG_AMU2_CCR2CH0_ADCCRE_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_RES64MCH0_IEEE64 (RO) */
#define RBA_REG_AMU2_RES64MCH0_IEEE64_POS                                  RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_RES64MCH0_IEEE64_LEN                                  RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_RES64LCH0_IEEE64 (RO) */
#define RBA_REG_AMU2_RES64LCH0_IEEE64_POS                                  RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_RES64LCH0_IEEE64_LEN                                  RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_SEIRCH0_DNIRQ (W1C) */
#define RBA_REG_AMU2_SEIRCH0_DNIRQ_POS                                     RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_SEIRCH0_DNIRQ_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH0_NCIRQ (W1C) */
#define RBA_REG_AMU2_SEIRCH0_NCIRQ_POS                                     RBA_REG_AMU2_UL(1)
#define RBA_REG_AMU2_SEIRCH0_NCIRQ_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH0_OVIRQ (W1C) */
#define RBA_REG_AMU2_SEIRCH0_OVIRQ_POS                                     RBA_REG_AMU2_UL(2)
#define RBA_REG_AMU2_SEIRCH0_OVIRQ_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH0_AEIRQ (W1C) */
#define RBA_REG_AMU2_SEIRCH0_AEIRQ_POS                                     RBA_REG_AMU2_UL(3)
#define RBA_REG_AMU2_SEIRCH0_AEIRQ_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH0_ADIRQ (W1C) */
#define RBA_REG_AMU2_SEIRCH0_ADIRQ_POS                                     RBA_REG_AMU2_UL(4)
#define RBA_REG_AMU2_SEIRCH0_ADIRQ_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH0_DEIRQ (W1C) */
#define RBA_REG_AMU2_SEIRCH0_DEIRQ_POS                                     RBA_REG_AMU2_UL(5)
#define RBA_REG_AMU2_SEIRCH0_DEIRQ_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH0_RGCERR (RO) */
#define RBA_REG_AMU2_SEIRCH0_RGCERR_POS                                    RBA_REG_AMU2_UL(7)
#define RBA_REG_AMU2_SEIRCH0_RGCERR_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH0_ECCERR (RO) */
#define RBA_REG_AMU2_SEIRCH0_ECCERR_POS                                    RBA_REG_AMU2_UL(8)
#define RBA_REG_AMU2_SEIRCH0_ECCERR_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH0_CKSERR (RO) */
#define RBA_REG_AMU2_SEIRCH0_CKSERR_POS                                    RBA_REG_AMU2_UL(9)
#define RBA_REG_AMU2_SEIRCH0_CKSERR_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH0_ADMERR (RO) */
#define RBA_REG_AMU2_SEIRCH0_ADMERR_POS                                    RBA_REG_AMU2_UL(10)
#define RBA_REG_AMU2_SEIRCH0_ADMERR_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH0_IDVERR (RO) */
#define RBA_REG_AMU2_SEIRCH0_IDVERR_POS                                    RBA_REG_AMU2_UL(11)
#define RBA_REG_AMU2_SEIRCH0_IDVERR_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH0_S1AFLT (RO) */
#define RBA_REG_AMU2_SEIRCH0_S1AFLT_POS                                    RBA_REG_AMU2_UL(12)
#define RBA_REG_AMU2_SEIRCH0_S1AFLT_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH0_S23AFLT (RO) */
#define RBA_REG_AMU2_SEIRCH0_S23AFLT_POS                                   RBA_REG_AMU2_UL(13)
#define RBA_REG_AMU2_SEIRCH0_S23AFLT_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH0_ZCAFLT (RO) */
#define RBA_REG_AMU2_SEIRCH0_ZCAFLT_POS                                    RBA_REG_AMU2_UL(14)
#define RBA_REG_AMU2_SEIRCH0_ZCAFLT_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH0_YCAFLT (RO) */
#define RBA_REG_AMU2_SEIRCH0_YCAFLT_POS                                    RBA_REG_AMU2_UL(15)
#define RBA_REG_AMU2_SEIRCH0_YCAFLT_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH0_DCURSP (RO) */
#define RBA_REG_AMU2_SEIRCH0_DCURSP_POS                                    RBA_REG_AMU2_UL(16)
#define RBA_REG_AMU2_SEIRCH0_DCURSP_LEN                                    RBA_REG_AMU2_UL(3)

/* RBA_REG_AMU2_SEIRCH0_ACURSP (RO) */
#define RBA_REG_AMU2_SEIRCH0_ACURSP_POS                                    RBA_REG_AMU2_UL(20)
#define RBA_REG_AMU2_SEIRCH0_ACURSP_LEN                                    RBA_REG_AMU2_UL(3)

/* RBA_REG_AMU2_SEIRCH0_QDSL (RO) */
#define RBA_REG_AMU2_SEIRCH0_QDSL_POS                                      RBA_REG_AMU2_UL(23)
#define RBA_REG_AMU2_SEIRCH0_QDSL_LEN                                      RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH0_ADMAS (RO) */
#define RBA_REG_AMU2_SEIRCH0_ADMAS_POS                                     RBA_REG_AMU2_UL(24)
#define RBA_REG_AMU2_SEIRCH0_ADMAS_LEN                                     RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_SEIRCH0_S1XS (RO) */
#define RBA_REG_AMU2_SEIRCH0_S1XS_POS                                      RBA_REG_AMU2_UL(26)
#define RBA_REG_AMU2_SEIRCH0_S1XS_LEN                                      RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_SEIRCH0_S23XS (RO) */
#define RBA_REG_AMU2_SEIRCH0_S23XS_POS                                     RBA_REG_AMU2_UL(28)
#define RBA_REG_AMU2_SEIRCH0_S23XS_LEN                                     RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_SEIRCH0_ADSTM (RO) */
#define RBA_REG_AMU2_SEIRCH0_ADSTM_POS                                     RBA_REG_AMU2_UL(30)
#define RBA_REG_AMU2_SEIRCH0_ADSTM_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH0_CHBSY (RO) */
#define RBA_REG_AMU2_SEIRCH0_CHBSY_POS                                     RBA_REG_AMU2_UL(31)
#define RBA_REG_AMU2_SEIRCH0_CHBSY_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ACKSCH0_UINT (RO) */
#define RBA_REG_AMU2_ACKSCH0_UINT_POS                                      RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_ACKSCH0_UINT_LEN                                      RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_RES32CH0_IEEE32 (RO) */
#define RBA_REG_AMU2_RES32CH0_IEEE32_POS                                   RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_RES32CH0_IEEE32_LEN                                   RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_ASEIRCH0_DNIRQ (W1C) */
#define RBA_REG_AMU2_ASEIRCH0_DNIRQ_POS                                    RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_ASEIRCH0_DNIRQ_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH0_NCIRQ (W1C) */
#define RBA_REG_AMU2_ASEIRCH0_NCIRQ_POS                                    RBA_REG_AMU2_UL(1)
#define RBA_REG_AMU2_ASEIRCH0_NCIRQ_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH0_OVIRQ (W1C) */
#define RBA_REG_AMU2_ASEIRCH0_OVIRQ_POS                                    RBA_REG_AMU2_UL(2)
#define RBA_REG_AMU2_ASEIRCH0_OVIRQ_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH0_AEIRQ (W1C) */
#define RBA_REG_AMU2_ASEIRCH0_AEIRQ_POS                                    RBA_REG_AMU2_UL(3)
#define RBA_REG_AMU2_ASEIRCH0_AEIRQ_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH0_ADIRQ (W1C) */
#define RBA_REG_AMU2_ASEIRCH0_ADIRQ_POS                                    RBA_REG_AMU2_UL(4)
#define RBA_REG_AMU2_ASEIRCH0_ADIRQ_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH0_DEIRQ (W1C) */
#define RBA_REG_AMU2_ASEIRCH0_DEIRQ_POS                                    RBA_REG_AMU2_UL(5)
#define RBA_REG_AMU2_ASEIRCH0_DEIRQ_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH0_RGCERR (RO) */
#define RBA_REG_AMU2_ASEIRCH0_RGCERR_POS                                   RBA_REG_AMU2_UL(7)
#define RBA_REG_AMU2_ASEIRCH0_RGCERR_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH0_ECCERR (RO) */
#define RBA_REG_AMU2_ASEIRCH0_ECCERR_POS                                   RBA_REG_AMU2_UL(8)
#define RBA_REG_AMU2_ASEIRCH0_ECCERR_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH0_CKSERR (RO) */
#define RBA_REG_AMU2_ASEIRCH0_CKSERR_POS                                   RBA_REG_AMU2_UL(9)
#define RBA_REG_AMU2_ASEIRCH0_CKSERR_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH0_ADMERR (RO) */
#define RBA_REG_AMU2_ASEIRCH0_ADMERR_POS                                   RBA_REG_AMU2_UL(10)
#define RBA_REG_AMU2_ASEIRCH0_ADMERR_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH0_IDVERR (RO) */
#define RBA_REG_AMU2_ASEIRCH0_IDVERR_POS                                   RBA_REG_AMU2_UL(11)
#define RBA_REG_AMU2_ASEIRCH0_IDVERR_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH0_S1AFLT (RO) */
#define RBA_REG_AMU2_ASEIRCH0_S1AFLT_POS                                   RBA_REG_AMU2_UL(12)
#define RBA_REG_AMU2_ASEIRCH0_S1AFLT_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH0_S23AFLT (RO) */
#define RBA_REG_AMU2_ASEIRCH0_S23AFLT_POS                                  RBA_REG_AMU2_UL(13)
#define RBA_REG_AMU2_ASEIRCH0_S23AFLT_LEN                                  RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH0_ZCAFLT (RO) */
#define RBA_REG_AMU2_ASEIRCH0_ZCAFLT_POS                                   RBA_REG_AMU2_UL(14)
#define RBA_REG_AMU2_ASEIRCH0_ZCAFLT_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH0_YCAFLT (RO) */
#define RBA_REG_AMU2_ASEIRCH0_YCAFLT_POS                                   RBA_REG_AMU2_UL(15)
#define RBA_REG_AMU2_ASEIRCH0_YCAFLT_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH0_DCURSP (RO) */
#define RBA_REG_AMU2_ASEIRCH0_DCURSP_POS                                   RBA_REG_AMU2_UL(16)
#define RBA_REG_AMU2_ASEIRCH0_DCURSP_LEN                                   RBA_REG_AMU2_UL(3)

/* RBA_REG_AMU2_ASEIRCH0_ACURSP (RO) */
#define RBA_REG_AMU2_ASEIRCH0_ACURSP_POS                                   RBA_REG_AMU2_UL(20)
#define RBA_REG_AMU2_ASEIRCH0_ACURSP_LEN                                   RBA_REG_AMU2_UL(3)

/* RBA_REG_AMU2_ASEIRCH0_QDSL (RO) */
#define RBA_REG_AMU2_ASEIRCH0_QDSL_POS                                     RBA_REG_AMU2_UL(23)
#define RBA_REG_AMU2_ASEIRCH0_QDSL_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH0_ADMAS (RO) */
#define RBA_REG_AMU2_ASEIRCH0_ADMAS_POS                                    RBA_REG_AMU2_UL(24)
#define RBA_REG_AMU2_ASEIRCH0_ADMAS_LEN                                    RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_ASEIRCH0_S1XS (RO) */
#define RBA_REG_AMU2_ASEIRCH0_S1XS_POS                                     RBA_REG_AMU2_UL(26)
#define RBA_REG_AMU2_ASEIRCH0_S1XS_LEN                                     RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_ASEIRCH0_S23XS (RO) */
#define RBA_REG_AMU2_ASEIRCH0_S23XS_POS                                    RBA_REG_AMU2_UL(28)
#define RBA_REG_AMU2_ASEIRCH0_S23XS_LEN                                    RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_ASEIRCH0_ADSTM (RO) */
#define RBA_REG_AMU2_ASEIRCH0_ADSTM_POS                                    RBA_REG_AMU2_UL(30)
#define RBA_REG_AMU2_ASEIRCH0_ADSTM_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH0_CHBSY (RO) */
#define RBA_REG_AMU2_ASEIRCH0_CHBSY_POS                                    RBA_REG_AMU2_UL(31)
#define RBA_REG_AMU2_ASEIRCH0_CHBSY_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_AACKSCH0_UINT (RO) */
#define RBA_REG_AMU2_AACKSCH0_UINT_POS                                     RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_AACKSCH0_UINT_LEN                                     RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_Y64MCH0_IEEE64 (RO) */
#define RBA_REG_AMU2_Y64MCH0_IEEE64_POS                                    RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_Y64MCH0_IEEE64_LEN                                    RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_Y64LCH0_IEEE64 (RO) */
#define RBA_REG_AMU2_Y64LCH0_IEEE64_POS                                    RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_Y64LCH0_IEEE64_LEN                                    RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_AP8CH0_UINT (RW) */
#define RBA_REG_AMU2_AP8CH0_UINT_POS                                       RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_AP8CH0_UINT_LEN                                       RBA_REG_AMU2_UL(16)

/* RBA_REG_AMU2_AP8CH0_THRHC (RW) */
#define RBA_REG_AMU2_AP8CH0_THRHC_POS                                      RBA_REG_AMU2_UL(16)
#define RBA_REG_AMU2_AP8CH0_THRHC_LEN                                      RBA_REG_AMU2_UL(16)

/* RBA_REG_AMU2_SEINCCH0_DNIRQ (RO) */
#define RBA_REG_AMU2_SEINCCH0_DNIRQ_POS                                    RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_SEINCCH0_DNIRQ_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH0_NCIRQ (RO) */
#define RBA_REG_AMU2_SEINCCH0_NCIRQ_POS                                    RBA_REG_AMU2_UL(1)
#define RBA_REG_AMU2_SEINCCH0_NCIRQ_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH0_OVIRQ (RO) */
#define RBA_REG_AMU2_SEINCCH0_OVIRQ_POS                                    RBA_REG_AMU2_UL(2)
#define RBA_REG_AMU2_SEINCCH0_OVIRQ_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH0_ERIRQ (RO) */
#define RBA_REG_AMU2_SEINCCH0_ERIRQ_POS                                    RBA_REG_AMU2_UL(3)
#define RBA_REG_AMU2_SEINCCH0_ERIRQ_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH0_ADIRQ (RO) */
#define RBA_REG_AMU2_SEINCCH0_ADIRQ_POS                                    RBA_REG_AMU2_UL(4)
#define RBA_REG_AMU2_SEINCCH0_ADIRQ_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH0_DEIRQ (RO) */
#define RBA_REG_AMU2_SEINCCH0_DEIRQ_POS                                    RBA_REG_AMU2_UL(5)
#define RBA_REG_AMU2_SEINCCH0_DEIRQ_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH0_RGCERR (RO) */
#define RBA_REG_AMU2_SEINCCH0_RGCERR_POS                                   RBA_REG_AMU2_UL(7)
#define RBA_REG_AMU2_SEINCCH0_RGCERR_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH0_ECCERR (RO) */
#define RBA_REG_AMU2_SEINCCH0_ECCERR_POS                                   RBA_REG_AMU2_UL(8)
#define RBA_REG_AMU2_SEINCCH0_ECCERR_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH0_CKSERR (RO) */
#define RBA_REG_AMU2_SEINCCH0_CKSERR_POS                                   RBA_REG_AMU2_UL(9)
#define RBA_REG_AMU2_SEINCCH0_CKSERR_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH0_ADMERR (RO) */
#define RBA_REG_AMU2_SEINCCH0_ADMERR_POS                                   RBA_REG_AMU2_UL(10)
#define RBA_REG_AMU2_SEINCCH0_ADMERR_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH0_IDVERR (RO) */
#define RBA_REG_AMU2_SEINCCH0_IDVERR_POS                                   RBA_REG_AMU2_UL(11)
#define RBA_REG_AMU2_SEINCCH0_IDVERR_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH0_S1AFLT (RO) */
#define RBA_REG_AMU2_SEINCCH0_S1AFLT_POS                                   RBA_REG_AMU2_UL(12)
#define RBA_REG_AMU2_SEINCCH0_S1AFLT_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH0_S23AFLT (RO) */
#define RBA_REG_AMU2_SEINCCH0_S23AFLT_POS                                  RBA_REG_AMU2_UL(13)
#define RBA_REG_AMU2_SEINCCH0_S23AFLT_LEN                                  RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH0_ZCAFLT (RO) */
#define RBA_REG_AMU2_SEINCCH0_ZCAFLT_POS                                   RBA_REG_AMU2_UL(14)
#define RBA_REG_AMU2_SEINCCH0_ZCAFLT_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH0_YCAFLT (RO) */
#define RBA_REG_AMU2_SEINCCH0_YCAFLT_POS                                   RBA_REG_AMU2_UL(15)
#define RBA_REG_AMU2_SEINCCH0_YCAFLT_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH0_DCURSP (RO) */
#define RBA_REG_AMU2_SEINCCH0_DCURSP_POS                                   RBA_REG_AMU2_UL(16)
#define RBA_REG_AMU2_SEINCCH0_DCURSP_LEN                                   RBA_REG_AMU2_UL(3)

/* RBA_REG_AMU2_SEINCCH0_ACURSP (RO) */
#define RBA_REG_AMU2_SEINCCH0_ACURSP_POS                                   RBA_REG_AMU2_UL(20)
#define RBA_REG_AMU2_SEINCCH0_ACURSP_LEN                                   RBA_REG_AMU2_UL(3)

/* RBA_REG_AMU2_SEINCCH0_QDSL (RO) */
#define RBA_REG_AMU2_SEINCCH0_QDSL_POS                                     RBA_REG_AMU2_UL(23)
#define RBA_REG_AMU2_SEINCCH0_QDSL_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH0_ADMAS (RO) */
#define RBA_REG_AMU2_SEINCCH0_ADMAS_POS                                    RBA_REG_AMU2_UL(24)
#define RBA_REG_AMU2_SEINCCH0_ADMAS_LEN                                    RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_SEINCCH0_S1XS (RO) */
#define RBA_REG_AMU2_SEINCCH0_S1XS_POS                                     RBA_REG_AMU2_UL(26)
#define RBA_REG_AMU2_SEINCCH0_S1XS_LEN                                     RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_SEINCCH0_S23XS (RO) */
#define RBA_REG_AMU2_SEINCCH0_S23XS_POS                                    RBA_REG_AMU2_UL(28)
#define RBA_REG_AMU2_SEINCCH0_S23XS_LEN                                    RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_SEINCCH0_ADSTM (RO) */
#define RBA_REG_AMU2_SEINCCH0_ADSTM_POS                                    RBA_REG_AMU2_UL(30)
#define RBA_REG_AMU2_SEINCCH0_ADSTM_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH0_CHBSY (RO) */
#define RBA_REG_AMU2_SEINCCH0_CHBSY_POS                                    RBA_REG_AMU2_UL(31)
#define RBA_REG_AMU2_SEINCCH0_CHBSY_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_Y32CH0_IEEE32 (RO) */
#define RBA_REG_AMU2_Y32CH0_IEEE32_POS                                     RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_Y32CH0_IEEE32_LEN                                     RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_IDVCH1_VER (RO) */
#define RBA_REG_AMU2_IDVCH1_VER_POS                                        RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_IDVCH1_VER_LEN                                        RBA_REG_AMU2_UL(4)

/* RBA_REG_AMU2_IDVCH1_CH (RO) */
#define RBA_REG_AMU2_IDVCH1_CH_POS                                         RBA_REG_AMU2_UL(16)
#define RBA_REG_AMU2_IDVCH1_CH_LEN                                         RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_NCH1_NCRS (RW) */
#define RBA_REG_AMU2_NCH1_NCRS_POS                                         RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_NCH1_NCRS_LEN                                         RBA_REG_AMU2_UL(16)

/* RBA_REG_AMU2_NCH1_NMSK (RW) */
#define RBA_REG_AMU2_NCH1_NMSK_POS                                         RBA_REG_AMU2_UL(16)
#define RBA_REG_AMU2_NCH1_NMSK_LEN                                         RBA_REG_AMU2_UL(16)

/* RBA_REG_AMU2_P1PTRCH1_PTR (RW) */
#define RBA_REG_AMU2_P1PTRCH1_PTR_POS                                      RBA_REG_AMU2_UL(2)
#define RBA_REG_AMU2_P1PTRCH1_PTR_LEN                                      RBA_REG_AMU2_UL(13)

/* RBA_REG_AMU2_P2PTRCH1_PTR (RW) */
#define RBA_REG_AMU2_P2PTRCH1_PTR_POS                                      RBA_REG_AMU2_UL(2)
#define RBA_REG_AMU2_P2PTRCH1_PTR_LEN                                      RBA_REG_AMU2_UL(13)

/* RBA_REG_AMU2_P3PTRCH1_PTR (RO) */
#define RBA_REG_AMU2_P3PTRCH1_PTR_POS                                      RBA_REG_AMU2_UL(2)
#define RBA_REG_AMU2_P3PTRCH1_PTR_LEN                                      RBA_REG_AMU2_UL(30)

/* RBA_REG_AMU2_P4CH1_IEEE32 (RW) */
#define RBA_REG_AMU2_P4CH1_IEEE32_POS                                      RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_P4CH1_IEEE32_LEN                                      RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_P5CH1_IEEE32 (RW) */
#define RBA_REG_AMU2_P5CH1_IEEE32_POS                                      RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_P5CH1_IEEE32_LEN                                      RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_P6CH1_UINT (RW) */
#define RBA_REG_AMU2_P6CH1_UINT_POS                                        RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_P6CH1_UINT_LEN                                        RBA_REG_AMU2_UL(16)

/* RBA_REG_AMU2_P7CH1_UINT (RW) */
#define RBA_REG_AMU2_P7CH1_UINT_POS                                        RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_P7CH1_UINT_LEN                                        RBA_REG_AMU2_UL(5)

/* RBA_REG_AMU2_P8CH1_UINT (RW) */
#define RBA_REG_AMU2_P8CH1_UINT_POS                                        RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_P8CH1_UINT_LEN                                        RBA_REG_AMU2_UL(16)

/* RBA_REG_AMU2_P8CH1_THRHC (RW) */
#define RBA_REG_AMU2_P8CH1_THRHC_POS                                       RBA_REG_AMU2_UL(16)
#define RBA_REG_AMU2_P8CH1_THRHC_LEN                                       RBA_REG_AMU2_UL(16)

/* RBA_REG_AMU2_P9MCH1_IEEE64 (RW) */
#define RBA_REG_AMU2_P9MCH1_IEEE64_POS                                     RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_P9MCH1_IEEE64_LEN                                     RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_P9LCH1_IEEE64 (RW) */
#define RBA_REG_AMU2_P9LCH1_IEEE64_POS                                     RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_P9LCH1_IEEE64_LEN                                     RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_VPTRCH1_PTR (RO) */
#define RBA_REG_AMU2_VPTRCH1_PTR_POS                                       RBA_REG_AMU2_UL(2)
#define RBA_REG_AMU2_VPTRCH1_PTR_LEN                                       RBA_REG_AMU2_UL(30)

/* RBA_REG_AMU2_LPTRCH1_PTR (RW) */
#define RBA_REG_AMU2_LPTRCH1_PTR_POS                                       RBA_REG_AMU2_UL(2)
#define RBA_REG_AMU2_LPTRCH1_PTR_LEN                                       RBA_REG_AMU2_UL(13)

/* RBA_REG_AMU2_UPTRCH1_PTR (RW) */
#define RBA_REG_AMU2_UPTRCH1_PTR_POS                                       RBA_REG_AMU2_UL(2)
#define RBA_REG_AMU2_UPTRCH1_PTR_LEN                                       RBA_REG_AMU2_UL(13)

/* RBA_REG_AMU2_DSACH1_PTR (RW) */
#define RBA_REG_AMU2_DSACH1_PTR_POS                                        RBA_REG_AMU2_UL(3)
#define RBA_REG_AMU2_DSACH1_PTR_LEN                                        RBA_REG_AMU2_UL(29)

/* RBA_REG_AMU2_DDACH1_PTR (RW) */
#define RBA_REG_AMU2_DDACH1_PTR_POS                                        RBA_REG_AMU2_UL(3)
#define RBA_REG_AMU2_DDACH1_PTR_LEN                                        RBA_REG_AMU2_UL(12)

/* RBA_REG_AMU2_DCNTCH1_BCNT (RW) */
#define RBA_REG_AMU2_DCNTCH1_BCNT_POS                                      RBA_REG_AMU2_UL(3)
#define RBA_REG_AMU2_DCNTCH1_BCNT_LEN                                      RBA_REG_AMU2_UL(13)

/* RBA_REG_AMU2_DCNTCH1_THRHC (RW) */
#define RBA_REG_AMU2_DCNTCH1_THRHC_POS                                     RBA_REG_AMU2_UL(21)
#define RBA_REG_AMU2_DCNTCH1_THRHC_LEN                                     RBA_REG_AMU2_UL(11)

/* RBA_REG_AMU2_DCKSCH1_UINT (RW) */
#define RBA_REG_AMU2_DCKSCH1_UINT_POS                                      RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_DCKSCH1_UINT_LEN                                      RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_DCCRCH1_SRT (RW) */
#define RBA_REG_AMU2_DCCRCH1_SRT_POS                                       RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_DCCRCH1_SRT_LEN                                       RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH1_FARZ (RW) */
#define RBA_REG_AMU2_DCCRCH1_FARZ_POS                                      RBA_REG_AMU2_UL(1)
#define RBA_REG_AMU2_DCCRCH1_FARZ_LEN                                      RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH1_RSM (RW) */
#define RBA_REG_AMU2_DCCRCH1_RSM_POS                                       RBA_REG_AMU2_UL(3)
#define RBA_REG_AMU2_DCCRCH1_RSM_LEN                                       RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH1_WFS1D (RW) */
#define RBA_REG_AMU2_DCCRCH1_WFS1D_POS                                     RBA_REG_AMU2_UL(4)
#define RBA_REG_AMU2_DCCRCH1_WFS1D_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH1_WFS23D (RW) */
#define RBA_REG_AMU2_DCCRCH1_WFS23D_POS                                    RBA_REG_AMU2_UL(5)
#define RBA_REG_AMU2_DCCRCH1_WFS23D_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH1_WFDNI (RW) */
#define RBA_REG_AMU2_DCCRCH1_WFDNI_POS                                     RBA_REG_AMU2_UL(6)
#define RBA_REG_AMU2_DCCRCH1_WFDNI_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH1_DEICFG (RW) */
#define RBA_REG_AMU2_DCCRCH1_DEICFG_POS                                    RBA_REG_AMU2_UL(7)
#define RBA_REG_AMU2_DCCRCH1_DEICFG_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH1_STP (RW) */
#define RBA_REG_AMU2_DCCRCH1_STP_POS                                       RBA_REG_AMU2_UL(8)
#define RBA_REG_AMU2_DCCRCH1_STP_LEN                                       RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH1_DSAS (RW) */
#define RBA_REG_AMU2_DCCRCH1_DSAS_POS                                      RBA_REG_AMU2_UL(9)
#define RBA_REG_AMU2_DCCRCH1_DSAS_LEN                                      RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH1_EHP (RW) */
#define RBA_REG_AMU2_DCCRCH1_EHP_POS                                       RBA_REG_AMU2_UL(10)
#define RBA_REG_AMU2_DCCRCH1_EHP_LEN                                       RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH1_STMV16 (RW) */
#define RBA_REG_AMU2_DCCRCH1_STMV16_POS                                    RBA_REG_AMU2_UL(11)
#define RBA_REG_AMU2_DCCRCH1_STMV16_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH1_STMV32 (RW) */
#define RBA_REG_AMU2_DCCRCH1_STMV32_POS                                    RBA_REG_AMU2_UL(12)
#define RBA_REG_AMU2_DCCRCH1_STMV32_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH1_STMP3 (RW) */
#define RBA_REG_AMU2_DCCRCH1_STMP3_POS                                     RBA_REG_AMU2_UL(13)
#define RBA_REG_AMU2_DCCRCH1_STMP3_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH1_DECC (RW) */
#define RBA_REG_AMU2_DCCRCH1_DECC_POS                                      RBA_REG_AMU2_UL(14)
#define RBA_REG_AMU2_DCCRCH1_DECC_LEN                                      RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH1_CADS (WORZ) */
#define RBA_REG_AMU2_DCCRCH1_CADS_POS                                      RBA_REG_AMU2_UL(15)
#define RBA_REG_AMU2_DCCRCH1_CADS_LEN                                      RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH1_ECRC (RW) */
#define RBA_REG_AMU2_DCCRCH1_ECRC_POS                                      RBA_REG_AMU2_UL(16)
#define RBA_REG_AMU2_DCCRCH1_ECRC_LEN                                      RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH1_HCRCE (RW) */
#define RBA_REG_AMU2_DCCRCH1_HCRCE_POS                                     RBA_REG_AMU2_UL(17)
#define RBA_REG_AMU2_DCCRCH1_HCRCE_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_DCCRCH1_DARU (RW) */
#define RBA_REG_AMU2_DCCRCH1_DARU_POS                                      RBA_REG_AMU2_UL(18)
#define RBA_REG_AMU2_DCCRCH1_DARU_LEN                                      RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_DCCRCH1_SARU (RW) */
#define RBA_REG_AMU2_DCCRCH1_SARU_POS                                      RBA_REG_AMU2_UL(20)
#define RBA_REG_AMU2_DCCRCH1_SARU_LEN                                      RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_DCCRCH1_ADICFG (RW) */
#define RBA_REG_AMU2_DCCRCH1_ADICFG_POS                                    RBA_REG_AMU2_UL(22)
#define RBA_REG_AMU2_DCCRCH1_ADICFG_LEN                                    RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_DCCRCH1_MAXSP (RW) */
#define RBA_REG_AMU2_DCCRCH1_MAXSP_POS                                     RBA_REG_AMU2_UL(24)
#define RBA_REG_AMU2_DCCRCH1_MAXSP_LEN                                     RBA_REG_AMU2_UL(3)

/* RBA_REG_AMU2_DCCRCH1_SRTSP (RW) */
#define RBA_REG_AMU2_DCCRCH1_SRTSP_POS                                     RBA_REG_AMU2_UL(28)
#define RBA_REG_AMU2_DCCRCH1_SRTSP_LEN                                     RBA_REG_AMU2_UL(3)

/* RBA_REG_AMU2_CCR1CH1_CMEXP (RW) */
#define RBA_REG_AMU2_CCR1CH1_CMEXP_POS                                     RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_CCR1CH1_CMEXP_LEN                                     RBA_REG_AMU2_UL(7)

/* RBA_REG_AMU2_CCR1CH1_VFH (RW) */
#define RBA_REG_AMU2_CCR1CH1_VFH_POS                                       RBA_REG_AMU2_UL(7)
#define RBA_REG_AMU2_CCR1CH1_VFH_LEN                                       RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR1CH1_V16 (RW) */
#define RBA_REG_AMU2_CCR1CH1_V16_POS                                       RBA_REG_AMU2_UL(8)
#define RBA_REG_AMU2_CCR1CH1_V16_LEN                                       RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR1CH1_ESTZC (RW) */
#define RBA_REG_AMU2_CCR1CH1_ESTZC_POS                                     RBA_REG_AMU2_UL(11)
#define RBA_REG_AMU2_CCR1CH1_ESTZC_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR1CH1_SETZ (RW) */
#define RBA_REG_AMU2_CCR1CH1_SETZ_POS                                      RBA_REG_AMU2_UL(12)
#define RBA_REG_AMU2_CCR1CH1_SETZ_LEN                                      RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR1CH1_DDSL (RW) */
#define RBA_REG_AMU2_CCR1CH1_DDSL_POS                                      RBA_REG_AMU2_UL(13)
#define RBA_REG_AMU2_CCR1CH1_DDSL_LEN                                      RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR1CH1_EECC (RW) */
#define RBA_REG_AMU2_CCR1CH1_EECC_POS                                      RBA_REG_AMU2_UL(14)
#define RBA_REG_AMU2_CCR1CH1_EECC_LEN                                      RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR1CH1_BPRI (RW) */
#define RBA_REG_AMU2_CCR1CH1_BPRI_POS                                      RBA_REG_AMU2_UL(15)
#define RBA_REG_AMU2_CCR1CH1_BPRI_LEN                                      RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR1CH1_DNICFG (RW) */
#define RBA_REG_AMU2_CCR1CH1_DNICFG_POS                                    RBA_REG_AMU2_UL(16)
#define RBA_REG_AMU2_CCR1CH1_DNICFG_LEN                                    RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_CCR1CH1_NCICFG (RW) */
#define RBA_REG_AMU2_CCR1CH1_NCICFG_POS                                    RBA_REG_AMU2_UL(18)
#define RBA_REG_AMU2_CCR1CH1_NCICFG_LEN                                    RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_CCR1CH1_OVICFG (RW) */
#define RBA_REG_AMU2_CCR1CH1_OVICFG_POS                                    RBA_REG_AMU2_UL(20)
#define RBA_REG_AMU2_CCR1CH1_OVICFG_LEN                                    RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_CCR1CH1_AEICFG (RW) */
#define RBA_REG_AMU2_CCR1CH1_AEICFG_POS                                    RBA_REG_AMU2_UL(22)
#define RBA_REG_AMU2_CCR1CH1_AEICFG_LEN                                    RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_CCR1CH1_MAXSP (RW) */
#define RBA_REG_AMU2_CCR1CH1_MAXSP_POS                                     RBA_REG_AMU2_UL(24)
#define RBA_REG_AMU2_CCR1CH1_MAXSP_LEN                                     RBA_REG_AMU2_UL(3)

/* RBA_REG_AMU2_CCR1CH1_SRTSP (RW) */
#define RBA_REG_AMU2_CCR1CH1_SRTSP_POS                                     RBA_REG_AMU2_UL(28)
#define RBA_REG_AMU2_CCR1CH1_SRTSP_LEN                                     RBA_REG_AMU2_UL(3)

/* RBA_REG_AMU2_CCR2CH1_S1SRT (RW) */
#define RBA_REG_AMU2_CCR2CH1_S1SRT_POS                                     RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_CCR2CH1_S1SRT_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH1_S23SRT (RW) */
#define RBA_REG_AMU2_CCR2CH1_S23SRT_POS                                    RBA_REG_AMU2_UL(1)
#define RBA_REG_AMU2_CCR2CH1_S23SRT_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH1_S23RSM (RW) */
#define RBA_REG_AMU2_CCR2CH1_S23RSM_POS                                    RBA_REG_AMU2_UL(3)
#define RBA_REG_AMU2_CCR2CH1_S23RSM_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH1_WFDS1 (RW) */
#define RBA_REG_AMU2_CCR2CH1_WFDS1_POS                                     RBA_REG_AMU2_UL(4)
#define RBA_REG_AMU2_CCR2CH1_WFDS1_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH1_WFDS23 (RW) */
#define RBA_REG_AMU2_CCR2CH1_WFDS23_POS                                    RBA_REG_AMU2_UL(5)
#define RBA_REG_AMU2_CCR2CH1_WFDS23_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH1_WFSS23 (RW) */
#define RBA_REG_AMU2_CCR2CH1_WFSS23_POS                                    RBA_REG_AMU2_UL(6)
#define RBA_REG_AMU2_CCR2CH1_WFSS23_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH1_S23STP (RW) */
#define RBA_REG_AMU2_CCR2CH1_S23STP_POS                                    RBA_REG_AMU2_UL(8)
#define RBA_REG_AMU2_CCR2CH1_S23STP_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH1_CSXXS (WORZ) */
#define RBA_REG_AMU2_CCR2CH1_CSXXS_POS                                     RBA_REG_AMU2_UL(15)
#define RBA_REG_AMU2_CCR2CH1_CSXXS_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH1_SNCRS (RW) */
#define RBA_REG_AMU2_CCR2CH1_SNCRS_POS                                     RBA_REG_AMU2_UL(16)
#define RBA_REG_AMU2_CCR2CH1_SNCRS_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH1_ENCRS (RW) */
#define RBA_REG_AMU2_CCR2CH1_ENCRS_POS                                     RBA_REG_AMU2_UL(17)
#define RBA_REG_AMU2_CCR2CH1_ENCRS_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH1_ADCCR31 (RW) */
#define RBA_REG_AMU2_CCR2CH1_ADCCR31_POS                                   RBA_REG_AMU2_UL(19)
#define RBA_REG_AMU2_CCR2CH1_ADCCR31_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH1_ADCCR27 (RW) */
#define RBA_REG_AMU2_CCR2CH1_ADCCR27_POS                                   RBA_REG_AMU2_UL(20)
#define RBA_REG_AMU2_CCR2CH1_ADCCR27_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH1_ADCCR26 (RW) */
#define RBA_REG_AMU2_CCR2CH1_ADCCR26_POS                                   RBA_REG_AMU2_UL(21)
#define RBA_REG_AMU2_CCR2CH1_ADCCR26_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH1_ADCCR25 (RW) */
#define RBA_REG_AMU2_CCR2CH1_ADCCR25_POS                                   RBA_REG_AMU2_UL(22)
#define RBA_REG_AMU2_CCR2CH1_ADCCR25_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH1_ADCCR20 (RW) */
#define RBA_REG_AMU2_CCR2CH1_ADCCR20_POS                                   RBA_REG_AMU2_UL(27)
#define RBA_REG_AMU2_CCR2CH1_ADCCR20_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH1_ADCCR19 (RW) */
#define RBA_REG_AMU2_CCR2CH1_ADCCR19_POS                                   RBA_REG_AMU2_UL(28)
#define RBA_REG_AMU2_CCR2CH1_ADCCR19_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH1_ADCCR18 (RW) */
#define RBA_REG_AMU2_CCR2CH1_ADCCR18_POS                                   RBA_REG_AMU2_UL(29)
#define RBA_REG_AMU2_CCR2CH1_ADCCR18_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_CCR2CH1_ADCCRE (WORZ) */
#define RBA_REG_AMU2_CCR2CH1_ADCCRE_POS                                    RBA_REG_AMU2_UL(30)
#define RBA_REG_AMU2_CCR2CH1_ADCCRE_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_RES64MCH1_IEEE64 (RO) */
#define RBA_REG_AMU2_RES64MCH1_IEEE64_POS                                  RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_RES64MCH1_IEEE64_LEN                                  RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_RES64LCH1_IEEE64 (RO) */
#define RBA_REG_AMU2_RES64LCH1_IEEE64_POS                                  RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_RES64LCH1_IEEE64_LEN                                  RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_SEIRCH1_DNIRQ (W1C) */
#define RBA_REG_AMU2_SEIRCH1_DNIRQ_POS                                     RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_SEIRCH1_DNIRQ_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH1_NCIRQ (W1C) */
#define RBA_REG_AMU2_SEIRCH1_NCIRQ_POS                                     RBA_REG_AMU2_UL(1)
#define RBA_REG_AMU2_SEIRCH1_NCIRQ_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH1_OVIRQ (W1C) */
#define RBA_REG_AMU2_SEIRCH1_OVIRQ_POS                                     RBA_REG_AMU2_UL(2)
#define RBA_REG_AMU2_SEIRCH1_OVIRQ_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH1_AEIRQ (W1C) */
#define RBA_REG_AMU2_SEIRCH1_AEIRQ_POS                                     RBA_REG_AMU2_UL(3)
#define RBA_REG_AMU2_SEIRCH1_AEIRQ_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH1_ADIRQ (W1C) */
#define RBA_REG_AMU2_SEIRCH1_ADIRQ_POS                                     RBA_REG_AMU2_UL(4)
#define RBA_REG_AMU2_SEIRCH1_ADIRQ_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH1_DEIRQ (W1C) */
#define RBA_REG_AMU2_SEIRCH1_DEIRQ_POS                                     RBA_REG_AMU2_UL(5)
#define RBA_REG_AMU2_SEIRCH1_DEIRQ_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH1_RGCERR (RO) */
#define RBA_REG_AMU2_SEIRCH1_RGCERR_POS                                    RBA_REG_AMU2_UL(7)
#define RBA_REG_AMU2_SEIRCH1_RGCERR_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH1_ECCERR (RO) */
#define RBA_REG_AMU2_SEIRCH1_ECCERR_POS                                    RBA_REG_AMU2_UL(8)
#define RBA_REG_AMU2_SEIRCH1_ECCERR_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH1_CKSERR (RO) */
#define RBA_REG_AMU2_SEIRCH1_CKSERR_POS                                    RBA_REG_AMU2_UL(9)
#define RBA_REG_AMU2_SEIRCH1_CKSERR_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH1_ADMERR (RO) */
#define RBA_REG_AMU2_SEIRCH1_ADMERR_POS                                    RBA_REG_AMU2_UL(10)
#define RBA_REG_AMU2_SEIRCH1_ADMERR_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH1_IDVERR (RO) */
#define RBA_REG_AMU2_SEIRCH1_IDVERR_POS                                    RBA_REG_AMU2_UL(11)
#define RBA_REG_AMU2_SEIRCH1_IDVERR_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH1_S1AFLT (RO) */
#define RBA_REG_AMU2_SEIRCH1_S1AFLT_POS                                    RBA_REG_AMU2_UL(12)
#define RBA_REG_AMU2_SEIRCH1_S1AFLT_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH1_S23AFLT (RO) */
#define RBA_REG_AMU2_SEIRCH1_S23AFLT_POS                                   RBA_REG_AMU2_UL(13)
#define RBA_REG_AMU2_SEIRCH1_S23AFLT_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH1_ZCAFLT (RO) */
#define RBA_REG_AMU2_SEIRCH1_ZCAFLT_POS                                    RBA_REG_AMU2_UL(14)
#define RBA_REG_AMU2_SEIRCH1_ZCAFLT_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH1_YCAFLT (RO) */
#define RBA_REG_AMU2_SEIRCH1_YCAFLT_POS                                    RBA_REG_AMU2_UL(15)
#define RBA_REG_AMU2_SEIRCH1_YCAFLT_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH1_DCURSP (RO) */
#define RBA_REG_AMU2_SEIRCH1_DCURSP_POS                                    RBA_REG_AMU2_UL(16)
#define RBA_REG_AMU2_SEIRCH1_DCURSP_LEN                                    RBA_REG_AMU2_UL(3)

/* RBA_REG_AMU2_SEIRCH1_ACURSP (RO) */
#define RBA_REG_AMU2_SEIRCH1_ACURSP_POS                                    RBA_REG_AMU2_UL(20)
#define RBA_REG_AMU2_SEIRCH1_ACURSP_LEN                                    RBA_REG_AMU2_UL(3)

/* RBA_REG_AMU2_SEIRCH1_QDSL (RO) */
#define RBA_REG_AMU2_SEIRCH1_QDSL_POS                                      RBA_REG_AMU2_UL(23)
#define RBA_REG_AMU2_SEIRCH1_QDSL_LEN                                      RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH1_ADMAS (RO) */
#define RBA_REG_AMU2_SEIRCH1_ADMAS_POS                                     RBA_REG_AMU2_UL(24)
#define RBA_REG_AMU2_SEIRCH1_ADMAS_LEN                                     RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_SEIRCH1_S1XS (RO) */
#define RBA_REG_AMU2_SEIRCH1_S1XS_POS                                      RBA_REG_AMU2_UL(26)
#define RBA_REG_AMU2_SEIRCH1_S1XS_LEN                                      RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_SEIRCH1_S23XS (RO) */
#define RBA_REG_AMU2_SEIRCH1_S23XS_POS                                     RBA_REG_AMU2_UL(28)
#define RBA_REG_AMU2_SEIRCH1_S23XS_LEN                                     RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_SEIRCH1_ADSTM (RO) */
#define RBA_REG_AMU2_SEIRCH1_ADSTM_POS                                     RBA_REG_AMU2_UL(30)
#define RBA_REG_AMU2_SEIRCH1_ADSTM_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEIRCH1_CHBSY (RO) */
#define RBA_REG_AMU2_SEIRCH1_CHBSY_POS                                     RBA_REG_AMU2_UL(31)
#define RBA_REG_AMU2_SEIRCH1_CHBSY_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ACKSCH1_UINT (RO) */
#define RBA_REG_AMU2_ACKSCH1_UINT_POS                                      RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_ACKSCH1_UINT_LEN                                      RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_RES32CH1_IEEE32 (RO) */
#define RBA_REG_AMU2_RES32CH1_IEEE32_POS                                   RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_RES32CH1_IEEE32_LEN                                   RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_ASEIRCH1_DNIRQ (W1C) */
#define RBA_REG_AMU2_ASEIRCH1_DNIRQ_POS                                    RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_ASEIRCH1_DNIRQ_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH1_NCIRQ (W1C) */
#define RBA_REG_AMU2_ASEIRCH1_NCIRQ_POS                                    RBA_REG_AMU2_UL(1)
#define RBA_REG_AMU2_ASEIRCH1_NCIRQ_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH1_OVIRQ (W1C) */
#define RBA_REG_AMU2_ASEIRCH1_OVIRQ_POS                                    RBA_REG_AMU2_UL(2)
#define RBA_REG_AMU2_ASEIRCH1_OVIRQ_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH1_AEIRQ (W1C) */
#define RBA_REG_AMU2_ASEIRCH1_AEIRQ_POS                                    RBA_REG_AMU2_UL(3)
#define RBA_REG_AMU2_ASEIRCH1_AEIRQ_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH1_ADIRQ (W1C) */
#define RBA_REG_AMU2_ASEIRCH1_ADIRQ_POS                                    RBA_REG_AMU2_UL(4)
#define RBA_REG_AMU2_ASEIRCH1_ADIRQ_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH1_DEIRQ (W1C) */
#define RBA_REG_AMU2_ASEIRCH1_DEIRQ_POS                                    RBA_REG_AMU2_UL(5)
#define RBA_REG_AMU2_ASEIRCH1_DEIRQ_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH1_RGCERR (RO) */
#define RBA_REG_AMU2_ASEIRCH1_RGCERR_POS                                   RBA_REG_AMU2_UL(7)
#define RBA_REG_AMU2_ASEIRCH1_RGCERR_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH1_ECCERR (RO) */
#define RBA_REG_AMU2_ASEIRCH1_ECCERR_POS                                   RBA_REG_AMU2_UL(8)
#define RBA_REG_AMU2_ASEIRCH1_ECCERR_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH1_CKSERR (RO) */
#define RBA_REG_AMU2_ASEIRCH1_CKSERR_POS                                   RBA_REG_AMU2_UL(9)
#define RBA_REG_AMU2_ASEIRCH1_CKSERR_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH1_ADMERR (RO) */
#define RBA_REG_AMU2_ASEIRCH1_ADMERR_POS                                   RBA_REG_AMU2_UL(10)
#define RBA_REG_AMU2_ASEIRCH1_ADMERR_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH1_IDVERR (RO) */
#define RBA_REG_AMU2_ASEIRCH1_IDVERR_POS                                   RBA_REG_AMU2_UL(11)
#define RBA_REG_AMU2_ASEIRCH1_IDVERR_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH1_S1AFLT (RO) */
#define RBA_REG_AMU2_ASEIRCH1_S1AFLT_POS                                   RBA_REG_AMU2_UL(12)
#define RBA_REG_AMU2_ASEIRCH1_S1AFLT_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH1_S23AFLT (RO) */
#define RBA_REG_AMU2_ASEIRCH1_S23AFLT_POS                                  RBA_REG_AMU2_UL(13)
#define RBA_REG_AMU2_ASEIRCH1_S23AFLT_LEN                                  RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH1_ZCAFLT (RO) */
#define RBA_REG_AMU2_ASEIRCH1_ZCAFLT_POS                                   RBA_REG_AMU2_UL(14)
#define RBA_REG_AMU2_ASEIRCH1_ZCAFLT_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH1_YCAFLT (RO) */
#define RBA_REG_AMU2_ASEIRCH1_YCAFLT_POS                                   RBA_REG_AMU2_UL(15)
#define RBA_REG_AMU2_ASEIRCH1_YCAFLT_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH1_DCURSP (RO) */
#define RBA_REG_AMU2_ASEIRCH1_DCURSP_POS                                   RBA_REG_AMU2_UL(16)
#define RBA_REG_AMU2_ASEIRCH1_DCURSP_LEN                                   RBA_REG_AMU2_UL(3)

/* RBA_REG_AMU2_ASEIRCH1_ACURSP (RO) */
#define RBA_REG_AMU2_ASEIRCH1_ACURSP_POS                                   RBA_REG_AMU2_UL(20)
#define RBA_REG_AMU2_ASEIRCH1_ACURSP_LEN                                   RBA_REG_AMU2_UL(3)

/* RBA_REG_AMU2_ASEIRCH1_QDSL (RO) */
#define RBA_REG_AMU2_ASEIRCH1_QDSL_POS                                     RBA_REG_AMU2_UL(23)
#define RBA_REG_AMU2_ASEIRCH1_QDSL_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH1_ADMAS (RO) */
#define RBA_REG_AMU2_ASEIRCH1_ADMAS_POS                                    RBA_REG_AMU2_UL(24)
#define RBA_REG_AMU2_ASEIRCH1_ADMAS_LEN                                    RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_ASEIRCH1_S1XS (RO) */
#define RBA_REG_AMU2_ASEIRCH1_S1XS_POS                                     RBA_REG_AMU2_UL(26)
#define RBA_REG_AMU2_ASEIRCH1_S1XS_LEN                                     RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_ASEIRCH1_S23XS (RO) */
#define RBA_REG_AMU2_ASEIRCH1_S23XS_POS                                    RBA_REG_AMU2_UL(28)
#define RBA_REG_AMU2_ASEIRCH1_S23XS_LEN                                    RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_ASEIRCH1_ADSTM (RO) */
#define RBA_REG_AMU2_ASEIRCH1_ADSTM_POS                                    RBA_REG_AMU2_UL(30)
#define RBA_REG_AMU2_ASEIRCH1_ADSTM_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_ASEIRCH1_CHBSY (RO) */
#define RBA_REG_AMU2_ASEIRCH1_CHBSY_POS                                    RBA_REG_AMU2_UL(31)
#define RBA_REG_AMU2_ASEIRCH1_CHBSY_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_AACKSCH1_UINT (RO) */
#define RBA_REG_AMU2_AACKSCH1_UINT_POS                                     RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_AACKSCH1_UINT_LEN                                     RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_Y64MCH1_IEEE64 (RO) */
#define RBA_REG_AMU2_Y64MCH1_IEEE64_POS                                    RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_Y64MCH1_IEEE64_LEN                                    RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_Y64LCH1_IEEE64 (RO) */
#define RBA_REG_AMU2_Y64LCH1_IEEE64_POS                                    RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_Y64LCH1_IEEE64_LEN                                    RBA_REG_AMU2_UL(32)

/* RBA_REG_AMU2_AP8CH1_UINT (RW) */
#define RBA_REG_AMU2_AP8CH1_UINT_POS                                       RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_AP8CH1_UINT_LEN                                       RBA_REG_AMU2_UL(16)

/* RBA_REG_AMU2_AP8CH1_THRHC (RW) */
#define RBA_REG_AMU2_AP8CH1_THRHC_POS                                      RBA_REG_AMU2_UL(16)
#define RBA_REG_AMU2_AP8CH1_THRHC_LEN                                      RBA_REG_AMU2_UL(16)

/* RBA_REG_AMU2_SEINCCH1_DNIRQ (RO) */
#define RBA_REG_AMU2_SEINCCH1_DNIRQ_POS                                    RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_SEINCCH1_DNIRQ_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH1_NCIRQ (RO) */
#define RBA_REG_AMU2_SEINCCH1_NCIRQ_POS                                    RBA_REG_AMU2_UL(1)
#define RBA_REG_AMU2_SEINCCH1_NCIRQ_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH1_OVIRQ (RO) */
#define RBA_REG_AMU2_SEINCCH1_OVIRQ_POS                                    RBA_REG_AMU2_UL(2)
#define RBA_REG_AMU2_SEINCCH1_OVIRQ_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH1_ERIRQ (RO) */
#define RBA_REG_AMU2_SEINCCH1_ERIRQ_POS                                    RBA_REG_AMU2_UL(3)
#define RBA_REG_AMU2_SEINCCH1_ERIRQ_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH1_ADIRQ (RO) */
#define RBA_REG_AMU2_SEINCCH1_ADIRQ_POS                                    RBA_REG_AMU2_UL(4)
#define RBA_REG_AMU2_SEINCCH1_ADIRQ_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH1_DEIRQ (RO) */
#define RBA_REG_AMU2_SEINCCH1_DEIRQ_POS                                    RBA_REG_AMU2_UL(5)
#define RBA_REG_AMU2_SEINCCH1_DEIRQ_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH1_RGCERR (RO) */
#define RBA_REG_AMU2_SEINCCH1_RGCERR_POS                                   RBA_REG_AMU2_UL(7)
#define RBA_REG_AMU2_SEINCCH1_RGCERR_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH1_ECCERR (RO) */
#define RBA_REG_AMU2_SEINCCH1_ECCERR_POS                                   RBA_REG_AMU2_UL(8)
#define RBA_REG_AMU2_SEINCCH1_ECCERR_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH1_CKSERR (RO) */
#define RBA_REG_AMU2_SEINCCH1_CKSERR_POS                                   RBA_REG_AMU2_UL(9)
#define RBA_REG_AMU2_SEINCCH1_CKSERR_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH1_ADMERR (RO) */
#define RBA_REG_AMU2_SEINCCH1_ADMERR_POS                                   RBA_REG_AMU2_UL(10)
#define RBA_REG_AMU2_SEINCCH1_ADMERR_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH1_IDVERR (RO) */
#define RBA_REG_AMU2_SEINCCH1_IDVERR_POS                                   RBA_REG_AMU2_UL(11)
#define RBA_REG_AMU2_SEINCCH1_IDVERR_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH1_S1AFLT (RO) */
#define RBA_REG_AMU2_SEINCCH1_S1AFLT_POS                                   RBA_REG_AMU2_UL(12)
#define RBA_REG_AMU2_SEINCCH1_S1AFLT_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH1_S23AFLT (RO) */
#define RBA_REG_AMU2_SEINCCH1_S23AFLT_POS                                  RBA_REG_AMU2_UL(13)
#define RBA_REG_AMU2_SEINCCH1_S23AFLT_LEN                                  RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH1_ZCAFLT (RO) */
#define RBA_REG_AMU2_SEINCCH1_ZCAFLT_POS                                   RBA_REG_AMU2_UL(14)
#define RBA_REG_AMU2_SEINCCH1_ZCAFLT_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH1_YCAFLT (RO) */
#define RBA_REG_AMU2_SEINCCH1_YCAFLT_POS                                   RBA_REG_AMU2_UL(15)
#define RBA_REG_AMU2_SEINCCH1_YCAFLT_LEN                                   RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH1_DCURSP (RO) */
#define RBA_REG_AMU2_SEINCCH1_DCURSP_POS                                   RBA_REG_AMU2_UL(16)
#define RBA_REG_AMU2_SEINCCH1_DCURSP_LEN                                   RBA_REG_AMU2_UL(3)

/* RBA_REG_AMU2_SEINCCH1_ACURSP (RO) */
#define RBA_REG_AMU2_SEINCCH1_ACURSP_POS                                   RBA_REG_AMU2_UL(20)
#define RBA_REG_AMU2_SEINCCH1_ACURSP_LEN                                   RBA_REG_AMU2_UL(3)

/* RBA_REG_AMU2_SEINCCH1_QDSL (RO) */
#define RBA_REG_AMU2_SEINCCH1_QDSL_POS                                     RBA_REG_AMU2_UL(23)
#define RBA_REG_AMU2_SEINCCH1_QDSL_LEN                                     RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH1_ADMAS (RO) */
#define RBA_REG_AMU2_SEINCCH1_ADMAS_POS                                    RBA_REG_AMU2_UL(24)
#define RBA_REG_AMU2_SEINCCH1_ADMAS_LEN                                    RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_SEINCCH1_S1XS (RO) */
#define RBA_REG_AMU2_SEINCCH1_S1XS_POS                                     RBA_REG_AMU2_UL(26)
#define RBA_REG_AMU2_SEINCCH1_S1XS_LEN                                     RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_SEINCCH1_S23XS (RO) */
#define RBA_REG_AMU2_SEINCCH1_S23XS_POS                                    RBA_REG_AMU2_UL(28)
#define RBA_REG_AMU2_SEINCCH1_S23XS_LEN                                    RBA_REG_AMU2_UL(2)

/* RBA_REG_AMU2_SEINCCH1_ADSTM (RO) */
#define RBA_REG_AMU2_SEINCCH1_ADSTM_POS                                    RBA_REG_AMU2_UL(30)
#define RBA_REG_AMU2_SEINCCH1_ADSTM_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_SEINCCH1_CHBSY (RO) */
#define RBA_REG_AMU2_SEINCCH1_CHBSY_POS                                    RBA_REG_AMU2_UL(31)
#define RBA_REG_AMU2_SEINCCH1_CHBSY_LEN                                    RBA_REG_AMU2_UL(1)

/* RBA_REG_AMU2_Y32CH1_IEEE32 (RO) */
#define RBA_REG_AMU2_Y32CH1_IEEE32_POS                                     RBA_REG_AMU2_UL(0)
#define RBA_REG_AMU2_Y32CH1_IEEE32_LEN                                     RBA_REG_AMU2_UL(32)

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
