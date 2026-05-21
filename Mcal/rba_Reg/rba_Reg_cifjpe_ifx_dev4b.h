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

 #ifndef RBA_CIFJPE_IFX_DEV4B_H
 #define RBA_CIFJPE_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_CIFJPE_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module CIFJPE on TC29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 GEN_HEADER;                                      //[0xF00E3800] : JPE Command To Start Stream Header Generation Register
    volatile uint32 ENCODE;                                          //[0xF00E3804] : JPE Start Command To Start JFIF Stream Encoding Register
    volatile uint32 INIT;                                            //[0xF00E3808] : JPE Automatic Configuration Update Register
    volatile uint32 Y_SCALE_EN;                                      //[0xF00E380C] : JPE Y Value Scaling Control Register
    volatile uint32 CBCR_SCALE_EN;                                   //[0xF00E3810] : JPE Cb/Cr Value Scaling Control Register
    volatile uint32 TABLE_FLUSH;                                     //[0xF00E3814] : JPE Header Generation Debug Register
    volatile uint32 ENC_HSIZE;                                       //[0xF00E3818] : JPEG Codec Horizontal Image Size For Encoding Register
    volatile uint32 ENC_VSIZE;                                       //[0xF00E381C] : JPEG Codec Vertical Image Size For Encoding Register
    volatile uint32 PIC_FORMAT;                                      //[0xF00E3820] : JPEG Picture Encoding Format Register
    volatile uint32 RESTART_INTERVAL;                                //[0xF00E3824] : JPE Restart Marker Insertion Register
    volatile uint32 TQ_Y_SELECT;                                     //[0xF00E3828] : Q- table Selector 0 Quant Table For Y Component
    volatile uint32 TQ_U_SELECT;                                     //[0xF00E382C] : Q- table Selector 1, Quant. Table For U Component
    volatile uint32 TQ_V_SELECT;                                     //[0xF00E3830] : Q- table Selector 2 Quant Table For V Component
    volatile uint32 DC_TABLE_SELECT;                                 //[0xF00E3834] : JPE Huffman Table Selector For DC Values Register
    volatile uint32 AC_TABLE_SELECT;                                 //[0xF00E3838] : JPE Huffman Table Selector For AC Values Register
    volatile uint32 TABLE_DATA;                                      //[0xF00E383C] : JPE Table Programming Register
    volatile uint32 TABLE_ID;                                        //[0xF00E3840] : JPE Table Programming Select Register
    volatile uint32 TAC0_LEN;                                        //[0xF00E3844] : JPE Huffman AC Table 0 Length Register
    volatile uint32 TDC0_LEN;                                        //[0xF00E3848] : JPE Huffman DC Table 0 Length Register
    volatile uint32 TAC1_LEN;                                        //[0xF00E384C] : JPE Huffman AC Table 1 Length Register
    volatile uint32 TDC1_LEN;                                        //[0xF00E3850] : JPE Huffman DC Table 1 Length Register
    volatile uint32 RESERVED0[1];                                    //[0xF00E3854...0xF00E3857] : reserved space
    volatile uint32 ENCODER_BUSY;                                    //[0xF00E3858] : JPE Encoder Status Flag Register
    volatile uint32 HEADER_MODE;                                     //[0xF00E385C] : JPE Header Mode Definition Register
    volatile uint32 ENCODE_MODE;                                     //[0xF00E3860] : JPE Encode Mode Register
    volatile uint32 DEBUG;                                           //[0xF00E3864] : JPE Debug Information Register
    volatile uint32 ERROR_IMR;                                       //[0xF00E3868] : JPE Error Interrupt Mask Register
    volatile uint32 ERROR_RIS;                                       //[0xF00E386C] : JPE Error Raw Interrupt Status Register
    volatile uint32 ERROR_MIS;                                       //[0xF00E3870] : JPE Error Masked Interrupt Status Register
    volatile uint32 ERROR_ICR;                                       //[0xF00E3874] : JPE Error Interrupt Clear Register
    volatile uint32 ERROR_ISR;                                       //[0xF00E3878] : JPE Error Interrupt Set Register
    volatile uint32 STATUS_IMR;                                      //[0xF00E387C] : JPEG Status Interrupt Mask Register
    volatile uint32 STATUS_RIS;                                      //[0xF00E3880] : JPEG Status Raw Interrupt Status Register
    volatile uint32 STATUS_MIS;                                      //[0xF00E3884] : JPEG Status Masked Interrupt Status Register
    volatile uint32 STATUS_ICR;                                      //[0xF00E3888] : JPEG Status Interrupt Clear Register
    volatile uint32 STATUS_ISR;                                      //[0xF00E388C] : JPEG Status Interrupt Set Register
} rba_Reg_CIFJPE_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_CIFJPE_tst CIFJPE        RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_CIFJPE_GEN_HEADER_GEN_HEADER (W) */
#define RBA_REG_CIFJPE_GEN_HEADER_GEN_HEADER_POS                           RBA_REG_CIFJPE_UL(0)
#define RBA_REG_CIFJPE_GEN_HEADER_GEN_HEADER_LEN                           RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_ENCODE_ENCODE (W) */
#define RBA_REG_CIFJPE_ENCODE_ENCODE_POS                                   RBA_REG_CIFJPE_UL(0)
#define RBA_REG_CIFJPE_ENCODE_ENCODE_LEN                                   RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_ENCODE_CONT_MODE (RW) */
#define RBA_REG_CIFJPE_ENCODE_CONT_MODE_POS                                RBA_REG_CIFJPE_UL(4)
#define RBA_REG_CIFJPE_ENCODE_CONT_MODE_LEN                                RBA_REG_CIFJPE_UL(2)

/* RBA_REG_CIFJPE_INIT_JP_INIT (W) */
#define RBA_REG_CIFJPE_INIT_JP_INIT_POS                                    RBA_REG_CIFJPE_UL(0)
#define RBA_REG_CIFJPE_INIT_JP_INIT_LEN                                    RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_Y_SCALE_EN_Y_SCALE_EN (RW) */
#define RBA_REG_CIFJPE_Y_SCALE_EN_Y_SCALE_EN_POS                           RBA_REG_CIFJPE_UL(0)
#define RBA_REG_CIFJPE_Y_SCALE_EN_Y_SCALE_EN_LEN                           RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_CBCR_SCALE_EN_CBCR_SCALE_EN (RW) */
#define RBA_REG_CIFJPE_CBCR_SCALE_EN_CBCR_SCALE_EN_POS                     RBA_REG_CIFJPE_UL(0)
#define RBA_REG_CIFJPE_CBCR_SCALE_EN_CBCR_SCALE_EN_LEN                     RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_TABLE_FLUSH_TABLE_FLUSH (RW) */
#define RBA_REG_CIFJPE_TABLE_FLUSH_TABLE_FLUSH_POS                         RBA_REG_CIFJPE_UL(0)
#define RBA_REG_CIFJPE_TABLE_FLUSH_TABLE_FLUSH_LEN                         RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_ENC_HSIZE_ENC_HSIZE (RW) */
#define RBA_REG_CIFJPE_ENC_HSIZE_ENC_HSIZE_POS                             RBA_REG_CIFJPE_UL(0)
#define RBA_REG_CIFJPE_ENC_HSIZE_ENC_HSIZE_LEN                             RBA_REG_CIFJPE_UL(12)

/* RBA_REG_CIFJPE_ENC_VSIZE_ENC_VSIZE (RW) */
#define RBA_REG_CIFJPE_ENC_VSIZE_ENC_VSIZE_POS                             RBA_REG_CIFJPE_UL(0)
#define RBA_REG_CIFJPE_ENC_VSIZE_ENC_VSIZE_LEN                             RBA_REG_CIFJPE_UL(12)

/* RBA_REG_CIFJPE_PIC_FORMAT_ENC_PIC_FORMAT (RW) */
#define RBA_REG_CIFJPE_PIC_FORMAT_ENC_PIC_FORMAT_POS                       RBA_REG_CIFJPE_UL(0)
#define RBA_REG_CIFJPE_PIC_FORMAT_ENC_PIC_FORMAT_LEN                       RBA_REG_CIFJPE_UL(3)

/* RBA_REG_CIFJPE_RESTART_INTERVAL_RESTART_INTERVAL (RW) */
#define RBA_REG_CIFJPE_RESTART_INTERVAL_RESTART_INTERVAL_POS               RBA_REG_CIFJPE_UL(0)
#define RBA_REG_CIFJPE_RESTART_INTERVAL_RESTART_INTERVAL_LEN               RBA_REG_CIFJPE_UL(16)

/* RBA_REG_CIFJPE_TQ_Y_SELECT_TQ0_SELECT (RW) */
#define RBA_REG_CIFJPE_TQ_Y_SELECT_TQ0_SELECT_POS                          RBA_REG_CIFJPE_UL(0)
#define RBA_REG_CIFJPE_TQ_Y_SELECT_TQ0_SELECT_LEN                          RBA_REG_CIFJPE_UL(2)

/* RBA_REG_CIFJPE_TQ_U_SELECT_TQ1_SELECT (RW) */
#define RBA_REG_CIFJPE_TQ_U_SELECT_TQ1_SELECT_POS                          RBA_REG_CIFJPE_UL(0)
#define RBA_REG_CIFJPE_TQ_U_SELECT_TQ1_SELECT_LEN                          RBA_REG_CIFJPE_UL(2)

/* RBA_REG_CIFJPE_TQ_V_SELECT_TQ2_SELECT (RW) */
#define RBA_REG_CIFJPE_TQ_V_SELECT_TQ2_SELECT_POS                          RBA_REG_CIFJPE_UL(0)
#define RBA_REG_CIFJPE_TQ_V_SELECT_TQ2_SELECT_LEN                          RBA_REG_CIFJPE_UL(2)

/* RBA_REG_CIFJPE_DC_TABLE_SELECT_DC_TABLE_SELECT (RW) */
#define RBA_REG_CIFJPE_DC_TABLE_SELECT_DC_TABLE_SELECT_POS                 RBA_REG_CIFJPE_UL(0)
#define RBA_REG_CIFJPE_DC_TABLE_SELECT_DC_TABLE_SELECT_LEN                 RBA_REG_CIFJPE_UL(3)

/* RBA_REG_CIFJPE_AC_TABLE_SELECT_AC_TABLE_SELECT (RW) */
#define RBA_REG_CIFJPE_AC_TABLE_SELECT_AC_TABLE_SELECT_POS                 RBA_REG_CIFJPE_UL(0)
#define RBA_REG_CIFJPE_AC_TABLE_SELECT_AC_TABLE_SELECT_LEN                 RBA_REG_CIFJPE_UL(3)

/* RBA_REG_CIFJPE_TABLE_DATA_TABLE_WDATA_L (W) */
#define RBA_REG_CIFJPE_TABLE_DATA_TABLE_WDATA_L_POS                        RBA_REG_CIFJPE_UL(0)
#define RBA_REG_CIFJPE_TABLE_DATA_TABLE_WDATA_L_LEN                        RBA_REG_CIFJPE_UL(8)

/* RBA_REG_CIFJPE_TABLE_DATA_TABLE_WDATA_H (W) */
#define RBA_REG_CIFJPE_TABLE_DATA_TABLE_WDATA_H_POS                        RBA_REG_CIFJPE_UL(8)
#define RBA_REG_CIFJPE_TABLE_DATA_TABLE_WDATA_H_LEN                        RBA_REG_CIFJPE_UL(8)

/* RBA_REG_CIFJPE_TABLE_ID_TABLE_ID (RW) */
#define RBA_REG_CIFJPE_TABLE_ID_TABLE_ID_POS                               RBA_REG_CIFJPE_UL(0)
#define RBA_REG_CIFJPE_TABLE_ID_TABLE_ID_LEN                               RBA_REG_CIFJPE_UL(4)

/* RBA_REG_CIFJPE_TAC0_LEN_TAC0_LEN (RW) */
#define RBA_REG_CIFJPE_TAC0_LEN_TAC0_LEN_POS                               RBA_REG_CIFJPE_UL(0)
#define RBA_REG_CIFJPE_TAC0_LEN_TAC0_LEN_LEN                               RBA_REG_CIFJPE_UL(8)

/* RBA_REG_CIFJPE_TDC0_LEN_TDC0_LEN (RW) */
#define RBA_REG_CIFJPE_TDC0_LEN_TDC0_LEN_POS                               RBA_REG_CIFJPE_UL(0)
#define RBA_REG_CIFJPE_TDC0_LEN_TDC0_LEN_LEN                               RBA_REG_CIFJPE_UL(8)

/* RBA_REG_CIFJPE_TAC1_LEN_TAC1_LEN (RW) */
#define RBA_REG_CIFJPE_TAC1_LEN_TAC1_LEN_POS                               RBA_REG_CIFJPE_UL(0)
#define RBA_REG_CIFJPE_TAC1_LEN_TAC1_LEN_LEN                               RBA_REG_CIFJPE_UL(8)

/* RBA_REG_CIFJPE_TDC1_LEN_TDC1_LEN (RW) */
#define RBA_REG_CIFJPE_TDC1_LEN_TDC1_LEN_POS                               RBA_REG_CIFJPE_UL(0)
#define RBA_REG_CIFJPE_TDC1_LEN_TDC1_LEN_LEN                               RBA_REG_CIFJPE_UL(8)

/* RBA_REG_CIFJPE_ENCODER_BUSY_CODEC_BUSY (R) */
#define RBA_REG_CIFJPE_ENCODER_BUSY_CODEC_BUSY_POS                         RBA_REG_CIFJPE_UL(0)
#define RBA_REG_CIFJPE_ENCODER_BUSY_CODEC_BUSY_LEN                         RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_HEADER_MODE_HEADER_MODE (RW) */
#define RBA_REG_CIFJPE_HEADER_MODE_HEADER_MODE_POS                         RBA_REG_CIFJPE_UL(0)
#define RBA_REG_CIFJPE_HEADER_MODE_HEADER_MODE_LEN                         RBA_REG_CIFJPE_UL(2)

/* RBA_REG_CIFJPE_ENCODE_MODE_ENCODE_MODE (R) */
#define RBA_REG_CIFJPE_ENCODE_MODE_ENCODE_MODE_POS                         RBA_REG_CIFJPE_UL(0)
#define RBA_REG_CIFJPE_ENCODE_MODE_ENCODE_MODE_LEN                         RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_DEBUG_DEB_QIQ_TABLE_ACC (R) */
#define RBA_REG_CIFJPE_DEBUG_DEB_QIQ_TABLE_ACC_POS                         RBA_REG_CIFJPE_UL(2)
#define RBA_REG_CIFJPE_DEBUG_DEB_QIQ_TABLE_ACC_LEN                         RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_DEBUG_DEB_VLC_ENCODE_BUSY (R) */
#define RBA_REG_CIFJPE_DEBUG_DEB_VLC_ENCODE_BUSY_POS                       RBA_REG_CIFJPE_UL(3)
#define RBA_REG_CIFJPE_DEBUG_DEB_VLC_ENCODE_BUSY_LEN                       RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_DEBUG_DEB_R2B_MEMORY_FULL (R) */
#define RBA_REG_CIFJPE_DEBUG_DEB_R2B_MEMORY_FULL_POS                       RBA_REG_CIFJPE_UL(4)
#define RBA_REG_CIFJPE_DEBUG_DEB_R2B_MEMORY_FULL_LEN                       RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_DEBUG_DEB_VLC_TABLE_BUSY (R) */
#define RBA_REG_CIFJPE_DEBUG_DEB_VLC_TABLE_BUSY_POS                        RBA_REG_CIFJPE_UL(5)
#define RBA_REG_CIFJPE_DEBUG_DEB_VLC_TABLE_BUSY_LEN                        RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_DEBUG_DEB_BAD_TABLE_ACCESS (R) */
#define RBA_REG_CIFJPE_DEBUG_DEB_BAD_TABLE_ACCESS_POS                      RBA_REG_CIFJPE_UL(8)
#define RBA_REG_CIFJPE_DEBUG_DEB_BAD_TABLE_ACCESS_LEN                      RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_ERROR_IMR_VLC_SYMBOL_ERR (RW) */
#define RBA_REG_CIFJPE_ERROR_IMR_VLC_SYMBOL_ERR_POS                        RBA_REG_CIFJPE_UL(4)
#define RBA_REG_CIFJPE_ERROR_IMR_VLC_SYMBOL_ERR_LEN                        RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_ERROR_IMR_DCT_ERR (RW) */
#define RBA_REG_CIFJPE_ERROR_IMR_DCT_ERR_POS                               RBA_REG_CIFJPE_UL(7)
#define RBA_REG_CIFJPE_ERROR_IMR_DCT_ERR_LEN                               RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_ERROR_IMR_R2B_IMG_SIZE_ERR (RW) */
#define RBA_REG_CIFJPE_ERROR_IMR_R2B_IMG_SIZE_ERR_POS                      RBA_REG_CIFJPE_UL(9)
#define RBA_REG_CIFJPE_ERROR_IMR_R2B_IMG_SIZE_ERR_LEN                      RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_ERROR_IMR_VLC_TABLE_ERR (RW) */
#define RBA_REG_CIFJPE_ERROR_IMR_VLC_TABLE_ERR_POS                         RBA_REG_CIFJPE_UL(10)
#define RBA_REG_CIFJPE_ERROR_IMR_VLC_TABLE_ERR_LEN                         RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_ERROR_RIS_VLC_SYMBOL_ERR (R) */
#define RBA_REG_CIFJPE_ERROR_RIS_VLC_SYMBOL_ERR_POS                        RBA_REG_CIFJPE_UL(4)
#define RBA_REG_CIFJPE_ERROR_RIS_VLC_SYMBOL_ERR_LEN                        RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_ERROR_RIS_DCT_ERR (R) */
#define RBA_REG_CIFJPE_ERROR_RIS_DCT_ERR_POS                               RBA_REG_CIFJPE_UL(7)
#define RBA_REG_CIFJPE_ERROR_RIS_DCT_ERR_LEN                               RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_ERROR_RIS_R2B_IMG_SIZE_ERR (R) */
#define RBA_REG_CIFJPE_ERROR_RIS_R2B_IMG_SIZE_ERR_POS                      RBA_REG_CIFJPE_UL(9)
#define RBA_REG_CIFJPE_ERROR_RIS_R2B_IMG_SIZE_ERR_LEN                      RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_ERROR_RIS_VLC_TABLE_ERR (R) */
#define RBA_REG_CIFJPE_ERROR_RIS_VLC_TABLE_ERR_POS                         RBA_REG_CIFJPE_UL(10)
#define RBA_REG_CIFJPE_ERROR_RIS_VLC_TABLE_ERR_LEN                         RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_ERROR_MIS_VLC_SYMBOL_ERR (R) */
#define RBA_REG_CIFJPE_ERROR_MIS_VLC_SYMBOL_ERR_POS                        RBA_REG_CIFJPE_UL(4)
#define RBA_REG_CIFJPE_ERROR_MIS_VLC_SYMBOL_ERR_LEN                        RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_ERROR_MIS_DCT_ERR (R) */
#define RBA_REG_CIFJPE_ERROR_MIS_DCT_ERR_POS                               RBA_REG_CIFJPE_UL(7)
#define RBA_REG_CIFJPE_ERROR_MIS_DCT_ERR_LEN                               RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_ERROR_MIS_R2B_IMG_SIZE_ERR (R) */
#define RBA_REG_CIFJPE_ERROR_MIS_R2B_IMG_SIZE_ERR_POS                      RBA_REG_CIFJPE_UL(9)
#define RBA_REG_CIFJPE_ERROR_MIS_R2B_IMG_SIZE_ERR_LEN                      RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_ERROR_MIS_VLC_TABLE_ERR (R) */
#define RBA_REG_CIFJPE_ERROR_MIS_VLC_TABLE_ERR_POS                         RBA_REG_CIFJPE_UL(10)
#define RBA_REG_CIFJPE_ERROR_MIS_VLC_TABLE_ERR_LEN                         RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_ERROR_ICR_VLC_SYMBOL_ERR (W) */
#define RBA_REG_CIFJPE_ERROR_ICR_VLC_SYMBOL_ERR_POS                        RBA_REG_CIFJPE_UL(4)
#define RBA_REG_CIFJPE_ERROR_ICR_VLC_SYMBOL_ERR_LEN                        RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_ERROR_ICR_DCT_ERR (W) */
#define RBA_REG_CIFJPE_ERROR_ICR_DCT_ERR_POS                               RBA_REG_CIFJPE_UL(7)
#define RBA_REG_CIFJPE_ERROR_ICR_DCT_ERR_LEN                               RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_ERROR_ICR_R2B_IMG_SIZE_ERR (W) */
#define RBA_REG_CIFJPE_ERROR_ICR_R2B_IMG_SIZE_ERR_POS                      RBA_REG_CIFJPE_UL(9)
#define RBA_REG_CIFJPE_ERROR_ICR_R2B_IMG_SIZE_ERR_LEN                      RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_ERROR_ICR_VLC_TABLE_ERR (W) */
#define RBA_REG_CIFJPE_ERROR_ICR_VLC_TABLE_ERR_POS                         RBA_REG_CIFJPE_UL(10)
#define RBA_REG_CIFJPE_ERROR_ICR_VLC_TABLE_ERR_LEN                         RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_ERROR_ISR_VLC_SYMBOL_ERR (W) */
#define RBA_REG_CIFJPE_ERROR_ISR_VLC_SYMBOL_ERR_POS                        RBA_REG_CIFJPE_UL(4)
#define RBA_REG_CIFJPE_ERROR_ISR_VLC_SYMBOL_ERR_LEN                        RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_ERROR_ISR_DCT_ERR (W) */
#define RBA_REG_CIFJPE_ERROR_ISR_DCT_ERR_POS                               RBA_REG_CIFJPE_UL(7)
#define RBA_REG_CIFJPE_ERROR_ISR_DCT_ERR_LEN                               RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_ERROR_ISR_R2B_IMG_SIZE_ERR (W) */
#define RBA_REG_CIFJPE_ERROR_ISR_R2B_IMG_SIZE_ERR_POS                      RBA_REG_CIFJPE_UL(9)
#define RBA_REG_CIFJPE_ERROR_ISR_R2B_IMG_SIZE_ERR_LEN                      RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_ERROR_ISR_VLC_TABLE_ERR (W) */
#define RBA_REG_CIFJPE_ERROR_ISR_VLC_TABLE_ERR_POS                         RBA_REG_CIFJPE_UL(10)
#define RBA_REG_CIFJPE_ERROR_ISR_VLC_TABLE_ERR_LEN                         RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_STATUS_IMR_ENCODE_DONE (RW) */
#define RBA_REG_CIFJPE_STATUS_IMR_ENCODE_DONE_POS                          RBA_REG_CIFJPE_UL(4)
#define RBA_REG_CIFJPE_STATUS_IMR_ENCODE_DONE_LEN                          RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_STATUS_IMR_GEN_HEADER_DONE (RW) */
#define RBA_REG_CIFJPE_STATUS_IMR_GEN_HEADER_DONE_POS                      RBA_REG_CIFJPE_UL(5)
#define RBA_REG_CIFJPE_STATUS_IMR_GEN_HEADER_DONE_LEN                      RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_STATUS_RIS_ENCODE_DONE (R) */
#define RBA_REG_CIFJPE_STATUS_RIS_ENCODE_DONE_POS                          RBA_REG_CIFJPE_UL(4)
#define RBA_REG_CIFJPE_STATUS_RIS_ENCODE_DONE_LEN                          RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_STATUS_RIS_GEN_HEADER_DONE (R) */
#define RBA_REG_CIFJPE_STATUS_RIS_GEN_HEADER_DONE_POS                      RBA_REG_CIFJPE_UL(5)
#define RBA_REG_CIFJPE_STATUS_RIS_GEN_HEADER_DONE_LEN                      RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_STATUS_MIS_ENCODE_DONE (R) */
#define RBA_REG_CIFJPE_STATUS_MIS_ENCODE_DONE_POS                          RBA_REG_CIFJPE_UL(4)
#define RBA_REG_CIFJPE_STATUS_MIS_ENCODE_DONE_LEN                          RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_STATUS_MIS_GEN_HEADER_DONE (R) */
#define RBA_REG_CIFJPE_STATUS_MIS_GEN_HEADER_DONE_POS                      RBA_REG_CIFJPE_UL(5)
#define RBA_REG_CIFJPE_STATUS_MIS_GEN_HEADER_DONE_LEN                      RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_STATUS_ICR_ENCODE_DONE (W) */
#define RBA_REG_CIFJPE_STATUS_ICR_ENCODE_DONE_POS                          RBA_REG_CIFJPE_UL(4)
#define RBA_REG_CIFJPE_STATUS_ICR_ENCODE_DONE_LEN                          RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_STATUS_ICR_GEN_HEADER_DONE (W) */
#define RBA_REG_CIFJPE_STATUS_ICR_GEN_HEADER_DONE_POS                      RBA_REG_CIFJPE_UL(5)
#define RBA_REG_CIFJPE_STATUS_ICR_GEN_HEADER_DONE_LEN                      RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_STATUS_ISR_ENCODE_DONE (W) */
#define RBA_REG_CIFJPE_STATUS_ISR_ENCODE_DONE_POS                          RBA_REG_CIFJPE_UL(4)
#define RBA_REG_CIFJPE_STATUS_ISR_ENCODE_DONE_LEN                          RBA_REG_CIFJPE_UL(1)

/* RBA_REG_CIFJPE_STATUS_ISR_GEN_HEADER_DONE (W) */
#define RBA_REG_CIFJPE_STATUS_ISR_GEN_HEADER_DONE_POS                      RBA_REG_CIFJPE_UL(5)
#define RBA_REG_CIFJPE_STATUS_ISR_GEN_HEADER_DONE_LEN                      RBA_REG_CIFJPE_UL(1)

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
