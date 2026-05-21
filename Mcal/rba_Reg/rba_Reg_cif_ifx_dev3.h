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

#ifndef RBA_CIF_IFX_DEV3_H
#define RBA_CIF_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_CIF_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module CIF on TC27xA
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 H_OFFS;
    volatile uint32 V_OFFS;
    volatile uint32 H_SIZE;
    volatile uint32 V_SIZE;
} rba_Reg_CIF_Off_size_tst;

typedef struct
{
    volatile uint32 H_OFFS_SHD;
    volatile uint32 V_OFFS_SHD;
    volatile uint32 H_SIZE_SHD;
    volatile uint32 V_SIZE_SHD;
} rba_Reg_CIF_Sdw_tst;

typedef struct
{
    volatile uint32 RIS;
    volatile uint32 MIS;
    volatile uint32 ICR;
    volatile uint32 ISR;
} rba_Reg_CIF_Cmn_Int_tst;

typedef struct
{
    volatile uint32 IMSC;
    rba_Reg_CIF_Cmn_Int_tst        CMN;
} rba_Reg_CIF_Int_tst;

typedef struct
{
    volatile uint32 IMR;
    rba_Reg_CIF_Cmn_Int_tst        UNIT;
} rba_Reg_CIF_Jpe_tst;

typedef struct
{
    volatile uint32 BASE_AD_INIT;                                    //[0xF00E3408] : Memory Interface Base Address For Main Picture Y Component, JPEG or RAW Data Register
    volatile uint32 SIZE_INIT;                                       //[0xF00E340C] : Memory Interface Size of main picture Y component, JPEG or RAW data Register
    volatile uint32 OFFS_CNT_INIT;                                   //[0xF00E3410] : Memory Interface Offset Counter Init Value For Main Picture Y, JPEG or RAW Data Register
    volatile uint32 OFFS_CNT_START;
} rba_Reg_CIF_Init_tst;

typedef struct
{
    volatile uint32 BASE_AD_SHD;                                     //[0xF00E3478] : Memory Interface Base Address Shadow Register For Main Picture Y Component, JPEG Register
    volatile uint32 SIZE_SHD;                                        //[0xF00E347C] : Memory Interface Size Shadow Register of Main Picture Y Component,JPEG or RAW Data Register
    volatile uint32 OFFS_CNT_SHD;                                    //[0xF00E3480] : Memory Interface Current Offset Counter of Main Picture Y Component JPEG or RAW Register
} rba_Reg_CIF_Shd_tst;

typedef struct
{
    volatile uint32 IC_CTRL;                                         //[0xF00E4900] : Extra Path 1 Image Cropping Control Register
    volatile uint32 IC_RECENTER;                                     //[0xF00E4904] : Extra Path 1 Image Cropping Recenter Register
    rba_Reg_CIF_Off_size_tst       OFF_IC;
    volatile uint32 IC_MAX_DX;                                       //[0xF00E4918] : Extra Path 1 Image Cropping Maximum Horizontal Displacement Register
    volatile uint32 IC_MAX_DY;                                       //[0xF00E491C] : Extra Path 1 Image Cropping Maximum Vertical Displacement Register
    volatile uint32 IC_DISPLACE;                                     //[0xF00E4920] : Extra Path 1 Image Cropping Camera Displacement Register
    rba_Reg_CIF_Sdw_tst            SDW_IC;
    volatile uint32 RESERVED17[51];                                  //[0xF00E4934...0xF00E49FF] : reserved space
} rba_Reg_CIF_Ep_tst;

typedef struct
{
    volatile uint32 CTRL;                                            //[0xF00E5500] : Memory Interface Extra Path 1 Control Register
    volatile uint32 INIT;                                            //[0xF00E5504] : Memory Interface Extra Path 1 Control Register For Address Init And Skip Function Register
    rba_Reg_CIF_Init_tst           INIT_MIEP;
    volatile uint32 IRQ_OFFS_INIT;                                   //[0xF00E5518] : Memory Interface Fill Level Interrupt Offset Value For Extra Path 1 Register
    volatile uint32 CTRL_SHD;                                        //[0xF00E551C] : Memory Interface Extra Path 1 Control Internal Shadow Register
    rba_Reg_CIF_Shd_tst            SHD_MIEP;
    volatile uint32 IRQ_OFFS_SHD;                                    //[0xF00E552C] : Memory Interface Shadow Register of Fill Level Interrupt Offset Value For Extra Path 1 Register
} rba_Reg_CIF_Mirba_Ep_tst;

typedef struct
{
    volatile uint32 BBB_CLC;                                         //[0xF00E1F00] : Clock Control Register
    volatile uint32 BBB_MODID;                                       //[0xF00E1F04] : Module Identification Register
    volatile uint32 BBB_GPCTL;                                       //[0xF00E1F08] : General Purpose Control Register
    volatile uint32 BBB_ACCEN[2];                                    //[0xF00E1F0C...0xF00E1F10] : Access Enable Register 0
    volatile uint32 BBB_KRST[2];                                     //[0xF00E1F14...0xF00E1F18] : Kernel Reset Register 0
    volatile uint32 BBB_KRSTCLR;                                     //[0xF00E1F1C] : Kernel Reset Status Clear Register
    volatile uint32 RESERVED0[56];                                   //[0xF00E1F20...0xF00E1FFF] : reserved space
    volatile uint32 CCL;                                             //[0xF00E2000] : Clock Control Register
    volatile uint32 RESERVED1[1];                                    //[0xF00E2004...0xF00E2007] : reserved space
    volatile uint32 ID;                                              //[0xF00E2008] : CIF Revision Identification Register
    volatile uint32 RESERVED2[1];                                    //[0xF00E200C...0xF00E200F] : reserved space
    volatile uint32 ICCL;                                            //[0xF00E2010] : CIF Internal Clock Control Register
    volatile uint32 IRCL;                                            //[0xF00E2014] : CIF Internal Reset Control Register
    volatile uint32 DPCL;                                            //[0xF00E2018] : CIF Data Path Control Register
    volatile uint32 RESERVED3[249];                                  //[0xF00E201C...0xF00E23FF] : reserved space
    volatile uint32 ISP_CTRL;                                        //[0xF00E2400] : ISP Global Control Register
    volatile uint32 ISP_ACQ_PROP;                                    //[0xF00E2404] : ISP Acquisition Properties Register
    rba_Reg_CIF_Off_size_tst       ISP_ACQ;
    volatile uint32 ISP_ACQ_NR_FRAMES;                               //[0xF00E2418] : ISP Acquisition Number of Frames Register
    volatile uint32 RESERVED4[94];                                   //[0xF00E241C...0xF00E2593] : reserved space
    rba_Reg_CIF_Off_size_tst       OFF_ISP_OUT;
    volatile uint32 RESERVED5[1];                                    //[0xF00E25A4...0xF00E25A7] : reserved space
    volatile uint32 ISP_FLAGS_SHD;                                   //[0xF00E25A8] : ISP Shadow Flags Register
    rba_Reg_CIF_Sdw_tst            ISP_OUT;
    rba_Reg_CIF_Int_tst            ISP;
    volatile uint32 RESERVED6[27];                                   //[0xF00E25D0...0xF00E263B] : reserved space
    volatile uint32 ISP_ERR;                                         //[0xF00E263C] : ISP Error Register
    volatile uint32 ISP_ERR_CLR;                                     //[0xF00E2640] : ISP Error Clear Register
    volatile uint32 ISP_FRAME_COUNT;                                 //[0xF00E2644] : ISP Frame Counter Register
    volatile uint32 RESERVED7[878];                                  //[0xF00E2648...0xF00E33FF] : reserved space
    volatile uint32 MI_CTRL;                                         //[0xF00E3400] : Memory Interface Global Control Register
    volatile uint32 MI_INIT;                                         //[0xF00E3404] : Memory Interface Control Register For Address Init And Skip Function Register
    rba_Reg_CIF_Init_tst           INIT_MI_MP_Y;
    volatile uint32 MI_MP_Y_IRQ_OFFS_INIT;                           //[0xF00E3418] : Memory Interface Fill Level Interrupt Offset Value For Main Picture Y, JPEG or RAW Data Register
    rba_Reg_CIF_Init_tst           INIT_MI_MP_CB;
    rba_Reg_CIF_Init_tst           INIT_MI_MP_CR;
    volatile uint32 RESERVED8[13];                                   //[0xF00E343C...0xF00E346F] : reserved space
    volatile uint32 MI_BYTE_CNT;                                     //[0xF00E3470] : Memory Interface Counter Value of JPEG or RAW Data Bytes Register
    volatile uint32 MI_CTRL_SHD;                                     //[0xF00E3474] : Memory Interface Global Control Internal Shadow Register
    rba_Reg_CIF_Shd_tst            SDW_MI_MP_Y;
    volatile uint32 MI_MP_Y_IRQ_OFFS_SHD;                            //[0xF00E3484] : Memory Interface Shadow Register of Fill Level Interrupt Offset Value For Main Picture Y Register
    rba_Reg_CIF_Shd_tst            SDW_MI_MP_CB;
    rba_Reg_CIF_Shd_tst            SDW_MI_MP_CR;
    volatile uint32 RESERVED9[22];                                   //[0xF00E34A0...0xF00E34F7] : reserved space
    rba_Reg_CIF_Int_tst            MI;
    volatile uint32 MI_STATUS;                                       //[0xF00E350C] : MI Status Register
    volatile uint32 MI_STATUS_CLR;                                   //[0xF00E3510] : MI Status Clear Register
    volatile uint32 RESERVED10[187];                                 //[0xF00E3514...0xF00E37FF] : reserved space
    volatile uint32 JPE_GEN_HEADER;                                  //[0xF00E3800] : JPE Command To Start Stream Header Generation Register
    volatile uint32 JPE_ENCODE;                                      //[0xF00E3804] : JPE Start Command To Start JFIF Stream Encoding Register
    volatile uint32 JPE_INIT;                                        //[0xF00E3808] : JPE Automatic Configuration Update Register
    volatile uint32 JPE_Y_SCALE_EN;                                  //[0xF00E380C] : JPE Y Value Scaling Control Register
    volatile uint32 JPE_CBCR_SCALE_EN;                               //[0xF00E3810] : JPE Cb/Cr Value Scaling Control Register
    volatile uint32 JPE_TABLE_FLUSH;                                 //[0xF00E3814] : JPE Header Generation Debug Register
    volatile uint32 JPE_ENC_HSIZE;                                   //[0xF00E3818] : JPEG Codec Horizontal Image Size For Encoding Register
    volatile uint32 JPE_ENC_VSIZE;                                   //[0xF00E381C] : JPEG Codec Vertical Image Size For Encoding Register
    volatile uint32 JPE_PIC_FORMAT;                                  //[0xF00E3820] : JPEG Picture Encoding Format Register
    volatile uint32 JPE_RESTART_INTERVAL;                            //[0xF00E3824] : JPE Restart Marker Insertion Register
    volatile uint32 JPE_TQ_Y_SELECT;                                 //[0xF00E3828] : Q- table Selector 0 Quant Table For Y Component
    volatile uint32 JPE_TQ_U_SELECT;                                 //[0xF00E382C] : Q- table Selector 1, Quant. Table For U Component
    volatile uint32 JPE_TQ_V_SELECT;                                 //[0xF00E3830] : Q- table Selector 2 Quant Table For V Component
    volatile uint32 JPE_DC_TABLE_SELECT;                             //[0xF00E3834] : JPE Huffman Table Selector For DC Values Register
    volatile uint32 JPE_AC_TABLE_SELECT;                             //[0xF00E3838] : JPE Huffman Table Selector For AC Values Register
    volatile uint32 JPE_TABLE_DATA;                                  //[0xF00E383C] : JPE Table Programming Register
    volatile uint32 JPE_TABLE_ID;                                    //[0xF00E3840] : JPE Table Programming Select Register
    volatile uint32 JPE_TAC0_LEN;                                    //[0xF00E3844] : JPE Huffman AC Table 0 Length Register
    volatile uint32 JPE_TDC0_LEN;                                    //[0xF00E3848] : JPE Huffman DC Table 0 Length Register
    volatile uint32 JPE_TAC1_LEN;                                    //[0xF00E384C] : JPE Huffman AC Table 1 Length Register
    volatile uint32 JPE_TDC1_LEN;                                    //[0xF00E3850] : JPE Huffman DC Table 1 Length Register
    volatile uint32 RESERVED11[1];                                   //[0xF00E3854...0xF00E3857] : reserved space
    volatile uint32 JPE_ENCODER_BUSY;                                //[0xF00E3858] : JPE Encoder Status Flag Register
    volatile uint32 JPE_HEADER_MODE;                                 //[0xF00E385C] : JPE Header Mode Definition Register
    volatile uint32 JPE_ENCODE_MODE;                                 //[0xF00E3860] : JPE Encode Mode Register
    volatile uint32 JPE_DEBUG;                                       //[0xF00E3864] : JPE Debug Information Register
    rba_Reg_CIF_Jpe_tst            ERROR;
    rba_Reg_CIF_Jpe_tst            STATUS;
    volatile uint32 RESERVED12[668];                                 //[0xF00E3890...0xF00E42FF] : reserved space
    volatile uint32 ISPIS_CTRL;                                      //[0xF00E4300] : ISP Image Stabilization Control Register
    volatile uint32 ISPIS_RECENTER;                                  //[0xF00E4304] : ISP Image Stabilization Recenter Register
    rba_Reg_CIF_Off_size_tst       OFF_ISPIS;
    volatile uint32 ISPIS_MAX_DX;                                    //[0xF00E4318] : ISP Image Stabilization Maximum Horizontal Displacement Register
    volatile uint32 ISPIS_MAX_DY;                                    //[0xF00E431C] : ISP Image Stabilization Maximum Vertical Displacement Register
    volatile uint32 ISPIS_DISPLACE;                                  //[0xF00E4320] : ISP Image Stabilization Camera Displacement Register
    rba_Reg_CIF_Sdw_tst            SDW_ISPIS;
    volatile uint32 RESERVED13[51];                                  //[0xF00E4334...0xF00E43FF] : reserved space
    volatile uint32 WD_CTRL;                                         //[0xF00E4400] : Watchdog Control Register
    volatile uint32 WD_V_TIMEOUT;                                    //[0xF00E4404] : Watchdog Vertical Timeout Register
    volatile uint32 WD_H_TIMEOUT;                                    //[0xF00E4408] : Watchdog Horizontal Timeout Register
    rba_Reg_CIF_Int_tst            WD;
    volatile uint32 RESERVED14[56];                                  //[0xF00E4420...0xF00E44FF] : reserved space
    volatile uint32 LDS_CTRL;                                        //[0xF00E4500] : Linear Downscaler Control Register
    volatile uint32 LDS_FAC;                                         //[0xF00E4504] : Linear Downscaler Factor Register
    volatile uint32 RESERVED15[126];                                 //[0xF00E4508...0xF00E46FF] : reserved space
    volatile uint32 DP_CTRL;                                         //[0xF00E4700] : Debug Path Control Register
    volatile uint32 DP_PDIV_CTRL;                                    //[0xF00E4704] : Debug Path Predivider Control Register
    volatile uint32 DP_FLC_STAT;                                     //[0xF00E4708] : Debug Path Frame/Line Counter Status Register
    volatile uint32 DP_PDIV_STAT;                                    //[0xF00E470C] : Debug Path Predivider Counter Status Register
    volatile uint32 DP_TSC_STAT;                                     //[0xF00E4710] : Debug Path Timestamp Counter Status Register
    volatile uint32 DP_UDS_1;                                        //[0xF00E4714] : Debug Path User Defined Symbol 1 Register
    volatile uint32 DP_UDS_2;                                        //[0xF00E4718] : Debug Path User Defined Symbol 2 Register
    volatile uint32 DP_UDS_3;                                        //[0xF00E471C] : Debug Path User Defined Symbol 3 Register
    volatile uint32 DP_UDS_4;                                        //[0xF00E4720] : Debug Path User Defined Symbol 4 Register
    volatile uint32 DP_UDS_5;                                        //[0xF00E4724] : Debug Path User Defined Symbol 5 Register
    volatile uint32 DP_UDS_6;                                        //[0xF00E4728] : Debug Path User Defined Symbol 6 Register
    volatile uint32 DP_UDS_7;                                        //[0xF00E472C] : Debug Path User Defined Symbol 7 Register
    volatile uint32 DP_UDS_8;                                        //[0xF00E4730] : Debug Path User Defined Symbol 8 Register
    volatile uint32 RESERVED16[115];                                 //[0xF00E4734...0xF00E48FF] : reserved space
    rba_Reg_CIF_Ep_tst             EP_1;
    rba_Reg_CIF_Ep_tst             EP_2;
    rba_Reg_CIF_Ep_tst             EP_3;
    rba_Reg_CIF_Ep_tst             EP_4;
    rba_Reg_CIF_Ep_tst             EP_5;
    volatile uint32 RESERVED17[384];                                 //[0xF00E4D34...0xF00E53FF] : reserved space
    volatile uint32 MIEP_STA_ERR;                                    //[0xF00E5400] : Extra Path Error Register
    volatile uint32 MIEP_STA_ERR_CLR;                                //[0xF00E5404] : Extra Path Error Clear Register
    rba_Reg_CIF_Int_tst            MIEP;
    volatile uint32 RESERVED18[57];                                  //[0xF00E541C...0xF00E54FF] : reserved space
    rba_Reg_CIF_Mirba_Ep_tst       MIEP_1;
    volatile uint32 RESERVED19[52];                                  //[0xF00E5530...0xF00E55FF] : reserved space
    rba_Reg_CIF_Mirba_Ep_tst       MIEP_2;
    volatile uint32 RESERVED20[52];                                  //[0xF00E5630...0xF00E56FF] : reserved space
    rba_Reg_CIF_Mirba_Ep_tst       MIEP_3;
    volatile uint32 RESERVED21[52];                                  //[0xF00E5730...0xF00E57FF] : reserved space
    rba_Reg_CIF_Mirba_Ep_tst       MIEP_4;
    volatile uint32 RESERVED22[52];                                  //[0xF00E5830...0xF00E58FF] : reserved space
    rba_Reg_CIF_Mirba_Ep_tst       MIEP_5;
} rba_Reg_CIF_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_CIF_tst CIF              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_CIF_BBB_CLC_DISR (rw) */
#define RBA_REG_CIF_BBB_CLC_DISR_POS                                       RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_BBB_CLC_DISR_LEN                                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_CLC_DISS (rh) */
#define RBA_REG_CIF_BBB_CLC_DISS_POS                                       RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_BBB_CLC_DISS_LEN                                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_MODID_MOD_REV (r) */
#define RBA_REG_CIF_BBB_MODID_MODREV_POS                                   RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_BBB_MODID_MODREV_LEN                                   RBA_REG_CIF_UL(8)

/* RBA_REG_CIF_BBB_MODID_MOD_TYPE (r) */
#define RBA_REG_CIF_BBB_MODID_MODTYPE_POS                                  RBA_REG_CIF_UL(8)
#define RBA_REG_CIF_BBB_MODID_MODTYPE_LEN                                  RBA_REG_CIF_UL(8)

/* RBA_REG_CIF_BBB_MODID_MOD_NUMBER (r) */
#define RBA_REG_CIF_BBB_MODID_MODNUMBER_POS                                RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_BBB_MODID_MODNUMBER_LEN                                RBA_REG_CIF_UL(16)

/* RBA_REG_CIF_BBB_ACCENx_EN0 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN0_POS                                     RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_BBB_ACCENx_EN0_LEN                                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN1 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN1_POS                                     RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_BBB_ACCENx_EN1_LEN                                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN2 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN2_POS                                     RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_BBB_ACCENx_EN2_LEN                                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN3 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN3_POS                                     RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_BBB_ACCENx_EN3_LEN                                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN4 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN4_POS                                     RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_BBB_ACCENx_EN4_LEN                                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN5 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN5_POS                                     RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_BBB_ACCENx_EN5_LEN                                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN6 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN6_POS                                     RBA_REG_CIF_UL(6)
#define RBA_REG_CIF_BBB_ACCENx_EN6_LEN                                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN7 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN7_POS                                     RBA_REG_CIF_UL(7)
#define RBA_REG_CIF_BBB_ACCENx_EN7_LEN                                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN8 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN8_POS                                     RBA_REG_CIF_UL(8)
#define RBA_REG_CIF_BBB_ACCENx_EN8_LEN                                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN9 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN9_POS                                     RBA_REG_CIF_UL(9)
#define RBA_REG_CIF_BBB_ACCENx_EN9_LEN                                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN10 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN10_POS                                    RBA_REG_CIF_UL(10)
#define RBA_REG_CIF_BBB_ACCENx_EN10_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN11 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN11_POS                                    RBA_REG_CIF_UL(11)
#define RBA_REG_CIF_BBB_ACCENx_EN11_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN12 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN12_POS                                    RBA_REG_CIF_UL(12)
#define RBA_REG_CIF_BBB_ACCENx_EN12_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN13 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN13_POS                                    RBA_REG_CIF_UL(13)
#define RBA_REG_CIF_BBB_ACCENx_EN13_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN14 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN14_POS                                    RBA_REG_CIF_UL(14)
#define RBA_REG_CIF_BBB_ACCENx_EN14_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN15 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN15_POS                                    RBA_REG_CIF_UL(15)
#define RBA_REG_CIF_BBB_ACCENx_EN15_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN16 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN16_POS                                    RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_BBB_ACCENx_EN16_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN17 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN17_POS                                    RBA_REG_CIF_UL(17)
#define RBA_REG_CIF_BBB_ACCENx_EN17_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN18 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN18_POS                                    RBA_REG_CIF_UL(18)
#define RBA_REG_CIF_BBB_ACCENx_EN18_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN19 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN19_POS                                    RBA_REG_CIF_UL(19)
#define RBA_REG_CIF_BBB_ACCENx_EN19_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN20 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN20_POS                                    RBA_REG_CIF_UL(20)
#define RBA_REG_CIF_BBB_ACCENx_EN20_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN21 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN21_POS                                    RBA_REG_CIF_UL(21)
#define RBA_REG_CIF_BBB_ACCENx_EN21_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN22 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN22_POS                                    RBA_REG_CIF_UL(22)
#define RBA_REG_CIF_BBB_ACCENx_EN22_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN23 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN23_POS                                    RBA_REG_CIF_UL(23)
#define RBA_REG_CIF_BBB_ACCENx_EN23_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN24 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN24_POS                                    RBA_REG_CIF_UL(24)
#define RBA_REG_CIF_BBB_ACCENx_EN24_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN25 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN25_POS                                    RBA_REG_CIF_UL(25)
#define RBA_REG_CIF_BBB_ACCENx_EN25_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN26 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN26_POS                                    RBA_REG_CIF_UL(26)
#define RBA_REG_CIF_BBB_ACCENx_EN26_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN27 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN27_POS                                    RBA_REG_CIF_UL(27)
#define RBA_REG_CIF_BBB_ACCENx_EN27_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN28 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN28_POS                                    RBA_REG_CIF_UL(28)
#define RBA_REG_CIF_BBB_ACCENx_EN28_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN29 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN29_POS                                    RBA_REG_CIF_UL(29)
#define RBA_REG_CIF_BBB_ACCENx_EN29_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN30 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN30_POS                                    RBA_REG_CIF_UL(30)
#define RBA_REG_CIF_BBB_ACCENx_EN30_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_ACCENx_EN31 (rw) */
#define RBA_REG_CIF_BBB_ACCENx_EN31_POS                                    RBA_REG_CIF_UL(31)
#define RBA_REG_CIF_BBB_ACCENx_EN31_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_KRST0_RST (rwh) */
#define RBA_REG_CIF_BBB_KRST0_RST_POS                                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_BBB_KRST0_RST_LEN                                      RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_KRST0_RSTSTAT (rh) */
#define RBA_REG_CIF_BBB_KRST0_RSTSTAT_POS                                  RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_BBB_KRST0_RSTSTAT_LEN                                  RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_KRST1_RST (rwh) */
#define RBA_REG_CIF_BBB_KRST1_RST_POS                                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_BBB_KRST1_RST_LEN                                      RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_BBB_KRSTCLR_CLR (w) */
#define RBA_REG_CIF_BBB_KRSTCLR_CLR_POS                                    RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_BBB_KRSTCLR_CLR_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_CCL_CIF_CCLFDIS (rw) */
#define RBA_REG_CIF_CCL_CIF_CCLFDIS_POS                                    RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_CCL_CIF_CCLFDIS_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_CCL_CIF_CCLDISS (r) */
#define RBA_REG_CIF_CCL_CIF_CCLDISS_POS                                    RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_CCL_CIF_CCLDISS_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ID_MOD_NUM (r) */
#define RBA_REG_CIF_ID_MOD_NUM_POS                                         RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_ID_MOD_NUM_LEN                                         RBA_REG_CIF_UL(16)

/* RBA_REG_CIF_ID_MOD_TYPE (r) */
#define RBA_REG_CIF_ID_MODTYPE_POS                                         RBA_REG_CIF_UL(8)
#define RBA_REG_CIF_ID_MODTYPE_LEN                                         RBA_REG_CIF_UL(8)

/* RBA_REG_CIF_ID_MOD_REV (r) */
#define RBA_REG_CIF_ID_MODREV_POS                                          RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ID_MODREV_LEN                                          RBA_REG_CIF_UL(8)

/* RBA_REG_CIF_ICCL_CIF_DEBUG_PATH_CLK_EN (rw) */
#define RBA_REG_CIF_ICCL_CIF_DEBUG_PATH_CLK_EN_POS                         RBA_REG_CIF_UL(19)
#define RBA_REG_CIF_ICCL_CIF_DEBUG_PATH_CLK_EN_LEN                         RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ICCL_CIF_EXTRA_PATHS_CLK_ENABLE (rw) */
#define RBA_REG_CIF_ICCL_CIF_EXTRA_PATHS_CLK_ENABLE_POS                    RBA_REG_CIF_UL(18)
#define RBA_REG_CIF_ICCL_CIF_EXTRA_PATHS_CLK_ENABLE_LEN                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ICCL_CIF_LIN_DSCALER_CLK_ENABLE (rw) */
#define RBA_REG_CIF_ICCL_CIF_LIN_DSCALER_CLK_ENABLE_POS                    RBA_REG_CIF_UL(17)
#define RBA_REG_CIF_ICCL_CIF_LIN_DSCALER_CLK_ENABLE_LEN                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ICCL_CIF_WATCHDOG_CLK_ENABLE (rw) */
#define RBA_REG_CIF_ICCL_CIF_WATCHDOG_CLK_ENABLE_POS                       RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_ICCL_CIF_WATCHDOG_CLK_ENABLE_LEN                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ICCL_CIF_MI_CLK_ENABLE (rw) */
#define RBA_REG_CIF_ICCL_CIF_MI_CLK_ENABLE_POS                             RBA_REG_CIF_UL(6)
#define RBA_REG_CIF_ICCL_CIF_MI_CLK_ENABLE_LEN                             RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ICCL_CIF_JPEG_CLK_ENABLE (rw) */
#define RBA_REG_CIF_ICCL_CIF_JPEG_CLK_ENABLE_POS                           RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_ICCL_CIF_JPEG_CLK_ENABLE_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ICCL_CIF_ISP_CLK_ENABLE (rw) */
#define RBA_REG_CIF_ICCL_CIF_ISP_CLK_ENABLE_POS                            RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ICCL_CIF_ISP_CLK_ENABLE_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_IRCL_CIF_DEBUG_PATH_RST (rw) */
#define RBA_REG_CIF_IRCL_CIF_DEBUG_PATH_RST_POS                            RBA_REG_CIF_UL(19)
#define RBA_REG_CIF_IRCL_CIF_DEBUG_PATH_RST_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_IRCL_CIF_EXTRA_PATHS_RST (rw) */
#define RBA_REG_CIF_IRCL_CIF_EXTRA_PATHS_RST_POS                           RBA_REG_CIF_UL(18)
#define RBA_REG_CIF_IRCL_CIF_EXTRA_PATHS_RST_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_IRCL_CIF_LIN_DSCALER_RST (rw) */
#define RBA_REG_CIF_IRCL_CIF_LIN_DSCALER_RST_POS                           RBA_REG_CIF_UL(17)
#define RBA_REG_CIF_IRCL_CIF_LIN_DSCALER_RST_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_IRCL_CIF_WATCHDOG_RST (rw) */
#define RBA_REG_CIF_IRCL_CIF_WATCHDOG_RST_POS                              RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_IRCL_CIF_WATCHDOG_RST_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_IRCL_CIF_GLOBAL_RST (rw) */
#define RBA_REG_CIF_IRCL_CIF_GLOBAL_RST_POS                                RBA_REG_CIF_UL(7)
#define RBA_REG_CIF_IRCL_CIF_GLOBAL_RST_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_IRCL_CIF_MI_SOFT_RST (rw) */
#define RBA_REG_CIF_IRCL_CIF_MI_SOFT_RST_POS                               RBA_REG_CIF_UL(6)
#define RBA_REG_CIF_IRCL_CIF_MI_SOFT_RST_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_IRCL_CIF_JPEG_SOFT_RST (rw) */
#define RBA_REG_CIF_IRCL_CIF_JPEG_SOFT_RST_POS                             RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_IRCL_CIF_JPEG_SOFT_RST_LEN                             RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_IRCL_CIF_YCS_SOFT_RST (rw) */
#define RBA_REG_CIF_IRCL_CIF_YCS_SOFT_RST_POS                              RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_IRCL_CIF_YCS_SOFT_RST_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_IRCL_CIF_ISP_SOFT_RST (rw) */
#define RBA_REG_CIF_IRCL_CIF_ISP_SOFT_RST_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_IRCL_CIF_ISP_SOFT_RST_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_DPCL_IF_SELECT (rw) */
#define RBA_REG_CIF_DPCL_IF_SELECT_POS                                     RBA_REG_CIF_UL(8)
#define RBA_REG_CIF_DPCL_IF_SELECT_LEN                                     RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_DPCL_CIF_CHAN_MODE (rw) */
#define RBA_REG_CIF_DPCL_CIF_CHAN_MODE_POS                                 RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_DPCL_CIF_CHAN_MODE_LEN                                 RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_DPCL_CIF_MP_MUX (rw) */
#define RBA_REG_CIF_DPCL_CIF_MP_MUX_POS                                    RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_DPCL_CIF_MP_MUX_LEN                                    RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_ISP_CTRL_ISP_CSM_C_RANGE (rw) */
#define RBA_REG_CIF_ISP_CTRL_ISP_CSM_C_RANGE_POS                           RBA_REG_CIF_UL(14)
#define RBA_REG_CIF_ISP_CTRL_ISP_CSM_C_RANGE_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_CTRL_ISP_CSM_Y_RANGE (rw) */
#define RBA_REG_CIF_ISP_CTRL_ISP_CSM_Y_RANGE_POS                           RBA_REG_CIF_UL(13)
#define RBA_REG_CIF_ISP_CTRL_ISP_CSM_Y_RANGE_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_CTRL_ISP_GEN_CFG_UPD (w) */
#define RBA_REG_CIF_ISP_CTRL_ISP_GEN_CFG_UPD_POS                           RBA_REG_CIF_UL(10)
#define RBA_REG_CIF_ISP_CTRL_ISP_GEN_CFG_UPD_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_CTRL_ISP_CFG_UPD (w) */
#define RBA_REG_CIF_ISP_CTRL_ISP_CFG_UPD_POS                               RBA_REG_CIF_UL(9)
#define RBA_REG_CIF_ISP_CTRL_ISP_CFG_UPD_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_CTRL_ISP_INFORM_ENABLE (rw) */
#define RBA_REG_CIF_ISP_CTRL_ISP_INFORM_ENABLE_POS                         RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_ISP_CTRL_ISP_INFORM_ENABLE_LEN                         RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_CTRL_ISP_MODE (rw) */
#define RBA_REG_CIF_ISP_CTRL_ISP_MODE_POS                                  RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_ISP_CTRL_ISP_MODE_LEN                                  RBA_REG_CIF_UL(3)

/* RBA_REG_CIF_ISP_CTRL_ISP_ENABLE (rw) */
#define RBA_REG_CIF_ISP_CTRL_ISP_ENABLE_POS                                RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISP_CTRL_ISP_ENABLE_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ACQ_PROP_INPUT_SELECTION_NO_APP (rw) */
#define RBA_REG_CIF_ISP_ACQ_PROP_INPUT_SELECTION_NO_APP_POS                RBA_REG_CIF_UL(20)
#define RBA_REG_CIF_ISP_ACQ_PROP_INPUT_SELECTION_NO_APP_LEN                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ACQ_PROP_INPUT_SELECTION (rw) */
#define RBA_REG_CIF_ISP_ACQ_PROP_INPUT_SELECTION_POS                       RBA_REG_CIF_UL(12)
#define RBA_REG_CIF_ISP_ACQ_PROP_INPUT_SELECTION_LEN                       RBA_REG_CIF_UL(4)

/* RBA_REG_CIF_ISP_ACQ_PROP_FIELD_INVERT (rw) */
#define RBA_REG_CIF_ISP_ACQ_PROP_FIELD_INVERT_POS                          RBA_REG_CIF_UL(11)
#define RBA_REG_CIF_ISP_ACQ_PROP_FIELD_INVERT_LEN                          RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ACQ_PROP_FIELD_SELECTION (rw) */
#define RBA_REG_CIF_ISP_ACQ_PROP_FIELD_SELECTION_POS                       RBA_REG_CIF_UL(9)
#define RBA_REG_CIF_ISP_ACQ_PROP_FIELD_SELECTION_LEN                       RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_ISP_ACQ_PROP_CCIR_SEQ (rw) */
#define RBA_REG_CIF_ISP_ACQ_PROP_CCIR_SEQ_POS                              RBA_REG_CIF_UL(7)
#define RBA_REG_CIF_ISP_ACQ_PROP_CCIR_SEQ_LEN                              RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_ISP_ACQ_PROP_VSYNC_POL (rw) */
#define RBA_REG_CIF_ISP_ACQ_PROP_VSYNC_POL_POS                             RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_ISP_ACQ_PROP_VSYNC_POL_LEN                             RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ACQ_PROP_HSYNC_POL (rw) */
#define RBA_REG_CIF_ISP_ACQ_PROP_HSYNC_POL_POS                             RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_ISP_ACQ_PROP_HSYNC_POL_LEN                             RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ACQ_PROP_SAMPLE_EDGE (rw) */
#define RBA_REG_CIF_ISP_ACQ_PROP_SAMPLE_EDGE_POS                           RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISP_ACQ_PROP_SAMPLE_EDGE_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ACQ_H_OFFS_ACQ_H_OFFS (rw) */
#define RBA_REG_CIF_ISP_ACQ_H_OFFS_ACQ_H_OFFS_POS                          RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISP_ACQ_H_OFFS_ACQ_H_OFFS_LEN                          RBA_REG_CIF_UL(13)

/* RBA_REG_CIF_ISP_ACQ_V_OFFS_ACQ_V_OFFS (rw) */
#define RBA_REG_CIF_ISP_ACQ_V_OFFS_ACQ_V_OFFS_POS                          RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISP_ACQ_V_OFFS_ACQ_V_OFFS_LEN                          RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_ISP_ACQ_H_SIZE_ACQ_H_SIZE (rw) */
#define RBA_REG_CIF_ISP_ACQ_H_SIZE_ACQ_H_SIZE_POS                          RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISP_ACQ_H_SIZE_ACQ_H_SIZE_LEN                          RBA_REG_CIF_UL(13)

/* RBA_REG_CIF_ISP_ACQ_V_SIZE_ACQ_V_SIZE (rw) */
#define RBA_REG_CIF_ISP_ACQ_V_SIZE_ACQ_V_SIZE_POS                          RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISP_ACQ_V_SIZE_ACQ_V_SIZE_LEN                          RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_ISP_ACQ_NR_FRAMES_ACQ_NR_FRAMES (rw) */
#define RBA_REG_CIF_ISP_ACQ_NR_FRAMES_ACQ_NR_FRAMES_POS                    RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISP_ACQ_NR_FRAMES_ACQ_NR_FRAMES_LEN                    RBA_REG_CIF_UL(10)

/* RBA_REG_CIF_ISP_OUT_H_OFFS_ISP_OUT_H_OFFS (rw) */
#define RBA_REG_CIF_ISP_OUT_H_OFFS_ISP_OUT_H_OFFS_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISP_OUT_H_OFFS_ISP_OUT_H_OFFS_LEN                      RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_ISP_OUT_V_OFFS_ISP_OUT_V_OFFS (rw) */
#define RBA_REG_CIF_ISP_OUT_V_OFFS_ISP_OUT_V_OFFS_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISP_OUT_V_OFFS_ISP_OUT_V_OFFS_LEN                      RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_ISP_OUT_H_SIZE_ISP_OUT_H_SIZE (rw) */
#define RBA_REG_CIF_ISP_OUT_H_SIZE_ISP_OUT_H_SIZE_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISP_OUT_H_SIZE_ISP_OUT_H_SIZE_LEN                      RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_ISP_OUT_V_SIZE_ISP_OUT_V_SIZE (rw) */
#define RBA_REG_CIF_ISP_OUT_V_SIZE_ISP_OUT_V_SIZE_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISP_OUT_V_SIZE_ISP_OUT_V_SIZE_LEN                      RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_ISP_FLAGS_SHD_S_HSYNC (r) */
#define RBA_REG_CIF_ISP_FLAGS_SHD_S_HSYNC_POS                              RBA_REG_CIF_UL(31)
#define RBA_REG_CIF_ISP_FLAGS_SHD_S_HSYNC_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_FLAGS_SHD_S_VSYNC (r) */
#define RBA_REG_CIF_ISP_FLAGS_SHD_S_VSYNC_POS                              RBA_REG_CIF_UL(30)
#define RBA_REG_CIF_ISP_FLAGS_SHD_S_VSYNC_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_FLAGS_SHD_S_DATA (r) */
#define RBA_REG_CIF_ISP_FLAGS_SHD_S_DATA_POS                               RBA_REG_CIF_UL(14)
#define RBA_REG_CIF_ISP_FLAGS_SHD_S_DATA_LEN                               RBA_REG_CIF_UL(16)

/* RBA_REG_CIF_ISP_FLAGS_SHD_INFORM_FIELD (r) */
#define RBA_REG_CIF_ISP_FLAGS_SHD_INFORM_FIELD_POS                         RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_ISP_FLAGS_SHD_INFORM_FIELD_LEN                         RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_FLAGS_SHD_ISP_INFORM_ENABLE_SHD (r) */
#define RBA_REG_CIF_ISP_FLAGS_SHD_ISP_INFORM_ENABLE_SHD_POS                RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_ISP_FLAGS_SHD_ISP_INFORM_ENABLE_SHD_LEN                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_FLAGS_SHD_ISP_ENABLE_SHD (r) */
#define RBA_REG_CIF_ISP_FLAGS_SHD_ISP_ENABLE_SHD_POS                       RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISP_FLAGS_SHD_ISP_ENABLE_SHD_LEN                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_OUT_H_OFFS_SHD_ISP_OUT_H_OFFS_SHD (r) */
#define RBA_REG_CIF_ISP_OUT_H_OFFS_SHD_ISP_OUT_H_OFFS_SHD_POS              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISP_OUT_H_OFFS_SHD_ISP_OUT_H_OFFS_SHD_LEN              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_ISP_OUT_V_OFFS_SHD_ISP_OUT_V_OFFS_SHD (r) */
#define RBA_REG_CIF_ISP_OUT_V_OFFS_SHD_ISP_OUT_V_OFFS_SHD_POS              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISP_OUT_V_OFFS_SHD_ISP_OUT_V_OFFS_SHD_LEN              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_ISP_OUT_H_SIZE_SHD_ISP_OUT_H_SIZE_SHD (r) */
#define RBA_REG_CIF_ISP_OUT_H_SIZE_SHD_ISP_OUT_H_SIZE_SHD_POS              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISP_OUT_H_SIZE_SHD_ISP_OUT_H_SIZE_SHD_LEN              RBA_REG_CIF_UL(13)

/* RBA_REG_CIF_ISP_OUT_V_SIZE_SHD_ISP_OUT_V_SIZE_SHD (r) */
#define RBA_REG_CIF_ISP_OUT_V_SIZE_SHD_ISP_OUT_V_SIZE_SHD_POS              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISP_OUT_V_SIZE_SHD_ISP_OUT_V_SIZE_SHD_LEN              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_ISP_IMSC_IMSC_WD_TRIG (rw) */
#define RBA_REG_CIF_ISP_IMSC_IMSC_WD_TRIG_POS                              RBA_REG_CIF_UL(19)
#define RBA_REG_CIF_ISP_IMSC_IMSC_WD_TRIG_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_IMSC_IMSC_H_START (rw) */
#define RBA_REG_CIF_ISP_IMSC_IMSC_H_START_POS                              RBA_REG_CIF_UL(7)
#define RBA_REG_CIF_ISP_IMSC_IMSC_H_START_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_IMSC_IMSC_V_START (rw) */
#define RBA_REG_CIF_ISP_IMSC_IMSC_V_START_POS                              RBA_REG_CIF_UL(6)
#define RBA_REG_CIF_ISP_IMSC_IMSC_V_START_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_IMSC_IMSC_FRAME_IN (rw) */
#define RBA_REG_CIF_ISP_IMSC_IMSC_FRAME_IN_POS                             RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_ISP_IMSC_IMSC_FRAME_IN_LEN                             RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_IMSC_IMSC_PIC_SIZE_ERR (rw) */
#define RBA_REG_CIF_ISP_IMSC_IMSC_PIC_SIZE_ERR_POS                         RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_ISP_IMSC_IMSC_PIC_SIZE_ERR_LEN                         RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_IMSC_IMSC_DATA_LOSS (rw) */
#define RBA_REG_CIF_ISP_IMSC_IMSC_DATA_LOSS_POS                            RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_ISP_IMSC_IMSC_DATA_LOSS_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_IMSC_IMSC_FRAME (rw) */
#define RBA_REG_CIF_ISP_IMSC_IMSC_FRAME_POS                                RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_ISP_IMSC_IMSC_FRAME_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_IMSC_IMSC_ISP_OFF (rw) */
#define RBA_REG_CIF_ISP_IMSC_IMSC_ISP_OFF_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISP_IMSC_IMSC_ISP_OFF_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_RIS_RIS_WD_TRIG (r) */
#define RBA_REG_CIF_ISP_RIS_RIS_WD_TRIG_POS                                RBA_REG_CIF_UL(19)
#define RBA_REG_CIF_ISP_RIS_RIS_WD_TRIG_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_RIS_RIS_H_START (r) */
#define RBA_REG_CIF_ISP_RIS_RIS_H_START_POS                                RBA_REG_CIF_UL(7)
#define RBA_REG_CIF_ISP_RIS_RIS_H_START_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_RIS_RIS_V_START (r) */
#define RBA_REG_CIF_ISP_RIS_RIS_V_START_POS                                RBA_REG_CIF_UL(6)
#define RBA_REG_CIF_ISP_RIS_RIS_V_START_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_RIS_RIS_FRAME_IN (r) */
#define RBA_REG_CIF_ISP_RIS_RIS_FRAME_IN_POS                               RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_ISP_RIS_RIS_FRAME_IN_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_RIS_RIS_PIC_SIZE_ERR (r) */
#define RBA_REG_CIF_ISP_RIS_RIS_PIC_SIZE_ERR_POS                           RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_ISP_RIS_RIS_PIC_SIZE_ERR_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_RIS_RIS_DATA_LOSS (r) */
#define RBA_REG_CIF_ISP_RIS_RIS_DATA_LOSS_POS                              RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_ISP_RIS_RIS_DATA_LOSS_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_RIS_RIS_FRAME (r) */
#define RBA_REG_CIF_ISP_RIS_RIS_FRAME_POS                                  RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_ISP_RIS_RIS_FRAME_LEN                                  RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_RIS_RIS_ISP_OFF (r) */
#define RBA_REG_CIF_ISP_RIS_RIS_ISP_OFF_POS                                RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISP_RIS_RIS_ISP_OFF_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_MIS_MIS_WD_TRIG (r) */
#define RBA_REG_CIF_ISP_MIS_MIS_WD_TRIG_POS                                RBA_REG_CIF_UL(19)
#define RBA_REG_CIF_ISP_MIS_MIS_WD_TRIG_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_MIS_MIS_H_START (r) */
#define RBA_REG_CIF_ISP_MIS_MIS_H_START_POS                                RBA_REG_CIF_UL(7)
#define RBA_REG_CIF_ISP_MIS_MIS_H_START_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_MIS_MIS_V_START (r) */
#define RBA_REG_CIF_ISP_MIS_MIS_V_START_POS                                RBA_REG_CIF_UL(6)
#define RBA_REG_CIF_ISP_MIS_MIS_V_START_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_MIS_MIS_FRAME_IN (r) */
#define RBA_REG_CIF_ISP_MIS_MIS_FRAME_IN_POS                               RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_ISP_MIS_MIS_FRAME_IN_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_MIS_MIS_PIC_SIZE_ERR (r) */
#define RBA_REG_CIF_ISP_MIS_MIS_PIC_SIZE_ERR_POS                           RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_ISP_MIS_MIS_PIC_SIZE_ERR_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_MIS_MIS_DATA_LOSS (r) */
#define RBA_REG_CIF_ISP_MIS_MIS_DATA_LOSS_POS                              RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_ISP_MIS_MIS_DATA_LOSS_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_MIS_MIS_FRAME (r) */
#define RBA_REG_CIF_ISP_MIS_MIS_FRAME_POS                                  RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_ISP_MIS_MIS_FRAME_LEN                                  RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_MIS_MIS_ISP_OFF (r) */
#define RBA_REG_CIF_ISP_MIS_MIS_ISP_OFF_POS                                RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISP_MIS_MIS_ISP_OFF_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ICR_ICR_WD_TRIG (w) */
#define RBA_REG_CIF_ISP_ICR_ICR_WD_TRIG_POS                                RBA_REG_CIF_UL(19)
#define RBA_REG_CIF_ISP_ICR_ICR_WD_TRIG_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ICR_ICR_H_START (w) */
#define RBA_REG_CIF_ISP_ICR_ICR_H_START_POS                                RBA_REG_CIF_UL(7)
#define RBA_REG_CIF_ISP_ICR_ICR_H_START_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ICR_ICR_V_START (w) */
#define RBA_REG_CIF_ISP_ICR_ICR_V_START_POS                                RBA_REG_CIF_UL(6)
#define RBA_REG_CIF_ISP_ICR_ICR_V_START_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ICR_ICR_FRAME_IN (w) */
#define RBA_REG_CIF_ISP_ICR_ICR_FRAME_IN_POS                               RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_ISP_ICR_ICR_FRAME_IN_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ICR_ICR_PIC_SIZE_ERR (w) */
#define RBA_REG_CIF_ISP_ICR_ICR_PIC_SIZE_ERR_POS                           RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_ISP_ICR_ICR_PIC_SIZE_ERR_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ICR_ICR_DATA_LOSS (w) */
#define RBA_REG_CIF_ISP_ICR_ICR_DATA_LOSS_POS                              RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_ISP_ICR_ICR_DATA_LOSS_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ICR_ICR_FRAME (w) */
#define RBA_REG_CIF_ISP_ICR_ICR_FRAME_POS                                  RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_ISP_ICR_ICR_FRAME_LEN                                  RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ICR_ICR_ISP_OFF (w) */
#define RBA_REG_CIF_ISP_ICR_ICR_ISP_OFF_POS                                RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISP_ICR_ICR_ISP_OFF_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ISR_ISR_WD_TRIG (w) */
#define RBA_REG_CIF_ISP_ISR_ISR_WD_TRIG_POS                                RBA_REG_CIF_UL(19)
#define RBA_REG_CIF_ISP_ISR_ISR_WD_TRIG_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ISR_ISR_H_START (w) */
#define RBA_REG_CIF_ISP_ISR_ISR_H_START_POS                                RBA_REG_CIF_UL(7)
#define RBA_REG_CIF_ISP_ISR_ISR_H_START_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ISR_ISR_V_START (w) */
#define RBA_REG_CIF_ISP_ISR_ISR_V_START_POS                                RBA_REG_CIF_UL(6)
#define RBA_REG_CIF_ISP_ISR_ISR_V_START_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ISR_ISR_FRAME_IN (w) */
#define RBA_REG_CIF_ISP_ISR_ISR_FRAME_IN_POS                               RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_ISP_ISR_ISR_FRAME_IN_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ISR_ISR_PIC_SIZE_ERR (w) */
#define RBA_REG_CIF_ISP_ISR_ISR_PIC_SIZE_ERR_POS                           RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_ISP_ISR_ISR_PIC_SIZE_ERR_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ISR_ISR_DATA_LOSS (w) */
#define RBA_REG_CIF_ISP_ISR_ISR_DATA_LOSS_POS                              RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_ISP_ISR_ISR_DATA_LOSS_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ISR_ISR_FRAME (w) */
#define RBA_REG_CIF_ISP_ISR_ISR_FRAME_POS                                  RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_ISP_ISR_ISR_FRAME_LEN                                  RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ISR_ISR_ISP_OFF (w) */
#define RBA_REG_CIF_ISP_ISR_ISR_ISP_OFF_POS                                RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISP_ISR_ISR_ISP_OFF_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ERR_OUTFORM_SIZE_ERR (r) */
#define RBA_REG_CIF_ISP_ERR_OUTFORM_SIZE_ERR_POS                           RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_ISP_ERR_OUTFORM_SIZE_ERR_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ERR_IS_SIZE_ERR (r) */
#define RBA_REG_CIF_ISP_ERR_IS_SIZE_ERR_POS                                RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_ISP_ERR_IS_SIZE_ERR_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ERR_INFORM_SIZE_ERR (r) */
#define RBA_REG_CIF_ISP_ERR_INFORM_SIZE_ERR_POS                            RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISP_ERR_INFORM_SIZE_ERR_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ERR_CLR_OUTFORM_SIZE_ERR_CLR (w) */
#define RBA_REG_CIF_ISP_ERR_CLR_OUTFORM_SIZE_ERR_CLR_POS                   RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_ISP_ERR_CLR_OUTFORM_SIZE_ERR_CLR_LEN                   RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ERR_CLR_IS_SIZE_ERR_CLR (w) */
#define RBA_REG_CIF_ISP_ERR_CLR_IS_SIZE_ERR_CLR_POS                        RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_ISP_ERR_CLR_IS_SIZE_ERR_CLR_LEN                        RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_ERR_CLR_INFORM_SIZE_ERR_CLR (w) */
#define RBA_REG_CIF_ISP_ERR_CLR_INFORM_SIZE_ERR_CLR_POS                    RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISP_ERR_CLR_INFORM_SIZE_ERR_CLR_LEN                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISP_FRAME_COUNT_FRAME_COUNTER (r) */
#define RBA_REG_CIF_ISP_FRAME_COUNT_FRAME_COUNTER_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISP_FRAME_COUNT_FRAME_COUNTER_LEN                      RBA_REG_CIF_UL(10)

/* RBA_REG_CIF_MI_CTRL_MP_WRITE_FORMAT (rw) */
#define RBA_REG_CIF_MI_CTRL_MP_WRITE_FORMAT_POS                            RBA_REG_CIF_UL(22)
#define RBA_REG_CIF_MI_CTRL_MP_WRITE_FORMAT_LEN                            RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MI_CTRL_INIT_OFFSET_EN (rw) */
#define RBA_REG_CIF_MI_CTRL_INIT_OFFSET_EN_POS                             RBA_REG_CIF_UL(21)
#define RBA_REG_CIF_MI_CTRL_INIT_OFFSET_EN_LEN                             RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_CTRL_INIT_BASE_EN (rw) */
#define RBA_REG_CIF_MI_CTRL_INIT_BASE_EN_POS                               RBA_REG_CIF_UL(20)
#define RBA_REG_CIF_MI_CTRL_INIT_BASE_EN_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_CTRL_BURST_LEN_CHROM (rw) */
#define RBA_REG_CIF_MI_CTRL_BURST_LEN_CHROM_POS                            RBA_REG_CIF_UL(18)
#define RBA_REG_CIF_MI_CTRL_BURST_LEN_CHROM_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_CTRL_BURST_LEN_LUM (rw) */
#define RBA_REG_CIF_MI_CTRL_BURST_LEN_LUM_POS                              RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_MI_CTRL_BURST_LEN_LUM_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_CTRL_BYTE_SWAP (rw) */
#define RBA_REG_CIF_MI_CTRL_BYTE_SWAP_POS                                  RBA_REG_CIF_UL(7)
#define RBA_REG_CIF_MI_CTRL_BYTE_SWAP_LEN                                  RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_CTRL_RAW_ENABLE (rw) */
#define RBA_REG_CIF_MI_CTRL_RAW_ENABLE_POS                                 RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_MI_CTRL_RAW_ENABLE_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_CTRL_JPEG_ENABLE (rw) */
#define RBA_REG_CIF_MI_CTRL_JPEG_ENABLE_POS                                RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_CTRL_JPEG_ENABLE_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_CTRL_MP_ENABLE (rw) */
#define RBA_REG_CIF_MI_CTRL_MP_ENABLE_POS                                  RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_CTRL_MP_ENABLE_LEN                                  RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_INIT_MI_CFG_UPD (w) */
#define RBA_REG_CIF_MI_INIT_MI_CFG_UPD_POS                                 RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_MI_INIT_MI_CFG_UPD_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_INIT_MI_SKIP (w) */
#define RBA_REG_CIF_MI_INIT_MI_SKIP_POS                                    RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_INIT_MI_SKIP_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_MP_Y_BASE_AD_INIT_MP_Y_BASE_AD_INIT (rw) */
#define RBA_REG_CIF_MI_MP_Y_BASE_AD_INIT_MP_Y_BASE_AD_INIT_POS             RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_MP_Y_BASE_AD_INIT_MP_Y_BASE_AD_INIT_LEN             RBA_REG_CIF_UL(30)

/* RBA_REG_CIF_MI_MP_Y_BASE_AD_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MI_MP_Y_BASE_AD_INIT_FIXED_TO_00_POS                   RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_MP_Y_BASE_AD_INIT_FIXED_TO_00_LEN                   RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MI_MP_Y_SIZE_INIT_MP_Y_SIZE_INIT (rw) */
#define RBA_REG_CIF_MI_MP_Y_SIZE_INIT_MP_Y_SIZE_INIT_POS                   RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_MP_Y_SIZE_INIT_MP_Y_SIZE_INIT_LEN                   RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MI_MP_Y_SIZE_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MI_MP_Y_SIZE_INIT_FIXED_TO_00_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_MP_Y_SIZE_INIT_FIXED_TO_00_LEN                      RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MI_MP_Y_OFFS_CNT_INIT_MP_Y_OFFS_CNT_INIT (rw) */
#define RBA_REG_CIF_MI_MP_Y_OFFS_CNT_INIT_MP_Y_OFFS_CNT_INIT_POS           RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_MP_Y_OFFS_CNT_INIT_MP_Y_OFFS_CNT_INIT_LEN           RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MI_MP_Y_OFFS_CNT_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MI_MP_Y_OFFS_CNT_INIT_FIXED_TO_00_POS                  RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_MP_Y_OFFS_CNT_INIT_FIXED_TO_00_LEN                  RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MI_MP_Y_OFFS_CNT_START_MP_Y_OFFS_CNT_START (r) */
#define RBA_REG_CIF_MI_MP_Y_OFFS_CNT_START_MP_Y_OFFS_CNT_START_POS         RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_MP_Y_OFFS_CNT_START_MP_Y_OFFS_CNT_START_LEN         RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MI_MP_Y_OFFS_CNT_START_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MI_MP_Y_OFFS_CNT_START_FIXED_TO_00_POS                 RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_MP_Y_OFFS_CNT_START_FIXED_TO_00_LEN                 RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MI_MP_Y_IRQ_OFFS_INIT_MP_Y_IRQ_OFFS_INIT (rw) */
#define RBA_REG_CIF_MI_MP_Y_IRQ_OFFS_INIT_MP_Y_IRQ_OFFS_INIT_POS           RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_MP_Y_IRQ_OFFS_INIT_MP_Y_IRQ_OFFS_INIT_LEN           RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MI_MP_Y_IRQ_OFFS_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MI_MP_Y_IRQ_OFFS_INIT_FIXED_TO_00_POS                  RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_MP_Y_IRQ_OFFS_INIT_FIXED_TO_00_LEN                  RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MI_MP_CB_BASE_AD_INIT_MP_CB_BASEAD_INIT (rw) */
#define RBA_REG_CIF_MI_MP_CB_BASE_AD_INIT_MP_CB_BASEAD_INIT_POS            RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_MP_CB_BASE_AD_INIT_MP_CB_BASEAD_INIT_LEN            RBA_REG_CIF_UL(30)

/* RBA_REG_CIF_MI_MP_CB_BASE_AD_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MI_MP_CB_BASE_AD_INIT_FIXED_TO_00_POS                  RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_MP_CB_BASE_AD_INIT_FIXED_TO_00_LEN                  RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MI_MP_CB_SIZE_INIT_MP_CB_SIZE_INIT (rw) */
#define RBA_REG_CIF_MI_MP_CB_SIZE_INIT_MP_CB_SIZE_INIT_POS                 RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_MP_CB_SIZE_INIT_MP_CB_SIZE_INIT_LEN                 RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MI_MP_CB_SIZE_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MI_MP_CB_SIZE_INIT_FIXED_TO_00_POS                     RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_MP_CB_SIZE_INIT_FIXED_TO_00_LEN                     RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MI_MP_CB_OFFS_CNT_INIT_MP_CB_OFFS_CNT_INIT (rw) */
#define RBA_REG_CIF_MI_MP_CB_OFFS_CNT_INIT_MP_CB_OFFS_CNT_INIT_POS         RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_MP_CB_OFFS_CNT_INIT_MP_CB_OFFS_CNT_INIT_LEN         RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MI_MP_CB_OFFS_CNT_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MI_MP_CB_OFFS_CNT_INIT_FIXED_TO_00_POS                 RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_MP_CB_OFFS_CNT_INIT_FIXED_TO_00_LEN                 RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MI_MP_CB_OFFS_CNT_START_MP_CB_OFFS_CNT_START (r) */
#define RBA_REG_CIF_MI_MP_CB_OFFS_CNT_START_MP_CB_OFFS_CNT_START_POS       RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_MP_CB_OFFS_CNT_START_MP_CB_OFFS_CNT_START_LEN       RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MI_MP_CB_OFFS_CNT_START_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MI_MP_CB_OFFS_CNT_START_FIXED_TO_00_POS                RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_MP_CB_OFFS_CNT_START_FIXED_TO_00_LEN                RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MI_MP_CR_BASE_AD_INIT_MP_CR_BASE_AD_INIT (rw) */
#define RBA_REG_CIF_MI_MP_CR_BASE_AD_INIT_MP_CR_BASE_AD_INIT_POS           RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_MP_CR_BASE_AD_INIT_MP_CR_BASE_AD_INIT_LEN           RBA_REG_CIF_UL(30)

/* RBA_REG_CIF_MI_MP_CR_BASE_AD_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MI_MP_CR_BASE_AD_INIT_FIXED_TO_00_POS                  RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_MP_CR_BASE_AD_INIT_FIXED_TO_00_LEN                  RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MI_MP_CR_SIZE_INIT_MP_CR_SIZE_INIT (rw) */
#define RBA_REG_CIF_MI_MP_CR_SIZE_INIT_MP_CR_SIZE_INIT_POS                 RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_MP_CR_SIZE_INIT_MP_CR_SIZE_INIT_LEN                 RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MI_MP_CR_SIZE_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MI_MP_CR_SIZE_INIT_FIXED_TO_00_POS                     RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_MP_CR_SIZE_INIT_FIXED_TO_00_LEN                     RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MI_MP_CR_OFFS_CNT_INIT_MP_CR_OFFS_CNT_INIT (rw) */
#define RBA_REG_CIF_MI_MP_CR_OFFS_CNT_INIT_MP_CR_OFFS_CNT_INIT_POS         RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_MP_CR_OFFS_CNT_INIT_MP_CR_OFFS_CNT_INIT_LEN         RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MI_MP_CR_OFFS_CNT_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MI_MP_CR_OFFS_CNT_INIT_FIXED_TO_00_POS                 RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_MP_CR_OFFS_CNT_INIT_FIXED_TO_00_LEN                 RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MI_MP_CR_OFFS_CNT_START_MP_CR_OFFS_CNT_START (r) */
#define RBA_REG_CIF_MI_MP_CR_OFFS_CNT_START_MP_CR_OFFS_CNT_START_POS       RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_MP_CR_OFFS_CNT_START_MP_CR_OFFS_CNT_START_LEN       RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MI_MP_CR_OFFS_CNT_START_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MI_MP_CR_OFFS_CNT_START_FIXED_TO_00_POS                RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_MP_CR_OFFS_CNT_START_FIXED_TO_00_LEN                RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MI_BYTE_CNT_BYTE_CNT (r) */
#define RBA_REG_CIF_MI_BYTE_CNT_BYTE_CNT_POS                               RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_BYTE_CNT_BYTE_CNT_LEN                               RBA_REG_CIF_UL(24)

/* RBA_REG_CIF_MI_CTRL_SHD_RAW_ENABLE_OUT (r) */
#define RBA_REG_CIF_MI_CTRL_SHD_RAW_ENABLE_OUT_POS                         RBA_REG_CIF_UL(19)
#define RBA_REG_CIF_MI_CTRL_SHD_RAW_ENABLE_OUT_LEN                         RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_CTRL_SHD_JPEG_ENABLE_OUT (r) */
#define RBA_REG_CIF_MI_CTRL_SHD_JPEG_ENABLE_OUT_POS                        RBA_REG_CIF_UL(18)
#define RBA_REG_CIF_MI_CTRL_SHD_JPEG_ENABLE_OUT_LEN                        RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_CTRL_SHD_MP_ENABLE_OUT (r) */
#define RBA_REG_CIF_MI_CTRL_SHD_MP_ENABLE_OUT_POS                          RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_MI_CTRL_SHD_MP_ENABLE_OUT_LEN                          RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_CTRL_SHD_RAW_ENABLE_IN (r) */
#define RBA_REG_CIF_MI_CTRL_SHD_RAW_ENABLE_IN_POS                          RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_MI_CTRL_SHD_RAW_ENABLE_IN_LEN                          RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_CTRL_SHD_JPEG_ENABLE_IN (r) */
#define RBA_REG_CIF_MI_CTRL_SHD_JPEG_ENABLE_IN_POS                         RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_MI_CTRL_SHD_JPEG_ENABLE_IN_LEN                         RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_CTRL_SHD_MP_ENABLE_IN (r) */
#define RBA_REG_CIF_MI_CTRL_SHD_MP_ENABLE_IN_POS                           RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_CTRL_SHD_MP_ENABLE_IN_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_MP_Y_BASE_AD_SHD_MP_Y_BASE_AD (r) */
#define RBA_REG_CIF_MI_MP_Y_BASE_AD_SHD_MP_Y_BASE_AD_POS                   RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_MP_Y_BASE_AD_SHD_MP_Y_BASE_AD_LEN                   RBA_REG_CIF_UL(30)

/* RBA_REG_CIF_MI_MP_Y_BASE_AD_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MI_MP_Y_BASE_AD_SHD_FIXED_TO_00_POS                    RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_MP_Y_BASE_AD_SHD_FIXED_TO_00_LEN                    RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MI_MP_Y_SIZE_SHD_MP_Y_SIZE (r) */
#define RBA_REG_CIF_MI_MP_Y_SIZE_SHD_MP_Y_SIZE_POS                         RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_MP_Y_SIZE_SHD_MP_Y_SIZE_LEN                         RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MI_MP_Y_SIZE_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MI_MP_Y_SIZE_SHD_FIXED_TO_00_POS                       RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_MP_Y_SIZE_SHD_FIXED_TO_00_LEN                       RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MI_MP_Y_OFFS_CNT_SHD_MP_Y_OFFS_CNT (r) */
#define RBA_REG_CIF_MI_MP_Y_OFFS_CNT_SHD_MP_Y_OFFS_CNT_POS                 RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_MP_Y_OFFS_CNT_SHD_MP_Y_OFFS_CNT_LEN                 RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MI_MP_Y_OFFS_CNT_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MI_MP_Y_OFFS_CNT_SHD_FIXED_TO_00_POS                   RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_MP_Y_OFFS_CNT_SHD_FIXED_TO_00_LEN                   RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MI_MP_Y_IRQ_OFFS_SHD_MP_Y_IRQ_OFFS (r) */
#define RBA_REG_CIF_MI_MP_Y_IRQ_OFFS_SHD_MP_Y_IRQ_OFFS_POS                 RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_MP_Y_IRQ_OFFS_SHD_MP_Y_IRQ_OFFS_LEN                 RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MI_MP_Y_IRQ_OFFS_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MI_MP_Y_IRQ_OFFS_SHD_FIXED_TO_00_POS                   RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_MP_Y_IRQ_OFFS_SHD_FIXED_TO_00_LEN                   RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MI_MP_CB_BASE_AD_SHD_MP_CB_BASE_AD (r) */
#define RBA_REG_CIF_MI_MP_CB_BASE_AD_SHD_MP_CB_BASE_AD_POS                 RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_MP_CB_BASE_AD_SHD_MP_CB_BASE_AD_LEN                 RBA_REG_CIF_UL(30)

/* RBA_REG_CIF_MI_MP_CB_BASE_AD_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MI_MP_CB_BASE_AD_SHD_FIXED_TO_00_POS                   RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_MP_CB_BASE_AD_SHD_FIXED_TO_00_LEN                   RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MI_MP_CB_SIZE_SHD_MP_CB_SIZE (r) */
#define RBA_REG_CIF_MI_MP_CB_SIZE_SHD_MP_CB_SIZE_POS                       RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_MP_CB_SIZE_SHD_MP_CB_SIZE_LEN                       RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MI_MP_CB_SIZE_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MI_MP_CB_SIZE_SHD_FIXED_TO_00_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_MP_CB_SIZE_SHD_FIXED_TO_00_LEN                      RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MI_MP_CB_OFFS_CNT_SHD_MP_CB_OFFS_CNT (r) */
#define RBA_REG_CIF_MI_MP_CB_OFFS_CNT_SHD_MP_CB_OFFS_CNT_POS               RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_MP_CB_OFFS_CNT_SHD_MP_CB_OFFS_CNT_LEN               RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MI_MP_CB_OFFS_CNT_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MI_MP_CB_OFFS_CNT_SHD_FIXED_TO_00_POS                  RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_MP_CB_OFFS_CNT_SHD_FIXED_TO_00_LEN                  RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MI_MP_CR_BASE_AD_SHD_MP_CR_BASE_AD (r) */
#define RBA_REG_CIF_MI_MP_CR_BASE_AD_SHD_MP_CR_BASE_AD_POS                 RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_MP_CR_BASE_AD_SHD_MP_CR_BASE_AD_LEN                 RBA_REG_CIF_UL(30)

/* RBA_REG_CIF_MI_MP_CR_BASE_AD_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MI_MP_CR_BASE_AD_SHD_FIXED_TO_00_POS                   RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_MP_CR_BASE_AD_SHD_FIXED_TO_00_LEN                   RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MI_MP_CR_SIZE_SHD_MP_CR_SIZE (r) */
#define RBA_REG_CIF_MI_MP_CR_SIZE_SHD_MP_CR_SIZE_POS                       RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_MP_CR_SIZE_SHD_MP_CR_SIZE_LEN                       RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MI_MP_CR_SIZE_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MI_MP_CR_SIZE_SHD_FIXED_TO_00_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_MP_CR_SIZE_SHD_FIXED_TO_00_LEN                      RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MI_MP_CR_OFFS_CNT_SHD_MP_CR_OFFS_CNT (r) */
#define RBA_REG_CIF_MI_MP_CR_OFFS_CNT_SHD_MP_CR_OFFS_CNT_POS               RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_MP_CR_OFFS_CNT_SHD_MP_CR_OFFS_CNT_LEN               RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MI_MP_CR_OFFS_CNT_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MI_MP_CR_OFFS_CNT_SHD_FIXED_TO_00_POS                  RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_MP_CR_OFFS_CNT_SHD_FIXED_TO_00_LEN                  RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MI_IMSC_BUS_ERROR (rw) */
#define RBA_REG_CIF_MI_IMSC_BUS_ERROR_POS                                  RBA_REG_CIF_UL(10)
#define RBA_REG_CIF_MI_IMSC_BUS_ERROR_LEN                                  RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_IMSC_WRAP_MP_CR (rw) */
#define RBA_REG_CIF_MI_IMSC_WRAP_MP_CR_POS                                 RBA_REG_CIF_UL(6)
#define RBA_REG_CIF_MI_IMSC_WRAP_MP_CR_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_IMSC_WRAP_MP_CB (rw) */
#define RBA_REG_CIF_MI_IMSC_WRAP_MP_CB_POS                                 RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_MI_IMSC_WRAP_MP_CB_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_IMSC_WRAP_MP_Y (rw) */
#define RBA_REG_CIF_MI_IMSC_WRAP_MP_Y_POS                                  RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_MI_IMSC_WRAP_MP_Y_LEN                                  RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_IMSC_FILL_MP_Y (rw) */
#define RBA_REG_CIF_MI_IMSC_FILL_MP_Y_POS                                  RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_MI_IMSC_FILL_MP_Y_LEN                                  RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_IMSC_MBLK_LINE (rw) */
#define RBA_REG_CIF_MI_IMSC_MBLK_LINE_POS                                  RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_IMSC_MBLK_LINE_LEN                                  RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_IMSC_MP_FRAME_END (rw) */
#define RBA_REG_CIF_MI_IMSC_MP_FRAME_END_POS                               RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_IMSC_MP_FRAME_END_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_RIS_BUS_ERROR (r) */
#define RBA_REG_CIF_MI_RIS_BUS_ERROR_POS                                   RBA_REG_CIF_UL(10)
#define RBA_REG_CIF_MI_RIS_BUS_ERROR_LEN                                   RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_RIS_WRAP_MP_CR (r) */
#define RBA_REG_CIF_MI_RIS_WRAP_MP_CR_POS                                  RBA_REG_CIF_UL(6)
#define RBA_REG_CIF_MI_RIS_WRAP_MP_CR_LEN                                  RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_RIS_WRAP_MP_CB (r) */
#define RBA_REG_CIF_MI_RIS_WRAP_MP_CB_POS                                  RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_MI_RIS_WRAP_MP_CB_LEN                                  RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_RIS_WRAP_MP_Y (r) */
#define RBA_REG_CIF_MI_RIS_WRAP_MP_Y_POS                                   RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_MI_RIS_WRAP_MP_Y_LEN                                   RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_RIS_FILL_MP_Y (r) */
#define RBA_REG_CIF_MI_RIS_FILL_MP_Y_POS                                   RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_MI_RIS_FILL_MP_Y_LEN                                   RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_RIS_MBLK_LINE (r) */
#define RBA_REG_CIF_MI_RIS_MBLK_LINE_POS                                   RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_RIS_MBLK_LINE_LEN                                   RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_RIS_MP_FRAME_END (r) */
#define RBA_REG_CIF_MI_RIS_MP_FRAME_END_POS                                RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_RIS_MP_FRAME_END_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_MIS_BUS_ERROR (r) */
#define RBA_REG_CIF_MI_MIS_BUS_ERROR_POS                                   RBA_REG_CIF_UL(10)
#define RBA_REG_CIF_MI_MIS_BUS_ERROR_LEN                                   RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_MIS_WRAP_MP_CR (r) */
#define RBA_REG_CIF_MI_MIS_WRAP_MP_CR_POS                                  RBA_REG_CIF_UL(6)
#define RBA_REG_CIF_MI_MIS_WRAP_MP_CR_LEN                                  RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_MIS_WRAP_MP_CB (r) */
#define RBA_REG_CIF_MI_MIS_WRAP_MP_CB_POS                                  RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_MI_MIS_WRAP_MP_CB_LEN                                  RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_MIS_WRAP_MP_Y (r) */
#define RBA_REG_CIF_MI_MIS_WRAP_MP_Y_POS                                   RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_MI_MIS_WRAP_MP_Y_LEN                                   RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_MIS_FILL_MP_Y (r) */
#define RBA_REG_CIF_MI_MIS_FILL_MP_Y_POS                                   RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_MI_MIS_FILL_MP_Y_LEN                                   RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_MIS_MBLK_LINE (r) */
#define RBA_REG_CIF_MI_MIS_MBLK_LINE_POS                                   RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_MIS_MBLK_LINE_LEN                                   RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_MIS_MP_FRAME_END (r) */
#define RBA_REG_CIF_MI_MIS_MP_FRAME_END_POS                                RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_MIS_MP_FRAME_END_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_ICR_BUS_ERROR (w) */
#define RBA_REG_CIF_MI_ICR_BUS_ERROR_POS                                   RBA_REG_CIF_UL(10)
#define RBA_REG_CIF_MI_ICR_BUS_ERROR_LEN                                   RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_ICR_WRAP_MP_CR (w) */
#define RBA_REG_CIF_MI_ICR_WRAP_MP_CR_POS                                  RBA_REG_CIF_UL(6)
#define RBA_REG_CIF_MI_ICR_WRAP_MP_CR_LEN                                  RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_ICR_WRAP_MP_CB (w) */
#define RBA_REG_CIF_MI_ICR_WRAP_MP_CB_POS                                  RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_MI_ICR_WRAP_MP_CB_LEN                                  RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_ICR_WRAP_MP_Y (w) */
#define RBA_REG_CIF_MI_ICR_WRAP_MP_Y_POS                                   RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_MI_ICR_WRAP_MP_Y_LEN                                   RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_ICR_FILL_MPY (w) */
#define RBA_REG_CIF_MI_ICR_FILL_MPY_POS                                    RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_MI_ICR_FILL_MPY_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_ICR_MBLK_LINE (w) */
#define RBA_REG_CIF_MI_ICR_MBLK_LINE_POS                                   RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_ICR_MBLK_LINE_LEN                                   RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_ICR_MP_FRAME_END (w) */
#define RBA_REG_CIF_MI_ICR_MP_FRAME_END_POS                                RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_ICR_MP_FRAME_END_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_ISR_BUS_ERROR (w) */
#define RBA_REG_CIF_MI_ISR_BUS_ERROR_POS                                   RBA_REG_CIF_UL(10)
#define RBA_REG_CIF_MI_ISR_BUS_ERROR_LEN                                   RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_ISR_WRAP_MP_CR (w) */
#define RBA_REG_CIF_MI_ISR_WRAP_MP_CR_POS                                  RBA_REG_CIF_UL(6)
#define RBA_REG_CIF_MI_ISR_WRAP_MP_CR_LEN                                  RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_ISR_WRAP_MP_CB (w) */
#define RBA_REG_CIF_MI_ISR_WRAP_MP_CB_POS                                  RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_MI_ISR_WRAP_MP_CB_LEN                                  RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_ISR_WRAP_MP_Y (w) */
#define RBA_REG_CIF_MI_ISR_WRAP_MP_Y_POS                                   RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_MI_ISR_WRAP_MP_Y_LEN                                   RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_ISR_FILL_MP_Y (w) */
#define RBA_REG_CIF_MI_ISR_FILL_MP_Y_POS                                   RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_MI_ISR_FILL_MP_Y_LEN                                   RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_ISR_MBLK_LINE (w) */
#define RBA_REG_CIF_MI_ISR_MBLK_LINE_POS                                   RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_ISR_MBLK_LINE_LEN                                   RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_ISR_MP_FRAME_END (w) */
#define RBA_REG_CIF_MI_ISR_MP_FRAME_END_POS                                RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_ISR_MP_FRAME_END_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_STATUS_BUS_WRITE_ERROR (r) */
#define RBA_REG_CIF_MI_STATUS_BUS_WRITE_ERROR_POS                          RBA_REG_CIF_UL(8)
#define RBA_REG_CIF_MI_STATUS_BUS_WRITE_ERROR_LEN                          RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_STATUS_MP_CR_FIFO_FULL (r) */
#define RBA_REG_CIF_MI_STATUS_MP_CR_FIFO_FULL_POS                          RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_STATUS_MP_CR_FIFO_FULL_LEN                          RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_STATUS_MP_CB_FIFO_FULL (r) */
#define RBA_REG_CIF_MI_STATUS_MP_CB_FIFO_FULL_POS                          RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_MI_STATUS_MP_CB_FIFO_FULL_LEN                          RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_STATUS_MP_Y_FIFO_FULL (r) */
#define RBA_REG_CIF_MI_STATUS_MP_Y_FIFO_FULL_POS                           RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_STATUS_MP_Y_FIFO_FULL_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_STATUS_CLR_EP_5_FIFO_FULL (w) */
#define RBA_REG_CIF_MI_STATUS_CLR_EP_5_FIFO_FULL_POS                       RBA_REG_CIF_UL(28)
#define RBA_REG_CIF_MI_STATUS_CLR_EP_5_FIFO_FULL_LEN                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_STATUS_CLR_EP_4_FIFO_FULL (w) */
#define RBA_REG_CIF_MI_STATUS_CLR_EP_4_FIFO_FULL_POS                       RBA_REG_CIF_UL(27)
#define RBA_REG_CIF_MI_STATUS_CLR_EP_4_FIFO_FULL_LEN                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_STATUS_CLR_EP_3_FIFO_FULL (w) */
#define RBA_REG_CIF_MI_STATUS_CLR_EP_3_FIFO_FULL_POS                       RBA_REG_CIF_UL(26)
#define RBA_REG_CIF_MI_STATUS_CLR_EP_3_FIFO_FULL_LEN                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_STATUS_CLR_EP_2_FIFO_FULL (w) */
#define RBA_REG_CIF_MI_STATUS_CLR_EP_2_FIFO_FULL_POS                       RBA_REG_CIF_UL(25)
#define RBA_REG_CIF_MI_STATUS_CLR_EP_2_FIFO_FULL_LEN                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_STATUS_CLR_EP_1_FIFO_FULL (w) */
#define RBA_REG_CIF_MI_STATUS_CLR_EP_1_FIFO_FULL_POS                       RBA_REG_CIF_UL(24)
#define RBA_REG_CIF_MI_STATUS_CLR_EP_1_FIFO_FULL_LEN                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_STATUS_CLR_BUS_WRITE_ERROR (w) */
#define RBA_REG_CIF_MI_STATUS_CLR_BUS_WRITE_ERROR_POS                      RBA_REG_CIF_UL(8)
#define RBA_REG_CIF_MI_STATUS_CLR_BUS_WRITE_ERROR_LEN                      RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_STATUS_CLR_MP_CR_FIFO_FULL (w) */
#define RBA_REG_CIF_MI_STATUS_CLR_MP_CR_FIFO_FULL_POS                      RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MI_STATUS_CLR_MP_CR_FIFO_FULL_LEN                      RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_STATUS_CLR_MP_CB_FIFO_FULL (w) */
#define RBA_REG_CIF_MI_STATUS_CLR_MP_CB_FIFO_FULL_POS                      RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_MI_STATUS_CLR_MP_CB_FIFO_FULL_LEN                      RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MI_STATUS_CLR_MP_Y_FIFO_FULL (w) */
#define RBA_REG_CIF_MI_STATUS_CLR_MP_Y_FIFO_FULL_POS                       RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MI_STATUS_CLR_MP_Y_FIFO_FULL_LEN                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_GEN_HEADER_GEN_HEADER (w) */
#define RBA_REG_CIF_JPE_GEN_HEADER_GEN_HEADER_POS                          RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_JPE_GEN_HEADER_GEN_HEADER_LEN                          RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_ENCODE_CONT_MODE (rw) */
#define RBA_REG_CIF_JPE_ENCODE_CONT_MODE_POS                               RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_JPE_ENCODE_CONT_MODE_LEN                               RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_JPE_ENCODE_ENCODE (w) */
#define RBA_REG_CIF_JPE_ENCODE_ENCODE_POS                                  RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_JPE_ENCODE_ENCODE_LEN                                  RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_INIT_JP_INIT (w) */
#define RBA_REG_CIF_JPE_INIT_JP_INIT_POS                                   RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_JPE_INIT_JP_INIT_LEN                                   RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_Y_SCALE_EN_Y_SCALE_EN (rw) */
#define RBA_REG_CIF_JPE_Y_SCALE_EN_Y_SCALE_EN_POS                          RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_JPE_Y_SCALE_EN_Y_SCALE_EN_LEN                          RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_CBCR_SCALE_EN_CBCR_SCALE_EN (rw) */
#define RBA_REG_CIF_JPE_CBCR_SCALE_EN_CBCR_SCALE_EN_POS                    RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_JPE_CBCR_SCALE_EN_CBCR_SCALE_EN_LEN                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_TABLE_FLUSH_TABLE_FLUSH (rw) */
#define RBA_REG_CIF_JPE_TABLE_FLUSH_TABLE_FLUSH_POS                        RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_JPE_TABLE_FLUSH_TABLE_FLUSH_LEN                        RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_ENC_HSIZE_ENC_HSIZE (rw) */
#define RBA_REG_CIF_JPE_ENC_HSIZE_ENC_HSIZE_POS                            RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_JPE_ENC_HSIZE_ENC_HSIZE_LEN                            RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_JPE_ENC_VSIZE_ENC_VSIZE (rw) */
#define RBA_REG_CIF_JPE_ENC_VSIZE_ENC_VSIZE_POS                            RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_JPE_ENC_VSIZE_ENC_VSIZE_LEN                            RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_JPE_PIC_FORMAT_ENC_PIC_FORMAT (rw) */
#define RBA_REG_CIF_JPE_PIC_FORMAT_ENC_PIC_FORMAT_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_JPE_PIC_FORMAT_ENC_PIC_FORMAT_LEN                      RBA_REG_CIF_UL(3)

/* RBA_REG_CIF_JPE_RESTART_INTERVAL_RESTART_INTERVAL (rw) */
#define RBA_REG_CIF_JPE_RESTART_INTERVAL_RESTART_INTERVAL_POS              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_JPE_RESTART_INTERVAL_RESTART_INTERVAL_LEN              RBA_REG_CIF_UL(16)

/* RBA_REG_CIF_JPE_TQ_Y_SELECT_TQ0_SELECT (rw) */
#define RBA_REG_CIF_JPE_TQ_Y_SELECT_TQ0_SELECT_POS                         RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_JPE_TQ_Y_SELECT_TQ0_SELECT_LEN                         RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_JPE_TQ_U_SELECT_TQ1_SELECT (rw) */
#define RBA_REG_CIF_JPE_TQ_U_SELECT_TQ1_SELECT_POS                         RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_JPE_TQ_U_SELECT_TQ1_SELECT_LEN                         RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_JPE_TQ_V_SELECT_TQ2_SELECT (rw) */
#define RBA_REG_CIF_JPE_TQ_V_SELECT_TQ2_SELECT_POS                         RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_JPE_TQ_V_SELECT_TQ2_SELECT_LEN                         RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_JPE_DC_TABLE_SELECT_DC_TABLE_SELECT (rw) */
#define RBA_REG_CIF_JPE_DC_TABLE_SELECT_DC_TABLE_SELECT_POS                RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_JPE_DC_TABLE_SELECT_DC_TABLE_SELECT_LEN                RBA_REG_CIF_UL(3)

/* RBA_REG_CIF_JPE_AC_TABLE_SELECT_AC_TABLE_SELECT (rw) */
#define RBA_REG_CIF_JPE_AC_TABLE_SELECT_AC_TABLE_SELECT_POS                RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_JPE_AC_TABLE_SELECT_AC_TABLE_SELECT_LEN                RBA_REG_CIF_UL(3)

/* RBA_REG_CIF_JPE_TABLE_DATA_TABLE_WDATA_H (w) */
#define RBA_REG_CIF_JPE_TABLE_DATA_TABLE_WDATA_H_POS                       RBA_REG_CIF_UL(8)
#define RBA_REG_CIF_JPE_TABLE_DATA_TABLE_WDATA_H_LEN                       RBA_REG_CIF_UL(8)

/* RBA_REG_CIF_JPE_TABLE_DATA_TABLE_WDATA_L (w) */
#define RBA_REG_CIF_JPE_TABLE_DATA_TABLE_WDATA_L_POS                       RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_JPE_TABLE_DATA_TABLE_WDATA_L_LEN                       RBA_REG_CIF_UL(8)

/* RBA_REG_CIF_JPE_TABLE_ID_TABLE_ID (rw) */
#define RBA_REG_CIF_JPE_TABLE_ID_TABLE_ID_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_JPE_TABLE_ID_TABLE_ID_LEN                              RBA_REG_CIF_UL(4)

/* RBA_REG_CIF_JPE_TAC0_LEN_TAC0_LEN (rw) */
#define RBA_REG_CIF_JPE_TAC0_LEN_TAC0_LEN_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_JPE_TAC0_LEN_TAC0_LEN_LEN                              RBA_REG_CIF_UL(8)

/* RBA_REG_CIF_JPE_TDC0_LEN_TDC0_LEN (rw) */
#define RBA_REG_CIF_JPE_TDC0_LEN_TDC0_LEN_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_JPE_TDC0_LEN_TDC0_LEN_LEN                              RBA_REG_CIF_UL(8)

/* RBA_REG_CIF_JPE_TAC1_LEN_TAC1_LEN (rw) */
#define RBA_REG_CIF_JPE_TAC1_LEN_TAC1_LEN_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_JPE_TAC1_LEN_TAC1_LEN_LEN                              RBA_REG_CIF_UL(8)

/* RBA_REG_CIF_JPE_TDC1_LEN_TDC1_LEN (rw) */
#define RBA_REG_CIF_JPE_TDC1_LEN_TDC1_LEN_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_JPE_TDC1_LEN_TDC1_LEN_LEN                              RBA_REG_CIF_UL(8)

/* RBA_REG_CIF_JPE_ENCODER_BUSY_CODEC_BUSY (r) */
#define RBA_REG_CIF_JPE_ENCODER_BUSY_CODEC_BUSY_POS                        RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_JPE_ENCODER_BUSY_CODEC_BUSY_LEN                        RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_HEADER_MODE_HEADER_MODE (rw) */
#define RBA_REG_CIF_JPE_HEADER_MODE_HEADER_MODE_POS                        RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_JPE_HEADER_MODE_HEADER_MODE_LEN                        RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_JPE_ENCODE_MODE_ENCODE_MODE (r) */
#define RBA_REG_CIF_JPE_ENCODE_MODE_ENCODE_MODE_POS                        RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_JPE_ENCODE_MODE_ENCODE_MODE_LEN                        RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_DEBUG_DEB_BAD_TABLE_ACCESS (r) */
#define RBA_REG_CIF_JPE_DEBUG_DEB_BAD_TABLE_ACCESS_POS                     RBA_REG_CIF_UL(8)
#define RBA_REG_CIF_JPE_DEBUG_DEB_BAD_TABLE_ACCESS_LEN                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_DEBUG_DEB_VLC_TABLE_BUSY (r) */
#define RBA_REG_CIF_JPE_DEBUG_DEB_VLC_TABLE_BUSY_POS                       RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_JPE_DEBUG_DEB_VLC_TABLE_BUSY_LEN                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_DEBUG_DEB_R2B_MEMORY_FULL (r) */
#define RBA_REG_CIF_JPE_DEBUG_DEB_R2B_MEMORY_FULL_POS                      RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_JPE_DEBUG_DEB_R2B_MEMORY_FULL_LEN                      RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_DEBUG_DEB_VLC_ENCODE_BUSY (r) */
#define RBA_REG_CIF_JPE_DEBUG_DEB_VLC_ENCODE_BUSY_POS                      RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_JPE_DEBUG_DEB_VLC_ENCODE_BUSY_LEN                      RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_DEBUG_DEB_QIQ_TABLE_ACC (r) */
#define RBA_REG_CIF_JPE_DEBUG_DEB_QIQ_TABLE_ACC_POS                        RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_JPE_DEBUG_DEB_QIQ_TABLE_ACC_LEN                        RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_ERROR_IMR_VLC_TABLE_ERR (rw) */
#define RBA_REG_CIF_JPE_ERROR_IMR_VLC_TABLE_ERR_POS                        RBA_REG_CIF_UL(10)
#define RBA_REG_CIF_JPE_ERROR_IMR_VLC_TABLE_ERR_LEN                        RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_ERROR_IMR_R2B_IMG_SIZE_ERR (rw) */
#define RBA_REG_CIF_JPE_ERROR_IMR_R2B_IMG_SIZE_ERR_POS                     RBA_REG_CIF_UL(9)
#define RBA_REG_CIF_JPE_ERROR_IMR_R2B_IMG_SIZE_ERR_LEN                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_ERROR_IMR_DCT_ERR (rw) */
#define RBA_REG_CIF_JPE_ERROR_IMR_DCT_ERR_POS                              RBA_REG_CIF_UL(7)
#define RBA_REG_CIF_JPE_ERROR_IMR_DCT_ERR_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_ERROR_IMR_VLC_SYMBOL_ERR (rw) */
#define RBA_REG_CIF_JPE_ERROR_IMR_VLC_SYMBOL_ERR_POS                       RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_JPE_ERROR_IMR_VLC_SYMBOL_ERR_LEN                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_ERROR_RIS_VLC_TABLE_ERR (r) */
#define RBA_REG_CIF_JPE_ERROR_RIS_VLC_TABLE_ERR_POS                        RBA_REG_CIF_UL(10)
#define RBA_REG_CIF_JPE_ERROR_RIS_VLC_TABLE_ERR_LEN                        RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_ERROR_RIS_R2B_IMG_SIZE_ERR (r) */
#define RBA_REG_CIF_JPE_ERROR_RIS_R2B_IMG_SIZE_ERR_POS                     RBA_REG_CIF_UL(9)
#define RBA_REG_CIF_JPE_ERROR_RIS_R2B_IMG_SIZE_ERR_LEN                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_ERROR_RIS_DCT_ERR (r) */
#define RBA_REG_CIF_JPE_ERROR_RIS_DCT_ERR_POS                              RBA_REG_CIF_UL(7)
#define RBA_REG_CIF_JPE_ERROR_RIS_DCT_ERR_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_ERROR_RIS_VLC_SYMBOL_ERR (r) */
#define RBA_REG_CIF_JPE_ERROR_RIS_VLC_SYMBOL_ERR_POS                       RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_JPE_ERROR_RIS_VLC_SYMBOL_ERR_LEN                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_ERROR_MIS_VLC_TABLE_ERR (r) */
#define RBA_REG_CIF_JPE_ERROR_MIS_VLC_TABLE_ERR_POS                        RBA_REG_CIF_UL(10)
#define RBA_REG_CIF_JPE_ERROR_MIS_VLC_TABLE_ERR_LEN                        RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_ERROR_MIS_R2B_IMG_SIZE_ERR (r) */
#define RBA_REG_CIF_JPE_ERROR_MIS_R2B_IMG_SIZE_ERR_POS                     RBA_REG_CIF_UL(9)
#define RBA_REG_CIF_JPE_ERROR_MIS_R2B_IMG_SIZE_ERR_LEN                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_ERROR_MIS_DCT_ERR (r) */
#define RBA_REG_CIF_JPE_ERROR_MIS_DCT_ERR_POS                              RBA_REG_CIF_UL(7)
#define RBA_REG_CIF_JPE_ERROR_MIS_DCT_ERR_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_ERROR_MIS_VLC_SYMBOL_ERR (r) */
#define RBA_REG_CIF_JPE_ERROR_MIS_VLC_SYMBOL_ERR_POS                       RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_JPE_ERROR_MIS_VLC_SYMBOL_ERR_LEN                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_ERROR_ICR_VLC_TABLE_ERR (w) */
#define RBA_REG_CIF_JPE_ERROR_ICR_VLC_TABLE_ERR_POS                        RBA_REG_CIF_UL(10)
#define RBA_REG_CIF_JPE_ERROR_ICR_VLC_TABLE_ERR_LEN                        RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_ERROR_ICR_R2B_IMG_SIZE_ERR (w) */
#define RBA_REG_CIF_JPE_ERROR_ICR_R2B_IMG_SIZE_ERR_POS                     RBA_REG_CIF_UL(9)
#define RBA_REG_CIF_JPE_ERROR_ICR_R2B_IMG_SIZE_ERR_LEN                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_ERROR_ICR_DCT_ERR (w) */
#define RBA_REG_CIF_JPE_ERROR_ICR_DCT_ERR_POS                              RBA_REG_CIF_UL(7)
#define RBA_REG_CIF_JPE_ERROR_ICR_DCT_ERR_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_ERROR_ICR_VLC_SYMBOL_ERR (w) */
#define RBA_REG_CIF_JPE_ERROR_ICR_VLC_SYMBOL_ERR_POS                       RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_JPE_ERROR_ICR_VLC_SYMBOL_ERR_LEN                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_ERROR_ISR_VLC_TABLE_ERR (w) */
#define RBA_REG_CIF_JPE_ERROR_ISR_VLC_TABLE_ERR_POS                        RBA_REG_CIF_UL(10)
#define RBA_REG_CIF_JPE_ERROR_ISR_VLC_TABLE_ERR_LEN                        RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_ERROR_ISR_R2B_IMG_SIZE_ERR (w) */
#define RBA_REG_CIF_JPE_ERROR_ISR_R2B_IMG_SIZE_ERR_POS                     RBA_REG_CIF_UL(9)
#define RBA_REG_CIF_JPE_ERROR_ISR_R2B_IMG_SIZE_ERR_LEN                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_ERROR_ISR_DCT_ERR (w) */
#define RBA_REG_CIF_JPE_ERROR_ISR_DCT_ERR_POS                              RBA_REG_CIF_UL(7)
#define RBA_REG_CIF_JPE_ERROR_ISR_DCT_ERR_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_ERROR_ISR_VLC_SYMBOL_ERR (w) */
#define RBA_REG_CIF_JPE_ERROR_ISR_VLC_SYMBOL_ERR_POS                       RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_JPE_ERROR_ISR_VLC_SYMBOL_ERR_LEN                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_STATUS_IMR_GEN_HEADER_DONE (rw) */
#define RBA_REG_CIF_JPE_STATUS_IMR_GEN_HEADER_DONE_POS                     RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_JPE_STATUS_IMR_GEN_HEADER_DONE_LEN                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_STATUS_IMR_ENCODE_DONE (rw) */
#define RBA_REG_CIF_JPE_STATUS_IMR_ENCODE_DONE_POS                         RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_JPE_STATUS_IMR_ENCODE_DONE_LEN                         RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_STATUS_RIS_GEN_HEADER_DONE (r) */
#define RBA_REG_CIF_JPE_STATUS_RIS_GEN_HEADER_DONE_POS                     RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_JPE_STATUS_RIS_GEN_HEADER_DONE_LEN                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_STATUS_RIS_ENCODE_DONE (r) */
#define RBA_REG_CIF_JPE_STATUS_RIS_ENCODE_DONE_POS                         RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_JPE_STATUS_RIS_ENCODE_DONE_LEN                         RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_STATUS_MIS_GEN_HEADER_DONE (r) */
#define RBA_REG_CIF_JPE_STATUS_MIS_GEN_HEADER_DONE_POS                     RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_JPE_STATUS_MIS_GEN_HEADER_DONE_LEN                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_STATUS_MIS_ENCODE_DONE (r) */
#define RBA_REG_CIF_JPE_STATUS_MIS_ENCODE_DONE_POS                         RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_JPE_STATUS_MIS_ENCODE_DONE_LEN                         RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_STATUS_ICR_GEN_HEADER_DONE (w) */
#define RBA_REG_CIF_JPE_STATUS_ICR_GEN_HEADER_DONE_POS                     RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_JPE_STATUS_ICR_GEN_HEADER_DONE_LEN                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_STATUS_ICR_ENCODE_DONE (w) */
#define RBA_REG_CIF_JPE_STATUS_ICR_ENCODE_DONE_POS                         RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_JPE_STATUS_ICR_ENCODE_DONE_LEN                         RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_STATUS_ISR_GEN_HEADER_DONE (w) */
#define RBA_REG_CIF_JPE_STATUS_ISR_GEN_HEADER_DONE_POS                     RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_JPE_STATUS_ISR_GEN_HEADER_DONE_LEN                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_JPE_STATUS_ISR_ENCODE_DONE (w) */
#define RBA_REG_CIF_JPE_STATUS_ISR_ENCODE_DONE_POS                         RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_JPE_STATUS_ISR_ENCODE_DONE_LEN                         RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISPIS_CTRL_IS_EN (rw) */
#define RBA_REG_CIF_ISPIS_CTRL_IS_EN_POS                                   RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISPIS_CTRL_IS_EN_LEN                                   RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ISPIS_RECENTER_RECENTER (rw) */
#define RBA_REG_CIF_ISPIS_RECENTER_RECENTER_POS                            RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISPIS_RECENTER_RECENTER_LEN                            RBA_REG_CIF_UL(3)

/* RBA_REG_CIF_ISPIS_H_OFFS_IS_H_OFFS (rw) */
#define RBA_REG_CIF_ISPIS_H_OFFS_IS_H_OFFS_POS                             RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISPIS_H_OFFS_IS_H_OFFS_LEN                             RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_ISPIS_V_OFFS_IS_V_OFFS (rw) */
#define RBA_REG_CIF_ISPIS_V_OFFS_IS_V_OFFS_POS                             RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISPIS_V_OFFS_IS_V_OFFS_LEN                             RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_ISPIS_H_SIZE_IS_H_SIZE (rw) */
#define RBA_REG_CIF_ISPIS_H_SIZE_IS_H_SIZE_POS                             RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISPIS_H_SIZE_IS_H_SIZE_LEN                             RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_ISPIS_V_SIZE_IS_V_SIZE (rw) */
#define RBA_REG_CIF_ISPIS_V_SIZE_IS_V_SIZE_POS                             RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISPIS_V_SIZE_IS_V_SIZE_LEN                             RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_ISPIS_MAX_DX_IS_MAX_DX (rw) */
#define RBA_REG_CIF_ISPIS_MAX_DX_IS_MAX_DX_POS                             RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISPIS_MAX_DX_IS_MAX_DX_LEN                             RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_ISPIS_MAX_DY_IS_MAX_DY (rw) */
#define RBA_REG_CIF_ISPIS_MAX_DY_IS_MAX_DY_POS                             RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISPIS_MAX_DY_IS_MAX_DY_LEN                             RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_ISPIS_DISPLACE_DY (rw) */
#define RBA_REG_CIF_ISPIS_DISPLACE_DY_POS                                  RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_ISPIS_DISPLACE_DY_LEN                                  RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_ISPIS_DISPLACE_DX (rw) */
#define RBA_REG_CIF_ISPIS_DISPLACE_DX_POS                                  RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISPIS_DISPLACE_DX_LEN                                  RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_ISPIS_H_OFFS_SHD_IS_H_OFFS_SHD (r) */
#define RBA_REG_CIF_ISPIS_H_OFFS_SHD_IS_H_OFFS_SHD_POS                     RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISPIS_H_OFFS_SHD_IS_H_OFFS_SHD_LEN                     RBA_REG_CIF_UL(13)

/* RBA_REG_CIF_ISPIS_V_OFFS_SHD_IS_V_OFFS_SHD (r) */
#define RBA_REG_CIF_ISPIS_V_OFFS_SHD_IS_V_OFFS_SHD_POS                     RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISPIS_V_OFFS_SHD_IS_V_OFFS_SHD_LEN                     RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_ISPIS_H_SIZE_SHD_ISP_H_SIZE_SHD (r) */
#define RBA_REG_CIF_ISPIS_H_SIZE_SHD_ISP_H_SIZE_SHD_POS                    RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISPIS_H_SIZE_SHD_ISP_H_SIZE_SHD_LEN                    RBA_REG_CIF_UL(13)

/* RBA_REG_CIF_ISPIS_V_SIZE_SHD_ISP_V_SIZE_SHD (r) */
#define RBA_REG_CIF_ISPIS_V_SIZE_SHD_ISP_V_SIZE_SHD_POS                    RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ISPIS_V_SIZE_SHD_ISP_V_SIZE_SHD_LEN                    RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_WD_CTRL_WD_PREDIV (rw) */
#define RBA_REG_CIF_WD_CTRL_WD_PREDIV_POS                                  RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_WD_CTRL_WD_PREDIV_LEN                                  RBA_REG_CIF_UL(16)

/* RBA_REG_CIF_WD_CTRL_RST_PD_CNT (w) */
#define RBA_REG_CIF_WD_CTRL_RST_PD_CNT_POS                                 RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_WD_CTRL_RST_PD_CNT_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_WD_CTRL_RST_V_CNT (w) */
#define RBA_REG_CIF_WD_CTRL_RST_V_CNT_POS                                  RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_WD_CTRL_RST_V_CNT_LEN                                  RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_WD_CTRL_RST_H_CNT (w) */
#define RBA_REG_CIF_WD_CTRL_RST_H_CNT_POS                                  RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_WD_CTRL_RST_H_CNT_LEN                                  RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_WD_CTRL_WD_EN (rw) */
#define RBA_REG_CIF_WD_CTRL_WD_EN_POS                                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_WD_CTRL_WD_EN_LEN                                      RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_WD_V_TIMEOUT_WD_VES_TO (rw) */
#define RBA_REG_CIF_WD_V_TIMEOUT_WD_VES_TO_POS                             RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_WD_V_TIMEOUT_WD_VES_TO_LEN                             RBA_REG_CIF_UL(16)

/* RBA_REG_CIF_WD_V_TIMEOUT_WD_VSE_TO (rw) */
#define RBA_REG_CIF_WD_V_TIMEOUT_WD_VSE_TO_POS                             RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_WD_V_TIMEOUT_WD_VSE_TO_LEN                             RBA_REG_CIF_UL(16)

/* RBA_REG_CIF_WD_H_TIMEOUT_WD_HES_TO (rw) */
#define RBA_REG_CIF_WD_H_TIMEOUT_WD_HES_TO_POS                             RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_WD_H_TIMEOUT_WD_HES_TO_LEN                             RBA_REG_CIF_UL(16)

/* RBA_REG_CIF_WD_H_TIMEOUT_WD_HSE_TO (rw) */
#define RBA_REG_CIF_WD_H_TIMEOUT_WD_HSE_TO_POS                             RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_WD_H_TIMEOUT_WD_HSE_TO_LEN                             RBA_REG_CIF_UL(16)

/* RBA_REG_CIF_WD_IMSC_IMSC_WD_VES_TO (rw) */
#define RBA_REG_CIF_WD_IMSC_IMSC_WD_VES_TO_POS                             RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_WD_IMSC_IMSC_WD_VES_TO_LEN                             RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_WD_IMSC_IMSC_WD_VSE_TO (rw) */
#define RBA_REG_CIF_WD_IMSC_IMSC_WD_VSE_TO_POS                             RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_WD_IMSC_IMSC_WD_VSE_TO_LEN                             RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_WD_IMSC_IMSC_WD_HES_TO (rw) */
#define RBA_REG_CIF_WD_IMSC_IMSC_WD_HES_TO_POS                             RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_WD_IMSC_IMSC_WD_HES_TO_LEN                             RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_WD_IMSC_IMSC_WD_HSE_TO (rw) */
#define RBA_REG_CIF_WD_IMSC_IMSC_WD_HSE_TO_POS                             RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_WD_IMSC_IMSC_WD_HSE_TO_LEN                             RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_WD_RIS_RIS_WD_VES_TO (r) */
#define RBA_REG_CIF_WD_RIS_RIS_WD_VES_TO_POS                               RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_WD_RIS_RIS_WD_VES_TO_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_WD_RIS_RIS_WD_VSE_TO (r) */
#define RBA_REG_CIF_WD_RIS_RIS_WD_VSE_TO_POS                               RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_WD_RIS_RIS_WD_VSE_TO_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_WD_RIS_RIS_WD_HES_TO (r) */
#define RBA_REG_CIF_WD_RIS_RIS_WD_HES_TO_POS                               RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_WD_RIS_RIS_WD_HES_TO_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_WD_RIS_RIS_WD_HSE_TO (r) */
#define RBA_REG_CIF_WD_RIS_RIS_WD_HSE_TO_POS                               RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_WD_RIS_RIS_WD_HSE_TO_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_WD_MIS_MIS_WD_VES_TO (r) */
#define RBA_REG_CIF_WD_MIS_MIS_WD_VES_TO_POS                               RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_WD_MIS_MIS_WD_VES_TO_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_WD_MIS_MIS_WD_VSE_TO (r) */
#define RBA_REG_CIF_WD_MIS_MIS_WD_VSE_TO_POS                               RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_WD_MIS_MIS_WD_VSE_TO_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_WD_MIS_MIS_WD_HES_TO (r) */
#define RBA_REG_CIF_WD_MIS_MIS_WD_HES_TO_POS                               RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_WD_MIS_MIS_WD_HES_TO_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_WD_MIS_MIS_WD_HSE_TO (r) */
#define RBA_REG_CIF_WD_MIS_MIS_WD_HSE_TO_POS                               RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_WD_MIS_MIS_WD_HSE_TO_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_WD_ICR_ICR_WD_VES_TO (w) */
#define RBA_REG_CIF_WD_ICR_ICR_WD_VES_TO_POS                               RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_WD_ICR_ICR_WD_VES_TO_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_WD_ICR_ICR_WD_VSE_TO (w) */
#define RBA_REG_CIF_WD_ICR_ICR_WD_VSE_TO_POS                               RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_WD_ICR_ICR_WD_VSE_TO_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_WD_ICR_ICR_WD_HES_TO (w) */
#define RBA_REG_CIF_WD_ICR_ICR_WD_HES_TO_POS                               RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_WD_ICR_ICR_WD_HES_TO_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_WD_ICR_ICR_WD_HSE_TO (w) */
#define RBA_REG_CIF_WD_ICR_ICR_WD_HSE_TO_POS                               RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_WD_ICR_ICR_WD_HSE_TO_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_WD_ISR_ISR_WD_VES_TO (w) */
#define RBA_REG_CIF_WD_ISR_ISR_WD_VES_TO_POS                               RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_WD_ISR_ISR_WD_VES_TO_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_WD_ISR_ISR_WD_VSE_TO (w) */
#define RBA_REG_CIF_WD_ISR_ISR_WD_VSE_TO_POS                               RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_WD_ISR_ISR_WD_VSE_TO_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_WD_ISR_ISR_WD_HES_TO (w) */
#define RBA_REG_CIF_WD_ISR_ISR_WD_HES_TO_POS                               RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_WD_ISR_ISR_WD_HES_TO_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_WD_ISR_ISR_WD_HSE_TO (w) */
#define RBA_REG_CIF_WD_ISR_ISR_WD_HSE_TO_POS                               RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_WD_ISR_ISR_WD_HSE_TO_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_LDS_CTRL_LDS_H_MODE (rw) */
#define RBA_REG_CIF_LDS_CTRL_LDS_H_MODE_POS                                RBA_REG_CIF_UL(8)
#define RBA_REG_CIF_LDS_CTRL_LDS_H_MODE_LEN                                RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_LDS_CTRL_LDS_V_MODE (rw) */
#define RBA_REG_CIF_LDS_CTRL_LDS_V_MODE_POS                                RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_LDS_CTRL_LDS_V_MODE_LEN                                RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_LDS_CTRL_LDS_H_EN (rw) */
#define RBA_REG_CIF_LDS_CTRL_LDS_H_EN_POS                                  RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_LDS_CTRL_LDS_H_EN_LEN                                  RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_LDS_CTRL_LDS_V_EN (rw) */
#define RBA_REG_CIF_LDS_CTRL_LDS_V_EN_POS                                  RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_LDS_CTRL_LDS_V_EN_LEN                                  RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_LDS_FAC_LDS_H_FAC (rw) */
#define RBA_REG_CIF_LDS_FAC_LDS_H_FAC_POS                                  RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_LDS_FAC_LDS_H_FAC_LEN                                  RBA_REG_CIF_UL(8)

/* RBA_REG_CIF_LDS_FAC_LDS_V_FAC (rw) */
#define RBA_REG_CIF_LDS_FAC_LDS_V_FAC_POS                                  RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_LDS_FAC_LDS_V_FAC_LEN                                  RBA_REG_CIF_UL(8)

/* RBA_REG_CIF_DP_CTRL_UDS8 (rw) */
#define RBA_REG_CIF_DP_CTRL_UDS8_POS                                       RBA_REG_CIF_UL(23)
#define RBA_REG_CIF_DP_CTRL_UDS8_LEN                                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_DP_CTRL_UDS7 (rw) */
#define RBA_REG_CIF_DP_CTRL_UDS7_POS                                       RBA_REG_CIF_UL(22)
#define RBA_REG_CIF_DP_CTRL_UDS7_LEN                                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_DP_CTRL_UDS6 (rw) */
#define RBA_REG_CIF_DP_CTRL_UDS6_POS                                       RBA_REG_CIF_UL(21)
#define RBA_REG_CIF_DP_CTRL_UDS6_LEN                                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_DP_CTRL_UDS5 (rw) */
#define RBA_REG_CIF_DP_CTRL_UDS5_POS                                       RBA_REG_CIF_UL(20)
#define RBA_REG_CIF_DP_CTRL_UDS5_LEN                                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_DP_CTRL_UDS4 (rw) */
#define RBA_REG_CIF_DP_CTRL_UDS4_POS                                       RBA_REG_CIF_UL(19)
#define RBA_REG_CIF_DP_CTRL_UDS4_LEN                                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_DP_CTRL_UDS3 (rw) */
#define RBA_REG_CIF_DP_CTRL_UDS3_POS                                       RBA_REG_CIF_UL(18)
#define RBA_REG_CIF_DP_CTRL_UDS3_LEN                                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_DP_CTRL_UDS2 (rw) */
#define RBA_REG_CIF_DP_CTRL_UDS2_POS                                       RBA_REG_CIF_UL(17)
#define RBA_REG_CIF_DP_CTRL_UDS2_LEN                                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_DP_CTRL_UDS1 (rw) */
#define RBA_REG_CIF_DP_CTRL_UDS1_POS                                       RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_DP_CTRL_UDS1_LEN                                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_DP_CTRL_TSC_EN (rw) */
#define RBA_REG_CIF_DP_CTRL_TSC_EN_POS                                     RBA_REG_CIF_UL(15)
#define RBA_REG_CIF_DP_CTRL_TSC_EN_LEN                                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_DP_CTRL_LNC_EN (rw) */
#define RBA_REG_CIF_DP_CTRL_LNC_EN_POS                                     RBA_REG_CIF_UL(14)
#define RBA_REG_CIF_DP_CTRL_LNC_EN_LEN                                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_DP_CTRL_FNC_EN (rw) */
#define RBA_REG_CIF_DP_CTRL_FNC_EN_POS                                     RBA_REG_CIF_UL(13)
#define RBA_REG_CIF_DP_CTRL_FNC_EN_LEN                                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_DP_CTRL_RST_PD (w) */
#define RBA_REG_CIF_DP_CTRL_RST_PD_POS                                     RBA_REG_CIF_UL(11)
#define RBA_REG_CIF_DP_CTRL_RST_PD_LEN                                     RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_DP_CTRL_RST_TSC (w) */
#define RBA_REG_CIF_DP_CTRL_RST_TSC_POS                                    RBA_REG_CIF_UL(10)
#define RBA_REG_CIF_DP_CTRL_RST_TSC_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_DP_CTRL_RST_LNC (w) */
#define RBA_REG_CIF_DP_CTRL_RST_LNC_POS                                    RBA_REG_CIF_UL(9)
#define RBA_REG_CIF_DP_CTRL_RST_LNC_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_DP_CTRL_RST_FNC (w) */
#define RBA_REG_CIF_DP_CTRL_RST_FNC_POS                                    RBA_REG_CIF_UL(8)
#define RBA_REG_CIF_DP_CTRL_RST_FNC_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_DP_CTRL_DP_SEL (rw) */
#define RBA_REG_CIF_DP_CTRL_DP_SEL_POS                                     RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_DP_CTRL_DP_SEL_LEN                                     RBA_REG_CIF_UL(3)

/* RBA_REG_CIF_DP_CTRL_DP_EN (rw) */
#define RBA_REG_CIF_DP_CTRL_DP_EN_POS                                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_DP_CTRL_DP_EN_LEN                                      RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_DP_PDIV_CTRL_PDIV_VAL (rw) */
#define RBA_REG_CIF_DP_PDIV_CTRL_PDIV_VAL_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_DP_PDIV_CTRL_PDIV_VAL_LEN                              RBA_REG_CIF_UL(32)

/* RBA_REG_CIF_DP_FLC_STAT_LNC_VAL (r) */
#define RBA_REG_CIF_DP_FLC_STAT_LNC_VAL_POS                                RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_DP_FLC_STAT_LNC_VAL_LEN                                RBA_REG_CIF_UL(15)

/* RBA_REG_CIF_DP_FLC_STAT_FNC_VAL (r) */
#define RBA_REG_CIF_DP_FLC_STAT_FNC_VAL_POS                                RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_DP_FLC_STAT_FNC_VAL_LEN                                RBA_REG_CIF_UL(15)

/* RBA_REG_CIF_DP_PDIV_STAT_PDIV_VAL (r) */
#define RBA_REG_CIF_DP_PDIV_STAT_PDIV_VAL_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_DP_PDIV_STAT_PDIV_VAL_LEN                              RBA_REG_CIF_UL(32)

/* RBA_REG_CIF_DP_TSC_STAT_TSC_VAL (r) */
#define RBA_REG_CIF_DP_TSC_STAT_TSC_VAL_POS                                RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_DP_TSC_STAT_TSC_VAL_LEN                                RBA_REG_CIF_UL(30)

/* RBA_REG_CIF_DP_UDS_1_UDS (rw) */
#define RBA_REG_CIF_DP_UDS_1_UDS_POS                                       RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_DP_UDS_1_UDS_LEN                                       RBA_REG_CIF_UL(15)

/* RBA_REG_CIF_DP_UDS_2_UDS (rw) */
#define RBA_REG_CIF_DP_UDS_2_UDS_POS                                       RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_DP_UDS_2_UDS_LEN                                       RBA_REG_CIF_UL(15)

/* RBA_REG_CIF_DP_UDS_3_UDS (rw) */
#define RBA_REG_CIF_DP_UDS_3_UDS_POS                                       RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_DP_UDS_3_UDS_LEN                                       RBA_REG_CIF_UL(15)

/* RBA_REG_CIF_DP_UDS_4_UDS (rw) */
#define RBA_REG_CIF_DP_UDS_4_UDS_POS                                       RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_DP_UDS_4_UDS_LEN                                       RBA_REG_CIF_UL(15)

/* RBA_REG_CIF_DP_UDS_5_UDS (rw) */
#define RBA_REG_CIF_DP_UDS_5_UDS_POS                                       RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_DP_UDS_5_UDS_LEN                                       RBA_REG_CIF_UL(15)

/* RBA_REG_CIF_DP_UDS_6_UDS (rw) */
#define RBA_REG_CIF_DP_UDS_6_UDS_POS                                       RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_DP_UDS_6_UDS_LEN                                       RBA_REG_CIF_UL(15)

/* RBA_REG_CIF_DP_UDS_7_UDS (rw) */
#define RBA_REG_CIF_DP_UDS_7_UDS_POS                                       RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_DP_UDS_7_UDS_LEN                                       RBA_REG_CIF_UL(15)

/* RBA_REG_CIF_DP_UDS_8_UDS (rw) */
#define RBA_REG_CIF_DP_UDS_8_UDS_POS                                       RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_DP_UDS_8_UDS_LEN                                       RBA_REG_CIF_UL(15)

/* RBA_REG_CIF_EP_1_IC_CTRL_IC_EN (rw) */
#define RBA_REG_CIF_EP_1_IC_CTRL_IC_EN_POS                                 RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_1_IC_CTRL_IC_EN_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_EP_1_IC_RECENTER_RECENTER (rw) */
#define RBA_REG_CIF_EP_1_IC_RECENTER_RECENTER_POS                          RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_1_IC_RECENTER_RECENTER_LEN                          RBA_REG_CIF_UL(3)

/* RBA_REG_CIF_EP_1_IC_H_OFFS_H_OFFS (rw) */
#define RBA_REG_CIF_EP_1_IC_H_OFFS_H_OFFS_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_1_IC_H_OFFS_H_OFFS_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_1_IC_V_OFFS_V_OFFS (rw) */
#define RBA_REG_CIF_EP_1_IC_V_OFFS_V_OFFS_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_1_IC_V_OFFS_V_OFFS_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_1_IC_H_SIZE_H_SIZE (rw) */
#define RBA_REG_CIF_EP_1_IC_H_SIZE_H_SIZE_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_1_IC_H_SIZE_H_SIZE_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_1_IC_V_SIZE_V_SIZE (rw) */
#define RBA_REG_CIF_EP_1_IC_V_SIZE_V_SIZE_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_1_IC_V_SIZE_V_SIZE_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_1_IC_MAX_DX_MAX_DX (rw) */
#define RBA_REG_CIF_EP_1_IC_MAX_DX_MAX_DX_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_1_IC_MAX_DX_MAX_DX_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_1_IC_MAX_DY_MAX_DY (rw) */
#define RBA_REG_CIF_EP_1_IC_MAX_DY_MAX_DY_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_1_IC_MAX_DY_MAX_DY_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_1_IC_DISPLACE_DY (rw) */
#define RBA_REG_CIF_EP_1_IC_DISPLACE_DY_POS                                RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_EP_1_IC_DISPLACE_DY_LEN                                RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_1_IC_DISPLACE_DX (rw) */
#define RBA_REG_CIF_EP_1_IC_DISPLACE_DX_POS                                RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_1_IC_DISPLACE_DX_LEN                                RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_1_IC_H_OFFS_SHD_H_OFFS_SHD (r) */
#define RBA_REG_CIF_EP_1_IC_H_OFFS_SHD_H_OFFS_SHD_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_1_IC_H_OFFS_SHD_H_OFFS_SHD_LEN                      RBA_REG_CIF_UL(13)

/* RBA_REG_CIF_EP_1_IC_V_OFFS_SHD_V_OFFS_SHD (r) */
#define RBA_REG_CIF_EP_1_IC_V_OFFS_SHD_V_OFFS_SHD_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_1_IC_V_OFFS_SHD_V_OFFS_SHD_LEN                      RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_1_IC_H_SIZE_SHD_H_SIZE_SHD (r) */
#define RBA_REG_CIF_EP_1_IC_H_SIZE_SHD_H_SIZE_SHD_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_1_IC_H_SIZE_SHD_H_SIZE_SHD_LEN                      RBA_REG_CIF_UL(13)

/* RBA_REG_CIF_EP_1_IC_V_SIZE_SHD_V_SIZE_SHD (r) */
#define RBA_REG_CIF_EP_1_IC_V_SIZE_SHD_V_SIZE_SHD_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_1_IC_V_SIZE_SHD_V_SIZE_SHD_LEN                      RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_2_IC_CTRL_IC_EN (rw) */
#define RBA_REG_CIF_EP_2_IC_CTRL_IC_EN_POS                                 RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_2_IC_CTRL_IC_EN_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_EP_2_IC_RECENTER_RECENTER (rw) */
#define RBA_REG_CIF_EP_2_IC_RECENTER_RECENTER_POS                          RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_2_IC_RECENTER_RECENTER_LEN                          RBA_REG_CIF_UL(3)

/* RBA_REG_CIF_EP_2_IC_H_OFFS_H_OFFS (rw) */
#define RBA_REG_CIF_EP_2_IC_H_OFFS_H_OFFS_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_2_IC_H_OFFS_H_OFFS_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_2_IC_V_OFFS_V_OFFS (rw) */
#define RBA_REG_CIF_EP_2_IC_V_OFFS_V_OFFS_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_2_IC_V_OFFS_V_OFFS_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_2_IC_H_SIZE_H_SIZE (rw) */
#define RBA_REG_CIF_EP_2_IC_H_SIZE_H_SIZE_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_2_IC_H_SIZE_H_SIZE_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_2_IC_V_SIZE_V_SIZE (rw) */
#define RBA_REG_CIF_EP_2_IC_V_SIZE_V_SIZE_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_2_IC_V_SIZE_V_SIZE_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_2_IC_MAX_DX_MAX_DX (rw) */
#define RBA_REG_CIF_EP_2_IC_MAX_DX_MAX_DX_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_2_IC_MAX_DX_MAX_DX_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_2_IC_MAX_DY_MAX_DY (rw) */
#define RBA_REG_CIF_EP_2_IC_MAX_DY_MAX_DY_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_2_IC_MAX_DY_MAX_DY_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_2_IC_DISPLACE_DY (rw) */
#define RBA_REG_CIF_EP_2_IC_DISPLACE_DY_POS                                RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_EP_2_IC_DISPLACE_DY_LEN                                RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_2_IC_DISPLACE_DX (rw) */
#define RBA_REG_CIF_EP_2_IC_DISPLACE_DX_POS                                RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_2_IC_DISPLACE_DX_LEN                                RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_2_IC_H_OFFS_SHD_H_OFFS_SHD (r) */
#define RBA_REG_CIF_EP_2_IC_H_OFFS_SHD_H_OFFS_SHD_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_2_IC_H_OFFS_SHD_H_OFFS_SHD_LEN                      RBA_REG_CIF_UL(13)

/* RBA_REG_CIF_EP_2_IC_V_OFFS_SHD_V_OFFS_SHD (r) */
#define RBA_REG_CIF_EP_2_IC_V_OFFS_SHD_V_OFFS_SHD_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_2_IC_V_OFFS_SHD_V_OFFS_SHD_LEN                      RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_2_IC_H_SIZE_SHD_H_SIZE_SHD (r) */
#define RBA_REG_CIF_EP_2_IC_H_SIZE_SHD_H_SIZE_SHD_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_2_IC_H_SIZE_SHD_H_SIZE_SHD_LEN                      RBA_REG_CIF_UL(13)

/* RBA_REG_CIF_EP_2_IC_V_SIZE_SHD_V_SIZE_SHD (r) */
#define RBA_REG_CIF_EP_2_IC_V_SIZE_SHD_V_SIZE_SHD_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_2_IC_V_SIZE_SHD_V_SIZE_SHD_LEN                      RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_3_IC_CTRL_IC_EN (rw) */
#define RBA_REG_CIF_EP_3_IC_CTRL_IC_EN_POS                                 RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_3_IC_CTRL_IC_EN_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_EP_3_IC_RECENTER_RECENTER (rw) */
#define RBA_REG_CIF_EP_3_IC_RECENTER_RECENTER_POS                          RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_3_IC_RECENTER_RECENTER_LEN                          RBA_REG_CIF_UL(3)

/* RBA_REG_CIF_EP_3_IC_H_OFFS_H_OFFS (rw) */
#define RBA_REG_CIF_EP_3_IC_H_OFFS_H_OFFS_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_3_IC_H_OFFS_H_OFFS_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_3_IC_V_OFFS_V_OFFS (rw) */
#define RBA_REG_CIF_EP_3_IC_V_OFFS_V_OFFS_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_3_IC_V_OFFS_V_OFFS_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_3_IC_H_SIZE_H_SIZE (rw) */
#define RBA_REG_CIF_EP_3_IC_H_SIZE_H_SIZE_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_3_IC_H_SIZE_H_SIZE_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_3_IC_V_SIZE_V_SIZE (rw) */
#define RBA_REG_CIF_EP_3_IC_V_SIZE_V_SIZE_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_3_IC_V_SIZE_V_SIZE_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_3_IC_MAX_DX_MAX_DX (rw) */
#define RBA_REG_CIF_EP_3_IC_MAX_DX_MAX_DX_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_3_IC_MAX_DX_MAX_DX_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_3_IC_MAX_DY_MAX_DY (rw) */
#define RBA_REG_CIF_EP_3_IC_MAX_DY_MAX_DY_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_3_IC_MAX_DY_MAX_DY_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_3_IC_DISPLACE_DY (rw) */
#define RBA_REG_CIF_EP_3_IC_DISPLACE_DY_POS                                RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_EP_3_IC_DISPLACE_DY_LEN                                RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_3_IC_DISPLACE_DX (rw) */
#define RBA_REG_CIF_EP_3_IC_DISPLACE_DX_POS                                RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_3_IC_DISPLACE_DX_LEN                                RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_3_IC_H_OFFS_SHD_H_OFFS_SHD (r) */
#define RBA_REG_CIF_EP_3_IC_H_OFFS_SHD_H_OFFS_SHD_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_3_IC_H_OFFS_SHD_H_OFFS_SHD_LEN                      RBA_REG_CIF_UL(13)

/* RBA_REG_CIF_EP_3_IC_V_OFFS_SHD_V_OFFS_SHD (r) */
#define RBA_REG_CIF_EP_3_IC_V_OFFS_SHD_V_OFFS_SHD_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_3_IC_V_OFFS_SHD_V_OFFS_SHD_LEN                      RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_3_IC_H_SIZE_SHD_H_SIZE_SHD (r) */
#define RBA_REG_CIF_EP_3_IC_H_SIZE_SHD_H_SIZE_SHD_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_3_IC_H_SIZE_SHD_H_SIZE_SHD_LEN                      RBA_REG_CIF_UL(13)

/* RBA_REG_CIF_EP_3_IC_V_SIZE_SHD_V_SIZE_SHD (r) */
#define RBA_REG_CIF_EP_3_IC_V_SIZE_SHD_V_SIZE_SHD_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_3_IC_V_SIZE_SHD_V_SIZE_SHD_LEN                      RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_4_IC_CTRL_IC_EN (rw) */
#define RBA_REG_CIF_EP_4_IC_CTRL_IC_EN_POS                                 RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_4_IC_CTRL_IC_EN_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_EP_4_IC_RECENTER_RECENTER (rw) */
#define RBA_REG_CIF_EP_4_IC_RECENTER_RECENTER_POS                          RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_4_IC_RECENTER_RECENTER_LEN                          RBA_REG_CIF_UL(3)

/* RBA_REG_CIF_EP_4_IC_H_OFFS_H_OFFS (rw) */
#define RBA_REG_CIF_EP_4_IC_H_OFFS_H_OFFS_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_4_IC_H_OFFS_H_OFFS_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_4_IC_V_OFFS_V_OFFS (rw) */
#define RBA_REG_CIF_EP_4_IC_V_OFFS_V_OFFS_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_4_IC_V_OFFS_V_OFFS_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_4_IC_H_SIZE_H_SIZE (rw) */
#define RBA_REG_CIF_EP_4_IC_H_SIZE_H_SIZE_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_4_IC_H_SIZE_H_SIZE_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_4_IC_V_SIZE_V_SIZE (rw) */
#define RBA_REG_CIF_EP_4_IC_V_SIZE_V_SIZE_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_4_IC_V_SIZE_V_SIZE_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_4_IC_MAX_DX_MAX_DX (rw) */
#define RBA_REG_CIF_EP_4_IC_MAX_DX_MAX_DX_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_4_IC_MAX_DX_MAX_DX_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_4_IC_MAX_DY_MAX_DY (rw) */
#define RBA_REG_CIF_EP_4_IC_MAX_DY_MAX_DY_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_4_IC_MAX_DY_MAX_DY_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_4_IC_DISPLACE_DY (rw) */
#define RBA_REG_CIF_EP_4_IC_DISPLACE_DY_POS                                RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_EP_4_IC_DISPLACE_DY_LEN                                RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_4_IC_DISPLACE_DX (rw) */
#define RBA_REG_CIF_EP_4_IC_DISPLACE_DX_POS                                RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_4_IC_DISPLACE_DX_LEN                                RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_4_IC_H_OFFS_SHD_H_OFFS_SHD (r) */
#define RBA_REG_CIF_EP_4_IC_H_OFFS_SHD_H_OFFS_SHD_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_4_IC_H_OFFS_SHD_H_OFFS_SHD_LEN                      RBA_REG_CIF_UL(13)

/* RBA_REG_CIF_EP_4_IC_V_OFFS_SHD_V_OFFS_SHD (r) */
#define RBA_REG_CIF_EP_4_IC_V_OFFS_SHD_V_OFFS_SHD_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_4_IC_V_OFFS_SHD_V_OFFS_SHD_LEN                      RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_4_IC_H_SIZE_SHD_H_SIZE_SHD (r) */
#define RBA_REG_CIF_EP_4_IC_H_SIZE_SHD_H_SIZE_SHD_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_4_IC_H_SIZE_SHD_H_SIZE_SHD_LEN                      RBA_REG_CIF_UL(13)

/* RBA_REG_CIF_EP_4_IC_V_SIZE_SHD_V_SIZE_SHD (r) */
#define RBA_REG_CIF_EP_4_IC_V_SIZE_SHD_V_SIZE_SHD_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_4_IC_V_SIZE_SHD_V_SIZE_SHD_LEN                      RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_5_IC_CTRL_IC_EN (rw) */
#define RBA_REG_CIF_EP_5_IC_CTRL_IC_EN_POS                                 RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_5_IC_CTRL_IC_EN_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_EP_5_IC_RECENTER_RECENTER (rw) */
#define RBA_REG_CIF_EP_5_IC_RECENTER_RECENTER_POS                          RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_5_IC_RECENTER_RECENTER_LEN                          RBA_REG_CIF_UL(3)

/* RBA_REG_CIF_EP_5_IC_H_OFFS_H_OFFS (rw) */
#define RBA_REG_CIF_EP_5_IC_H_OFFS_H_OFFS_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_5_IC_H_OFFS_H_OFFS_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_5_IC_V_OFFS_V_OFFS (rw) */
#define RBA_REG_CIF_EP_5_IC_V_OFFS_V_OFFS_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_5_IC_V_OFFS_V_OFFS_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_5_IC_H_SIZE_H_SIZE (rw) */
#define RBA_REG_CIF_EP_5_IC_H_SIZE_H_SIZE_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_5_IC_H_SIZE_H_SIZE_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_5_IC_V_SIZE_V_SIZE (rw) */
#define RBA_REG_CIF_EP_5_IC_V_SIZE_V_SIZE_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_5_IC_V_SIZE_V_SIZE_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_5_IC_MAX_DX_MAX_DX (rw) */
#define RBA_REG_CIF_EP_5_IC_MAX_DX_MAX_DX_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_5_IC_MAX_DX_MAX_DX_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_5_IC_MAX_DY_MAX_DY (rw) */
#define RBA_REG_CIF_EP_5_IC_MAX_DY_MAX_DY_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_5_IC_MAX_DY_MAX_DY_LEN                              RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_5_IC_DISPLACE_DY (rw) */
#define RBA_REG_CIF_EP_5_IC_DISPLACE_DY_POS                                RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_EP_5_IC_DISPLACE_DY_LEN                                RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_5_IC_DISPLACE_DX (rw) */
#define RBA_REG_CIF_EP_5_IC_DISPLACE_DX_POS                                RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_5_IC_DISPLACE_DX_LEN                                RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_5_IC_H_OFFS_SHD_H_OFFS_SHD (r) */
#define RBA_REG_CIF_EP_5_IC_H_OFFS_SHD_H_OFFS_SHD_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_5_IC_H_OFFS_SHD_H_OFFS_SHD_LEN                      RBA_REG_CIF_UL(13)

/* RBA_REG_CIF_EP_5_IC_V_OFFS_SHD_V_OFFS_SHD (r) */
#define RBA_REG_CIF_EP_5_IC_V_OFFS_SHD_V_OFFS_SHD_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_5_IC_V_OFFS_SHD_V_OFFS_SHD_LEN                      RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_EP_5_IC_H_SIZE_SHD_H_SIZE_SHD (r) */
#define RBA_REG_CIF_EP_5_IC_H_SIZE_SHD_H_SIZE_SHD_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_5_IC_H_SIZE_SHD_H_SIZE_SHD_LEN                      RBA_REG_CIF_UL(13)

/* RBA_REG_CIF_EP_5_IC_V_SIZE_SHD_V_SIZE_SHD (r) */
#define RBA_REG_CIF_EP_5_IC_V_SIZE_SHD_V_SIZE_SHD_POS                      RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_EP_5_IC_V_SIZE_SHD_V_SIZE_SHD_LEN                      RBA_REG_CIF_UL(12)

/* RBA_REG_CIF_MIEP_STA_ERR_EP_5_FIFO_FULL (r) */
#define RBA_REG_CIF_MIEP_STA_ERR_EP_5_FIFO_FULL_POS                        RBA_REG_CIF_UL(21)
#define RBA_REG_CIF_MIEP_STA_ERR_EP_5_FIFO_FULL_LEN                        RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_STA_ERR_EP_4_FIFO_FULL (r) */
#define RBA_REG_CIF_MIEP_STA_ERR_EP_4_FIFO_FULL_POS                        RBA_REG_CIF_UL(20)
#define RBA_REG_CIF_MIEP_STA_ERR_EP_4_FIFO_FULL_LEN                        RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_STA_ERR_EP_3_FIFO_FULL (r) */
#define RBA_REG_CIF_MIEP_STA_ERR_EP_3_FIFO_FULL_POS                        RBA_REG_CIF_UL(19)
#define RBA_REG_CIF_MIEP_STA_ERR_EP_3_FIFO_FULL_LEN                        RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_STA_ERR_EP_2_FIFO_FULL (r) */
#define RBA_REG_CIF_MIEP_STA_ERR_EP_2_FIFO_FULL_POS                        RBA_REG_CIF_UL(18)
#define RBA_REG_CIF_MIEP_STA_ERR_EP_2_FIFO_FULL_LEN                        RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_STA_ERR_EP_1_FIFO_FULL (r) */
#define RBA_REG_CIF_MIEP_STA_ERR_EP_1_FIFO_FULL_POS                        RBA_REG_CIF_UL(17)
#define RBA_REG_CIF_MIEP_STA_ERR_EP_1_FIFO_FULL_LEN                        RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_STA_ERR_EP_5_IC_SIZE_ERR (r) */
#define RBA_REG_CIF_MIEP_STA_ERR_EP_5_IC_SIZE_ERR_POS                      RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_MIEP_STA_ERR_EP_5_IC_SIZE_ERR_LEN                      RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_STA_ERR_EP_4_IC_SIZE_ERR (r) */
#define RBA_REG_CIF_MIEP_STA_ERR_EP_4_IC_SIZE_ERR_POS                      RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_MIEP_STA_ERR_EP_4_IC_SIZE_ERR_LEN                      RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_STA_ERR_EP_3_IC_SIZE_ERR (r) */
#define RBA_REG_CIF_MIEP_STA_ERR_EP_3_IC_SIZE_ERR_POS                      RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_MIEP_STA_ERR_EP_3_IC_SIZE_ERR_LEN                      RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_STA_ERR_EP_2_IC_SIZE_ERR (r) */
#define RBA_REG_CIF_MIEP_STA_ERR_EP_2_IC_SIZE_ERR_POS                      RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_STA_ERR_EP_2_IC_SIZE_ERR_LEN                      RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_STA_ERR_EP_1_IC_SIZE_ERR (r) */
#define RBA_REG_CIF_MIEP_STA_ERR_EP_1_IC_SIZE_ERR_POS                      RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_MIEP_STA_ERR_EP_1_IC_SIZE_ERR_LEN                      RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_STA_ERR_CLR_EP_5_IC_SIZE_ERR_CLR (w) */
#define RBA_REG_CIF_MIEP_STA_ERR_CLR_EP_5_IC_SIZE_ERR_CLR_POS              RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_MIEP_STA_ERR_CLR_EP_5_IC_SIZE_ERR_CLR_LEN              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_STA_ERR_CLR_EP_4_IC_SIZE_ERR_CLR (w) */
#define RBA_REG_CIF_MIEP_STA_ERR_CLR_EP_4_IC_SIZE_ERR_CLR_POS              RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_MIEP_STA_ERR_CLR_EP_4_IC_SIZE_ERR_CLR_LEN              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_STA_ERR_CLR_EP_3_IC_SIZE_ERR_CLR (w) */
#define RBA_REG_CIF_MIEP_STA_ERR_CLR_EP_3_IC_SIZE_ERR_CLR_POS              RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_MIEP_STA_ERR_CLR_EP_3_IC_SIZE_ERR_CLR_LEN              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_STA_ERR_CLR_EP_2_IC_SIZE_ERR_CLR (w) */
#define RBA_REG_CIF_MIEP_STA_ERR_CLR_EP_2_IC_SIZE_ERR_CLR_POS              RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_STA_ERR_CLR_EP_2_IC_SIZE_ERR_CLR_LEN              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_STA_ERR_CLR_EP_1_IC_SIZE_ERR_CLR (w) */
#define RBA_REG_CIF_MIEP_STA_ERR_CLR_EP_1_IC_SIZE_ERR_CLR_POS              RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_MIEP_STA_ERR_CLR_EP_1_IC_SIZE_ERR_CLR_LEN              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_IMSC_MBLK_LINE_EP_5 (rw) */
#define RBA_REG_CIF_MIEP_IMSC_MBLK_LINE_EP_5_POS                           RBA_REG_CIF_UL(19)
#define RBA_REG_CIF_MIEP_IMSC_MBLK_LINE_EP_5_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_IMSC_WRAP_EP_5 (rw) */
#define RBA_REG_CIF_MIEP_IMSC_WRAP_EP_5_POS                                RBA_REG_CIF_UL(18)
#define RBA_REG_CIF_MIEP_IMSC_WRAP_EP_5_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_IMSC_FILL_EP_5 (rw) */
#define RBA_REG_CIF_MIEP_IMSC_FILL_EP_5_POS                                RBA_REG_CIF_UL(17)
#define RBA_REG_CIF_MIEP_IMSC_FILL_EP_5_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_IMSC_FRAME_END_EP_5 (rw) */
#define RBA_REG_CIF_MIEP_IMSC_FRAME_END_EP_5_POS                           RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_MIEP_IMSC_FRAME_END_EP_5_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_IMSC_MBLK_LINE_EP_4 (rw) */
#define RBA_REG_CIF_MIEP_IMSC_MBLK_LINE_EP_4_POS                           RBA_REG_CIF_UL(15)
#define RBA_REG_CIF_MIEP_IMSC_MBLK_LINE_EP_4_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_IMSC_WRAP_EP_4 (rw) */
#define RBA_REG_CIF_MIEP_IMSC_WRAP_EP_4_POS                                RBA_REG_CIF_UL(14)
#define RBA_REG_CIF_MIEP_IMSC_WRAP_EP_4_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_IMSC_FILL_EP_4 (rw) */
#define RBA_REG_CIF_MIEP_IMSC_FILL_EP_4_POS                                RBA_REG_CIF_UL(13)
#define RBA_REG_CIF_MIEP_IMSC_FILL_EP_4_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_IMSC_FRAME_END_EP_4 (rw) */
#define RBA_REG_CIF_MIEP_IMSC_FRAME_END_EP_4_POS                           RBA_REG_CIF_UL(12)
#define RBA_REG_CIF_MIEP_IMSC_FRAME_END_EP_4_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_IMSC_MBLK_LINE_EP_3 (rw) */
#define RBA_REG_CIF_MIEP_IMSC_MBLK_LINE_EP_3_POS                           RBA_REG_CIF_UL(11)
#define RBA_REG_CIF_MIEP_IMSC_MBLK_LINE_EP_3_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_IMSC_WRAP_EP_3 (rw) */
#define RBA_REG_CIF_MIEP_IMSC_WRAP_EP_3_POS                                RBA_REG_CIF_UL(10)
#define RBA_REG_CIF_MIEP_IMSC_WRAP_EP_3_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_IMSC_FILL_EP_3 (rw) */
#define RBA_REG_CIF_MIEP_IMSC_FILL_EP_3_POS                                RBA_REG_CIF_UL(9)
#define RBA_REG_CIF_MIEP_IMSC_FILL_EP_3_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_IMSC_FRAME_END_EP_3 (rw) */
#define RBA_REG_CIF_MIEP_IMSC_FRAME_END_EP_3_POS                           RBA_REG_CIF_UL(8)
#define RBA_REG_CIF_MIEP_IMSC_FRAME_END_EP_3_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_IMSC_MBLK_LINE_EP_2 (rw) */
#define RBA_REG_CIF_MIEP_IMSC_MBLK_LINE_EP_2_POS                           RBA_REG_CIF_UL(7)
#define RBA_REG_CIF_MIEP_IMSC_MBLK_LINE_EP_2_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_IMSC_WRAP_EP_2 (rw) */
#define RBA_REG_CIF_MIEP_IMSC_WRAP_EP_2_POS                                RBA_REG_CIF_UL(6)
#define RBA_REG_CIF_MIEP_IMSC_WRAP_EP_2_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_IMSC_FILL_EP_2 (rw) */
#define RBA_REG_CIF_MIEP_IMSC_FILL_EP_2_POS                                RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_MIEP_IMSC_FILL_EP_2_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_IMSC_FRAME_END_EP_2 (rw) */
#define RBA_REG_CIF_MIEP_IMSC_FRAME_END_EP_2_POS                           RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_MIEP_IMSC_FRAME_END_EP_2_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_IMSC_MBLK_LINE_EP_1 (rw) */
#define RBA_REG_CIF_MIEP_IMSC_MBLK_LINE_EP_1_POS                           RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_MIEP_IMSC_MBLK_LINE_EP_1_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_IMSC_WRAP_EP_1 (rw) */
#define RBA_REG_CIF_MIEP_IMSC_WRAP_EP_1_POS                                RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_IMSC_WRAP_EP_1_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_IMSC_FILL_EP_1 (rw) */
#define RBA_REG_CIF_MIEP_IMSC_FILL_EP_1_POS                                RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_MIEP_IMSC_FILL_EP_1_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_IMSC_FRAME_END_EP_1 (rw) */
#define RBA_REG_CIF_MIEP_IMSC_FRAME_END_EP_1_POS                           RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_IMSC_FRAME_END_EP_1_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_RIS_MBLK_LINE_EP_5 (r) */
#define RBA_REG_CIF_MIEP_RIS_MBLK_LINE_EP_5_POS                            RBA_REG_CIF_UL(19)
#define RBA_REG_CIF_MIEP_RIS_MBLK_LINE_EP_5_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_RIS_WRAP_EP_5 (r) */
#define RBA_REG_CIF_MIEP_RIS_WRAP_EP_5_POS                                 RBA_REG_CIF_UL(18)
#define RBA_REG_CIF_MIEP_RIS_WRAP_EP_5_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_RIS_FILL_EP_5 (r) */
#define RBA_REG_CIF_MIEP_RIS_FILL_EP_5_POS                                 RBA_REG_CIF_UL(17)
#define RBA_REG_CIF_MIEP_RIS_FILL_EP_5_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_RIS_FRAME_END_EP_5 (r) */
#define RBA_REG_CIF_MIEP_RIS_FRAME_END_EP_5_POS                            RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_MIEP_RIS_FRAME_END_EP_5_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_RIS_MBLK_LINE_EP_4 (r) */
#define RBA_REG_CIF_MIEP_RIS_MBLK_LINE_EP_4_POS                            RBA_REG_CIF_UL(15)
#define RBA_REG_CIF_MIEP_RIS_MBLK_LINE_EP_4_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_RIS_WRAP_EP_4 (r) */
#define RBA_REG_CIF_MIEP_RIS_WRAP_EP_4_POS                                 RBA_REG_CIF_UL(14)
#define RBA_REG_CIF_MIEP_RIS_WRAP_EP_4_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_RIS_FILL_EP_4 (r) */
#define RBA_REG_CIF_MIEP_RIS_FILL_EP_4_POS                                 RBA_REG_CIF_UL(13)
#define RBA_REG_CIF_MIEP_RIS_FILL_EP_4_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_RIS_FRAME_END_EP_4 (r) */
#define RBA_REG_CIF_MIEP_RIS_FRAME_END_EP_4_POS                            RBA_REG_CIF_UL(12)
#define RBA_REG_CIF_MIEP_RIS_FRAME_END_EP_4_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_RIS_MBLK_LINE_EP_3 (r) */
#define RBA_REG_CIF_MIEP_RIS_MBLK_LINE_EP_3_POS                            RBA_REG_CIF_UL(11)
#define RBA_REG_CIF_MIEP_RIS_MBLK_LINE_EP_3_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_RIS_WRAP_EP_3 (r) */
#define RBA_REG_CIF_MIEP_RIS_WRAP_EP_3_POS                                 RBA_REG_CIF_UL(10)
#define RBA_REG_CIF_MIEP_RIS_WRAP_EP_3_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_RIS_FILL_EP_3 (r) */
#define RBA_REG_CIF_MIEP_RIS_FILL_EP_3_POS                                 RBA_REG_CIF_UL(9)
#define RBA_REG_CIF_MIEP_RIS_FILL_EP_3_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_RIS_FRAME_END_EP_3 (r) */
#define RBA_REG_CIF_MIEP_RIS_FRAME_END_EP_3_POS                            RBA_REG_CIF_UL(8)
#define RBA_REG_CIF_MIEP_RIS_FRAME_END_EP_3_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_RIS_MBLK_LINE_EP_2 (r) */
#define RBA_REG_CIF_MIEP_RIS_MBLK_LINE_EP_2_POS                            RBA_REG_CIF_UL(7)
#define RBA_REG_CIF_MIEP_RIS_MBLK_LINE_EP_2_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_RIS_WRAP_EP_2 (r) */
#define RBA_REG_CIF_MIEP_RIS_WRAP_EP_2_POS                                 RBA_REG_CIF_UL(6)
#define RBA_REG_CIF_MIEP_RIS_WRAP_EP_2_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_RIS_FILL_EP_2 (r) */
#define RBA_REG_CIF_MIEP_RIS_FILL_EP_2_POS                                 RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_MIEP_RIS_FILL_EP_2_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_RIS_FRAME_END_EP_2 (r) */
#define RBA_REG_CIF_MIEP_RIS_FRAME_END_EP_2_POS                            RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_MIEP_RIS_FRAME_END_EP_2_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_RIS_MBLK_LINE_EP_1 (r) */
#define RBA_REG_CIF_MIEP_RIS_MBLK_LINE_EP_1_POS                            RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_MIEP_RIS_MBLK_LINE_EP_1_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_RIS_WRAP_EP_1 (r) */
#define RBA_REG_CIF_MIEP_RIS_WRAP_EP_1_POS                                 RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_RIS_WRAP_EP_1_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_RIS_FILL_EP_1 (r) */
#define RBA_REG_CIF_MIEP_RIS_FILL_EP_1_POS                                 RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_MIEP_RIS_FILL_EP_1_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_RIS_FRAME_END_EP_1 (r) */
#define RBA_REG_CIF_MIEP_RIS_FRAME_END_EP_1_POS                            RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_RIS_FRAME_END_EP_1_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_MIS_MBLK_LINE_EP_5 (r) */
#define RBA_REG_CIF_MIEP_MIS_MBLK_LINE_EP_5_POS                            RBA_REG_CIF_UL(19)
#define RBA_REG_CIF_MIEP_MIS_MBLK_LINE_EP_5_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_MIS_WRAP_EP_5 (r) */
#define RBA_REG_CIF_MIEP_MIS_WRAP_EP_5_POS                                 RBA_REG_CIF_UL(18)
#define RBA_REG_CIF_MIEP_MIS_WRAP_EP_5_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_MIS_FILL_EP_5 (r) */
#define RBA_REG_CIF_MIEP_MIS_FILL_EP_5_POS                                 RBA_REG_CIF_UL(17)
#define RBA_REG_CIF_MIEP_MIS_FILL_EP_5_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_MIS_FRAME_END_EP_5 (r) */
#define RBA_REG_CIF_MIEP_MIS_FRAME_END_EP_5_POS                            RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_MIEP_MIS_FRAME_END_EP_5_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_MIS_MBLK_LINE_EP_4 (r) */
#define RBA_REG_CIF_MIEP_MIS_MBLK_LINE_EP_4_POS                            RBA_REG_CIF_UL(15)
#define RBA_REG_CIF_MIEP_MIS_MBLK_LINE_EP_4_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_MIS_WRAP_EP_4 (r) */
#define RBA_REG_CIF_MIEP_MIS_WRAP_EP_4_POS                                 RBA_REG_CIF_UL(14)
#define RBA_REG_CIF_MIEP_MIS_WRAP_EP_4_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_MIS_FILL_EP_4 (r) */
#define RBA_REG_CIF_MIEP_MIS_FILL_EP_4_POS                                 RBA_REG_CIF_UL(13)
#define RBA_REG_CIF_MIEP_MIS_FILL_EP_4_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_MIS_FRAME_END_EP_4 (r) */
#define RBA_REG_CIF_MIEP_MIS_FRAME_END_EP_4_POS                            RBA_REG_CIF_UL(12)
#define RBA_REG_CIF_MIEP_MIS_FRAME_END_EP_4_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_MIS_MBLK_LINE_EP_3 (r) */
#define RBA_REG_CIF_MIEP_MIS_MBLK_LINE_EP_3_POS                            RBA_REG_CIF_UL(11)
#define RBA_REG_CIF_MIEP_MIS_MBLK_LINE_EP_3_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_MIS_WRAP_EP_3 (r) */
#define RBA_REG_CIF_MIEP_MIS_WRAP_EP_3_POS                                 RBA_REG_CIF_UL(10)
#define RBA_REG_CIF_MIEP_MIS_WRAP_EP_3_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_MIS_FILL_EP_3 (r) */
#define RBA_REG_CIF_MIEP_MIS_FILL_EP_3_POS                                 RBA_REG_CIF_UL(9)
#define RBA_REG_CIF_MIEP_MIS_FILL_EP_3_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_MIS_FRAME_END_EP_3 (r) */
#define RBA_REG_CIF_MIEP_MIS_FRAME_END_EP_3_POS                            RBA_REG_CIF_UL(8)
#define RBA_REG_CIF_MIEP_MIS_FRAME_END_EP_3_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_MIS_MBLK_LINE_EP_2 (r) */
#define RBA_REG_CIF_MIEP_MIS_MBLK_LINE_EP_2_POS                            RBA_REG_CIF_UL(7)
#define RBA_REG_CIF_MIEP_MIS_MBLK_LINE_EP_2_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_MIS_WRAP_EP_2 (r) */
#define RBA_REG_CIF_MIEP_MIS_WRAP_EP_2_POS                                 RBA_REG_CIF_UL(6)
#define RBA_REG_CIF_MIEP_MIS_WRAP_EP_2_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_MIS_FILL_EP_2 (r) */
#define RBA_REG_CIF_MIEP_MIS_FILL_EP_2_POS                                 RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_MIEP_MIS_FILL_EP_2_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_MIS_FRAME_END_EP_2 (r) */
#define RBA_REG_CIF_MIEP_MIS_FRAME_END_EP_2_POS                            RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_MIEP_MIS_FRAME_END_EP_2_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_MIS_MBLK_LINE_EP_1 (r) */
#define RBA_REG_CIF_MIEP_MIS_MBLK_LINE_EP_1_POS                            RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_MIEP_MIS_MBLK_LINE_EP_1_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_MIS_WRAP_EP_1 (r) */
#define RBA_REG_CIF_MIEP_MIS_WRAP_EP_1_POS                                 RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_MIS_WRAP_EP_1_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_MIS_FILL_EP_1 (r) */
#define RBA_REG_CIF_MIEP_MIS_FILL_EP_1_POS                                 RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_MIEP_MIS_FILL_EP_1_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_MIS_FRAME_END_EP_1 (r) */
#define RBA_REG_CIF_MIEP_MIS_FRAME_END_EP_1_POS                            RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_MIS_FRAME_END_EP_1_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ICR_MBLK_LINE_EP_5 (w) */
#define RBA_REG_CIF_MIEP_ICR_MBLK_LINE_EP_5_POS                            RBA_REG_CIF_UL(19)
#define RBA_REG_CIF_MIEP_ICR_MBLK_LINE_EP_5_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ICR_WRAP_EP_5 (w) */
#define RBA_REG_CIF_MIEP_ICR_WRAP_EP_5_POS                                 RBA_REG_CIF_UL(18)
#define RBA_REG_CIF_MIEP_ICR_WRAP_EP_5_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ICR_FILL_EP_5 (w) */
#define RBA_REG_CIF_MIEP_ICR_FILL_EP_5_POS                                 RBA_REG_CIF_UL(17)
#define RBA_REG_CIF_MIEP_ICR_FILL_EP_5_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ICR_FRAME_END_EP_5 (w) */
#define RBA_REG_CIF_MIEP_ICR_FRAME_END_EP_5_POS                            RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_MIEP_ICR_FRAME_END_EP_5_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ICR_MBLK_LINE_EP_4 (w) */
#define RBA_REG_CIF_MIEP_ICR_MBLK_LINE_EP_4_POS                            RBA_REG_CIF_UL(15)
#define RBA_REG_CIF_MIEP_ICR_MBLK_LINE_EP_4_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ICR_WRAP_EP_4 (w) */
#define RBA_REG_CIF_MIEP_ICR_WRAP_EP_4_POS                                 RBA_REG_CIF_UL(14)
#define RBA_REG_CIF_MIEP_ICR_WRAP_EP_4_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ICR_FILL_EP_4 (w) */
#define RBA_REG_CIF_MIEP_ICR_FILL_EP_4_POS                                 RBA_REG_CIF_UL(13)
#define RBA_REG_CIF_MIEP_ICR_FILL_EP_4_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ICR_FRAME_END_EP_4 (w) */
#define RBA_REG_CIF_MIEP_ICR_FRAME_END_EP_4_POS                            RBA_REG_CIF_UL(12)
#define RBA_REG_CIF_MIEP_ICR_FRAME_END_EP_4_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ICR_MBLK_LINE_EP_3 (w) */
#define RBA_REG_CIF_MIEP_ICR_MBLK_LINE_EP_3_POS                            RBA_REG_CIF_UL(11)
#define RBA_REG_CIF_MIEP_ICR_MBLK_LINE_EP_3_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ICR_WRAP_EP_3 (w) */
#define RBA_REG_CIF_MIEP_ICR_WRAP_EP_3_POS                                 RBA_REG_CIF_UL(10)
#define RBA_REG_CIF_MIEP_ICR_WRAP_EP_3_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ICR_FILL_EP_3 (w) */
#define RBA_REG_CIF_MIEP_ICR_FILL_EP_3_POS                                 RBA_REG_CIF_UL(9)
#define RBA_REG_CIF_MIEP_ICR_FILL_EP_3_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ICR_FRAME_END_EP_3 (w) */
#define RBA_REG_CIF_MIEP_ICR_FRAME_END_EP_3_POS                            RBA_REG_CIF_UL(8)
#define RBA_REG_CIF_MIEP_ICR_FRAME_END_EP_3_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ICR_WRAP_EP_2 (w) */
#define RBA_REG_CIF_MIEP_ICR_WRAP_EP_2_POS                                 RBA_REG_CIF_UL(6)
#define RBA_REG_CIF_MIEP_ICR_WRAP_EP_2_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ICR_FILL_EP_2 (w) */
#define RBA_REG_CIF_MIEP_ICR_FILL_EP_2_POS                                 RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_MIEP_ICR_FILL_EP_2_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ICR_FRAME_END_EP_2 (w) */
#define RBA_REG_CIF_MIEP_ICR_FRAME_END_EP_2_POS                            RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_MIEP_ICR_FRAME_END_EP_2_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ICR_MBLK_LINE_EP_1 (w) */
#define RBA_REG_CIF_MIEP_ICR_MBLK_LINE_EP_1_POS                            RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_MIEP_ICR_MBLK_LINE_EP_1_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ICR_WRAP_EP_1 (w) */
#define RBA_REG_CIF_MIEP_ICR_WRAP_EP_1_POS                                 RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_ICR_WRAP_EP_1_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ICR_FILL_EP_1 (w) */
#define RBA_REG_CIF_MIEP_ICR_FILL_EP_1_POS                                 RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_MIEP_ICR_FILL_EP_1_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ICR_FRAME_END_EP_1 (w) */
#define RBA_REG_CIF_MIEP_ICR_FRAME_END_EP_1_POS                            RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_ICR_FRAME_END_EP_1_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ISR_MBLK_LINE_EP_5 (w) */
#define RBA_REG_CIF_MIEP_ISR_MBLK_LINE_EP_5_POS                            RBA_REG_CIF_UL(19)
#define RBA_REG_CIF_MIEP_ISR_MBLK_LINE_EP_5_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ISR_WRAP_EP_5 (w) */
#define RBA_REG_CIF_MIEP_ISR_WRAP_EP_5_POS                                 RBA_REG_CIF_UL(18)
#define RBA_REG_CIF_MIEP_ISR_WRAP_EP_5_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ISR_FILL_EP_5 (w) */
#define RBA_REG_CIF_MIEP_ISR_FILL_EP_5_POS                                 RBA_REG_CIF_UL(17)
#define RBA_REG_CIF_MIEP_ISR_FILL_EP_5_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ISR_FRAME_END_EP_5 (w) */
#define RBA_REG_CIF_MIEP_ISR_FRAME_END_EP_5_POS                            RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_MIEP_ISR_FRAME_END_EP_5_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ISR_MBLK_LINE_EP_4 (w) */
#define RBA_REG_CIF_MIEP_ISR_MBLK_LINE_EP_4_POS                            RBA_REG_CIF_UL(15)
#define RBA_REG_CIF_MIEP_ISR_MBLK_LINE_EP_4_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ISR_WRAP_EP_4 (w) */
#define RBA_REG_CIF_MIEP_ISR_WRAP_EP_4_POS                                 RBA_REG_CIF_UL(14)
#define RBA_REG_CIF_MIEP_ISR_WRAP_EP_4_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ISR_FILL_EP_4 (w) */
#define RBA_REG_CIF_MIEP_ISR_FILL_EP_4_POS                                 RBA_REG_CIF_UL(13)
#define RBA_REG_CIF_MIEP_ISR_FILL_EP_4_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ISR_FRAME_END_EP_4 (w) */
#define RBA_REG_CIF_MIEP_ISR_FRAME_END_EP_4_POS                            RBA_REG_CIF_UL(12)
#define RBA_REG_CIF_MIEP_ISR_FRAME_END_EP_4_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ISR_MBLK_LINE_EP_3 (w) */
#define RBA_REG_CIF_MIEP_ISR_MBLK_LINE_EP_3_POS                            RBA_REG_CIF_UL(11)
#define RBA_REG_CIF_MIEP_ISR_MBLK_LINE_EP_3_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ISR_WRAP_EP_3 (w) */
#define RBA_REG_CIF_MIEP_ISR_WRAP_EP_3_POS                                 RBA_REG_CIF_UL(10)
#define RBA_REG_CIF_MIEP_ISR_WRAP_EP_3_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ISR_FILL_EP_3 (w) */
#define RBA_REG_CIF_MIEP_ISR_FILL_EP_3_POS                                 RBA_REG_CIF_UL(9)
#define RBA_REG_CIF_MIEP_ISR_FILL_EP_3_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ISR_FRAME_END_EP_3 (w) */
#define RBA_REG_CIF_MIEP_ISR_FRAME_END_EP_3_POS                            RBA_REG_CIF_UL(8)
#define RBA_REG_CIF_MIEP_ISR_FRAME_END_EP_3_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ISR_MBLK_LINE_EP_2 (w) */
#define RBA_REG_CIF_MIEP_ISR_MBLK_LINE_EP_2_POS                            RBA_REG_CIF_UL(7)
#define RBA_REG_CIF_MIEP_ISR_MBLK_LINE_EP_2_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ISR_WRAP_EP_2 (w) */
#define RBA_REG_CIF_MIEP_ISR_WRAP_EP_2_POS                                 RBA_REG_CIF_UL(6)
#define RBA_REG_CIF_MIEP_ISR_WRAP_EP_2_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ISR_FILL_EP_2 (w) */
#define RBA_REG_CIF_MIEP_ISR_FILL_EP_2_POS                                 RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_MIEP_ISR_FILL_EP_2_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ISR_FRAME_END_EP_2 (w) */
#define RBA_REG_CIF_MIEP_ISR_FRAME_END_EP_2_POS                            RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_MIEP_ISR_FRAME_END_EP_2_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ISR_MBLK_LINE_EP_1 (w) */
#define RBA_REG_CIF_MIEP_ISR_MBLK_LINE_EP_1_POS                            RBA_REG_CIF_UL(3)
#define RBA_REG_CIF_MIEP_ISR_MBLK_LINE_EP_1_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ISR_WRAP_EP_1 (w) */
#define RBA_REG_CIF_MIEP_ISR_WRAP_EP_1_POS                                 RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_ISR_WRAP_EP_1_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ISR_FILL_EP_1 (w) */
#define RBA_REG_CIF_MIEP_ISR_FILL_EP_1_POS                                 RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_MIEP_ISR_FILL_EP_1_LEN                                 RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_ISR_FRAME_END_EP_1 (w) */
#define RBA_REG_CIF_MIEP_ISR_FRAME_END_EP_1_POS                            RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_ISR_FRAME_END_EP_1_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_1_CTRL_EP_WRITE_FORMAT (rw) */
#define RBA_REG_CIF_MIEP_1_CTRL_EP_WRITE_FORMAT_POS                        RBA_REG_CIF_UL(22)
#define RBA_REG_CIF_MIEP_1_CTRL_EP_WRITE_FORMAT_LEN                        RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_1_CTRL_INIT_OFFSET_EN (rw) */
#define RBA_REG_CIF_MIEP_1_CTRL_INIT_OFFSET_EN_POS                         RBA_REG_CIF_UL(21)
#define RBA_REG_CIF_MIEP_1_CTRL_INIT_OFFSET_EN_LEN                         RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_1_CTRL_INIT_BASE_EN (rw) */
#define RBA_REG_CIF_MIEP_1_CTRL_INIT_BASE_EN_POS                           RBA_REG_CIF_UL(20)
#define RBA_REG_CIF_MIEP_1_CTRL_INIT_BASE_EN_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_1_CTRL_BYTE_SWAP (rw) */
#define RBA_REG_CIF_MIEP_1_CTRL_BYTE_SWAP_POS                              RBA_REG_CIF_UL(7)
#define RBA_REG_CIF_MIEP_1_CTRL_BYTE_SWAP_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_1_CTRL_EP_ENABLE (rw) */
#define RBA_REG_CIF_MIEP_1_CTRL_EP_ENABLE_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_1_CTRL_EP_ENABLE_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_1_INIT_MI_EP_CFG_UPD (w) */
#define RBA_REG_CIF_MIEP_1_INIT_MI_EP_CFG_UPD_POS                          RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_MIEP_1_INIT_MI_EP_CFG_UPD_LEN                          RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_1_INIT_MI_EP_SKIP (w) */
#define RBA_REG_CIF_MIEP_1_INIT_MI_EP_SKIP_POS                             RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_1_INIT_MI_EP_SKIP_LEN                             RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_1_BASE_AD_INIT_EP_BASE_AD_INIT (rw) */
#define RBA_REG_CIF_MIEP_1_BASE_AD_INIT_EP_BASE_AD_INIT_POS                RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_1_BASE_AD_INIT_EP_BASE_AD_INIT_LEN                RBA_REG_CIF_UL(30)

/* RBA_REG_CIF_MIEP_1_BASE_AD_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_1_BASE_AD_INIT_FIXED_TO_00_POS                    RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_1_BASE_AD_INIT_FIXED_TO_00_LEN                    RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_1_SIZE_INIT_EP_SIZE_INIT (rw) */
#define RBA_REG_CIF_MIEP_1_SIZE_INIT_EP_SIZE_INIT_POS                      RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_1_SIZE_INIT_EP_SIZE_INIT_LEN                      RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_1_SIZE_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_1_SIZE_INIT_FIXED_TO_00_POS                       RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_1_SIZE_INIT_FIXED_TO_00_LEN                       RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_1_OFFS_CNT_INIT_EP_OFFS_CNT_INIT (rw) */
#define RBA_REG_CIF_MIEP_1_OFFS_CNT_INIT_EP_OFFS_CNT_INIT_POS              RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_1_OFFS_CNT_INIT_EP_OFFS_CNT_INIT_LEN              RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_1_OFFS_CNT_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_1_OFFS_CNT_INIT_FIXED_TO_00_POS                   RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_1_OFFS_CNT_INIT_FIXED_TO_00_LEN                   RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_1_OFFS_CNT_START_EP_OFFS_CNT_START (r) */
#define RBA_REG_CIF_MIEP_1_OFFS_CNT_START_EP_OFFS_CNT_START_POS            RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_1_OFFS_CNT_START_EP_OFFS_CNT_START_LEN            RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_1_OFFS_CNT_START_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_1_OFFS_CNT_START_FIXED_TO_00_POS                  RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_1_OFFS_CNT_START_FIXED_TO_00_LEN                  RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_1_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT (rw) */
#define RBA_REG_CIF_MIEP_1_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT_POS              RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_1_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT_LEN              RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_1_IRQ_OFFS_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_1_IRQ_OFFS_INIT_FIXED_TO_00_POS                   RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_1_IRQ_OFFS_INIT_FIXED_TO_00_LEN                   RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_1_CTRL_SHD_EP_ENABLE_OUT (r) */
#define RBA_REG_CIF_MIEP_1_CTRL_SHD_EP_ENABLE_OUT_POS                      RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_MIEP_1_CTRL_SHD_EP_ENABLE_OUT_LEN                      RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_1_CTRL_SHD_EP_ENABLE_IN (r) */
#define RBA_REG_CIF_MIEP_1_CTRL_SHD_EP_ENABLE_IN_POS                       RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_1_CTRL_SHD_EP_ENABLE_IN_LEN                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_1_BASE_AD_SHD_EP_BASE_AD (r) */
#define RBA_REG_CIF_MIEP_1_BASE_AD_SHD_EP_BASE_AD_POS                      RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_1_BASE_AD_SHD_EP_BASE_AD_LEN                      RBA_REG_CIF_UL(30)

/* RBA_REG_CIF_MIEP_1_BASE_AD_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_1_BASE_AD_SHD_FIXED_TO_00_POS                     RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_1_BASE_AD_SHD_FIXED_TO_00_LEN                     RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_1_SIZE_SHD_EP_SIZE (r) */
#define RBA_REG_CIF_MIEP_1_SIZE_SHD_EP_SIZE_POS                            RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_1_SIZE_SHD_EP_SIZE_LEN                            RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_1_SIZE_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_1_SIZE_SHD_FIXED_TO_00_POS                        RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_1_SIZE_SHD_FIXED_TO_00_LEN                        RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_1_OFFS_CNT_SHD_EP_OFFS_CNT (r) */
#define RBA_REG_CIF_MIEP_1_OFFS_CNT_SHD_EP_OFFS_CNT_POS                    RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_1_OFFS_CNT_SHD_EP_OFFS_CNT_LEN                    RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_1_OFFS_CNT_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_1_OFFS_CNT_SHD_FIXED_TO_00_POS                    RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_1_OFFS_CNT_SHD_FIXED_TO_00_LEN                    RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_1_IRQ_OFFS_SHD_EP_IRQ_OFFS (r) */
#define RBA_REG_CIF_MIEP_1_IRQ_OFFS_SHD_EP_IRQ_OFFS_POS                    RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_1_IRQ_OFFS_SHD_EP_IRQ_OFFS_LEN                    RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_1_IRQ_OFFS_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_1_IRQ_OFFS_SHD_FIXED_TO_00_POS                    RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_1_IRQ_OFFS_SHD_FIXED_TO_00_LEN                    RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_2_CTRL_EP_WRITE_FORMAT (rw) */
#define RBA_REG_CIF_MIEP_2_CTRL_EP_WRITE_FORMAT_POS                        RBA_REG_CIF_UL(22)
#define RBA_REG_CIF_MIEP_2_CTRL_EP_WRITE_FORMAT_LEN                        RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_2_CTRL_INIT_OFFSET_EN (rw) */
#define RBA_REG_CIF_MIEP_2_CTRL_INIT_OFFSET_EN_POS                         RBA_REG_CIF_UL(21)
#define RBA_REG_CIF_MIEP_2_CTRL_INIT_OFFSET_EN_LEN                         RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_2_CTRL_INIT_BASE_EN (rw) */
#define RBA_REG_CIF_MIEP_2_CTRL_INIT_BASE_EN_POS                           RBA_REG_CIF_UL(20)
#define RBA_REG_CIF_MIEP_2_CTRL_INIT_BASE_EN_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_2_CTRL_BYTE_SWAP (rw) */
#define RBA_REG_CIF_MIEP_2_CTRL_BYTE_SWAP_POS                              RBA_REG_CIF_UL(7)
#define RBA_REG_CIF_MIEP_2_CTRL_BYTE_SWAP_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_2_CTRL_EP_ENABLE (rw) */
#define RBA_REG_CIF_MIEP_2_CTRL_EP_ENABLE_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_2_CTRL_EP_ENABLE_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_2_INIT_MI_EP_CFG_UPD (w) */
#define RBA_REG_CIF_MIEP_2_INIT_MI_EP_CFG_UPD_POS                          RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_MIEP_2_INIT_MI_EP_CFG_UPD_LEN                          RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_2_INIT_MI_EP_SKIP (w) */
#define RBA_REG_CIF_MIEP_2_INIT_MI_EP_SKIP_POS                             RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_2_INIT_MI_EP_SKIP_LEN                             RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_2_BASE_AD_INIT_EP_BASE_AD_INIT (rw) */
#define RBA_REG_CIF_MIEP_2_BASE_AD_INIT_EP_BASE_AD_INIT_POS                RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_2_BASE_AD_INIT_EP_BASE_AD_INIT_LEN                RBA_REG_CIF_UL(30)

/* RBA_REG_CIF_MIEP_2_BASE_AD_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_2_BASE_AD_INIT_FIXED_TO_00_POS                    RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_2_BASE_AD_INIT_FIXED_TO_00_LEN                    RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_2_SIZE_INIT_EP_SIZE_INIT (rw) */
#define RBA_REG_CIF_MIEP_2_SIZE_INIT_EP_SIZE_INIT_POS                      RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_2_SIZE_INIT_EP_SIZE_INIT_LEN                      RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_2_SIZE_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_2_SIZE_INIT_FIXED_TO_00_POS                       RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_2_SIZE_INIT_FIXED_TO_00_LEN                       RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_2_OFFS_CNT_INIT_EP_OFFS_CNT_INIT (rw) */
#define RBA_REG_CIF_MIEP_2_OFFS_CNT_INIT_EP_OFFS_CNT_INIT_POS              RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_2_OFFS_CNT_INIT_EP_OFFS_CNT_INIT_LEN              RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_2_OFFS_CNT_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_2_OFFS_CNT_INIT_FIXED_TO_00_POS                   RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_2_OFFS_CNT_INIT_FIXED_TO_00_LEN                   RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_2_OFFS_CNT_START_EP_OFFS_CNT_START (r) */
#define RBA_REG_CIF_MIEP_2_OFFS_CNT_START_EP_OFFS_CNT_START_POS            RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_2_OFFS_CNT_START_EP_OFFS_CNT_START_LEN            RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_2_OFFS_CNT_START_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_2_OFFS_CNT_START_FIXED_TO_00_POS                  RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_2_OFFS_CNT_START_FIXED_TO_00_LEN                  RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_2_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT (rw) */
#define RBA_REG_CIF_MIEP_2_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT_POS              RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_2_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT_LEN              RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_2_IRQ_OFFS_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_2_IRQ_OFFS_INIT_FIXED_TO_00_POS                   RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_2_IRQ_OFFS_INIT_FIXED_TO_00_LEN                   RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_2_CTRL_SHD_EP_ENABLE_OUT (r) */
#define RBA_REG_CIF_MIEP_2_CTRL_SHD_EP_ENABLE_OUT_POS                      RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_MIEP_2_CTRL_SHD_EP_ENABLE_OUT_LEN                      RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_2_CTRL_SHD_EP_ENABLE_IN (r) */
#define RBA_REG_CIF_MIEP_2_CTRL_SHD_EP_ENABLE_IN_POS                       RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_2_CTRL_SHD_EP_ENABLE_IN_LEN                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_2_BASE_AD_SHD_EP_BASE_AD (r) */
#define RBA_REG_CIF_MIEP_2_BASE_AD_SHD_EP_BASE_AD_POS                      RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_2_BASE_AD_SHD_EP_BASE_AD_LEN                      RBA_REG_CIF_UL(30)

/* RBA_REG_CIF_MIEP_2_BASE_AD_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_2_BASE_AD_SHD_FIXED_TO_00_POS                     RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_2_BASE_AD_SHD_FIXED_TO_00_LEN                     RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_2_SIZE_SHD_EP_SIZE (r) */
#define RBA_REG_CIF_MIEP_2_SIZE_SHD_EP_SIZE_POS                            RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_2_SIZE_SHD_EP_SIZE_LEN                            RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_2_SIZE_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_2_SIZE_SHD_FIXED_TO_00_POS                        RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_2_SIZE_SHD_FIXED_TO_00_LEN                        RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_2_OFFS_CNT_SHD_EP_OFFS_CNT (r) */
#define RBA_REG_CIF_MIEP_2_OFFS_CNT_SHD_EP_OFFS_CNT_POS                    RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_2_OFFS_CNT_SHD_EP_OFFS_CNT_LEN                    RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_2_OFFS_CNT_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_2_OFFS_CNT_SHD_FIXED_TO_00_POS                    RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_2_OFFS_CNT_SHD_FIXED_TO_00_LEN                    RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_2_IRQ_OFFS_SHD_EP_IRQ_OFFS (r) */
#define RBA_REG_CIF_MIEP_2_IRQ_OFFS_SHD_EP_IRQ_OFFS_POS                    RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_2_IRQ_OFFS_SHD_EP_IRQ_OFFS_LEN                    RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_2_IRQ_OFFS_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_2_IRQ_OFFS_SHD_FIXED_TO_00_POS                    RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_2_IRQ_OFFS_SHD_FIXED_TO_00_LEN                    RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_3_CTRL_EP_WRITE_FORMAT (rw) */
#define RBA_REG_CIF_MIEP_3_CTRL_EP_WRITE_FORMAT_POS                        RBA_REG_CIF_UL(22)
#define RBA_REG_CIF_MIEP_3_CTRL_EP_WRITE_FORMAT_LEN                        RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_3_CTRL_INIT_OFFSET_EN (rw) */
#define RBA_REG_CIF_MIEP_3_CTRL_INIT_OFFSET_EN_POS                         RBA_REG_CIF_UL(21)
#define RBA_REG_CIF_MIEP_3_CTRL_INIT_OFFSET_EN_LEN                         RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_3_CTRL_INIT_BASE_EN (rw) */
#define RBA_REG_CIF_MIEP_3_CTRL_INIT_BASE_EN_POS                           RBA_REG_CIF_UL(20)
#define RBA_REG_CIF_MIEP_3_CTRL_INIT_BASE_EN_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_3_CTRL_BYTE_SWAP (rw) */
#define RBA_REG_CIF_MIEP_3_CTRL_BYTE_SWAP_POS                              RBA_REG_CIF_UL(7)
#define RBA_REG_CIF_MIEP_3_CTRL_BYTE_SWAP_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_3_CTRL_EP_ENABLE (rw) */
#define RBA_REG_CIF_MIEP_3_CTRL_EP_ENABLE_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_3_CTRL_EP_ENABLE_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_3_INIT_MI_EP_CFG_UPD (w) */
#define RBA_REG_CIF_MIEP_3_INIT_MI_EP_CFG_UPD_POS                          RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_MIEP_3_INIT_MI_EP_CFG_UPD_LEN                          RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_3_INIT_MI_EP_SKIP (w) */
#define RBA_REG_CIF_MIEP_3_INIT_MI_EP_SKIP_POS                             RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_3_INIT_MI_EP_SKIP_LEN                             RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_3_BASE_AD_INIT_EP_BASE_AD_INIT (rw) */
#define RBA_REG_CIF_MIEP_3_BASE_AD_INIT_EP_BASE_AD_INIT_POS                RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_3_BASE_AD_INIT_EP_BASE_AD_INIT_LEN                RBA_REG_CIF_UL(30)

/* RBA_REG_CIF_MIEP_3_BASE_AD_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_3_BASE_AD_INIT_FIXED_TO_00_POS                    RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_3_BASE_AD_INIT_FIXED_TO_00_LEN                    RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_3_SIZE_INIT_EP_SIZE_INIT (rw) */
#define RBA_REG_CIF_MIEP_3_SIZE_INIT_EP_SIZE_INIT_POS                      RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_3_SIZE_INIT_EP_SIZE_INIT_LEN                      RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_3_SIZE_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_3_SIZE_INIT_FIXED_TO_00_POS                       RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_3_SIZE_INIT_FIXED_TO_00_LEN                       RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_3_OFFS_CNT_INIT_EP_OFFS_CNT_INIT (rw) */
#define RBA_REG_CIF_MIEP_3_OFFS_CNT_INIT_EP_OFFS_CNT_INIT_POS              RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_3_OFFS_CNT_INIT_EP_OFFS_CNT_INIT_LEN              RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_3_OFFS_CNT_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_3_OFFS_CNT_INIT_FIXED_TO_00_POS                   RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_3_OFFS_CNT_INIT_FIXED_TO_00_LEN                   RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_3_OFFS_CNT_START_EP_OFFS_CNT_START (r) */
#define RBA_REG_CIF_MIEP_3_OFFS_CNT_START_EP_OFFS_CNT_START_POS            RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_3_OFFS_CNT_START_EP_OFFS_CNT_START_LEN            RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_3_OFFS_CNT_START_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_3_OFFS_CNT_START_FIXED_TO_00_POS                  RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_3_OFFS_CNT_START_FIXED_TO_00_LEN                  RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_3_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT (rw) */
#define RBA_REG_CIF_MIEP_3_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT_POS              RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_3_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT_LEN              RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_3_IRQ_OFFS_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_3_IRQ_OFFS_INIT_FIXED_TO_00_POS                   RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_3_IRQ_OFFS_INIT_FIXED_TO_00_LEN                   RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_3_CTRL_SHD_EP_ENABLE_OUT (r) */
#define RBA_REG_CIF_MIEP_3_CTRL_SHD_EP_ENABLE_OUT_POS                      RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_MIEP_3_CTRL_SHD_EP_ENABLE_OUT_LEN                      RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_3_CTRL_SHD_EP_ENABLE_IN (r) */
#define RBA_REG_CIF_MIEP_3_CTRL_SHD_EP_ENABLE_IN_POS                       RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_3_CTRL_SHD_EP_ENABLE_IN_LEN                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_3_BASE_AD_SHD_EP_BASE_AD (r) */
#define RBA_REG_CIF_MIEP_3_BASE_AD_SHD_EP_BASE_AD_POS                      RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_3_BASE_AD_SHD_EP_BASE_AD_LEN                      RBA_REG_CIF_UL(30)

/* RBA_REG_CIF_MIEP_3_BASE_AD_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_3_BASE_AD_SHD_FIXED_TO_00_POS                     RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_3_BASE_AD_SHD_FIXED_TO_00_LEN                     RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_3_SIZE_SHD_EP_SIZE (r) */
#define RBA_REG_CIF_MIEP_3_SIZE_SHD_EP_SIZE_POS                            RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_3_SIZE_SHD_EP_SIZE_LEN                            RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_3_SIZE_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_3_SIZE_SHD_FIXED_TO_00_POS                        RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_3_SIZE_SHD_FIXED_TO_00_LEN                        RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_3_OFFS_CNT_SHD_EP_OFFS_CNT (r) */
#define RBA_REG_CIF_MIEP_3_OFFS_CNT_SHD_EP_OFFS_CNT_POS                    RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_3_OFFS_CNT_SHD_EP_OFFS_CNT_LEN                    RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_3_OFFS_CNT_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_3_OFFS_CNT_SHD_FIXED_TO_00_POS                    RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_3_OFFS_CNT_SHD_FIXED_TO_00_LEN                    RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_3_IRQ_OFFS_SHD_EP_IRQ_OFFS (r) */
#define RBA_REG_CIF_MIEP_3_IRQ_OFFS_SHD_EP_IRQ_OFFS_POS                    RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_3_IRQ_OFFS_SHD_EP_IRQ_OFFS_LEN                    RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_3_IRQ_OFFS_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_3_IRQ_OFFS_SHD_FIXED_TO_00_POS                    RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_3_IRQ_OFFS_SHD_FIXED_TO_00_LEN                    RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_4_CTRL_EP_WRITE_FORMAT (rw) */
#define RBA_REG_CIF_MIEP_4_CTRL_EP_WRITE_FORMAT_POS                        RBA_REG_CIF_UL(22)
#define RBA_REG_CIF_MIEP_4_CTRL_EP_WRITE_FORMAT_LEN                        RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_4_CTRL_INIT_OFFSET_EN (rw) */
#define RBA_REG_CIF_MIEP_4_CTRL_INIT_OFFSET_EN_POS                         RBA_REG_CIF_UL(21)
#define RBA_REG_CIF_MIEP_4_CTRL_INIT_OFFSET_EN_LEN                         RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_4_CTRL_INIT_BASE_EN (rw) */
#define RBA_REG_CIF_MIEP_4_CTRL_INIT_BASE_EN_POS                           RBA_REG_CIF_UL(20)
#define RBA_REG_CIF_MIEP_4_CTRL_INIT_BASE_EN_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_4_CTRL_BYTE_SWAP (rw) */
#define RBA_REG_CIF_MIEP_4_CTRL_BYTE_SWAP_POS                              RBA_REG_CIF_UL(7)
#define RBA_REG_CIF_MIEP_4_CTRL_BYTE_SWAP_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_4_CTRL_EP_ENABLE (rw) */
#define RBA_REG_CIF_MIEP_4_CTRL_EP_ENABLE_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_4_CTRL_EP_ENABLE_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_4_INIT_MI_EP_CFG_UPD (w) */
#define RBA_REG_CIF_MIEP_4_INIT_MI_EP_CFG_UPD_POS                          RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_MIEP_4_INIT_MI_EP_CFG_UPD_LEN                          RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_4_INIT_MI_EP_SKIP (w) */
#define RBA_REG_CIF_MIEP_4_INIT_MI_EP_SKIP_POS                             RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_4_INIT_MI_EP_SKIP_LEN                             RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_4_BASE_AD_INIT_EP_BASE_AD_INIT (rw) */
#define RBA_REG_CIF_MIEP_4_BASE_AD_INIT_EP_BASE_AD_INIT_POS                RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_4_BASE_AD_INIT_EP_BASE_AD_INIT_LEN                RBA_REG_CIF_UL(30)

/* RBA_REG_CIF_MIEP_4_BASE_AD_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_4_BASE_AD_INIT_FIXED_TO_00_POS                    RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_4_BASE_AD_INIT_FIXED_TO_00_LEN                    RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_4_SIZE_INIT_EP_SIZE_INIT (rw) */
#define RBA_REG_CIF_MIEP_4_SIZE_INIT_EP_SIZE_INIT_POS                      RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_4_SIZE_INIT_EP_SIZE_INIT_LEN                      RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_4_SIZE_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_4_SIZE_INIT_FIXED_TO_00_POS                       RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_4_SIZE_INIT_FIXED_TO_00_LEN                       RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_4_OFFS_CNT_INIT_EP_OFFS_CNT_INIT (rw) */
#define RBA_REG_CIF_MIEP_4_OFFS_CNT_INIT_EP_OFFS_CNT_INIT_POS              RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_4_OFFS_CNT_INIT_EP_OFFS_CNT_INIT_LEN              RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_4_OFFS_CNT_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_4_OFFS_CNT_INIT_FIXED_TO_00_POS                   RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_4_OFFS_CNT_INIT_FIXED_TO_00_LEN                   RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_4_OFFS_CNT_START_EP_OFFS_CNT_START (r) */
#define RBA_REG_CIF_MIEP_4_OFFS_CNT_START_EP_OFFS_CNT_START_POS            RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_4_OFFS_CNT_START_EP_OFFS_CNT_START_LEN            RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_4_OFFS_CNT_START_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_4_OFFS_CNT_START_FIXED_TO_00_POS                  RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_4_OFFS_CNT_START_FIXED_TO_00_LEN                  RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_4_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT (rw) */
#define RBA_REG_CIF_MIEP_4_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT_POS              RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_4_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT_LEN              RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_4_IRQ_OFFS_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_4_IRQ_OFFS_INIT_FIXED_TO_00_POS                   RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_4_IRQ_OFFS_INIT_FIXED_TO_00_LEN                   RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_4_CTRL_SHD_EP_ENABLE_OUT (r) */
#define RBA_REG_CIF_MIEP_4_CTRL_SHD_EP_ENABLE_OUT_POS                      RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_MIEP_4_CTRL_SHD_EP_ENABLE_OUT_LEN                      RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_4_CTRL_SHD_EP_ENABLE_IN (r) */
#define RBA_REG_CIF_MIEP_4_CTRL_SHD_EP_ENABLE_IN_POS                       RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_4_CTRL_SHD_EP_ENABLE_IN_LEN                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_4_BASE_AD_SHD_EP_BASE_AD (r) */
#define RBA_REG_CIF_MIEP_4_BASE_AD_SHD_EP_BASE_AD_POS                      RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_4_BASE_AD_SHD_EP_BASE_AD_LEN                      RBA_REG_CIF_UL(30)

/* RBA_REG_CIF_MIEP_4_BASE_AD_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_4_BASE_AD_SHD_FIXED_TO_00_POS                     RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_4_BASE_AD_SHD_FIXED_TO_00_LEN                     RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_4_SIZE_SHD_EP_SIZE (r) */
#define RBA_REG_CIF_MIEP_4_SIZE_SHD_EP_SIZE_POS                            RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_4_SIZE_SHD_EP_SIZE_LEN                            RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_4_SIZE_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_4_SIZE_SHD_FIXED_TO_00_POS                        RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_4_SIZE_SHD_FIXED_TO_00_LEN                        RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_4_OFFS_CNT_SHD_EP_OFFS_CNT (r) */
#define RBA_REG_CIF_MIEP_4_OFFS_CNT_SHD_EP_OFFS_CNT_POS                    RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_4_OFFS_CNT_SHD_EP_OFFS_CNT_LEN                    RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_4_OFFS_CNT_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_4_OFFS_CNT_SHD_FIXED_TO_00_POS                    RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_4_OFFS_CNT_SHD_FIXED_TO_00_LEN                    RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_4_IRQ_OFFS_SHD_EP_IRQ_OFFS (r) */
#define RBA_REG_CIF_MIEP_4_IRQ_OFFS_SHD_EP_IRQ_OFFS_POS                    RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_4_IRQ_OFFS_SHD_EP_IRQ_OFFS_LEN                    RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_4_IRQ_OFFS_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_4_IRQ_OFFS_SHD_FIXED_TO_00_POS                    RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_4_IRQ_OFFS_SHD_FIXED_TO_00_LEN                    RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_5_CTRL_EP_WRITE_FORMAT (rw) */
#define RBA_REG_CIF_MIEP_5_CTRL_EP_WRITE_FORMAT_POS                        RBA_REG_CIF_UL(22)
#define RBA_REG_CIF_MIEP_5_CTRL_EP_WRITE_FORMAT_LEN                        RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_5_CTRL_INIT_OFFSET_EN (rw) */
#define RBA_REG_CIF_MIEP_5_CTRL_INIT_OFFSET_EN_POS                         RBA_REG_CIF_UL(21)
#define RBA_REG_CIF_MIEP_5_CTRL_INIT_OFFSET_EN_LEN                         RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_5_CTRL_INIT_BASE_EN (rw) */
#define RBA_REG_CIF_MIEP_5_CTRL_INIT_BASE_EN_POS                           RBA_REG_CIF_UL(20)
#define RBA_REG_CIF_MIEP_5_CTRL_INIT_BASE_EN_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_5_CTRL_BYTE_SWAP (rw) */
#define RBA_REG_CIF_MIEP_5_CTRL_BYTE_SWAP_POS                              RBA_REG_CIF_UL(7)
#define RBA_REG_CIF_MIEP_5_CTRL_BYTE_SWAP_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_5_CTRL_EP_ENABLE (rw) */
#define RBA_REG_CIF_MIEP_5_CTRL_EP_ENABLE_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_5_CTRL_EP_ENABLE_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_5_INIT_MI_EP_CFG_UPD (w) */
#define RBA_REG_CIF_MIEP_5_INIT_MI_EP_CFG_UPD_POS                          RBA_REG_CIF_UL(4)
#define RBA_REG_CIF_MIEP_5_INIT_MI_EP_CFG_UPD_LEN                          RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_5_INIT_MI_EP_SKIP (w) */
#define RBA_REG_CIF_MIEP_5_INIT_MI_EP_SKIP_POS                             RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_5_INIT_MI_EP_SKIP_LEN                             RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_5_BASE_AD_INIT_EP_BASE_AD_INIT (rw) */
#define RBA_REG_CIF_MIEP_5_BASE_AD_INIT_EP_BASE_AD_INIT_POS                RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_5_BASE_AD_INIT_EP_BASE_AD_INIT_LEN                RBA_REG_CIF_UL(30)

/* RBA_REG_CIF_MIEP_5_BASE_AD_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_5_BASE_AD_INIT_FIXED_TO_00_POS                    RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_5_BASE_AD_INIT_FIXED_TO_00_LEN                    RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_5_SIZE_INIT_EP_SIZE_INIT (rw) */
#define RBA_REG_CIF_MIEP_5_SIZE_INIT_EP_SIZE_INIT_POS                      RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_5_SIZE_INIT_EP_SIZE_INIT_LEN                      RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_5_SIZE_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_5_SIZE_INIT_FIXED_TO_00_POS                       RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_5_SIZE_INIT_FIXED_TO_00_LEN                       RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_5_OFFS_CNT_INIT_EP_OFFS_CNT_INIT (rw) */
#define RBA_REG_CIF_MIEP_5_OFFS_CNT_INIT_EP_OFFS_CNT_INIT_POS              RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_5_OFFS_CNT_INIT_EP_OFFS_CNT_INIT_LEN              RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_5_OFFS_CNT_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_5_OFFS_CNT_INIT_FIXED_TO_00_POS                   RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_5_OFFS_CNT_INIT_FIXED_TO_00_LEN                   RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_5_OFFS_CNT_START_EP_OFFS_CNT_START (r) */
#define RBA_REG_CIF_MIEP_5_OFFS_CNT_START_EP_OFFS_CNT_START_POS            RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_5_OFFS_CNT_START_EP_OFFS_CNT_START_LEN            RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_5_OFFS_CNT_START_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_5_OFFS_CNT_START_FIXED_TO_00_POS                  RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_5_OFFS_CNT_START_FIXED_TO_00_LEN                  RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_5_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT (rw) */
#define RBA_REG_CIF_MIEP_5_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT_POS              RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_5_IRQ_OFFS_INIT_EP_IRQ_OFFS_INIT_LEN              RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_5_IRQ_OFFS_INIT_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_5_IRQ_OFFS_INIT_FIXED_TO_00_POS                   RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_5_IRQ_OFFS_INIT_FIXED_TO_00_LEN                   RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_5_CTRL_SHD_EP_ENABLE_OUT (r) */
#define RBA_REG_CIF_MIEP_5_CTRL_SHD_EP_ENABLE_OUT_POS                      RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_MIEP_5_CTRL_SHD_EP_ENABLE_OUT_LEN                      RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_5_CTRL_SHD_EP_ENABLE_IN (r) */
#define RBA_REG_CIF_MIEP_5_CTRL_SHD_EP_ENABLE_IN_POS                       RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_5_CTRL_SHD_EP_ENABLE_IN_LEN                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_MIEP_5_BASE_AD_SHD_EP_BASE_AD (r) */
#define RBA_REG_CIF_MIEP_5_BASE_AD_SHD_EP_BASE_AD_POS                      RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_5_BASE_AD_SHD_EP_BASE_AD_LEN                      RBA_REG_CIF_UL(30)

/* RBA_REG_CIF_MIEP_5_BASE_AD_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_5_BASE_AD_SHD_FIXED_TO_00_POS                     RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_5_BASE_AD_SHD_FIXED_TO_00_LEN                     RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_5_SIZE_SHD_EP_SIZE (r) */
#define RBA_REG_CIF_MIEP_5_SIZE_SHD_EP_SIZE_POS                            RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_5_SIZE_SHD_EP_SIZE_LEN                            RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_5_SIZE_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_5_SIZE_SHD_FIXED_TO_00_POS                        RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_5_SIZE_SHD_FIXED_TO_00_LEN                        RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_5_OFFS_CNT_SHD_EP_OFFS_CNT (r) */
#define RBA_REG_CIF_MIEP_5_OFFS_CNT_SHD_EP_OFFS_CNT_POS                    RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_5_OFFS_CNT_SHD_EP_OFFS_CNT_LEN                    RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_5_OFFS_CNT_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_5_OFFS_CNT_SHD_FIXED_TO_00_POS                    RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_5_OFFS_CNT_SHD_FIXED_TO_00_LEN                    RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_MIEP_5_IRQ_OFFS_SHD_EP_IRQ_OFFS (r) */
#define RBA_REG_CIF_MIEP_5_IRQ_OFFS_SHD_EP_IRQ_OFFS_POS                    RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_MIEP_5_IRQ_OFFS_SHD_EP_IRQ_OFFS_LEN                    RBA_REG_CIF_UL(22)

/* RBA_REG_CIF_MIEP_5_IRQ_OFFS_SHD_FIXED_TO_00 (r) */
#define RBA_REG_CIF_MIEP_5_IRQ_OFFS_SHD_FIXED_TO_00_POS                    RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_MIEP_5_IRQ_OFFS_SHD_FIXED_TO_00_LEN                    RBA_REG_CIF_UL(2)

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
