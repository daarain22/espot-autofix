/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

#ifndef RBA_IOEXTFSCSRV_PRIV_H
#define RBA_IOEXTFSCSRV_PRIV_H

//---------------------------------------------------------------------------------------------------------------------
// needed for inline function rba_IoExtFscSrv_SetCommonError()
//---------------------------------------------------------------------------------------------------------------------
#include "rba_IoExtFscSrv_Cfg_SchM.h"
/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCSRV_ITF_FREE  0u
#define RBA_IOEXTFSCSRV_ITF_LOCK  1u

#define RBA_IOEXTFSCSRV_METHOD_STATUS_FREE  RBA_IOEXTFSCSRV_ITF_FREE
#define RBA_IOEXTFSCSRV_METHOD_STATUS_LOCK  RBA_IOEXTFSCSRV_ITF_LOCK


/*
 ***************************************************************************************************
 * SPI checkbyte layout -  the checkbyte will be transfered if a command byte is sent
 * +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 * | 15  | 14  | 13  | 12  | 11  | 10  |  9  |  8  |  7  |  6  |  5  |  4  |  3  |  2  |  1  |  0  |
 * +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 * |                       |                       |                       |     |cksys|frame|word |
 * | <-------- A --------> | <-------- A --------> | <-------- A --------> |  1  |err  | err | err |
 * |                       |                       |                       |     |     |     |     |
 * +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCSRV_SPI_CHECK_WORD_MSK           0xFFFFu
#define RBA_IOEXTFSCSRV_SPI_CHECK_WORD_OK            0xAAA8u


/*
 ***************************************************************************************************
 * SPI command-word layout
 * +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 * | 15  | 14  | 13  | 12  | 11  | 10  |  9  |  8  |  7  |  6  |  5  |  4  |  3  |  2  |  1  |  0  |
 * +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 * |1=RD |                                                           |                             |
 * |     | <----------------------- offset ------------------------> | <--------- length --------> |
 * |0=WR |                                                           |           (max 31)          |
 * +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCSRV_SPI_CMD_RW_MSK            0x8000u
#define RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL            0x8000u
#define RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL            0x0000u

#define RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_MSK        0x7fe0u
#define RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT           5u

#define RBA_IOEXTFSCSRV_SPI_CMD_LENGTH_MSK        0x001Fu

#define RBA_IOEXTFSCSRV_SPI_CMD_SPARE            (RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL | 0x0001u)

/*
 ***************************************************************************************************
 * Driver_Status Register 0x1D2 (eMGS625)
 * Driver_Status Register 0x1B2 (eMGS3325)
 * +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 * | 15  | 14  | 13  | 12  | 11  | 10  |  9  |  8  |  7  |  6  |  5  |  4  |  3  |  2  |  1  |  0  |
 * +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 * |                                                     |loss |DrvEn|DrvEn|Over |Uv   |Uv   |Uv   |
 * |<-------------------- 00000000 --------------------->|of   |latch|value|temp |boost|ucc5 |vccp |
 * |                                                     |clock|     |     |     |     |     |     |
 * +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCSRV_REG_DSR_DRVEN_VALUE_MSK   0x0010u
#define RBA_IOEXTFSCSRV_REG_DSR_DRVEN_LATCH_MSK   0x0020u
#define RBA_IOEXTFSCSRV_REG_DSR_DRVEN_MSK         0x0030u

#define RBA_IOEXTFSCSRV_REG_DSR_DRVEN_VALUE_POS   4u
#define RBA_IOEXTFSCSRV_REG_DSR_DRVEN_LATCH_POS   5u
#define RBA_IOEXTFSCSRV_REG_DSR_DRVEN_POS         4u

#define RBA_IOEXTFSCSRV_REG_DSR_ERROR1_MSK        0x000Fu
#define RBA_IOEXTFSCSRV_REG_DSR_ERROR1_POS        0u

#define RBA_IOEXTFSCSRV_REG_DSR_ERROR2_MSK        0x0040u
#define RBA_IOEXTFSCSRV_REG_DSR_ERROR2_POS        6u

/*
 ***************************************************************************************************
 * SPI Error Register 0x1D3
 * +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 * | 15  | 14  | 13  | 12  | 11  | 10  |  9  |  8  |  7  |  6  |  5  |  4  |  3  |  2  |  1  |  0  |
 * +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 * |                                                                             |cksys|frame|word |
 * |<---------------------------------- 00000000 ------------------------------->|miss.|err  |err  |
 * |                                                                             |     |     |     |
 * +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCSRV_REG_SER_MSK                  0x0007u
#define RBA_IOEXTFSCSRV_REG_SER_POS                  0u

#define RBA_IOEXTFSCSRV_REG_SER_WORD_ERR_MSK         0x0001u
#define RBA_IOEXTFSCSRV_REG_SER_WORD_ERR_POS         0u

#define RBA_IOEXTFSCSRV_REG_SER_FRAME_ERR_MSK        0x0002u
#define RBA_IOEXTFSCSRV_REG_SER_FRAME_ERR_POS        1u

#define RBA_IOEXTFSCSRV_REG_SER_CLOCK_ERR_MSK        0x0004u
#define RBA_IOEXTFSCSRV_REG_SER_CLOCK_ERR_POS        2u

/*
 ***************************************************************************************************
 * (t0)eMGS625 Interrupt Register 0x1D4
 * +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 * |15|  |  |12|11|  |  | 8| 7|  |  | 4| 3|  |  | 0|
 * +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 * |        | CRC | C| S| D|   code    |   diag    |
 * |        |  |  | K| P| R|  |  |  |  |  |  |  |  |
 * |        |  |  |  | I| V|S1|S2|S1|S2|S1|S2|S1|S2|
 * |        |C2|C1|  |  |  |C2|C2|C1|C1|C2|C2|C1|C1|
 * +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 *          :              ::.........: :.........:.............................................
 *          :              :     :............................................           ......:......
 *          :              :                                     :           :           :           :
 * (t1)eMGS3325 Interrupt Register Part2 0x1B5       (t1)eMGS3325 Interrupt Register Part2 0x1B4     :
 * +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+ +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 * |31|  |  |28|27|  |  |24|23|  |  |20|19|  |  |16| |15|  |  |12|11|  |  | 8| 7|  |  | 4| 3|  |  | 0|
 * +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+ +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 * |     |  CRC   | C| S| D|                       | |     |      code       |     |      diag       |
 * |     |  |  |  | K| P| R|                       | |     |  |  |  |  |  |  |     |  |  |  |  |  |  |
 * |     |  |  |  |  | I| V|                       | |     |S1|S2|S1|S2|S1|S2|     |S1|S2|S1|S2|S1|S2|
 * |     |C3|C2|C1|  |  |  |                       | |     |C3|C3|C2|C2|C1|C1|     |C3|C3|C2|C2|C1|C1|
 * +--+--+--+--+--+-- --+--+--+--+--+--+--+--+--+--+ +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 *       :                 :                       :.:     :                 :     :                 :
 * srcIsr_u32  standard interrupt source            :      :                 :     :                 :
 * +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+---+---+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 * |31|  |  |28|27|  |  |24|23|  |  |20|19|  |  | 16|15 |  |  |12|11|  |  | 8| 7|  |  | 4| 3|  |  | 0|
 * +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+---+---+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 * |     |  CRC   | C| S| D|                        |      |      code       |     |      diag       |
 * |     |  |  |  | K| P| R|                        |      |  |  |  |  |  |  |     |  |  |  |  |  |  |
 * |     |  |  |  |  | I| V|                        |      |S1|S2|S1|S2|S1|S2|     |S1|S2|S1|S2|S1|S2|
 * |     |C3|C2|C1|  |  |  |                        |      |C3|C3|C2|C2|C1|C1|     |C3|C3|C2|C2|C1|C1|
 * +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+---+---+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCSRV_ISR_DIAG10_MSK       0x00000001uL
#define RBA_IOEXTFSCSRV_ISR_DIAG11_MSK       0x00000002uL
#define RBA_IOEXTFSCSRV_ISR_DIAG20_MSK       0x00000004uL
#define RBA_IOEXTFSCSRV_ISR_DIAG21_MSK       0x00000008uL
#define RBA_IOEXTFSCSRV_ISR_DIAG30_MSK       0x00000010uL
#define RBA_IOEXTFSCSRV_ISR_DIAG31_MSK       0x00000020uL
#define RBA_IOEXTFSCSRV_ISR_DIAG_MSK        (RBA_IOEXTFSCSRV_ISR_DIAG10_MSK | \
                                             RBA_IOEXTFSCSRV_ISR_DIAG11_MSK | \
                                             RBA_IOEXTFSCSRV_ISR_DIAG20_MSK | \
                                             RBA_IOEXTFSCSRV_ISR_DIAG21_MSK | \
                                             RBA_IOEXTFSCSRV_ISR_DIAG30_MSK | \
                                             RBA_IOEXTFSCSRV_ISR_DIAG31_MSK)
#define RBA_IOEXTFSCSRV_ISR_CODE10_MSK       0x00000100uL
#define RBA_IOEXTFSCSRV_ISR_CODE11_MSK       0x00000200uL
#define RBA_IOEXTFSCSRV_ISR_CODE20_MSK       0x00000400uL
#define RBA_IOEXTFSCSRV_ISR_CODE21_MSK       0x00000800uL
#define RBA_IOEXTFSCSRV_ISR_CODE30_MSK       0x00001000uL
#define RBA_IOEXTFSCSRV_ISR_CODE31_MSK       0x00002000uL
#define RBA_IOEXTFSCSRV_ISR_CODE_MSK        (RBA_IOEXTFSCSRV_ISR_CODE10_MSK  | \
                                             RBA_IOEXTFSCSRV_ISR_CODE11_MSK  | \
                                             RBA_IOEXTFSCSRV_ISR_CODE20_MSK  | \
                                             RBA_IOEXTFSCSRV_ISR_CODE21_MSK  | \
                                             RBA_IOEXTFSCSRV_ISR_CODE30_MSK  | \
                                             RBA_IOEXTFSCSRV_ISR_CODE31_MSK)
#define RBA_IOEXTFSCSRV_ISR_DRVEN_MSK        0x01000000uL
#define RBA_IOEXTFSCSRV_ISR_SPI_MSK          0x02000000uL
#define RBA_IOEXTFSCSRV_ISR_CKSYS_MSK        0x04000000uL
#define RBA_IOEXTFSCSRV_ISR_CRC1_MSK         0x08000000uL
#define RBA_IOEXTFSCSRV_ISR_CRC2_MSK         0x10000000uL
#define RBA_IOEXTFSCSRV_ISR_CRC3_MSK         0x20000000uL
#define RBA_IOEXTFSCSRV_ISR_SUM_MSK         (RBA_IOEXTFSCSRV_ISR_SUM1_MSK  | \
                                             RBA_IOEXTFSCSRV_ISR_SUM2_MSK  | \
                                             RBA_IOEXTFSCSRV_ISR_SUM3_MSK)


#define RBA_IOEXTFSCSRV_T0_REG_ISR_DIAG10_MSK       0x0001u
#define RBA_IOEXTFSCSRV_T0_REG_ISR_DIAG11_MSK       0x0002u
#define RBA_IOEXTFSCSRV_T0_REG_ISR_DIAG20_MSK       0x0004u
#define RBA_IOEXTFSCSRV_T0_REG_ISR_DIAG21_MSK       0x0008u
#define RBA_IOEXTFSCSRV_T0_REG_ISR_DIAG_MSK        (RBA_IOEXTFSCSRV_T0_REG_ISR_DIAG10_MSK | \
                                                    RBA_IOEXTFSCSRV_T0_REG_ISR_DIAG11_MSK | \
                                                    RBA_IOEXTFSCSRV_T0_REG_ISR_DIAG20_MSK | \
                                                    RBA_IOEXTFSCSRV_T0_REG_ISR_DIAG21_MSK)
#define RBA_IOEXTFSCSRV_T0_REG_ISR_CODE10_MSK       0x0010u
#define RBA_IOEXTFSCSRV_T0_REG_ISR_CODE11_MSK       0x0020u
#define RBA_IOEXTFSCSRV_T0_REG_ISR_CODE20_MSK       0x0040u
#define RBA_IOEXTFSCSRV_T0_REG_ISR_CODE21_MSK       0x0080u
#define RBA_IOEXTFSCSRV_T0_REG_ISR_CODE_MSK        (RBA_IOEXTFSCSRV_T0_REG_ISR_CODE10_MSK  | \
                                                    RBA_IOEXTFSCSRV_T0_REG_ISR_CODE11_MSK  | \
                                                    RBA_IOEXTFSCSRV_T0_REG_ISR_CODE20_MSK  | \
                                                    RBA_IOEXTFSCSRV_T0_REG_ISR_CODE21_MSK)
#define RBA_IOEXTFSCSRV_T0_REG_ISR_DRVEN_MSK        0x0100u
#define RBA_IOEXTFSCSRV_T0_REG_ISR_SPI_MSK          0x0200u
#define RBA_IOEXTFSCSRV_T0_REG_ISR_CLOCK_MSK        0x0400u
#define RBA_IOEXTFSCSRV_T0_REG_ISR_SUM1_MSK         0x0800u
#define RBA_IOEXTFSCSRV_T0_REG_ISR_SUM2_MSK         0x1000u
#define RBA_IOEXTFSCSRV_T0_REG_ISR_SUM_MSK         (RBA_IOEXTFSCSRV_T0_REG_ISR_SUM1_MSK  | \
                                                    RBA_IOEXTFSCSRV_T0_REG_ISR_SUM2_MSK)

#define RBA_IOEXTFSCSRV_T1_REG_ISR_DIAG10_MSK       0x0001u
#define RBA_IOEXTFSCSRV_T1_REG_ISR_DIAG11_MSK       0x0002u
#define RBA_IOEXTFSCSRV_T1_REG_ISR_DIAG20_MSK       0x0004u
#define RBA_IOEXTFSCSRV_T1_REG_ISR_DIAG21_MSK       0x0008u
#define RBA_IOEXTFSCSRV_T1_REG_ISR_DIAG30_MSK       0x0010u
#define RBA_IOEXTFSCSRV_T1_REG_ISR_DIAG31_MSK       0x0020u
#define RBA_IOEXTFSCSRV_T1_REG_ISR_DIAG_MSK        (RBA_IOEXTFSCSRV_T1_REG_ISR_DIAG10_MSK | \
                                                    RBA_IOEXTFSCSRV_T1_REG_ISR_DIAG11_MSK | \
                                                    RBA_IOEXTFSCSRV_T1_REG_ISR_DIAG20_MSK | \
                                                    RBA_IOEXTFSCSRV_T1_REG_ISR_DIAG21_MSK | \
                                                    RBA_IOEXTFSCSRV_T1_REG_ISR_DIAG30_MSK | \
                                                    RBA_IOEXTFSCSRV_T1_REG_ISR_DIAG31_MSK)
#define RBA_IOEXTFSCSRV_T1_REG_ISR_CODE10_MSK       0x0100u
#define RBA_IOEXTFSCSRV_T1_REG_ISR_CODE11_MSK       0x0200u
#define RBA_IOEXTFSCSRV_T1_REG_ISR_CODE20_MSK       0x0400u
#define RBA_IOEXTFSCSRV_T1_REG_ISR_CODE21_MSK       0x0800u
#define RBA_IOEXTFSCSRV_T1_REG_ISR_CODE30_MSK       0x1000u
#define RBA_IOEXTFSCSRV_T1_REG_ISR_CODE31_MSK       0x2000u
#define RBA_IOEXTFSCSRV_T1_REG_ISR_CODE_MSK        (RBA_IOEXTFSCSRV_T1_REG_ISR_CODE10_MSK  | \
                                                    RBA_IOEXTFSCSRV_T1_REG_ISR_CODE11_MSK  | \
                                                    RBA_IOEXTFSCSRV_T1_REG_ISR_CODE20_MSK  | \
                                                    RBA_IOEXTFSCSRV_T1_REG_ISR_CODE21_MSK  | \
                                                    RBA_IOEXTFSCSRV_T1_REG_ISR_CODE30_MSK  | \
                                                    RBA_IOEXTFSCSRV_T1_REG_ISR_CODE31_MSK)
#define RBA_IOEXTFSCSRV_T1_REG_ISR_DRVEN_MSK        0x0100u
#define RBA_IOEXTFSCSRV_T1_REG_ISR_SPI_MSK          0x0200u
#define RBA_IOEXTFSCSRV_T1_REG_ISR_CLOCK_MSK        0x0400u
#define RBA_IOEXTFSCSRV_T1_REG_ISR_SUM1_MSK         0x0800u
#define RBA_IOEXTFSCSRV_T1_REG_ISR_SUM2_MSK         0x1000u
#define RBA_IOEXTFSCSRV_T1_REG_ISR_SUM3_MSK         0x2000u
#define RBA_IOEXTFSCSRV_T1_REG_ISR_SUM_MSK         (RBA_IOEXTFSCSRV_T1_REG_ISR_SUM1_MSK  | \
                                                    RBA_IOEXTFSCSRV_T1_REG_ISR_SUM2_MSK  | \
                                                    RBA_IOEXTFSCSRV_T1_REG_ISR_SUM3_MSK)

/*
 ***************************************************************************************************
 * Backup Clock Status 0x1D7
 * +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 * | 15  | 14  | 13  | 12  | 11  | 10  |  9  |  8  |  7  |  6  |  5  |  4  |  3  |  2  |  1  |  0  |
 * +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 * |                                         |Tim. |cksys|seq1 |seq0 |seq1 |seq0 |uc   |swit.|loss |
 * |                         T0              |viol.|dis  |ch2  |ch2  |ch1  |ch1   irq  |to   |of   |
 * |                                         |     |drive|irq  |irq  |irq  |irq  |en   |clk  |clock|
 * +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 * |Tim. |cksys|                             |seq1 |seq0 |seq1 |seq0 |seq1 |seq0 |uc   |swit.|loss |
 * |viol.|dis  |             T1              |ch3  |ch3  |ch2  |ch2  |ch1  |ch1   irq  |to   |of   |
 * |     |drive|                             |irq  |irq  |irq  |irq  |irq  |irq  |en   |clk  |clock|
 * +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCSRV_REG_BCR_LOC_MSK           0x0001u
#define RBA_IOEXTFSCSRV_REG_BCR_LOC_POS           0u


/* ---------------------------------------------------------------------------------------------- */
/* ACCESS CRAM Channel 1,2,3 (Selection register is set during runtime)                           */
/* ---------------------------------------------------------------------------------------------- */
/* no offset and length is needed at this point only the RD-WR bit is set */
#define RBA_IOEXTFSCSRV_RD_CRAM                   RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL
#define RBA_IOEXTFSCSRV_WR_CRAM                   RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL

/* ---------------------------------------------------------------------------------------------- */
/* ACCESS DRAM Channel 1+2+3 (offset,length are set during runtime)                               */
/* ---------------------------------------------------------------------------------------------- */
/* no offset and length is needed at this point only the RD-WR bit is set */
#define RBA_IOEXTFSCSRV_RD_DRAM                   RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL
#define RBA_IOEXTFSCSRV_WR_DRAM                   RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL



/* ---------------------------------------------------------------------------------------------- */
/*                                                                                                */
/* T0  eMGS625 specific spi commands                                                              */
/*                                                                                                */
/* ---------------------------------------------------------------------------------------------- */
/* ---------------------------------------------------------------------------------------------- */
/* CHANNEL 1 Configuration register                                                               */
/* ---------------------------------------------------------------------------------------------- */
/*      Command Name                                RD/WR                             OFFSET                                                                                           LENGTH  */
#define RBA_IOEXTFSCSRV_T0_RD_FLASH_ENABLE_CH1    ( RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_FLASH_ENABLE_CH1           << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
/* ------------------------------------------------------------------------------------------- */
#define RBA_IOEXTFSCSRV_T0_WR_CH1                 ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_FLASH_ENABLE_CH1           << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0013u )
#define RBA_IOEXTFSCSRV_T0_WR_FLASH_ENABLE_CH1    ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_FLASH_ENABLE_CH1           << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T0_WR_UNLOCK_WORD_CH1     ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_UNLOCK_REG_CH1             << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T0_UNLOCK_CH_WORD           0xBEEF
#define RBA_IOEXTFSCSRV_T0_WR_START_CONFIG_CH1    ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_START_CONFIG_REG_CH1       << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )

/* ------------------------------------------------------------------------------------------- */
/* CHANNEL 2 Configuration register                                                            */
/* ------------------------------------------------------------------------------------------- */
/*      Command Name                                RD/WR                             OFFSET                                                                                           LENGTH  */
#define RBA_IOEXTFSCSRV_T0_RD_FLASH_ENABLE_CH2    ( RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_FLASH_ENABLE_CH2           << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
/* ------------------------------------------------------------------------------------------- */
#define RBA_IOEXTFSCSRV_T0_WR_CH2                 ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_FLASH_ENABLE_CH2           << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0013u )
#define RBA_IOEXTFSCSRV_T0_WR_FLASH_ENABLE_CH2    ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_FLASH_ENABLE_CH2           << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T0_WR_UNLOCK_WORD_CH2     ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_UNLOCK_REG_CH2             << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )

#define RBA_IOEXTFSCSRV_T0_WR_START_CONFIG_CH2    ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_START_CONFIG_REG_CH2       << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )

/* ------------------------------------------------------------------------------------------- */
/* DIAGNOSIS Configuration register                                                            */
/* ------------------------------------------------------------------------------------------- */
/*      Command Name                                RD/WR                             OFFSET                                                                                           LENGTH  */
#define RBA_IOEXTFSCSRV_T0_WR_LS                  ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_LS1_DIAG_CONFIG1           << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0013u )
#define RBA_IOEXTFSCSRV_T0_WR_HS                  ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_HS1_DIAG_CONFIG1           << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0019u )

/* ------------------------------------------------------------------------------------------- */
/* IO Configuration register                                                                   */
/* ------------------------------------------------------------------------------------------- */
/*      Command Name                                RD/WR                             OFFSET                                                                                           LENGTH  */
#define RBA_IOEXTFSCSRV_T0_WR_IO                  ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_FBK_SENS_SEQ0_CH1          << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x001bu )
#define RBA_IOEXTFSCSRV_T0_WR_IO_DAC              ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_BOOST_DAC                  << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0013u )
#define RBA_IOEXTFSCSRV_T0_WR_HSLS_ACT            ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_HS12_LS_ACT                << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0003u )

/* ------------------------------------------------------------------------------------------- */
/* MAIN Configuration register                                                                 */
/* ------------------------------------------------------------------------------------------- */
/*      Command Name                                RD/WR                             OFFSET                                                                                           LENGTH  */
#define RBA_IOEXTFSCSRV_T0_RD_VIP                 ( RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_CLOCK_PRESCALER            << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x000Au )
#define RBA_IOEXTFSCSRV_T0_RD_MAIN_ERR            ( RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_DRIVER_STATUS              << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0005u )
#define RBA_IOEXTFSCSRV_T0_RD_DRIVER_STATUS       ( RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_DRIVER_STATUS              << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T0_RD_SPI_ERROR           ( RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_SPI_ERROR_CODE             << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T0_RD_ID                  ( RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_IDENTIFIER_REVISION        << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T0_RD_VIP_ERR             ( RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_DRIVER_CONFIG              << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0003u )
#define RBA_IOEXTFSCSRV_T0_RD_CLOCK_BACKUP        ( RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_BACKUP_CLOCK_STATUS        << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T0_RD_SPI_CONFIG          ( RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_SPI_CONFIG                 << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
/* setup expected ident to verify them during ini time ( if a different ident will be found then the ini will be abort ) */
#define RBA_IOEXTFSCSRV_T0_IDENT                  0x9C00u
/* setup minimum revision to verify them during ini time ( if a older revision will be found then the ini will be abort )*/
/*       A-Si         0x00 (PC900685AE)                                                                                  */
/*       AB-Si, AC-Si 0x11 (PC900685AE)                                                                                  */
/*       C-Si         0x22 (PC/SC900685AE)                                                                               */
/*       D-Si         0x33 (PC/SC900714AE                                                                                */
/* no A-silicon support use 0x0011 as minimum revision                                                                   */
/* only  D-silicon and higher support use 0x0022 as minimum revision                                                                   */
#define RBA_IOEXTFSCSRV_T0_REVISION               0x0033u
/* ------------------------------------------------------------------------------------------- */
#define RBA_IOEXTFSCSRV_T0_WR_VIP                 ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_CLOCK_PRESCALER            << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0007u )
#define RBA_IOEXTFSCSRV_T0_WR_PLL_CONFIG          ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_PLL_CONFIG                 << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T0_WR_CLOCK_BACKUP        ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_BACKUP_CLOCK_STATUS        << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T0_WR_VIP2                ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_SPI_CONFIG                 << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0005u )
#define RBA_IOEXTFSCSRV_T0_WR_SPI                 ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_SPI_CONFIG                 << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T0_WR_DEVICE_LOCK         ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_DEVICE_LOCK                << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T0_WR_VIP3                ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_RESET_BEHAVIOUR            << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0002u )
#define RBA_IOEXTFSCSRV_T0_WR_DEVICE_UNLOCK       ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T0_REGADDR_DEVICE_UNLOCK              << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T0_UNLOCK_DEVICE_WORD       0x1337u

#define RBA_IOEXTFSCSRV_T0_WR_SELECTION           ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(0x03FFu                                               << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T0_SELECTION_CRAM_CH1     0x0001u
#define RBA_IOEXTFSCSRV_T0_SELECTION_CRAM_CH2     0x0002u
#define RBA_IOEXTFSCSRV_T0_SELECTION_COMM         0x0104u

/* ------------------------------------------------------------------------------------------- */
/*                                                                                             */
/* T1 eMGS3325 specific spi commands                                                           */
/*                                                                                             */
/* ------------------------------------------------------------------------------------------- */
/* ------------------------------------------------------------------------------------------- */
/* CHANNEL 1 Configuration register                                                            */
/* ------------------------------------------------------------------------------------------- */
/*      Command Name                                RD/WR                             OFFSET                                                                                           LENGTH  */
#define RBA_IOEXTFSCSRV_T1_RD_FLASH_ENABLE_CH1    ( RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_FLASH_ENABLE_CH1           << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
/* ------------------------------------------------------------------------------------------- */
#define RBA_IOEXTFSCSRV_T1_WR_CH1                 ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_FLASH_ENABLE_CH1           << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0014u )
#define RBA_IOEXTFSCSRV_T1_WR_FLASH_ENABLE_CH1    ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_FLASH_ENABLE_CH1           << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T1_WR_UNLOCK_WORD_CH1     ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_UNLOCK_REG_CH1             << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T1_UNLOCK_CH_WORD           0xBEEF
#define RBA_IOEXTFSCSRV_T1_WR_START_CONFIG_CH1    ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_START_CONFIG_REG_PART1_CH1 << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0002u )

/* ------------------------------------------------------------------------------------------- */
/* CHANNEL 2 Configuration register                                                            */
/* ------------------------------------------------------------------------------------------- */
/*      Command Name                                RD/WR                             OFFSET                                                                                           LENGTH  */
#define RBA_IOEXTFSCSRV_T1_RD_FLASH_ENABLE_CH2    ( RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_FLASH_ENABLE_CH2           << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
/* ------------------------------------------------------------------------------------------- */
#define RBA_IOEXTFSCSRV_T1_WR_CH2                 ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_FLASH_ENABLE_CH2           << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0014u )
#define RBA_IOEXTFSCSRV_T1_WR_FLASH_ENABLE_CH2    ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_FLASH_ENABLE_CH2           << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T1_WR_UNLOCK_WORD_CH2     ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_UNLOCK_REG_CH2             << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )

#define RBA_IOEXTFSCSRV_T1_WR_START_CONFIG_CH2    ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_START_CONFIG_REG_PART1_CH2 << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0002u )

/* ------------------------------------------------------------------------------------------- */
/* CHANNEL 3 Configuration register                                                            */
/* ------------------------------------------------------------------------------------------- */
/*      Command Name                                RD/WR                             OFFSET                                                                                           LENGTH  */
#define RBA_IOEXTFSCSRV_T1_RD_FLASH_ENABLE_CH3    ( RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_FLASH_ENABLE_CH3           << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
/* ------------------------------------------------------------------------------------------- */
#define RBA_IOEXTFSCSRV_T1_WR_CH3                 ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_FLASH_ENABLE_CH3           << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0014u )
#define RBA_IOEXTFSCSRV_T1_WR_FLASH_ENABLE_CH3    ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_FLASH_ENABLE_CH3           << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T1_WR_UNLOCK_WORD_CH3     ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_UNLOCK_REG_CH3             << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )

#define RBA_IOEXTFSCSRV_T1_WR_START_CONFIG_CH3    ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_START_CONFIG_REG_PART1_CH3 << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0002u )

/* ------------------------------------------------------------------------------------------- */
/* DIAGNOSIS Configuration register                                                            */
/* ------------------------------------------------------------------------------------------- */
/*      Command Name                                RD/WR                             OFFSET                                                                                           LENGTH  */
#define RBA_IOEXTFSCSRV_T1_WR_LS                  ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_LS1_DIAG_CONFIG1           << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0018u )
#define RBA_IOEXTFSCSRV_T1_WR_HS                  ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_HS1_DIAG_CONFIG1           << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0015u )
#define RBA_IOEXTFSCSRV_T1_WR_DIAGNOSIS_OPTION    ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_DIAGNOSIS_OPTION           << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )

/* ------------------------------------------------------------------------------------------- */
/* IO Configuration register                                                                   */
/* ------------------------------------------------------------------------------------------- */
/*      Command Name                                RD/WR                             OFFSET                                                                                           LENGTH  */
#define RBA_IOEXTFSCSRV_T1_WR_IO                  ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_FBK_SENS_SEQ0_CH1_PART1    << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x001Du )
#define RBA_IOEXTFSCSRV_T1_WR_IO2                 ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_HS_SLEWRATE                << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x000Eu )
#define RBA_IOEXTFSCSRV_T1_WR_IO_DAC              ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_BOOST_DAC                  << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x001Eu )
#define RBA_IOEXTFSCSRV_T1_WR_HSLS_ACT            ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_HS1_LS_ACT                 << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0007u )

/* ------------------------------------------------------------------------------------------- */
/* MAIN Configuration register                                                                 */
/* ------------------------------------------------------------------------------------------- */
/*      Command Name                                RD/WR                             OFFSET                                                                                           LENGTH  */
#define RBA_IOEXTFSCSRV_T1_RD_VIP                 ( RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_CLOCK_PRESCALER            << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x000Au )
#define RBA_IOEXTFSCSRV_T1_RD_VIP_ERR             ( RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_DRIVER_CONFIG_PART1        << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0004u )
#define RBA_IOEXTFSCSRV_T1_RD_MAIN_ERR            ( RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_DRIVER_STATUS              << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0006u )
#define RBA_IOEXTFSCSRV_T1_RD_DRIVER_STATUS       ( RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_DRIVER_STATUS              << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T1_RD_SPI_ERROR           ( RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_SPI_ERROR_CODE             << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T1_RD_ID                  ( RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_IDENTIFIER_REVISION        << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T1_RD_CLOCK_BACKUP        ( RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_BACKUP_CLOCK_STATUS        << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T1_RD_SPI_CONFIG          ( RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_SPI_CONFIG                 << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
/* setup expected ident to verify them during ini time ( if a different ident will be found then the ini will be abort */
#define RBA_IOEXTFSCSRV_T1_IDENT                  0xAE00u
/* setup minimum revision to verify them during ini time ( if a older revision will be found then the ini will be abort     */
/* We want to support only C-Si. But for compatibility reason during the next year we support the old one in parallel       */
/*                               During Ini phase we detect the installed device and init the register and code accordingly */
/*       A-Si         0x00 (PC900715AE)                                                                                     */
/*       AB-Si        0x10 (PC900715AE)                                                                                     */
/*       C-Si         0x21 (PC/CS900715AE) ->new encryption                                                                 */
#define RBA_IOEXTFSCSRV_T1_REVISIONOLD            0x0000u
#ifdef RBA_IOEXTFSCSRV_CFG_SILICON3325_A
    #define RBA_IOEXTFSCSRV_T1_REVISION               0x0000u
#else
    #define RBA_IOEXTFSCSRV_T1_REVISION               0x0021u
#endif

/* ------------------------------------------------------------------------------------------- */
#define RBA_IOEXTFSCSRV_T1_WR_VIP                 ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_CLOCK_PRESCALER            << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0008u )
#define RBA_IOEXTFSCSRV_T1_WR_PLL_CONFIG          ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_PLL_CONFIG                 << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T1_WR_CLOCK_BACKUP        ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_BACKUP_CLOCK_STATUS        << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T1_WR_VIP2                ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_SPI_CONFIG                 << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0004u )
#define RBA_IOEXTFSCSRV_T1_WR_SPI                 ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_SPI_CONFIG                 << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T1_WR_DEVICE_LOCK         ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_DEVICE_LOCK                << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T1_WR_VIP3                ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_RESET_BEHAVIOUR            << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0002u )
#define RBA_IOEXTFSCSRV_T1_WR_DEVICE_UNLOCK       ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(RBA_IOEXTFSCSRV_T1_REGADDR_DEVICE_UNLOCK              << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T1_UNLOCK_DEVICE_WORD       0x1337

#define RBA_IOEXTFSCSRV_T1_WR_SELECTION           ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL | (uint16)(0x03FFu                                               << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT) | 0x0001u )
#define RBA_IOEXTFSCSRV_T1_SELECTION_CRAM_CH1     0x0001u
#define RBA_IOEXTFSCSRV_T1_SELECTION_CRAM_CH2     0x0002u
#define RBA_IOEXTFSCSRV_T1_SELECTION_CRAM_CH3     0x0004u
#define RBA_IOEXTFSCSRV_T1_SELECTION_COMM         0x0104u


/**
 **********************************************************************************************************************
 * \brief   Extern declarations - variables
 **********************************************************************************************************************
 */
#define RBA_IOEXTFSCSRV_START_SEC_PBS_CLEARED_32
#include "rba_IoExtFscSrv_MemMap.h"
extern const rba_IoExtFscSrv_PbC_tst             *  rba_IoExtFscSrv_Pb_pcst;   // defined in rba_IoExtFscSrv_Init.c
#define RBA_IOEXTFSCSRV_STOP_SEC_PBS_CLEARED_32
#include "rba_IoExtFscSrv_MemMap.h"

typedef enum
{
    RBA_IOEXTFSCSRV_STATE_POWER_ON           = 0,
    RBA_IOEXTFSCSRV_STATE_INIT_DONE          = 1,
    RBA_IOEXTFSCSRV_STATE_INI1_DONE          = 2,
    RBA_IOEXTFSCSRV_STATE_INI2_DONE          = 3,
    RBA_IOEXTFSCSRV_STATE_INIEND1_DONE       = 4,
    RBA_IOEXTFSCSRV_STATE_READY              = 5,
    RBA_IOEXTFSCSRV_STATE_READY_1            = 6,
    RBA_IOEXTFSCSRV_STATE_READY_2            = 7
}rba_IoExtFscSrv_stDriver_ten;

#define RBA_IOEXTFSCSRV_START_SEC_VAR_INIT_8
#include "rba_IoExtFscSrv_MemMap.h"
extern rba_IoExtFscSrv_stDriver_ten                 rba_IoExtFscSrv_stDriver_en;
#define RBA_IOEXTFSCSRV_STOP_SEC_VAR_INIT_8
#include "rba_IoExtFscSrv_MemMap.h"

#define RBA_IOEXTFSCSRV_START_SEC_VAR_INIT_32
#include "rba_IoExtFscSrv_MemMap.h"
extern       uint32                                 rba_IoExtFscSrv_Error_u32;
#define RBA_IOEXTFSCSRV_STOP_SEC_VAR_INIT_32
#include "rba_IoExtFscSrv_MemMap.h"

#define RBA_IOEXTFSCSRV_START_SEC_VAR_INIT_32
#include "rba_IoExtFscSrv_MemMap.h"
extern       uint32                                 rba_IoExtFscSrv_SyncStartTime_u32;
#define RBA_IOEXTFSCSRV_STOP_SEC_VAR_INIT_32
#include "rba_IoExtFscSrv_MemMap.h"
#define      RBA_IOEXTFSCSRV_SYNCTIME_EXTCLOCK      100u
#define      RBA_IOEXTFSCSRV_SYNCTIME_EXTCLOCK_MAX  390u

#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscSrv_MemMap.h"
extern const rba_IoExtFscSrv_PbC_tst                rba_IoExtFscSrv_Pb_cast      [ ];
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscSrv_MemMap.h"


#define RBA_IOEXTFSCSRV_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscSrv_MemMap.h"
extern       rba_IoExtFscSrv_Method_tst             rba_IoExtFscSrv_Method_ast   [ ];
extern       rba_IoExtFscSrv_Diag_tst               rba_IoExtFscSrv_Diag_ast     [ ];
extern       rba_IoExtFscSrv_Device_tst             rba_IoExtFscSrv_Device_ast   [ ];
#define RBA_IOEXTFSCSRV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscSrv_MemMap.h"

#define RBA_IOEXTFSCSRV_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscSrv_MemMap.h"
extern       rba_IoExtFscSrv_RegMon_tst             rba_IoExtFscSrv_RegMon_st;
#define RBA_IOEXTFSCSRV_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscSrv_MemMap.h"

/**
 **********************************************************************************************************************
 * \brief   Extern declarations - internal functions
 **********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE_FAST
#include "rba_IoExtFscSrv_MemMap.h"
extern void   rba_IoExtFscSrv_ActvMethod_Callback   (rba_IoExtFscSrv_MethodId_ten  idxMethod_en );
extern void   rba_IoExtFscSrv_Isr_T0_Callback       (uint16  xDev_u16);
extern void   rba_IoExtFscSrv_Isr_T1_Callback       (uint16  xDev_u16);
extern void   rba_IoExtFscSrv_Isr_Handler           (uint16  xDev_u16, uint16  spiErr_u16, uint32 srcIsr_u32 );
extern void   rba_IoExtFscSrv_Dve_Callback          (uint16  xDev_u16);
extern void   rba_IoExtFscSrv_Str_Callback          (uint16  xDev_u16, uint16  xCha_u16 );
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE_FAST
#include "rba_IoExtFscSrv_MemMap.h"

#ifdef RBA_IOEXTFSCSRV_CFG_REGMON_ENABLE
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
extern void   rba_IoExtFscSrv_RegMon                (void);
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
/* RBA_IOEXTFSCSRV_CFG_REGMON_ENABLE */
#endif

/*
 ***************************************************************************************************
 * rba_IoExtFscSrv_SetCommonError
 *
 * Set the given bit position under interrupt suspend
 * call the DET   -> extern FUNC(Std_ReturnType, DET_CODE) Det_ReportError(uint16 ModuleId,
 *                                                                         uint8 InstanceId,
 *                                                                         uint8 ApiId,
 *                                                                         uint8 ErrorId);
 * \param           ApiId_u8    api id where the error occurs
 * \param           ErrId_u8    err id of the error
 *
 * \return          void
 *
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_IoExtFscSrv_SetCommonError( uint8 ApiId_u8, uint8 ErrId_u8 )
{
    /* Set the given bit position under interrupt suspend */
    SchM_Enter_rba_IoExtFscSrv_Error();
    rba_IoExtFscSrv_Error_u32 |= (uint32)(1uL << ErrId_u8);
    SchM_Exit_rba_IoExtFscSrv_Error();

    #if ( RBA_IOEXTFSCSRV_CFG_DEV_ERROR_DETECT == STD_ON )
    /* call the DET */
    /* return code is not evaluated because the interface return always E_OK */
    (void) Det_ReportError( RBA_IOEXTFSCSRV_MODULE_ID,
                            RBA_IOEXTFSCSRV_INSTANCE_ID,
                            ApiId_u8,
                            ErrId_u8 );
    #endif
}

/* RBA_IOEXTFSCSRV_PRIV_H */
#endif
