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

#ifndef RBA_GTM_ST_DEV3PLUS_H
#define RBA_GTM_ST_DEV3PLUS_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_GTM_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module GTM on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 NUM;
    volatile uint32 DEN;
} rba_Reg_GTM_Cmu_Gclk_tst;

typedef struct
{
    volatile uint32 CLK_EN;
    rba_Reg_GTM_Cmu_Gclk_tst       GCLK;
    volatile uint32 CLK_CTRL[8];
    rba_Reg_GTM_Cmu_Gclk_tst       ECLK[3];
    volatile uint32 FXCLK_CTRL;
    volatile uint32 CMU_GLB_CTRL;
} rba_Reg_GTM_Cmu_Clk_tst;

typedef struct
{
    volatile uint32 ADDR;
    volatile uint32 DEST;
} rba_Reg_GTM_Brc_Src_tst;

typedef struct
{
    volatile uint32 GPR0;                                            //[0xFD001000]
    volatile uint32 GPR1;                                            //[0xFD001004]
    volatile uint32 CNT;                                             //[0xFD001008]
    volatile uint32 ECNT;                                            //[0xFD00100C]
    volatile uint32 CNTS;                                            //[0xFD001010]
    volatile uint32 TDUC;                                            //[0xFD001014]
    volatile uint32 TDUV;                                            //[0xFD001018]
    volatile uint32 FLT_RE;                                          //[0xFD00101C]
    volatile uint32 FLT_FE;                                          //[0xFD001020]
    volatile uint32 CTRL;                                            //[0xFD001024]
    volatile uint32 ECTRL;                                           //[0xFD001028]
    volatile uint32 IRQ_NOTIFY;                                      //[0xFD00102C]
    volatile uint32 IRQ_EN;                                          //[0xFD001030]
    volatile uint32 IRQ_FORCINT;                                     //[0xFD001034]
    volatile uint32 IRQ_MODE;                                        //[0xFD001038]
    volatile uint32 EIRQ_EN;                                         //[0xFD00103C]
    volatile uint32 RESERVED0[16];                                   //[0xFD001040...0xFD00107F]
} rba_Reg_GTM_Tim_Channel_tst;

typedef struct
{
    volatile uint32 RESERVED0[29];                                   //[0xFD001000...0xFD001073]
    volatile uint32 INP_VAL;                                         //[0xFD001074]
    volatile uint32 IN_SRC;                                          //[0xFD001078]
    volatile uint32 RST;                                             //[0xFD00107C]
    volatile uint32 RESERVED1[480];                                  //[0xFD001080...0xFD0017FF]
} rba_Reg_GTM_TimGc_tst;

typedef union
{
    rba_Reg_GTM_Tim_Channel_tst    CH[16];
    rba_Reg_GTM_TimGc_tst          GC;
} rba_Reg_GTM_Tim_tun;

typedef struct
{
    volatile uint32 CTRL;                                            //[0xFFD08000]
    volatile uint32 SR0;                                             //[0xFFD08004]
    volatile uint32 SR1;                                             //[0xFFD08008]
    volatile uint32 CM0;                                             //[0xFFD0800C]
    volatile uint32 CM1;                                             //[0xFFD08010]
    volatile uint32 CN0;                                             //[0xFFD08014]
    volatile uint32 STAT;                                            //[0xFFD08018]
    volatile uint32 IRQ_NOTIFY;                                      //[0xFFD0801C]
    volatile uint32 IRQ_EN;                                          //[0xFFD08020]
    volatile uint32 IRQ_FORCINT;                                     //[0xFFD08024]
    volatile uint32 IRQ_MODE;                                        //[0xFFD08028]
    volatile uint32 RESERVED[5];                                     //[0xFFD0802C...0xFFD0803F]
} rba_Reg_GTM_Tom_Channel_tst;

typedef struct
{
    volatile uint32 RESERVED0[12];                                   //[0xFFD08000...0xFFD0802F]
    volatile uint32 GLB_CTRL;                                        //[0xFFD08030]
    volatile uint32 ACT_TB;                                          //[0xFFD08034]
    volatile uint32 FUPD_CTRL;                                       //[0xFFD08038]
    volatile uint32 INT_TRIG;                                        //[0xFFD0803C]
    volatile uint32 RESERVED1[12];                                   //[0xFFD08040...0xFFD0806F]
    volatile uint32 ENDIS_CTRL;                                      //[0xFFD08070]
    volatile uint32 ENDIS_STAT;                                      //[0xFFD08074]
    volatile uint32 OUTEN_CTRL;                                      //[0xFFD08078]
    volatile uint32 OUTEN_STAT;                                      //[0xFFD0807C]
    volatile uint32 RESERVED2[96];                                   //[0xFFD08080...0xFFD081FF]
} rba_Reg_GTM_Tgc_tst;

typedef union
{
    rba_Reg_GTM_Tom_Channel_tst    CH[32];
    rba_Reg_GTM_Tgc_tst            TGC[4];
} rba_Reg_GTM_Tom_tun;

typedef struct
{
    volatile uint32 RDADDR;                                          //[0xFFD0D000]
    volatile uint32 CTRL;                                            //[0xFFD0D004]
    volatile uint32 SR0;                                             //[0xFFD0D008]
    volatile uint32 SR1;                                             //[0xFFD0D00C]
    volatile uint32 CM0;                                             //[0xFFD0D010]
    volatile uint32 CM1;                                             //[0xFFD0D014]
    volatile uint32 CN0;                                             //[0xFFD0D018]
    volatile uint32 STAT;                                            //[0xFFD0D01C]
    volatile uint32 IRQ_NOTIFY;                                      //[0xFFD0D020]
    volatile uint32 IRQ_EN;                                          //[0xFFD0D024]
    volatile uint32 IRQ_FORCINT;                                     //[0xFFD0D028]
    volatile uint32 IRQ_MODE;                                        //[0xFFD0D02C]
    volatile uint32 RESERVED0[20];                                   //[0xFFD0D030...0xFFD0D07F]
} rba_Reg_GTM_Atom_Channel_tst;

typedef struct
{
    volatile uint32 RESERVED0[16];                                   //[0xFFD0D000...0xFFD0D03F]
    volatile uint32 GLB_CTRL;                                        //[0xFFD0D040]
    volatile uint32 ENDIS_CTRL;                                      //[0xFFD0D044]
    volatile uint32 ENDIS_STAT;                                      //[0xFFD0D048]
    volatile uint32 ACT_TB;                                          //[0xFFD0D04C]
    volatile uint32 OUTEN_CTRL;                                      //[0xFFD0D050]
    volatile uint32 OUTEN_STAT;                                      //[0xFFD0D054]
    volatile uint32 FUPD_CTRL;                                       //[0xFFD0D058]
    volatile uint32 INT_TRIG;                                        //[0xFFD0D05C]
    volatile uint32 RESERVED1[8];                                    //[0xFFD0D060...0xFFD0D07F]
    volatile uint32 RESERVED2[480];                                  //[0xFFD0D080...0xFFD0D7FF]
} rba_Reg_GTM_Agc_tst;

typedef union
{
    rba_Reg_GTM_Atom_Channel_tst   CH[16];
    rba_Reg_GTM_Agc_tst            AGC;
} rba_Reg_GTM_Atom_tun;

typedef struct
{
    volatile uint32 CTRL;                                            //[0xFD013000] : GTM_DTM0_CTRL
    volatile uint32 CH_CTRL1;                                        //[0xFD013004] : GTM_DTM0_CH_CTRL1
    volatile uint32 CH_CTRL2;                                        //[0xFD013008] : GTM_DTM0_CH_CTRL2
    volatile uint32 CH_CTRL2_SR;                                     //[0xFD01300C] : GTM_DTM0_CH_CTRL2_SR
    volatile uint32 PS_CTRL;                                         //[0xFD013010] : GTM_DTM0_PS_CTRL
    volatile uint32 CH_DTV[4];                                       //[0xFD013014...0xFD01303F] : GTM_DTM0_CH0_DTV .. CH3_DTV
//    volatile uint32 CH0_DTV;            //[0xFD013014] : GTM_DTM0_CH0_DTV
//    volatile uint32 CH1_DTV;            //[0xFD013018] : GTM_DTM0_CH1_DTV
//    volatile uint32 CH2_DTV;            //[0xFD01301C] : GTM_DTM0_CH2_DTV
//    volatile uint32 CH3_DTV;            //[0xFD013020] : GTM_DTM0_CH3_DTV
    volatile uint32 CH_SR;                                           //[0xFD013024] : GTM_DTM0_CH_SR
    volatile uint32 CH_CTRL3;                                        //[0xFD013028] : GTM_DTM0_CH_CTRL3
    volatile uint32 RESERVED0[5];                                    //[0xFD01302C...0xFD01303F] : reserved space
} rba_Reg_GTM_Dtm_tst;

typedef struct
{
    volatile uint32 ARU_RD[8];
    volatile uint32 STR_CFG[8];
} rba_Reg_GTM_F2a_Ch_tst;

typedef struct
{
    rba_Reg_GTM_F2a_Ch_tst         CH;
    volatile uint32 ENABLE;
    volatile uint32 CTRL;
    volatile uint32 RESERVED[4078];
} rba_Reg_GTM_F2a_tst;

typedef struct
{
    volatile uint32 BUF_ACC;
    volatile uint32 RESERVED[3];
} rba_Reg_GTM_Afd_Ch_tst;

typedef struct
{
    volatile uint32 RESERVED0[32];
    rba_Reg_GTM_Afd_Ch_tst         CH[8];
    volatile uint32 RESERVED1[4032];
} rba_Reg_GTM_Afd_tst;

typedef struct
{
    volatile uint32 CTRL;                                            //[0xFFD18400]
    volatile uint32 END_ADDR;                                        //[0xFFD18404]
    volatile uint32 START_ADDR;                                      //[0xFFD18408]
    volatile uint32 UPPER_WM;                                        //[0xFFD1840C]
    volatile uint32 LOWER_WM;                                        //[0xFFD18410]
    volatile uint32 STATUS;                                          //[0xFFD18414]
    volatile uint32 FILL_LEVEL;                                      //[0xFFD18418]
    volatile uint32 WR_PTR;                                          //[0xFFD1841C]
    volatile uint32 RD_PTR;                                          //[0xFFD18420]
    volatile uint32 IRQ_NOTIFY;                                      //[0xFFD18424]
    volatile uint32 IRQ_EN;                                          //[0xFFD18428]
    volatile uint32 IRQ_FORCINT;                                     //[0xFFD1842C]
    volatile uint32 IRQ_MODE;                                        //[0xFFD18430]
    volatile uint32 EIRQ_EN;                                         //[0xFFD18434]
    volatile uint32 RESERVED3[2];                                    //[0xFFD18438...0xFFD1843F]
} rba_Reg_GTM_Fifo_Channel_tst;

typedef struct
{
    volatile uint32 RESERVED0[256];
    rba_Reg_GTM_Fifo_Channel_tst   CH[8];
    volatile uint32 RESERVED1[640];                                  //[0xFFD18600...0xFFD18FFF]
    volatile uint32 MEM[1024];                                       //[0xFFD19000]
    volatile uint32 RESERVED2[2048];
} rba_Reg_GTM_Fifo_tst;

typedef union
{
    rba_Reg_GTM_F2a_tst            F2A;
    rba_Reg_GTM_Afd_tst            AFD;
    rba_Reg_GTM_Fifo_tst           FIFO;
} rba_Reg_GTM_F2aAfdFifo_tun;

typedef struct
{
    volatile uint32 R0;                                              //0xFFD30000
    volatile uint32 R1;                                              //0xFFD30004
    volatile uint32 R2;                                              //0xFFD30008
    volatile uint32 R3;                                              //0xFFD3000C
    volatile uint32 R4;                                              //0xFFD30010
    volatile uint32 R5;                                              //0xFFD30014
    volatile uint32 R6;                                              //0xFFD30018
    volatile uint32 R7;                                              //0xFFD3001C
    volatile uint32 CTRL;                                            //0xFFD300020
    volatile uint32 ACB;                                             //0xFFD30024
    volatile uint32 RESERVED0[5];                                    //0xFFD30028...0xFFD3003F
    volatile uint32 MHB;
    volatile uint32 PC;                                              //0xFFD30040
    volatile uint32 IRQ_NOTIFY;                                      //0xFFD30044
    volatile uint32 IRQ_EN;                                          //0xFFD30048
    volatile uint32 IRQ_FORCINT;                                     //0xFFD3004C
    volatile uint32 IRQ_MODE;                                        //0xFFD30050
    volatile uint32 EIRQ_EN;                                         //0xFFD30054
    volatile uint32 RESERVED[10];                                    //0xFFD30058...0xFFD3007F
} rba_Reg_GTM_Mcs_Channel_tst;

typedef struct
{
    volatile uint32 RESERVED0[10];                                   //0xFFD30000...0xFFD30027
    volatile uint32 CTRG;                                            //0xFFD30028
    volatile uint32 STRG;                                            //0xFFD3002C
    volatile uint32 RESERVED1[13];                                   //0xFFD30030...0xFFD30073
    volatile uint32 CTRL_STAT;                                       //0xFFD30074
    volatile uint32 RESET;                                           //0xFFD30078
    volatile uint32 CAT;
    volatile uint32 CWT;
    volatile uint32 RESERVED3[2];
    volatile uint32 ERR;                                             //0xFFD3007C
    volatile uint32 RESERVED2[992];                                  //0xFFD30080...0xFFD30FFF
} rba_Reg_GTM_McsGc_tst;

typedef union
{
    rba_Reg_GTM_Mcs_Channel_tst    CH[32];
    rba_Reg_GTM_McsGc_tst          GC;
} rba_Reg_GTM_Mcs_tun;

typedef struct
{
    volatile uint32 MEM[4096];
    volatile uint32 RESERVED[4096];
} rba_Reg_GTM_Mcs_Mem_tst;

typedef struct
{
    volatile uint32 REV;                                             //[0xFD000000] : GTM_REV
    volatile uint32 RST;                                             //[0xFD000004] : GTM_RST
    volatile uint32 CTRL;                                            //[0xFD000008] : GTM_CTRL
    volatile uint32 AEI_ADDR_XPT;                                    //[0xFD00000C] : GTM_AEI_ADDR_XPT
    volatile uint32 IRQ_NOTIFY;                                      //[0xFD000010] : GTM_IRQ_NOTIFY
    volatile uint32 IRQ_EN;                                          //[0xFD000014] : GTM_IRQ_EN
    volatile uint32 IRQ_FORCINT;                                     //[0xFD000018] : GTM_IRQ_FORCINT
    volatile uint32 IRQ_MODE;                                        //[0xFD00001C] : GTM_IRQ_MODE
    volatile uint32 EIRQ_EN;                                         //[0xFD000020] : GTM_EIRQ_EN
    volatile uint32 HW_CONF;                                         //[0xFD000024] : GTM_HW_CONF
    volatile uint32 RESERVED0[2];                                    //[0xFD000028...0xFD00002F] : reserved space
    volatile uint32 BRIDGE_MODE;                                     //[0xFD000030] : GTM_BRIDGE_MODE
    volatile uint32 BRIDGE_PTR1;                                     //[0xFD000034] : GTM_BRIDGE_PTR1
    volatile uint32 BRIDGE_PTR2;                                     //[0xFD000038] : GTM_BRIDGE_PTR2
    volatile uint32 MCS_AEM_DIS;                                     //[0xFD00003C] : GTM_MCS_AEM_DIS
    volatile uint32 TIMx_AUX_IN_SRC[5];                              //[0xFD000040...0xFD000053] : GTM_TIM0_AUX_IN_SRC
    volatile uint32 RESERVED1[2];                                    //[0xFD000054...0xFD00005B] : reserved space
    volatile uint32 EXT_CAP_EN[5];                                   //[0xFD00005C...0xFD00006C] : GTM_EXT_CAP_EN_0
    volatile uint32 RESERVED2[4];                                    //[0xFD000070...0xFD00007F] : reserved space
    volatile uint32 TOM0_OUT;                                        //[0xFD000080] : GTM_TOM0_OUT
    volatile uint32 TOM1_OUT;                                        //[0xFD000084] : GTM_TOM1_OUT
    volatile uint32 TOM2_OUT;                                        //[0xFD000088] : GTM_TOM2_OUT
    volatile uint32 TOM3_OUT;                                        //[0xFD00008C] : GTM_TOM3_OUT
    volatile uint32 RESERVED3[2];                                    //[0xFD000090...0xFD000097] : reserved space
    volatile uint32 ATOM0_OUT;                                       //[0xFD000098] : GTM_ATOM0_OUT
    volatile uint32 ATOM2_OUT;                                       //[0xFD00009C] : GTM_ATOM2_OUT
    volatile uint32 ATOM4_OUT;                                       //[0xFD0000A0] : GTM_ATOM4_OUT
    volatile uint32 RESERVED4[7];                                    //[0xFD0000A4...0xFD0000BF] : reserved space
    volatile uint32 MCR;                                             //[0xFD0000C0] : MCR Module Configuration Register
    volatile uint32 RESERVED4a[1];                                   //[0xFD0000C4] : reserved space
    volatile uint32 INTCLR;                                          //[0xFD0000C8] : INTCLR Interrupts Clear Register
    volatile uint32 AEICR;                                           //[0xFD0000CC] : AEI Control Register
    volatile uint32 RESERVED4b[12];                                  //[0xFD0000D0...0xFD0000FC] : GTM_SVM_RESERVED0
    volatile uint32 TBU_CHEN;                                        //[0xFD000100] : GTM_TBU_CHEN
    volatile uint32 TBU_CH0_CTRL;                                    //[0xFD000104] : GTM_TBU_CH0_CTRL
    volatile uint32 TBU_CH0_BASE;                                    //[0xFD000108] : GTM_TBU_CH0_BASE
    volatile uint32 TBU_CH1_CTRL;                                    //[0xFD00010C] : GTM_TBU_CH1_CTRL
    volatile uint32 TBU_CH1_BASE;                                    //[0xFD000110] : GTM_TBU_CH1_BASE
    volatile uint32 TBU_CH2_CTRL;                                    //[0xFD000114] : GTM_TBU_CH2_CTRL
    volatile uint32 TBU_CH2_BASE;                                    //[0xFD000118] : GTM_TBU_CH2_BASE
    volatile uint32 RESERVED5[25];                                   //[0xFD00011C...0xFD00017F] : reserved space
    volatile uint32 MON_STATUS;                                      //[0xFD000180] : GTM_MON_STATUS
    volatile uint32 MON_ACTIVITY_0;                                  //[0xFD000184] : GTM_MON_ACTIVITY_0
    volatile uint32 MON_ACTIVITY_1;                                  //[0xFD000188] : GTM_MON_ACTIVITY_1
    volatile uint32 MON_ACTIVITY_MCS[5];                             //[0xFD00018C...0xFD00019C] : GTM_MON_ACTIVITY_MCS0
    volatile uint32 RESERVED6[24];                                   //[0xFD0001A0...0xFD0001FF] : reserved space
    volatile uint32 CMP_EN;                                          //[0xFD000200] : GTM_CMP_EN
    volatile uint32 CMP_IRQ_NOTIFY;                                  //[0xFD000204] : GTM_CMP_IRQ_NOTIFY
    volatile uint32 CMP_IRQ_EN;                                      //[0xFD000208] : GTM_CMP_IRQ_EN
    volatile uint32 CMP_IRQ_FORCINT;                                 //[0xFD00020C] : GTM_CMP_IRQ_FORCINT
    volatile uint32 CMP_IRQ_MODE;                                    //[0xFD000210] : GTM_CMP_IRQ_MODE
    volatile uint32 CMP_EIRQ_EN;                                     //[0xFD000214] : GTM_CMP_EIRQ_EN
    volatile uint32 RESERVED7[26];                                   //[0xFD000218...0xFD00027F] : reserved space
    volatile uint32 ARU_ACCESS;                                      //[0xFD000280] : GTM_ARU_ACCESS
    volatile uint32 ARU_DATA_H;                                      //[0xFD000284] : GTM_ARU_DATA_H
    volatile uint32 ARU_DATA_L;                                      //[0xFD000288] : GTM_ARU_DATA_L
    volatile uint32 ARU_DBG_ACCESS0;                                 //[0xFD00028C] : GTM_ARU_DBG_ACCESS0
    volatile uint32 ARU_DBG_DATA0_H;                                 //[0xFD000290] : GTM_ARU_DBG_DATA0_H
    volatile uint32 ARU_DBG_DATA0_L;                                 //[0xFD000294] : GTM_ARU_DBG_DATA0_L
    volatile uint32 ARU_DBG_ACCESS1;                                 //[0xFD000298] : GTM_ARU_DBG_ACCESS1
    volatile uint32 ARU_DBG_DATA1_H;                                 //[0xFD00029C] : GTM_ARU_DBG_DATA1_H
    volatile uint32 ARU_DBG_DATA1_L;                                 //[0xFD0002A0] : GTM_ARU_DBG_DATA1_L
    volatile uint32 ARU_IRQ_NOTIFY;                                  //[0xFD0002A4] : GTM_ARU_IRQ_NOTIFY
    volatile uint32 ARU_IRQ_EN;                                      //[0xFD0002A8] : GTM_ARU_IRQ_EN
    volatile uint32 ARU_IRQ_FORCINT;                                 //[0xFD0002AC] : GTM_ARU_IRQ_FORCINT
    volatile uint32 ARU_IRQ_MODE;                                    //[0xFD0002B0] : GTM_ARU_IRQ_MODE
    volatile uint32 ARU_CADDR_END;                                   //[0xFD0002B4] : GTM_ARU_CADDR_END
    volatile uint32 RESERVED8[1];                                    //[0xFD0002B8...0xFD0002BB] : reserved space
    volatile uint32 ARU_CTRL;                                        //[0xFD0002BC] : GTM_ARU_CTRL
    volatile uint32 ARU_DYN_CTRL[2];                                 //[0xFD0002C0...0xFD0002C4] : GTM_ARU__DYN_CTRL0
    volatile uint32 ARU_DYN_ROUTE_LOW[2];                            //[0xFD0002C8...0xFD0002CC] : GTM_ARU__DYN_ROUTE_LOW0
    volatile uint32 ARU_DYN_ROUTE_HIGH[2];                           //[0xFD0002D0...0xFD0002D4] : GTM_ARU__DYN_ROUTE_HIGH0
    volatile uint32 ARU_DYN_ROUTE_SR_LOW[2];                         //[0xFD0002D8...0xFD0002DC] : GTM_ARU__DYN_ROUTE_SR_LOW0
    volatile uint32 ARU_DYN_ROUTE_SR_HIGH[2];                        //[0xFD0002E0...0xFD0002E4] : GTM_ARU__DYN_ROUTE_SR_HIGH0
    volatile uint32 ARU_DYN_RDADDR[2];                               //[0xFD0002E8...0xFD0002EC] : GTM_ARU__DYN_RDADDR0
    volatile uint32 RESERVED9[3];                                    //[0xFD0002F0...0xFD0002FB] : reserved space
    volatile uint32 ARU_CADDR;                                       //[0xFD0002FC] : GTM_ARU_CADDR
    rba_Reg_GTM_Cmu_Clk_tst        CMU;
    volatile uint32 RESERVED10[45];                                  //[0xFD00034C...0xFD0003FF] : reserved space
    rba_Reg_GTM_Brc_Src_tst        BRC_SRC[12];
    volatile uint32 BRC_IRQ_NOTIFY;                                  //[0xFD000460] : GTM_BRC_IRQ_NOTIFY
    volatile uint32 BRC_IRQ_EN;                                      //[0xFD000464] : GTM_BRC_IRQ_EN
    volatile uint32 BRC_IRQ_FORCINT;                                 //[0xFD000468] : GTM_BRC_IRQ_FORCINT
    volatile uint32 BRC_IRQ_MODE;                                    //[0xFD00046C] : GTM_BRC_IRQ_MODE
    volatile uint32 BRC_RST;                                         //[0xFD000470] : GTM_BRC_RST
    volatile uint32 BRC_EIRQ_EN;                                     //[0xFD000474] : GTM_BRC_EIRQ_EN
    volatile uint32 RESERVED11[98];                                  //[0xFD000478...0xFD0005FF] : reserved space
    volatile uint32 ICM_IRQG_0;                                      //[0xFD000600] : GTM_ICM_IRQG_0
    volatile uint32 ICM_IRQG_1;                                      //[0xFD000604] : GTM_ICM_IRQG_0
    volatile uint32 ICM_IRQG_2;                                      //[0xFD000608] : GTM_ICM_IRQG_0
    volatile uint32 ICM_IRQG_3;                                      //[0xFD00060C] : GTM_ICM_IRQG_0
    volatile uint32 ICM_IRQG_4;                                      //[0xFD000610] : GTM_ICM_IRQG_0
    volatile uint32 ICM_IRQG_5;                                      //[0xFD000614] : GTM_ICM_IRQG_0
    volatile uint32 ICM_IRQG_6;                                      //[0xFD000618] : GTM_ICM_IRQG_0
    volatile uint32 ICM_IRQG_7;                                      //[0xFD00061C] : GTM_ICM_IRQG_0
    volatile uint32 ICM_IRQG_8;                                      //[0xFD000620] : GTM_ICM_IRQG_0
    volatile uint32 ICM_IRQG_9;                                      //[0xFD000624] : GTM_ICM_IRQG_0
    volatile uint32 ICM_IRQG_10;                                     //[0xFD000628] : GTM_ICM_IRQG_0
    volatile uint32 ICM_IRQG_11;                                     //[0xFD00062C] : GTM_ICM_IRQG_0
    volatile uint32 ICM_IRQG_MEI;                                    //[0xFD000630] : GTM_ICM_IRQG_MEI
    volatile uint32 ICM_IRQG_CEI0;                                   //[0xFD000634...0xFD000644] : GTM_ICM_IRQG_CEI0
    volatile uint32 ICM_IRQG_CEI1;                                   //[0xFD000634...0xFD000644] : GTM_ICM_IRQG_CEI0
    volatile uint32 ICM_IRQG_CEI2;                                   //[0xFD000634...0xFD000644] : GTM_ICM_IRQG_CEI0
    volatile uint32 ICM_IRQG_CEI3;                                   //[0xFD000634...0xFD000644] : GTM_ICM_IRQG_CEI0
    volatile uint32 ICM_IRQG_CEI4;                                   //[0xFD000634...0xFD000644] : GTM_ICM_IRQG_CEI0
    volatile uint32 ICM_IRQG_MCS0_CI;                                //[0xFD000648] : GTM_ICM_IRQG_MCS0_CI
    volatile uint32 ICM_IRQG_MCS1_CI;                                //[0xFD00064C] : GTM_ICM_IRQG_MCS1_CI
    volatile uint32 ICM_IRQG_MCS2_CI;                                //[0xFD000650] : GTM_ICM_IRQG_MCS2_CI
    volatile uint32 ICM_IRQG_MCS3_CI;                                //[0xFD000654] : GTM_ICM_IRQG_MCS3_CI
    volatile uint32 ICM_IRQG_MCS4_CI;                                //[0xFD000658] : GTM_ICM_IRQG_MCS4_CI
    volatile uint32 ICM_IRQG_MCS5_CI;                                //[0xFD00065C] : GTM_ICM_IRQG_MCS5_CI
    volatile uint32 ICM_IRQG_MCS6_CI;                                //[0xFD000660] : GTM_ICM_IRQG_MCS6_CI
    volatile uint32 ICM_IRQG_MCS0_CEI;                               //[0xFD000664] : GTM_ICM_IRQG_MCS0_CEI
    volatile uint32 ICM_IRQG_MCS1_CEI;                               //[0xFD000668] : GTM_ICM_IRQG_MCS1_CEI
    volatile uint32 ICM_IRQG_MCS2_CEI;                               //[0xFD00066C] : GTM_ICM_IRQG_MCS2_CEI
    volatile uint32 ICM_IRQG_MCS3_CEI;                               //[0xFD000670] : GTM_ICM_IRQG_MCS3_CEI
    volatile uint32 ICM_IRQG_MCS4_CEI;                               //[0xFD000674] : GTM_ICM_IRQG_MCS4_CEI
    volatile uint32 ICM_IRQG_MCS5_CEI;                               //[0xFD000678] : GTM_ICM_IRQG_MCS5_CEI
    volatile uint32 ICM_IRQG_MCS6_CEI;                               //[0xFD00067C] : GTM_ICM_IRQG_MCS6_CEI
    volatile uint32 RESERVED12[96];                                  //[0xFD000680...0xFD0007FF] : reserved space
    volatile uint32 SPE0_CTRL_STAT;                                  //[0xFD000800] : GTM_SPE0_CTRL_STAT
    volatile uint32 SPE0_PAT;                                        //[0xFD000804] : GTM_SPE0_PAT
    volatile uint32 SPE0_OUT_PAT[8];                                 //[0xFD000808...0xFD000824] : GTM_SPE0_OUT_PAT0
    volatile uint32 SPE0_OUT_CTRL;                                   //[0xFD000828] : GTM_SPE0_OUT_CTRL
    volatile uint32 SPE0_IRQ_NOTIFY;                                 //[0xFD00082C] : GTM_SPE0_IRQ_NOTIFY
    volatile uint32 SPE0_IRQ_EN;                                     //[0xFD000830] : GTM_SPE0_IRQ_EN
    volatile uint32 SPE0_IRQ_FORCINT;                                //[0xFD000834] : GTM_SPE0_IRQ_FORCINT
    volatile uint32 SPE0_IRQ_MODE;                                   //[0xFD000838] : GTM_SPE0_IRQ_MODE
    volatile uint32 SPE0_EIRQ_EN;                                    //[0xFD00083C] : GTM_SPE0_EIRQ_EN
    volatile uint32 SPE0_REV_CNT;                                    //[0xFD000840] : GTM_SPE0_REV_CNT
    volatile uint32 SPE0_REV_CMP;                                    //[0xFD000844] : GTM_SPE0_REV_CMP
    volatile uint32 RESERVED13[14];                                  //[0xFD000848...0xFD00087F] : reserved space
    volatile uint32 SPE1_CTRL_STAT;                                  //[0xFD000880] : GTM_SPE1_CTRL_STAT
    volatile uint32 SPE1_PAT;                                        //[0xFD000884] : GTM_SPE1_PAT
    volatile uint32 SPE1_OUT_PAT[8];                                 //[0xFD000888...0xFD0008A4] : GTM_SPE1_OUT_PAT0
    volatile uint32 SPE1_OUT_CTRL;                                   //[0xFD0008A8] : GTM_SPE1_OUT_CTRL
    volatile uint32 SPE1_IRQ_NOTIFY;                                 //[0xFD0008AC] : GTM_SPE1_IRQ_NOTIFY
    volatile uint32 SPE1_IRQ_EN;                                     //[0xFD0008B0] : GTM_SPE1_IRQ_EN
    volatile uint32 SPE1_IRQ_FORCINT;                                //[0xFD0008B4] : GTM_SPE1_IRQ_FORCINT
    volatile uint32 SPE1_IRQ_MODE;                                   //[0xFD0008B8] : GTM_SPE1_IRQ_MODE
    volatile uint32 SPE1_EIRQ_EN;                                    //[0xFD0008BC] : GTM_SPE1_EIRQ_EN
    volatile uint32 SPE1_REV_CNT;                                    //[0xFD0008C0] : GTM_SPE1_REV_CNT
    volatile uint32 SPE1_REV_CMP;                                    //[0xFD0008C4] : GTM_SPE1_REV_CMP
    volatile uint32 RESERVED14[14];                                  //[0xFD0008C8...0xFD0008FF] : reserved space
    volatile uint32 SPE2_CTRL_STAT;                                  //[0xFD000900] : GTM_SPE2_CTRL_STAT
    volatile uint32 SPE2_PAT;                                        //[0xFD000904] : GTM_SPE2_PAT
    volatile uint32 SPE2_OUT_PAT[8];                                 //[0xFD000908...0xFD000924] : GTM_SPE2_OUT_PAT0
    volatile uint32 SPE2_OUT_CTRL;                                   //[0xFD000928] : GTM_SPE2_OUT_CTRL
    volatile uint32 SPE2_IRQ_NOTIFY;                                 //[0xFD00092C] : GTM_SPE2_IRQ_NOTIFY
    volatile uint32 SPE2_IRQ_EN;                                     //[0xFD000930] : GTM_SPE2_IRQ_EN
    volatile uint32 SPE2_IRQ_FORCINT;                                //[0xFD000934] : GTM_SPE2_IRQ_FORCINT
    volatile uint32 SPE2_IRQ_MODE;                                   //[0xFD000938] : GTM_SPE2_IRQ_MODE
    volatile uint32 SPE2_EIRQ_EN;                                    //[0xFD00093C] : GTM_SPE2_EIRQ_EN
    volatile uint32 SPE2_REV_CNT;                                    //[0xFD000940] : GTM_SPE2_REV_CNT
    volatile uint32 SPE2_REV_CMP;                                    //[0xFD000944] : GTM_SPE2_REV_CMP
    volatile uint32 RESERVED15[14];                                  //[0xFD000948...0xFD00097F] : reserved space
    volatile uint32 SPE3_CTRL_STAT;                                  //[0xFD000980] : GTM_SPE3_CTRL_STAT
    volatile uint32 SPE3_PAT;                                        //[0xFD000984] : GTM_SPE3_PAT
    volatile uint32 SPE3_OUT_PAT[8];                                 //[0xFD000988...0xFD0009A4] : GTM_SPE3_OUT_PAT0
    volatile uint32 SPE3_OUT_CTRL;                                   //[0xFD0009A8] : GTM_SPE3_OUT_CTRL
    volatile uint32 SPE3_IRQ_NOTIFY;                                 //[0xFD0009AC] : GTM_SPE3_IRQ_NOTIFY
    volatile uint32 SPE3_IRQ_EN;                                     //[0xFD0009B0] : GTM_SPE3_IRQ_EN
    volatile uint32 SPE3_IRQ_FORCINT;                                //[0xFD0009B4] : GTM_SPE3_IRQ_FORCINT
    volatile uint32 SPE3_IRQ_MODE;                                   //[0xFD0009B8] : GTM_SPE3_IRQ_MODE
    volatile uint32 SPE3_EIRQ_EN;                                    //[0xFD0009BC] : GTM_SPE3_EIRQ_EN
    volatile uint32 SPE3_REV_CNT;                                    //[0xFD0009C0] : GTM_SPE3_REV_CNT
    volatile uint32 SPE3_REV_CMP;                                    //[0xFD0009C4] : GTM_SPE3_REV_CMP
    volatile uint32 RESERVED16[14];                                  //[0xFD0009C8...0xFD0009FF] : reserved space
    volatile uint32 SPE4_CTRL_STAT;                                  //[0xFD000A00] : GTM_SPE4_CTRL_STAT
    volatile uint32 SPE4_PAT;                                        //[0xFD000A04] : GTM_SPE4_PAT
    volatile uint32 SPE4_OUT_PAT[8];                                 //[0xFD000A08...0xFD000A24] : GTM_SPE4_OUT_PAT0
    volatile uint32 SPE4_OUT_CTRL;                                   //[0xFD000A28] : GTM_SPE4_OUT_CTRL
    volatile uint32 SPE4_IRQ_NOTIFY;                                 //[0xFD000A2C] : GTM_SPE4_IRQ_NOTIFY
    volatile uint32 SPE4_IRQ_EN;                                     //[0xFD000A30] : GTM_SPE4_IRQ_EN
    volatile uint32 SPE4_IRQ_FORCINT;                                //[0xFD000A34] : GTM_SPE4_IRQ_FORCINT
    volatile uint32 SPE4_IRQ_MODE;                                   //[0xFD000A38] : GTM_SPE4_IRQ_MODE
    volatile uint32 SPE4_EIRQ_EN;                                    //[0xFD000A3C] : GTM_SPE4_EIRQ_EN
    volatile uint32 SPE4_REV_CNT;                                    //[0xFD000A40] : GTM_SPE4_REV_CNT
    volatile uint32 SPE4_REV_CMP;                                    //[0xFD000A44] : GTM_SPE4_REV_CMP
    volatile uint32 RESERVED17[14];                                  //[0xFD000A48...0xFD000A7F] : reserved space
    volatile uint32 SPE5_CTRL_STAT;                                  //[0xFD000A80] : GTM_SPE5_CTRL_STAT
    volatile uint32 SPE5_PAT;                                        //[0xFD000A84] : GTM_SPE5_PAT
    volatile uint32 SPE5_OUT_PAT[8];                                 //[0xFD000A88...0xFD000AA4] : GTM_SPE5_OUT_PAT0
    volatile uint32 SPE5_OUT_CTRL;                                   //[0xFD000AA8] : GTM_SPE5_OUT_CTRL
    volatile uint32 SPE5_IRQ_NOTIFY;                                 //[0xFD000AAC] : GTM_SPE5_IRQ_NOTIFY
    volatile uint32 SPE5_IRQ_EN;                                     //[0xFD000AB0] : GTM_SPE5_IRQ_EN
    volatile uint32 SPE5_IRQ_FORCINT;                                //[0xFD000AB4] : GTM_SPE5_IRQ_FORCINT
    volatile uint32 SPE5_IRQ_MODE;                                   //[0xFD000AB8] : GTM_SPE5_IRQ_MODE
    volatile uint32 SPE5_EIRQ_EN;                                    //[0xFD000ABC] : GTM_SPE5_EIRQ_EN
    volatile uint32 SPE5_REV_CNT;                                    //[0xFD000AC0] : GTM_SPE5_REV_CNT
    volatile uint32 SPE5_REV_CMP;                                    //[0xFD000AC4] : GTM_SPE5_REV_CMP
    volatile uint32 RESERVED18[270];                                 //[0xFD000AC8...0xFD000EFF] : reserved space
    volatile uint32 MAP_CTRL;                                        //[0xFD000F00] : GTM_MAP_CTRL
    volatile uint32 RESERVED19[15];                                  //[0xFD000F04...0xFD000F3F] : reserved space
    volatile uint32 MCFG_CTRL;                                       //[0xFD000F40] : GTM_MCFG_CTRL
    volatile uint32 RESERVED20[47];                                  //[0xFD000F44...0xFD000FFF] : reserved space
    rba_Reg_GTM_Tim_tun            TIM[8];
    volatile uint32 RESERVED84[3072];                                //[0xFD004BC0...0xFD007FFF] : reserved space
    rba_Reg_GTM_Tom_tun            TOM[6];
    volatile uint32 RESERVED180[2048];                               //[0xFD00ABEC...0xFD00CFFF] : reserved space
    rba_Reg_GTM_Atom_tun           ATOM[12];
    rba_Reg_GTM_Dtm_tst            DTM[48];
    volatile uint32 RESERVED336[4352];                               //[0xFD013BEC...0xFD017FFF] : reserved space
    rba_Reg_GTM_F2aAfdFifo_tun     F2A_AFD_FIFO[3];
    volatile uint32 RESERVED390[4096];                               //[0xFD022000...0xFD027FFF] : reserved space
    volatile uint32 DPLL_CTRL[6];                                    //[0xFD028000...0xFD028014] : GTM_DPLL_CTRL_0
    volatile uint32 DPLL_ACT_STA;                                    //[0xFD028018] : GTM_DPLL_ACT_STA
    volatile uint32 DPLL_OSW;                                        //[0xFD02801C] : GTM_DPLL_OSW
    volatile uint32 DPLL_AOSV_2;                                     //[0xFD028020] : GTM_DPLL_AOSV_2
    volatile uint32 DPLL_APT;                                        //[0xFD028024] : GTM_DPLL_APT
    volatile uint32 DPLL_APS;                                        //[0xFD028028] : GTM_DPLL_APS
    volatile uint32 DPLL_APT_2C;                                     //[0xFD02802C] : GTM_DPLL_APT_2C
    volatile uint32 DPLL_APS_1C3;                                    //[0xFD028030] : GTM_DPLL_APS_1C3
    volatile uint32 DPLL_NUTC;                                       //[0xFD028034] : GTM_DPLL_NUTC
    volatile uint32 DPLL_NUSC;                                       //[0xFD028038] : GTM_DPLL_NUSC
    volatile uint32 DPLL_NTI_CNT;                                    //[0xFD02803C] : GTM_DPLL_NTI_CNT
    volatile uint32 DPLL_IRQ_NOTIFY;                                 //[0xFD028040] : GTM_DPLL_IRQ_NOTIFY
    volatile uint32 DPLL_IRQ_EN;                                     //[0xFD028044] : GTM_DPLL_IRQ_EN
    volatile uint32 DPLL_IRQ_FORCINT;                                //[0xFD028048] : GTM_DPLL_IRQ_FORCINT
    volatile uint32 DPLL_IRQ_MODE;                                   //[0xFD02804C] : GTM_DPLL_IRQ_MODE
    volatile uint32 DPLL_EIRQ_EN;                                    //[0xFD028050] : GTM_DPLL_EIRQ_EN
    volatile uint32 RESERVED391[23];                                 //[0xFD028054...0xFD0280AF] : reserved space
    volatile uint32 DPLL_INC_CNT1;                                   //[0xFD0280B0] : GTM_DPLL_INC_CNT1
    volatile uint32 DPLL_INC_CNT2;                                   //[0xFD0280B4] : GTM_DPLL_INC_CNT2
    volatile uint32 DPLL_APT_SYNC;                                   //[0xFD0280B8] : GTM_DPLL_APT_SYNC
    volatile uint32 DPLL_APS_SYNC;                                   //[0xFD0280BC] : GTM_DPLL_APS_SYNC
    volatile uint32 TBU_TS0_T;                                       //[0xFD0280C0] : GTM_DPLL_TBU_TS0_T
    volatile uint32 TBU_TS0_S;                                       //[0xFD0280C4] : GTM_DPLL_TBU_TS0_S
    volatile uint32 ADD_IN_LD1;                                      //[0xFD0280C8] : GTM_DPLL_ADD_IN_LD1
    volatile uint32 ADD_IN_LD2;                                      //[0xFD0280CC] : GTM_DPLL_ADD_IN_LD2
    volatile uint32 RESERVED392[11];                                 //[0xFD0280D0...0xFD0280FB] : reserved space
    volatile uint32 DPLL_STATUS;                                     //[0xFD0280FC] : GTM_DPLL_STATUS
    volatile uint32 DPLL_ID_PMTR[32];                                //[0xFD028100...0xFD02817C] : GTM_DPLL_ID_PMTR_0
    volatile uint32 RESERVED393[24];                                 //[0xFD028180...0xFD0281DF] : reserved space
    volatile uint32 DPLL_CTRL_0_SHADOW_TRIGGER;                      //[0xFD0281E0] : GTM_DPLL_CTRL_0_SHADOW_TRIGGER
    volatile uint32 DPLL_CTRL_0_SHADOW_STATE;                        //[0xFD0281E4] : GTM_DPLL_CTRL_0_SHADOW_STATE
    volatile uint32 DPLL_CTRL_1_SHADOW_TRIGGER;                      //[0xFD0281E8] : GTM_DPLL_CTRL_1_SHADOW_TRIGGER
    volatile uint32 DPLL_CTRL_1_SHADOW_STATE;                        //[0xFD0281EC] : GTM_DPLL_CTRL_1_SHADOW_STATE
    volatile uint32 RESERVED394[3];                                  //[0xFD0281F0...0xFD0281FB] : reserved space
    volatile uint32 DPLL_RAM_INI;                                    //[0xFD0281FC] : GTM_DPLL_RAM_INI
    volatile uint32 RESERVED395[128];                                //[0xFD028200...0xFD0283FF] : reserved space
    volatile uint32 DPLL_TS_T;                                       //[0xFD028400] : GTM_DPLL_TS_T
    volatile uint32 DPLL_TS_T_OLD;                                   //[0xFD028404] : GTM_DPLL_TS_T_OLD
    volatile uint32 DPLL_FTV_T;                                      //[0xFD028408] : GTM_DPLL_FTV_T
    volatile uint32 RESERVED396[1];                                  //[0xFD02840C...0xFD02840F] : reserved space
    volatile uint32 DPLL_TS_S;                                       //[0xFD028410] : GTM_DPLL_TS_S
    volatile uint32 DPLL_TS_S_OLD;                                   //[0xFD028414] : GTM_DPLL_TS_S_OLD
    volatile uint32 DPLL_FTV_S;                                      //[0xFD028418] : GTM_DPLL_FTV_S
    volatile uint32 RESERVED397[1];                                  //[0xFD02841C...0xFD02841F] : reserved space
    volatile uint32 DPLL_THMI;                                       //[0xFD028420] : GTM_DPLL_THMI
    volatile uint32 DPLL_THMA;                                       //[0xFD028424] : GTM_DPLL_THMA
    volatile uint32 DPLL_THVAL;                                      //[0xFD028428] : GTM_DPLL_THVAL
    volatile uint32 RESERVED398[1];                                  //[0xFD02842C...0xFD02842F] : reserved space
    volatile uint32 DPLL_TOV;                                        //[0xFD028430] : GTM_DPLL_TOV
    volatile uint32 DPLL_TOV_S;                                      //[0xFD028434] : GTM_DPLL_TOV_S
    volatile uint32 DPLL_ADD_IN_CAL1;                                //[0xFD028438] : GTM_DPLL_ADD_IN_CAL1
    volatile uint32 DPLL_ADD_IN_CAL2;                                //[0xFD02843C] : GTM_DPLL_ADD_IN_CAL2
    volatile uint32 DPLL_MPVAL1;                                     //[0xFD028440] : GTM_DPLL_MPVAL1
    volatile uint32 DPLL_MPVAL2;                                     //[0xFD028444] : GTM_DPLL_MPVAL2
    volatile uint32 DPLL_NMB_T_TAR;                                  //[0xFD028448] : GTM_DPLL_NMB_T_TAR
    volatile uint32 DPLL_NMB_T_TAR_OLD;                              //[0xFD02844C] : GTM_DPLL_NMB_T_TAR_OLD
    volatile uint32 DPLL_NMB_S_TAR;                                  //[0xFD028450] : GTM_DPLL_NMB_S_TAR
    volatile uint32 DPLL_NMB_S_TAR_OLD;                              //[0xFD028454] : GTM_DPLL_NMB_S_TAR_OLD
    volatile uint32 RESERVED399[2];                                  //[0xFD028458...0xFD02845F] : reserved space
    volatile uint32 DPLL_RCDT_TX;                                    //[0xFD028460] : GTM_DPLL_RCDT_TX
    volatile uint32 DPLL_RCDT_SX;                                    //[0xFD028464] : GTM_DPLL_RCDT_SX
    volatile uint32 DPLL_RCDT_TX_NOM;                                //[0xFD028468] : GTM_DPLL_RCDT_TX_NOM
    volatile uint32 DPLL_RCDT_SX_NOM;                                //[0xFD02846C] : GTM_DPLL_RCDT_SX_NOM
    volatile uint32 DPLL_RDT_T_ACTUAL;                               //[0xFD028470] : GTM_DPLL_RDT_T_ACT
    volatile uint32 DPLL_RDT_S_ACTUAL;                               //[0xFD028474] : GTM_DPLL_RDT_S_ACT
    volatile uint32 DPLL_DT_T_ACTUAL;                                //[0xFD028478] : GTM_DPLL_DT_T_ACT
    volatile uint32 DPLL_DT_S_ACTUAL;                                //[0xFD02847C] : GTM_DPLL_DT_S_ACT
    volatile uint32 DPLL_EDT_T;                                      //[0xFD028480] : GTM_DPLL_EDT_T
    volatile uint32 DPLL_MEDT_T;                                     //[0xFD028484] : GTM_DPLL_MEDT_T
    volatile uint32 DPLL_EDT_S;                                      //[0xFD028488] : GTM_DPLL_EDT_S
    volatile uint32 DPLL_MEDT_S;                                     //[0xFD02848C] : GTM_DPLL_MEDT_S
    volatile uint32 DPLL_CDT_TX;                                     //[0xFD028490] : GTM_DPLL_CDT_TX
    volatile uint32 DPLL_CDT_SX;                                     //[0xFD028494] : GTM_DPLL_CDT_SX
    volatile uint32 DPLL_CDT_TX_NOM;                                 //[0xFD028498] : GTM_DPLL_CDT_TX_NOM
    volatile uint32 DPLL_CDT_SX_NOM;                                 //[0xFD02849C] : GTM_DPLL_CDT_SX_NOM
    volatile uint32 DPLL_TLR;                                        //[0xFD0284A0] : GTM_DPLL_TLR
    volatile uint32 DPLL_SLR;                                        //[0xFD0284A4] : GTM_DPLL_SLR
    volatile uint32 RESERVED400[22];                                 //[0xFD0284A8...0xFD0284FF] : reserved space
    volatile uint32 DPLL_PD_T[32];                                   //[0xFD028500...0xFD02857C] : GTM_DPLL_PDT_0
    volatile uint32 RESERVED401[16];                                 //[0xFD028580...0xFD0285BF] : reserved space
    volatile uint32 DPLL_MLS1;                                       //[0xFD0285C0] : GTM_DPLL_MLS1
    volatile uint32 DPLL_MLS2;                                       //[0xFD0285C4] : GTM_DPLL_MLS2
    volatile uint32 DPLL_CNT_NUM_1;                                  //[0xFD0285C8] : GTM_DPLL_CNT_NUM_1
    volatile uint32 DPLL_CNT_NUM_2;                                  //[0xFD0285CC] : GTM_DPLL_CNT_NUM_2
    volatile uint32 DPLL_PVT;                                        //[0xFD0285D0] : GTM_DPLL_PVT
    volatile uint32 RESERVED402[3];                                  //[0xFD0285D4...0xFD0285DF] : reserved space
    volatile uint32 DPLL_PSTC;                                       //[0xFD0285E0] : GTM_DPLL_PSTC
    volatile uint32 DPLL_PSSC;                                       //[0xFD0285E4] : GTM_DPLL_PSSC
    volatile uint32 DPLL_PSTM;                                       //[0xFD0285E8] : GTM_DPLL_PSTM
    volatile uint32 DPLL_PSTM_OLD;                                   //[0xFD0285EC] : GTM_DPLL_PSTM_OLD
    volatile uint32 DPLL_PSSM;                                       //[0xFD0285F0] : GTM_DPLL_PSSM
    volatile uint32 DPLL_PSSM_OLD;                                   //[0xFD0285F4] : GTM_DPLL_PSSM_OLD
    volatile uint32 DPLL_NMB_T;                                      //[0xFD0285F8] : GTM_DPLL_NMB_T
    volatile uint32 DPLL_NMB_S;                                      //[0xFD0285FC] : GTM_DPLL_NMB_S
    volatile uint32 DPLL_RDT_S[64];                                  //[0xFD028600...0xFD0286FC] : GTM_DPLL_RDT_S0
    volatile uint32 DPLL_TSF_S[64];                                  //[0xFD028700...0xFD0287FC] : GTM_DPLL_TSF_S0
    volatile uint32 DPLL_ADT_S[64];                                  //[0xFD028800...0xFD0288FC] : GTM_DPLL_ADT_S0
    volatile uint32 DPLL_DT_S[64];                                   //[0xFD028900...0xFD0289FC] : GTM_DPLL_DT_S0
    volatile uint32 RESERVED403[256];                                //[0xFD028A00...0xFD028DFF] : reserved space
    volatile uint32 DPLL_TSA[32];                                    //[0xFD028E00...0xFD028E7C] : GTM_DPLL_TSAC0
    volatile uint32 DPLL_PSAC[32];                                   //[0xFD028E80...0xFD028EFC] : GTM_DPLL_PSAC0
    volatile uint32 DPLL_ACB[8];                                     //[0xFD028F00...0xFD028F1C] : GTM_DPLL_ACB_0
    volatile uint32 DPLL_CTRL_11;                                    //[0xFD028F20] : GTM_DPLL_CTRL_11
    volatile uint32 DPLL_THVAL2;                                     //[0xFD028F24] : GTM_DPLL_THVAL2
    volatile uint32 DPLL_TIDEL;                                      //[0xFD028F28] : GTM_DPLL_TIDEL
    volatile uint32 DPLL_SIDEL;                                      //[0xFD028F2C] : GTM_DPLL_SIDEL
    volatile uint32 RESERVED404[4];                                  //[0xFD028F30...0xFD028F3F] : reserved space
    volatile uint32 DPLL_STA;                                        //[0xFD028F40] : GTM_DPLL_STA
    volatile uint32 RESERVED405[3119];                               //[0xFD028F44...0xFD02BFFF] : reserved space
    volatile uint32 DPLL_RR2[4096];                                  //[0xFD02C000] : GTM_DPLL_RR20
    rba_Reg_GTM_Mcs_tun            MCS[8];
    rba_Reg_GTM_Mcs_Mem_tst        MCS_MEM[8];
} rba_Reg_GTM_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_GTM_tst GTM              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* Compatibiility Macros */

/* RBA_REG_GTM_REV_YEAR (r) */
#define RBA_REG_GTM_REV_YEAR_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_REV_YEAR_LEN                                           RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC7 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC7_POS                               RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC7_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMU_ECLK_0_NUM_ECLK_NUM (rw) */
#define RBA_REG_GTM_CMU_ECLK_0_NUM_ECLK_NUM_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_ECLK_0_NUM_ECLK_NUM_LEN                            RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_ECLK_0_DEN_ECLK_DEN (rw) */
#define RBA_REG_GTM_CMU_ECLK_0_DEN_ECLK_DEN_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_ECLK_0_DEN_ECLK_DEN_LEN                            RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_ECLK_1_NUM_ECLK_NUM (rw) */
#define RBA_REG_GTM_CMU_ECLK_1_NUM_ECLK_NUM_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_ECLK_1_NUM_ECLK_NUM_LEN                            RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_ECLK_1_DEN_ECLK_DEN (rw) */
#define RBA_REG_GTM_CMU_ECLK_1_DEN_ECLK_DEN_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_ECLK_1_DEN_ECLK_DEN_LEN                            RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_ECLK_2_NUM_ECLK_NUM (rw) */
#define RBA_REG_GTM_CMU_ECLK_2_NUM_ECLK_NUM_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_ECLK_2_NUM_ECLK_NUM_LEN                            RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_ECLK_2_DEN_ECLK_DEN (rw) */
#define RBA_REG_GTM_CMU_ECLK_2_DEN_ECLK_DEN_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_ECLK_2_DEN_ECLK_DEN_LEN                            RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_SPE1_OUT_PAT0_SPE_OUT_PAT (rw) */
#define RBA_REG_GTM_SPE1_OUT_PAT0_SPE_OUT_PAT_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_OUT_PAT0_SPE_OUT_PAT_LEN                          RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE1_OUT_PAT1_SPE_OUT_PAT (rw) */
#define RBA_REG_GTM_SPE1_OUT_PAT1_SPE_OUT_PAT_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_OUT_PAT1_SPE_OUT_PAT_LEN                          RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE1_OUT_PAT2_SPE_OUT_PAT (rw) */
#define RBA_REG_GTM_SPE1_OUT_PAT2_SPE_OUT_PAT_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_OUT_PAT2_SPE_OUT_PAT_LEN                          RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE1_OUT_PAT3_SPE_OUT_PAT (rw) */
#define RBA_REG_GTM_SPE1_OUT_PAT3_SPE_OUT_PAT_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_OUT_PAT3_SPE_OUT_PAT_LEN                          RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE1_OUT_PAT4_SPE_OUT_PAT (rw) */
#define RBA_REG_GTM_SPE1_OUT_PAT4_SPE_OUT_PAT_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_OUT_PAT4_SPE_OUT_PAT_LEN                          RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE1_OUT_PAT5_SPE_OUT_PAT (rw) */
#define RBA_REG_GTM_SPE1_OUT_PAT5_SPE_OUT_PAT_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_OUT_PAT5_SPE_OUT_PAT_LEN                          RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE1_OUT_PAT6_SPE_OUT_PAT (rw) */
#define RBA_REG_GTM_SPE1_OUT_PAT6_SPE_OUT_PAT_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_OUT_PAT6_SPE_OUT_PAT_LEN                          RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE1_OUT_PAT7_SPE_OUT_PAT (rw) */
#define RBA_REG_GTM_SPE1_OUT_PAT7_SPE_OUT_PAT_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_OUT_PAT7_SPE_OUT_PAT_LEN                          RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TIMx_CHy_CTRL_TBU0X_SEL (rw) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_TBU0X_SEL_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_TIMx_CHy_CTRL_TBU0X_SEL_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GPRxOFL (rwh) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GPRxOFL_POS                        RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GPRxOFL_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_FUPD_CTRL0 (rw) */
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_FUPD_CTRL0_POS                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_FUPD_CTRL0_LEN                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_FUPD_CTRL1 (rw) */
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_FUPD_CTRL1_POS                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_FUPD_CTRL1_LEN                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_FUPD_CTRL2 (rw) */
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_FUPD_CTRL2_POS                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_FUPD_CTRL2_LEN                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_FUPD_CTRL3 (rw) */
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_FUPD_CTRL3_POS                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_FUPD_CTRL3_LEN                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_FUPD_CTRL4 (rw) */
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_FUPD_CTRL4_POS                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_FUPD_CTRL4_LEN                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_FUPD_CTRL5 (rw) */
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_FUPD_CTRL5_POS                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_FUPD_CTRL5_LEN                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_FUPD_CTRL6 (rw) */
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_FUPD_CTRL6_POS                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_FUPD_CTRL6_LEN                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_FUPD_CTRL7 (rw) */
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_FUPD_CTRL7_POS                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_FUPD_CTRL7_LEN                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_RSTCN0_CH0 (rw) */
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_RSTCN0_CH0_POS                    RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_RSTCN0_CH0_LEN                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_RSTCN0_CH1 (rw) */
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_RSTCN0_CH1_POS                    RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_RSTCN0_CH1_LEN                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_RSTCN0_CH2 (rw) */
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_RSTCN0_CH2_POS                    RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_RSTCN0_CH2_LEN                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_RSTCN0_CH3 (rw) */
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_RSTCN0_CH3_POS                    RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_RSTCN0_CH3_LEN                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_RSTCN0_CH4 (rw) */
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_RSTCN0_CH4_POS                    RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_RSTCN0_CH4_LEN                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_RSTCN0_CH5 (rw) */
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_RSTCN0_CH5_POS                    RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_RSTCN0_CH5_LEN                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_RSTCN0_CH6 (rw) */
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_RSTCN0_CH6_POS                    RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_RSTCN0_CH6_LEN                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_RSTCN0_CH7 (rw) */
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_RSTCN0_CH7_POS                    RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ATOMx_AGC0_FUPD_CTRL_RSTCN0_CH7_LEN                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_CLK_SRC (rw) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_CLK_SRC_POS                             RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_CLK_SRC_LEN                             RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_ATOMx_AGC0_OUTEN_CTRL_OUTEN_CTRL0 (rw) */
#define RBA_REG_GTM_ATOMx_AGC0_OUTEN_CTRL_OUTEN_CTRL0_POS                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_AGC0_OUTEN_CTRL_OUTEN_CTRL0_LEN                  RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC0_OUTEN_CTRL_OUTEN_CTRL1 (rw) */
#define RBA_REG_GTM_ATOMx_AGC0_OUTEN_CTRL_OUTEN_CTRL1_POS                  RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ATOMx_AGC0_OUTEN_CTRL_OUTEN_CTRL1_LEN                  RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC0_OUTEN_CTRL_OUTEN_CTRL3 (rw) */
#define RBA_REG_GTM_ATOMx_AGC0_OUTEN_CTRL_OUTEN_CTRL3_POS                  RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ATOMx_AGC0_OUTEN_CTRL_OUTEN_CTRL3_LEN                  RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC0_OUTEN_CTRL_OUTEN_CTRL4 (rw) */
#define RBA_REG_GTM_ATOMx_AGC0_OUTEN_CTRL_OUTEN_CTRL4_POS                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ATOMx_AGC0_OUTEN_CTRL_OUTEN_CTRL4_LEN                  RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC0_OUTEN_CTRL_OUTEN_CTRL5 (rw) */
#define RBA_REG_GTM_ATOMx_AGC0_OUTEN_CTRL_OUTEN_CTRL5_POS                  RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ATOMx_AGC0_OUTEN_CTRL_OUTEN_CTRL5_LEN                  RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC0_OUTEN_CTRL_OUTEN_CTRL6 (rw) */
#define RBA_REG_GTM_ATOMx_AGC0_OUTEN_CTRL_OUTEN_CTRL6_POS                  RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ATOMx_AGC0_OUTEN_CTRL_OUTEN_CTRL6_LEN                  RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC0_OUTEN_CTRL_OUTEN_CTRL7 (rw) */
#define RBA_REG_GTM_ATOMx_AGC0_OUTEN_CTRL_OUTEN_CTRL7_POS                  RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ATOMx_AGC0_OUTEN_CTRL_OUTEN_CTRL7_LEN                  RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC0_OUTEN_CTRL_OUTEN_CTRL2 (rw) */
#define RBA_REG_GTM_ATOMx_AGC0_OUTEN_CTRL_OUTEN_CTRL2_POS                  RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ATOMx_AGC0_OUTEN_CTRL_OUTEN_CTRL2_LEN                  RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT0 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT0_LEN                   RBA_REG_GTM_UL(2)

/* End of Compatibility Macros */

/* RBA_REG_GTM_ID_MOD_NUMBER (r) */
#define RBA_REG_GTM_ID_MOD_NUMBER_POS                                      RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ID_MOD_NUMBER_LEN                                      RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_ID_MOD_REV (r) */
#define RBA_REG_GTM_ID_MOD_REV_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ID_MOD_REV_LEN                                         RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_ID_MOD_TYPE (r) */
#define RBA_REG_GTM_ID_MOD_TYPE_POS                                        RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ID_MOD_TYPE_LEN                                        RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_REV_YEAR (RW) */
#define RBA_REG_GTM_REV_YEAR_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_REV_YEAR_LEN                                           RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_REV_NO (RW) */
#define RBA_REG_GTM_REV_NO_POS                                             RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_REV_NO_LEN                                             RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_REV_MINOR (RW) */
#define RBA_REG_GTM_REV_MINOR_POS                                          RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_REV_MINOR_LEN                                          RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_REV_MAJOR (RW) */
#define RBA_REG_GTM_REV_MAJOR_POS                                          RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_REV_MAJOR_LEN                                          RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_REV_DEV_CODE0 (RW) */
#define RBA_REG_GTM_REV_DEV_CODE0_POS                                      RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_REV_DEV_CODE0_LEN                                      RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_REV_DEV_CODE1 (RW) */
#define RBA_REG_GTM_REV_DEV_CODE1_POS                                      RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_REV_DEV_CODE1_LEN                                      RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_REV_DEV_CODE2 (RW) */
#define RBA_REG_GTM_REV_DEV_CODE2_POS                                      RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_REV_DEV_CODE2_LEN                                      RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_RST_RST (RW) */
#define RBA_REG_GTM_RST_RST_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_RST_RST_LEN                                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_RST_MCS0_USE_V3 (RW) */
#define RBA_REG_GTM_RST_MCS0_USE_V3_POS                                    RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_RST_MCS0_USE_V3_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CTRL_RF_PROT (RW) */
#define RBA_REG_GTM_CTRL_RF_PROT_POS                                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CTRL_RF_PROT_LEN                                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CTRL_TO_MODE (RW) */
#define RBA_REG_GTM_CTRL_TO_MODE_POS                                       RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_CTRL_TO_MODE_LEN                                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CTRL_TO_VAL (RW) */
#define RBA_REG_GTM_CTRL_TO_VAL_POS                                        RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_CTRL_TO_VAL_LEN                                        RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_AEI_ADDR_XPT_TO_ADDR (RW) */
#define RBA_REG_GTM_AEI_ADDR_XPT_TO_ADDR_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_AEI_ADDR_XPT_TO_ADDR_LEN                               RBA_REG_GTM_UL(20)

/* RBA_REG_GTM_AEI_ADDR_XPT_TO_W1R0 (RW) */
#define RBA_REG_GTM_AEI_ADDR_XPT_TO_W1R0_POS                               RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_AEI_ADDR_XPT_TO_W1R0_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_NOTIFY_AEI_TO_XPT (RW) */
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_TO_XPT_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_TO_XPT_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_NOTIFY_AEI_USP_ADDR (RW) */
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_USP_ADDR_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_USP_ADDR_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_NOTIFY_AEI_IM_ADDR (RW) */
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_IM_ADDR_POS                             RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_IM_ADDR_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_NOTIFY_AEI_USP_BE (RW) */
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_USP_BE_POS                              RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_USP_BE_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_NOTIFY_AEIM_USP_ADDR (RW) */
#define RBA_REG_GTM_IRQ_NOTIFY_AEIM_USP_ADDR_POS                           RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_IRQ_NOTIFY_AEIM_USP_ADDR_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_NOTIFY_AEIM_IM_ADDR (RW) */
#define RBA_REG_GTM_IRQ_NOTIFY_AEIM_IM_ADDR_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_IRQ_NOTIFY_AEIM_IM_ADDR_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_NOTIFY_AEIM_USP_BE (RW) */
#define RBA_REG_GTM_IRQ_NOTIFY_AEIM_USP_BE_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_IRQ_NOTIFY_AEIM_USP_BE_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_EN_AEI_TO_XPT_IRQ_EN (RW) */
#define RBA_REG_GTM_IRQ_EN_AEI_TO_XPT_IRQ_EN_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_IRQ_EN_AEI_TO_XPT_IRQ_EN_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_EN_AEI_USP_ADDR_IRQ_EN (RW) */
#define RBA_REG_GTM_IRQ_EN_AEI_USP_ADDR_IRQ_EN_POS                         RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_IRQ_EN_AEI_USP_ADDR_IRQ_EN_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_EN_AEI_IM_ADDR_IRQ_EN (RW) */
#define RBA_REG_GTM_IRQ_EN_AEI_IM_ADDR_IRQ_EN_POS                          RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_IRQ_EN_AEI_IM_ADDR_IRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_EN_AEI_USP_BE_IRQ_EN (RW) */
#define RBA_REG_GTM_IRQ_EN_AEI_USP_BE_IRQ_EN_POS                           RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_IRQ_EN_AEI_USP_BE_IRQ_EN_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_EN_AEIM_USP_ADDR_IRQ_EN (RW) */
#define RBA_REG_GTM_IRQ_EN_AEIM_USP_ADDR_IRQ_EN_POS                        RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_IRQ_EN_AEIM_USP_ADDR_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_EN_AEIM_IM_ADDR_IRQ_EN (RW) */
#define RBA_REG_GTM_IRQ_EN_AEIM_IM_ADDR_IRQ_EN_POS                         RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_IRQ_EN_AEIM_IM_ADDR_IRQ_EN_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_EN_AEIM_USP_BE_IRQ_EN (RW) */
#define RBA_REG_GTM_IRQ_EN_AEIM_USP_BE_IRQ_EN_POS                          RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_IRQ_EN_AEIM_USP_BE_IRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_TO_XPT (RW) */
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_TO_XPT_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_TO_XPT_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_USP_ADDR (RW) */
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_USP_ADDR_POS                       RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_USP_ADDR_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_IM_ADDR (RW) */
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_IM_ADDR_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_IM_ADDR_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_USP_BE (RW) */
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_USP_BE_POS                         RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_USP_BE_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_FORCINT_TRG_AEIM_USP_ADDR (RW) */
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEIM_USP_ADDR_POS                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEIM_USP_ADDR_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_FORCINT_TRG_AEIM_IM_ADDR (RW) */
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEIM_IM_ADDR_POS                       RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEIM_IM_ADDR_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_FORCINT_TRG_AEIM_USP_BE (RW) */
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEIM_USP_BE_POS                        RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEIM_USP_BE_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_MODE_IRQ_MODE (RW) */
#define RBA_REG_GTM_IRQ_MODE_IRQ_MODE_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_IRQ_MODE_IRQ_MODE_LEN                                  RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_EIRQ_EN_AEI_TO_XPT_EIRQ_EN (RW) */
#define RBA_REG_GTM_EIRQ_EN_AEI_TO_XPT_EIRQ_EN_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_EIRQ_EN_AEI_TO_XPT_EIRQ_EN_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_EIRQ_EN_AEI_USP_ADDR_EIRQ_EN (RW) */
#define RBA_REG_GTM_EIRQ_EN_AEI_USP_ADDR_EIRQ_EN_POS                       RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_EIRQ_EN_AEI_USP_ADDR_EIRQ_EN_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_EIRQ_EN_AEI_IM_ADDR_EIRQ_EN (RW) */
#define RBA_REG_GTM_EIRQ_EN_AEI_IM_ADDR_EIRQ_EN_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_EIRQ_EN_AEI_IM_ADDR_EIRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_EIRQ_EN_AEI_USP_BE_EIRQ_EN (RW) */
#define RBA_REG_GTM_EIRQ_EN_AEI_USP_BE_EIRQ_EN_POS                         RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_EIRQ_EN_AEI_USP_BE_EIRQ_EN_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_EIRQ_EN_AEIM_USP_ADDR_EIRQ_EN (RW) */
#define RBA_REG_GTM_EIRQ_EN_AEIM_USP_ADDR_EIRQ_EN_POS                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_EIRQ_EN_AEIM_USP_ADDR_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_EIRQ_EN_AEIM_IM_ADDR_EIRQ_EN (RW) */
#define RBA_REG_GTM_EIRQ_EN_AEIM_IM_ADDR_EIRQ_EN_POS                       RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_EIRQ_EN_AEIM_IM_ADDR_EIRQ_EN_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_EIRQ_EN_AEIM_USP_BE_EIRQ_EN (RW) */
#define RBA_REG_GTM_EIRQ_EN_AEIM_USP_BE_EIRQ_EN_POS                        RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_EIRQ_EN_AEIM_USP_BE_EIRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_HW_CONF_GRSTEN (RW) */
#define RBA_REG_GTM_HW_CONF_GRSTEN_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_HW_CONF_GRSTEN_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_HW_CONF_BRIDGE_MODE_RST (RW) */
#define RBA_REG_GTM_HW_CONF_BRIDGE_MODE_RST_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_HW_CONF_BRIDGE_MODE_RST_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_HW_CONF_SYNC_INPUT_REG (RW) */
#define RBA_REG_GTM_HW_CONF_SYNC_INPUT_REG_POS                             RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_HW_CONF_SYNC_INPUT_REG_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_HW_CONF_ATOM_OUT_RST (RW) */
#define RBA_REG_GTM_HW_CONF_ATOM_OUT_RST_POS                               RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_HW_CONF_ATOM_OUT_RST_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_HW_CONF_ATOM_TRIG_CHAIN (RW) */
#define RBA_REG_GTM_HW_CONF_ATOM_TRIG_CHAIN_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_HW_CONF_ATOM_TRIG_CHAIN_LEN                            RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_HW_CONF_TOM_OUT_RST (RW) */
#define RBA_REG_GTM_HW_CONF_TOM_OUT_RST_POS                                RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_HW_CONF_TOM_OUT_RST_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_HW_CONF_TOM_TRIG_CHAIN (RW) */
#define RBA_REG_GTM_HW_CONF_TOM_TRIG_CHAIN_POS                             RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_HW_CONF_TOM_TRIG_CHAIN_LEN                             RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_HW_CONF_RAM_INIT_RST (RW) */
#define RBA_REG_GTM_HW_CONF_RAM_INIT_RST_POS                               RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_HW_CONF_RAM_INIT_RST_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_HW_CONF_IRQ_MODE_LEVEL (RW) */
#define RBA_REG_GTM_HW_CONF_IRQ_MODE_LEVEL_POS                             RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_HW_CONF_IRQ_MODE_LEVEL_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_HW_CONF_IRQ_MODE_PULSE (RW) */
#define RBA_REG_GTM_HW_CONF_IRQ_MODE_PULSE_POS                             RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_HW_CONF_IRQ_MODE_PULSE_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_HW_CONF_IRQ_MODE_PULSE_NOTIFY (RW) */
#define RBA_REG_GTM_HW_CONF_IRQ_MODE_PULSE_NOTIFY_POS                      RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_HW_CONF_IRQ_MODE_PULSE_NOTIFY_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_HW_CONF_IRQ_MODE_SINGLE_PULSE (RW) */
#define RBA_REG_GTM_HW_CONF_IRQ_MODE_SINGLE_PULSE_POS                      RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_HW_CONF_IRQ_MODE_SINGLE_PULSE_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRIDGE_MODE_BRG_MODE (RW) */
#define RBA_REG_GTM_BRIDGE_MODE_BRG_MODE_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRIDGE_MODE_BRG_MODE_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRIDGE_MODE_MSK_WR_RSP (RW) */
#define RBA_REG_GTM_BRIDGE_MODE_MSK_WR_RSP_POS                             RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_BRIDGE_MODE_MSK_WR_RSP_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRIDGE_MODE_MODE_UP_PGR (RW) */
#define RBA_REG_GTM_BRIDGE_MODE_MODE_UP_PGR_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_BRIDGE_MODE_MODE_UP_PGR_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRIDGE_MODE_BUFF_OVL (RW) */
#define RBA_REG_GTM_BRIDGE_MODE_BUFF_OVL_POS                               RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_BRIDGE_MODE_BUFF_OVL_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRIDGE_MODE_SYNC_INPUT_REG (RW) */
#define RBA_REG_GTM_BRIDGE_MODE_SYNC_INPUT_REG_POS                         RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_BRIDGE_MODE_SYNC_INPUT_REG_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRIDGE_MODE_BRG_RST (RW) */
#define RBA_REG_GTM_BRIDGE_MODE_BRG_RST_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_BRIDGE_MODE_BRG_RST_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRIDGE_MODE_BUFF_DPT (RW) */
#define RBA_REG_GTM_BRIDGE_MODE_BUFF_DPT_POS                               RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_BRIDGE_MODE_BUFF_DPT_LEN                               RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_BRIDGE_PTR1_NEW_TRAN_PTR (RW) */
#define RBA_REG_GTM_BRIDGE_PTR1_NEW_TRAN_PTR_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRIDGE_PTR1_NEW_TRAN_PTR_LEN                           RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_BRIDGE_PTR1_FIRST_RSP_PTR (RW) */
#define RBA_REG_GTM_BRIDGE_PTR1_FIRST_RSP_PTR_POS                          RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_BRIDGE_PTR1_FIRST_RSP_PTR_LEN                          RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_BRIDGE_PTR1_TRAN_IN_PGR (RW) */
#define RBA_REG_GTM_BRIDGE_PTR1_TRAN_IN_PGR_POS                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_BRIDGE_PTR1_TRAN_IN_PGR_LEN                            RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_BRIDGE_PTR1_ABT_TRAN_PGR (RW) */
#define RBA_REG_GTM_BRIDGE_PTR1_ABT_TRAN_PGR_POS                           RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_BRIDGE_PTR1_ABT_TRAN_PGR_LEN                           RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_BRIDGE_PTR1_FBC (RW) */
#define RBA_REG_GTM_BRIDGE_PTR1_FBC_POS                                    RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_BRIDGE_PTR1_FBC_LEN                                    RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_BRIDGE_PTR1_RSP_TRAN_RDY (RW) */
#define RBA_REG_GTM_BRIDGE_PTR1_RSP_TRAN_RDY_POS                           RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_BRIDGE_PTR1_RSP_TRAN_RDY_LEN                           RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_BRIDGE_PTR2_TRAN_IN_PGR2 (RW) */
#define RBA_REG_GTM_BRIDGE_PTR2_TRAN_IN_PGR2_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRIDGE_PTR2_TRAN_IN_PGR2_LEN                           RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MCS_AEM_DIS_DIS_CLS0 (RW) */
#define RBA_REG_GTM_MCS_AEM_DIS_DIS_CLS0_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCS_AEM_DIS_DIS_CLS0_LEN                               RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIM0_AUX_IN_SRC_SRC_CH0 (RW) */
#define RBA_REG_GTM_TIM0_AUX_IN_SRC_SRC_CH0_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIM0_AUX_IN_SRC_SRC_CH0_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM0_AUX_IN_SRC_SRC_CH1 (RW) */
#define RBA_REG_GTM_TIM0_AUX_IN_SRC_SRC_CH1_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIM0_AUX_IN_SRC_SRC_CH1_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM0_AUX_IN_SRC_SRC_CH2 (RW) */
#define RBA_REG_GTM_TIM0_AUX_IN_SRC_SRC_CH2_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIM0_AUX_IN_SRC_SRC_CH2_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM0_AUX_IN_SRC_SRC_CH3 (RW) */
#define RBA_REG_GTM_TIM0_AUX_IN_SRC_SRC_CH3_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIM0_AUX_IN_SRC_SRC_CH3_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM0_AUX_IN_SRC_SRC_CH4 (RW) */
#define RBA_REG_GTM_TIM0_AUX_IN_SRC_SRC_CH4_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIM0_AUX_IN_SRC_SRC_CH4_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM0_AUX_IN_SRC_SRC_CH5 (RW) */
#define RBA_REG_GTM_TIM0_AUX_IN_SRC_SRC_CH5_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIM0_AUX_IN_SRC_SRC_CH5_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM0_AUX_IN_SRC_SRC_CH6 (RW) */
#define RBA_REG_GTM_TIM0_AUX_IN_SRC_SRC_CH6_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TIM0_AUX_IN_SRC_SRC_CH6_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM0_AUX_IN_SRC_SRC_CH7 (RW) */
#define RBA_REG_GTM_TIM0_AUX_IN_SRC_SRC_CH7_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_TIM0_AUX_IN_SRC_SRC_CH7_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM1_AUX_IN_SRC_SRC_CH0 (RW) */
#define RBA_REG_GTM_TIM1_AUX_IN_SRC_SRC_CH0_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIM1_AUX_IN_SRC_SRC_CH0_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM1_AUX_IN_SRC_SRC_CH1 (RW) */
#define RBA_REG_GTM_TIM1_AUX_IN_SRC_SRC_CH1_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIM1_AUX_IN_SRC_SRC_CH1_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM1_AUX_IN_SRC_SRC_CH2 (RW) */
#define RBA_REG_GTM_TIM1_AUX_IN_SRC_SRC_CH2_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIM1_AUX_IN_SRC_SRC_CH2_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM1_AUX_IN_SRC_SRC_CH3 (RW) */
#define RBA_REG_GTM_TIM1_AUX_IN_SRC_SRC_CH3_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIM1_AUX_IN_SRC_SRC_CH3_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM1_AUX_IN_SRC_SRC_CH4 (RW) */
#define RBA_REG_GTM_TIM1_AUX_IN_SRC_SRC_CH4_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIM1_AUX_IN_SRC_SRC_CH4_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM1_AUX_IN_SRC_SRC_CH5 (RW) */
#define RBA_REG_GTM_TIM1_AUX_IN_SRC_SRC_CH5_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIM1_AUX_IN_SRC_SRC_CH5_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM1_AUX_IN_SRC_SRC_CH6 (RW) */
#define RBA_REG_GTM_TIM1_AUX_IN_SRC_SRC_CH6_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TIM1_AUX_IN_SRC_SRC_CH6_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM1_AUX_IN_SRC_SRC_CH7 (RW) */
#define RBA_REG_GTM_TIM1_AUX_IN_SRC_SRC_CH7_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_TIM1_AUX_IN_SRC_SRC_CH7_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM2_AUX_IN_SRC_SRC_CH0 (RW) */
#define RBA_REG_GTM_TIM2_AUX_IN_SRC_SRC_CH0_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIM2_AUX_IN_SRC_SRC_CH0_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM2_AUX_IN_SRC_SRC_CH1 (RW) */
#define RBA_REG_GTM_TIM2_AUX_IN_SRC_SRC_CH1_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIM2_AUX_IN_SRC_SRC_CH1_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM2_AUX_IN_SRC_SRC_CH2 (RW) */
#define RBA_REG_GTM_TIM2_AUX_IN_SRC_SRC_CH2_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIM2_AUX_IN_SRC_SRC_CH2_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM2_AUX_IN_SRC_SRC_CH3 (RW) */
#define RBA_REG_GTM_TIM2_AUX_IN_SRC_SRC_CH3_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIM2_AUX_IN_SRC_SRC_CH3_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM2_AUX_IN_SRC_SRC_CH4 (RW) */
#define RBA_REG_GTM_TIM2_AUX_IN_SRC_SRC_CH4_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIM2_AUX_IN_SRC_SRC_CH4_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM2_AUX_IN_SRC_SRC_CH5 (RW) */
#define RBA_REG_GTM_TIM2_AUX_IN_SRC_SRC_CH5_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIM2_AUX_IN_SRC_SRC_CH5_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM2_AUX_IN_SRC_SRC_CH6 (RW) */
#define RBA_REG_GTM_TIM2_AUX_IN_SRC_SRC_CH6_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TIM2_AUX_IN_SRC_SRC_CH6_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM2_AUX_IN_SRC_SRC_CH7 (RW) */
#define RBA_REG_GTM_TIM2_AUX_IN_SRC_SRC_CH7_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_TIM2_AUX_IN_SRC_SRC_CH7_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM3_AUX_IN_SRC_SRC_CH0 (RW) */
#define RBA_REG_GTM_TIM3_AUX_IN_SRC_SRC_CH0_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIM3_AUX_IN_SRC_SRC_CH0_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM3_AUX_IN_SRC_SRC_CH1 (RW) */
#define RBA_REG_GTM_TIM3_AUX_IN_SRC_SRC_CH1_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIM3_AUX_IN_SRC_SRC_CH1_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM3_AUX_IN_SRC_SRC_CH2 (RW) */
#define RBA_REG_GTM_TIM3_AUX_IN_SRC_SRC_CH2_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIM3_AUX_IN_SRC_SRC_CH2_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM3_AUX_IN_SRC_SRC_CH3 (RW) */
#define RBA_REG_GTM_TIM3_AUX_IN_SRC_SRC_CH3_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIM3_AUX_IN_SRC_SRC_CH3_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM3_AUX_IN_SRC_SRC_CH4 (RW) */
#define RBA_REG_GTM_TIM3_AUX_IN_SRC_SRC_CH4_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIM3_AUX_IN_SRC_SRC_CH4_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM3_AUX_IN_SRC_SRC_CH5 (RW) */
#define RBA_REG_GTM_TIM3_AUX_IN_SRC_SRC_CH5_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIM3_AUX_IN_SRC_SRC_CH5_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM3_AUX_IN_SRC_SRC_CH6 (RW) */
#define RBA_REG_GTM_TIM3_AUX_IN_SRC_SRC_CH6_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TIM3_AUX_IN_SRC_SRC_CH6_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM3_AUX_IN_SRC_SRC_CH7 (RW) */
#define RBA_REG_GTM_TIM3_AUX_IN_SRC_SRC_CH7_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_TIM3_AUX_IN_SRC_SRC_CH7_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM4_AUX_IN_SRC_SRC_CH0 (RW) */
#define RBA_REG_GTM_TIM4_AUX_IN_SRC_SRC_CH0_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIM4_AUX_IN_SRC_SRC_CH0_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM4_AUX_IN_SRC_SRC_CH1 (RW) */
#define RBA_REG_GTM_TIM4_AUX_IN_SRC_SRC_CH1_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIM4_AUX_IN_SRC_SRC_CH1_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM4_AUX_IN_SRC_SRC_CH2 (RW) */
#define RBA_REG_GTM_TIM4_AUX_IN_SRC_SRC_CH2_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIM4_AUX_IN_SRC_SRC_CH2_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM4_AUX_IN_SRC_SRC_CH3 (RW) */
#define RBA_REG_GTM_TIM4_AUX_IN_SRC_SRC_CH3_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIM4_AUX_IN_SRC_SRC_CH3_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM4_AUX_IN_SRC_SRC_CH4 (RW) */
#define RBA_REG_GTM_TIM4_AUX_IN_SRC_SRC_CH4_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIM4_AUX_IN_SRC_SRC_CH4_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM4_AUX_IN_SRC_SRC_CH5 (RW) */
#define RBA_REG_GTM_TIM4_AUX_IN_SRC_SRC_CH5_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIM4_AUX_IN_SRC_SRC_CH5_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM4_AUX_IN_SRC_SRC_CH6 (RW) */
#define RBA_REG_GTM_TIM4_AUX_IN_SRC_SRC_CH6_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TIM4_AUX_IN_SRC_SRC_CH6_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM4_AUX_IN_SRC_SRC_CH7 (RW) */
#define RBA_REG_GTM_TIM4_AUX_IN_SRC_SRC_CH7_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_TIM4_AUX_IN_SRC_SRC_CH7_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_EXT_CAP_ENx_TIM_I_EXT_CAP_EN (RW) */
#define RBA_REG_GTM_EXT_CAP_ENx_TIM_I_EXT_CAP_EN_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_EXT_CAP_ENx_TIM_I_EXT_CAP_EN_LEN                       RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_EXT_CAP_ENx_TIM_IP1_EXT_CAP_EN (RW) */
#define RBA_REG_GTM_EXT_CAP_ENx_TIM_IP1_EXT_CAP_EN_POS                     RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_EXT_CAP_ENx_TIM_IP1_EXT_CAP_EN_LEN                     RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TOMx_OUT_TOM_OUT (RW) */
#define RBA_REG_GTM_TOMx_OUT_TOM_OUT_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_OUT_TOM_OUT_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TOMx_OUT_TOM_OUT_N (RW) */
#define RBA_REG_GTM_TOMx_OUT_TOM_OUT_N_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TOMx_OUT_TOM_OUT_N_LEN                                 RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_ATOM0_OUT_ATOM_I_OUT (RW) */
#define RBA_REG_GTM_ATOM0_OUT_ATOM_I_OUT_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOM0_OUT_ATOM_I_OUT_LEN                               RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_ATOM0_OUT_ATOM_I_OUT_N (RW) */
#define RBA_REG_GTM_ATOM0_OUT_ATOM_I_OUT_N_POS                             RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ATOM0_OUT_ATOM_I_OUT_N_LEN                             RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_ATOM0_OUT_ATOM_IP1_OUT (RW) */
#define RBA_REG_GTM_ATOM0_OUT_ATOM_IP1_OUT_POS                             RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ATOM0_OUT_ATOM_IP1_OUT_LEN                             RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_ATOM0_OUT_ATOM_IP1_OUT_N (RW) */
#define RBA_REG_GTM_ATOM0_OUT_ATOM_IP1_OUT_N_POS                           RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ATOM0_OUT_ATOM_IP1_OUT_N_LEN                           RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_ATOM2_OUT_ATOM_I_OUT (RW) */
#define RBA_REG_GTM_ATOM2_OUT_ATOM_I_OUT_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOM2_OUT_ATOM_I_OUT_LEN                               RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_ATOM2_OUT_ATOM_I_OUT_N (RW) */
#define RBA_REG_GTM_ATOM2_OUT_ATOM_I_OUT_N_POS                             RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ATOM2_OUT_ATOM_I_OUT_N_LEN                             RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_ATOM2_OUT_ATOM_IP1_OUT (RW) */
#define RBA_REG_GTM_ATOM2_OUT_ATOM_IP1_OUT_POS                             RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ATOM2_OUT_ATOM_IP1_OUT_LEN                             RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_ATOM2_OUT_ATOM_IP1_OUT_N (RW) */
#define RBA_REG_GTM_ATOM2_OUT_ATOM_IP1_OUT_N_POS                           RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ATOM2_OUT_ATOM_IP1_OUT_N_LEN                           RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_ATOM4_OUT_ATOM_I_OUT (RW) */
#define RBA_REG_GTM_ATOM4_OUT_ATOM_I_OUT_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOM4_OUT_ATOM_I_OUT_LEN                               RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_ATOM4_OUT_ATOM_I_OUT_N (RW) */
#define RBA_REG_GTM_ATOM4_OUT_ATOM_I_OUT_N_POS                             RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ATOM4_OUT_ATOM_I_OUT_N_LEN                             RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_ATOM4_OUT_ATOM_IP1_OUT (RW) */
#define RBA_REG_GTM_ATOM4_OUT_ATOM_IP1_OUT_POS                             RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ATOM4_OUT_ATOM_IP1_OUT_LEN                             RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_ATOM4_OUT_ATOM_IP1_OUT_N (RW) */
#define RBA_REG_GTM_ATOM4_OUT_ATOM_IP1_OUT_N_POS                           RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ATOM4_OUT_ATOM_IP1_OUT_N_LEN                           RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TBU_CHEN_ENDIS_CH0 (RW) */
#define RBA_REG_GTM_TBU_CHEN_ENDIS_CH0_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_CHEN_ENDIS_CH0_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TBU_CHEN_ENDIS_CH1 (RW) */
#define RBA_REG_GTM_TBU_CHEN_ENDIS_CH1_POS                                 RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TBU_CHEN_ENDIS_CH1_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TBU_CHEN_ENDIS_CH2 (RW) */
#define RBA_REG_GTM_TBU_CHEN_ENDIS_CH2_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TBU_CHEN_ENDIS_CH2_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TBU_CH0_CTRL_LOW_RES (RW) */
#define RBA_REG_GTM_TBU_CH0_CTRL_LOW_RES_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_CH0_CTRL_LOW_RES_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TBU_CH0_CTRL_CH_CLK_SRC (RW) */
#define RBA_REG_GTM_TBU_CH0_CTRL_CH_CLK_SRC_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TBU_CH0_CTRL_CH_CLK_SRC_LEN                            RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TBU_CH0_BASE_BASE (RW) */
#define RBA_REG_GTM_TBU_CH0_BASE_BASE_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_CH0_BASE_BASE_LEN                                  RBA_REG_GTM_UL(27)

/* RBA_REG_GTM_TBU_CH1_CTRL_CH_MODE (RW) */
#define RBA_REG_GTM_TBU_CH1_CTRL_CH_MODE_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_CH1_CTRL_CH_MODE_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TBU_CH1_CTRL_CH_CLK_SRC (RW) */
#define RBA_REG_GTM_TBU_CH1_CTRL_CH_CLK_SRC_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TBU_CH1_CTRL_CH_CLK_SRC_LEN                            RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TBU_CH1_BASE_BASE (RW) */
#define RBA_REG_GTM_TBU_CH1_BASE_BASE_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_CH1_BASE_BASE_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TBU_CH2_CTRL_CH_MODE (RW) */
#define RBA_REG_GTM_TBU_CH2_CTRL_CH_MODE_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_CH2_CTRL_CH_MODE_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TBU_CH2_CTRL_CH_CLK_SRC (RW) */
#define RBA_REG_GTM_TBU_CH2_CTRL_CH_CLK_SRC_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TBU_CH2_CTRL_CH_CLK_SRC_LEN                            RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TBU_CH2_BASE_BASE (RW) */
#define RBA_REG_GTM_TBU_CH2_BASE_BASE_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_CH2_BASE_BASE_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU0 (RW) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU0_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU0_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU1 (RW) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU1_POS                                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU1_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU2 (RW) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU2_POS                                RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU3 (RW) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU3_POS                                RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU3_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU4 (RW) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU4_POS                                RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU4_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU5 (RW) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU5_POS                                RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU5_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU6 (RW) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU6_POS                                RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU6_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU7 (RW) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU7_POS                                RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU7_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMUFX0 (RW) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX0_POS                              RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX0_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMUFX1 (RW) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX1_POS                              RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX1_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMUFX2 (RW) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX2_POS                              RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX2_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMUFX3 (RW) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX3_POS                              RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX3_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMUFX4 (RW) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX4_POS                              RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX4_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_CMP_ERR (RW) */
#define RBA_REG_GTM_MON_STATUS_CMP_ERR_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MON_STATUS_CMP_ERR_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_MCS0_ERR (RW) */
#define RBA_REG_GTM_MON_STATUS_MCS0_ERR_POS                                RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_MON_STATUS_MCS0_ERR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_MCS1_ERR (RW) */
#define RBA_REG_GTM_MON_STATUS_MCS1_ERR_POS                                RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_MON_STATUS_MCS1_ERR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_MCS2_ERR (RW) */
#define RBA_REG_GTM_MON_STATUS_MCS2_ERR_POS                                RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_MON_STATUS_MCS2_ERR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_MCS3_ERR (RW) */
#define RBA_REG_GTM_MON_STATUS_MCS3_ERR_POS                                RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_MON_STATUS_MCS3_ERR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_MCS4_ERR (RW) */
#define RBA_REG_GTM_MON_STATUS_MCS4_ERR_POS                                RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_MON_STATUS_MCS4_ERR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_MCS5_ERR (RW) */
#define RBA_REG_GTM_MON_STATUS_MCS5_ERR_POS                                RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_MON_STATUS_MCS5_ERR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_MCS6_ERR (RW) */
#define RBA_REG_GTM_MON_STATUS_MCS6_ERR_POS                                RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_MON_STATUS_MCS6_ERR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_0 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_0_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_1 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_1_POS                             RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_1_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_2 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_2_POS                             RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_2_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_3 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_3_POS                             RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_3_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_4 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_4_POS                             RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_4_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_5 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_5_POS                             RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_5_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_6 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_6_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_6_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_7 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_7_POS                             RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_7_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_0 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_0_POS                             RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_1 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_1_POS                             RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_1_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_2 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_2_POS                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_2_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_3 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_3_POS                             RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_3_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_4 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_4_POS                             RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_4_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_5 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_5_POS                             RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_5_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_6 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_6_POS                             RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_6_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_7 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_7_POS                             RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_7_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_0 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_0_POS                             RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_1 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_1_POS                             RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_1_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_2 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_2_POS                             RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_2_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_3 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_3_POS                             RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_3_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_4 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_4_POS                             RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_4_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_5 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_5_POS                             RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_5_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_6 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_6_POS                             RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_6_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_7 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_7_POS                             RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_7_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_0 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_0_POS                             RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_1 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_1_POS                             RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_1_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_2 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_2_POS                             RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_2_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_3 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_3_POS                             RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_3_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_4 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_4_POS                             RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_4_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_5 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_5_POS                             RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_5_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_6 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_6_POS                             RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_6_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_7 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_7_POS                             RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_7_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_0 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_0_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_1 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_1_POS                             RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_1_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_2 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_2_POS                             RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_2_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_3 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_3_POS                             RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_3_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_4 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_4_POS                             RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_4_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_5 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_5_POS                             RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_5_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_6 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_6_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_6_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_7 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_7_POS                             RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_7_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_0 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_0_POS                             RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_1 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_1_POS                             RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_1_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_2 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_2_POS                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_2_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_3 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_3_POS                             RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_3_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_4 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_4_POS                             RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_4_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_5 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_5_POS                             RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_5_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_6 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_6_POS                             RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_6_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_7 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_7_POS                             RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_7_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_6_0 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_6_0_POS                             RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_6_0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_6_1 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_6_1_POS                             RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_6_1_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_6_2 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_6_2_POS                             RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_6_2_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_6_3 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_6_3_POS                             RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_6_3_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_6_4 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_6_4_POS                             RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_6_4_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_6_5 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_6_5_POS                             RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_6_5_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_6_6 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_6_6_POS                             RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_6_6_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_6_7 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_6_7_POS                             RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_6_7_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_0 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_0_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_0_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_1 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_1_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_1_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_2 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_2_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_2_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_3 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_3_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_3_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_4 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_4_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_4_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_5 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_5_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_5_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_6 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_6_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_6_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_7 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_7_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_7_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_8 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_8_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_8_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_9 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_9_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_9_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_10 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_10_POS                           RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_10_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_11 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_11_POS                           RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_11_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_12 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_12_POS                           RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_12_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_13 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_13_POS                           RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_13_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_14 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_14_POS                           RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_14_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_15 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_15_POS                           RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_15_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_16 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_16_POS                           RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_16_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_17 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_17_POS                           RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_17_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_18 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_18_POS                           RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_18_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_19 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_19_POS                           RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_19_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_20 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_20_POS                           RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_20_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_21 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_21_POS                           RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_21_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_22 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_22_POS                           RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_22_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_23 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_23_POS                           RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_23_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_24 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_24_POS                           RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_24_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_25 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_25_POS                           RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_25_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_26 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_26_POS                           RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_26_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_27 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_27_POS                           RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_27_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_28 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_28_POS                           RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_28_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_29 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_29_POS                           RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_29_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_30 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_30_POS                           RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_30_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_31 (RW) */
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_31_POS                           RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_MON_ACTIVITY_MCSx_MCA_31_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_ABWC0_EN (RW) */
#define RBA_REG_GTM_CMP_EN_ABWC0_EN_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMP_EN_ABWC0_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_ABWC1_EN (RW) */
#define RBA_REG_GTM_CMP_EN_ABWC1_EN_POS                                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_CMP_EN_ABWC1_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_ABWC2_EN (RW) */
#define RBA_REG_GTM_CMP_EN_ABWC2_EN_POS                                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_CMP_EN_ABWC2_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_ABWC3_EN (RW) */
#define RBA_REG_GTM_CMP_EN_ABWC3_EN_POS                                    RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_CMP_EN_ABWC3_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_ABWC4_EN (RW) */
#define RBA_REG_GTM_CMP_EN_ABWC4_EN_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_CMP_EN_ABWC4_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_ABWC5_EN (RW) */
#define RBA_REG_GTM_CMP_EN_ABWC5_EN_POS                                    RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_CMP_EN_ABWC5_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_ABWC6_EN (RW) */
#define RBA_REG_GTM_CMP_EN_ABWC6_EN_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_CMP_EN_ABWC6_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_ABWC7_EN (RW) */
#define RBA_REG_GTM_CMP_EN_ABWC7_EN_POS                                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_CMP_EN_ABWC7_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_ABWC8_EN (RW) */
#define RBA_REG_GTM_CMP_EN_ABWC8_EN_POS                                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_CMP_EN_ABWC8_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_ABWC9_EN (RW) */
#define RBA_REG_GTM_CMP_EN_ABWC9_EN_POS                                    RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_CMP_EN_ABWC9_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_ABWC10_EN (RW) */
#define RBA_REG_GTM_CMP_EN_ABWC10_EN_POS                                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_CMP_EN_ABWC10_EN_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_ABWC11_EN (RW) */
#define RBA_REG_GTM_CMP_EN_ABWC11_EN_POS                                   RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_CMP_EN_ABWC11_EN_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_TBWC0_EN (RW) */
#define RBA_REG_GTM_CMP_EN_TBWC0_EN_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_CMP_EN_TBWC0_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_TBWC1_EN (RW) */
#define RBA_REG_GTM_CMP_EN_TBWC1_EN_POS                                    RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_CMP_EN_TBWC1_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_TBWC2_EN (RW) */
#define RBA_REG_GTM_CMP_EN_TBWC2_EN_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_CMP_EN_TBWC2_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_TBWC3_EN (RW) */
#define RBA_REG_GTM_CMP_EN_TBWC3_EN_POS                                    RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_CMP_EN_TBWC3_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_TBWC4_EN (RW) */
#define RBA_REG_GTM_CMP_EN_TBWC4_EN_POS                                    RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_CMP_EN_TBWC4_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_TBWC5_EN (RW) */
#define RBA_REG_GTM_CMP_EN_TBWC5_EN_POS                                    RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_CMP_EN_TBWC5_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_TBWC6_EN (RW) */
#define RBA_REG_GTM_CMP_EN_TBWC6_EN_POS                                    RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_CMP_EN_TBWC6_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_TBWC7_EN (RW) */
#define RBA_REG_GTM_CMP_EN_TBWC7_EN_POS                                    RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_CMP_EN_TBWC7_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_TBWC8_EN (RW) */
#define RBA_REG_GTM_CMP_EN_TBWC8_EN_POS                                    RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_CMP_EN_TBWC8_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_TBWC9_EN (RW) */
#define RBA_REG_GTM_CMP_EN_TBWC9_EN_POS                                    RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_CMP_EN_TBWC9_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_TBWC10_EN (RW) */
#define RBA_REG_GTM_CMP_EN_TBWC10_EN_POS                                   RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_CMP_EN_TBWC10_EN_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_TBWC11_EN (RW) */
#define RBA_REG_GTM_CMP_EN_TBWC11_EN_POS                                   RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_CMP_EN_TBWC11_EN_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC0 (RW) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC0_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC0_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC1 (RW) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC1_POS                               RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC1_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC2 (RW) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC2_POS                               RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC2_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC3 (RW) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC3_POS                               RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC3_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC4 (RW) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC4_POS                               RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC4_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC5 (RW) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC5_POS                               RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC5_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC6 (RW) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC6_POS                               RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC6_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC7 (RW) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC7_POS                               RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC7_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC8 (RW) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC8_POS                               RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC8_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC9 (RW) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC9_POS                               RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC9_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC10 (RW) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC10_POS                              RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC10_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC11 (RW) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC11_POS                              RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC11_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC0 (RW) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC0_POS                               RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC0_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC1 (RW) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC1_POS                               RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC1_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC2 (RW) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC2_POS                               RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC2_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC3 (RW) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC3_POS                               RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC3_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC4 (RW) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC4_POS                               RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC4_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC5 (RW) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC5_POS                               RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC5_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC6 (RW) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC6_POS                               RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC6_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC7 (RW) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC7_POS                               RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC7_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC8 (RW) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC8_POS                               RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC8_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC9 (RW) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC9_POS                               RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC9_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC10 (RW) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC10_POS                              RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC10_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC11 (RW) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC11_POS                              RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC11_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_ABWC0_EN_IRQ (RW) */
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC0_EN_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC0_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_ABWC1_EN_IRQ (RW) */
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC1_EN_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC1_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_ABWC2_EN_IRQ (RW) */
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC2_EN_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC2_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_ABWC3_EN_IRQ (RW) */
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC3_EN_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC3_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_ABWC4_EN_IRQ (RW) */
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC4_EN_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC4_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_ABWC5_EN_IRQ (RW) */
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC5_EN_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC5_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_ABWC6_EN_IRQ (RW) */
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC6_EN_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC6_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_ABWC7_EN_IRQ (RW) */
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC7_EN_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC7_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_ABWC8_EN_IRQ (RW) */
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC8_EN_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC8_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_ABWC9_EN_IRQ (RW) */
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC9_EN_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC9_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_ABWC10_EN_IRQ (RW) */
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC10_EN_IRQ_POS                           RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC10_EN_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_ABWC11_EN_IRQ (RW) */
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC11_EN_IRQ_POS                           RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC11_EN_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_TBWC0_EN_IRQ (RW) */
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC0_EN_IRQ_POS                            RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC0_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_TBWC1_EN_IRQ (RW) */
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC1_EN_IRQ_POS                            RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC1_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_TBWC2_EN_IRQ (RW) */
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC2_EN_IRQ_POS                            RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC2_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_TBWC3_EN_IRQ (RW) */
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC3_EN_IRQ_POS                            RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC3_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_TBWC4_EN_IRQ (RW) */
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC4_EN_IRQ_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC4_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_TBWC5_EN_IRQ (RW) */
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC5_EN_IRQ_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC5_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_TBWC6_EN_IRQ (RW) */
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC6_EN_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC6_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_TBWC7_EN_IRQ (RW) */
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC7_EN_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC7_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_TBWC8_EN_IRQ (RW) */
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC8_EN_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC8_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_TBWC9_EN_IRQ (RW) */
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC9_EN_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC9_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_TBWC10_EN_IRQ (RW) */
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC10_EN_IRQ_POS                           RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC10_EN_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_TBWC11_EN_IRQ (RW) */
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC11_EN_IRQ_POS                           RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC11_EN_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC0 (RW) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC0_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC0_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC1 (RW) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC1_POS                          RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC1_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC2 (RW) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC2_POS                          RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC2_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC3 (RW) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC3_POS                          RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC3_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC4 (RW) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC4_POS                          RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC4_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC5 (RW) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC5_POS                          RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC5_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC6 (RW) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC6_POS                          RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC6_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC7 (RW) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC7_POS                          RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC7_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC8 (RW) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC8_POS                          RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC8_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC9 (RW) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC9_POS                          RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC9_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC10 (RW) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC10_POS                         RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC10_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC11 (RW) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC11_POS                         RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC11_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC0 (RW) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC0_POS                          RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC0_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC1 (RW) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC1_POS                          RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC1_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC2 (RW) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC2_POS                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC2_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC3 (RW) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC3_POS                          RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC3_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC4 (RW) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC4_POS                          RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC4_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC5 (RW) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC5_POS                          RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC5_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC6 (RW) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC6_POS                          RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC6_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC7 (RW) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC7_POS                          RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC7_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC8 (RW) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC8_POS                          RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC8_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC9 (RW) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC9_POS                          RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC9_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC10 (RW) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC10_POS                         RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC10_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC11 (RW) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC11_POS                         RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC11_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_MODE_IRQ_MODE (RW) */
#define RBA_REG_GTM_CMP_IRQ_MODE_IRQ_MODE_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMP_IRQ_MODE_IRQ_MODE_LEN                              RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMP_EIRQ_EN_ABWC0_EN_EIRQ (RW) */
#define RBA_REG_GTM_CMP_EIRQ_EN_ABWC0_EN_EIRQ_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMP_EIRQ_EN_ABWC0_EN_EIRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EIRQ_EN_ABWC1_EN_EIRQ (RW) */
#define RBA_REG_GTM_CMP_EIRQ_EN_ABWC1_EN_EIRQ_POS                          RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_CMP_EIRQ_EN_ABWC1_EN_EIRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EIRQ_EN_ABWC2_EN_EIRQ (RW) */
#define RBA_REG_GTM_CMP_EIRQ_EN_ABWC2_EN_EIRQ_POS                          RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_CMP_EIRQ_EN_ABWC2_EN_EIRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EIRQ_EN_ABWC3_EN_EIRQ (RW) */
#define RBA_REG_GTM_CMP_EIRQ_EN_ABWC3_EN_EIRQ_POS                          RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_CMP_EIRQ_EN_ABWC3_EN_EIRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EIRQ_EN_ABWC4_EN_EIRQ (RW) */
#define RBA_REG_GTM_CMP_EIRQ_EN_ABWC4_EN_EIRQ_POS                          RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_CMP_EIRQ_EN_ABWC4_EN_EIRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EIRQ_EN_ABWC5_EN_EIRQ (RW) */
#define RBA_REG_GTM_CMP_EIRQ_EN_ABWC5_EN_EIRQ_POS                          RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_CMP_EIRQ_EN_ABWC5_EN_EIRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EIRQ_EN_ABWC6_EN_EIRQ (RW) */
#define RBA_REG_GTM_CMP_EIRQ_EN_ABWC6_EN_EIRQ_POS                          RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_CMP_EIRQ_EN_ABWC6_EN_EIRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EIRQ_EN_ABWC7_EN_EIRQ (RW) */
#define RBA_REG_GTM_CMP_EIRQ_EN_ABWC7_EN_EIRQ_POS                          RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_CMP_EIRQ_EN_ABWC7_EN_EIRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EIRQ_EN_ABWC8_EN_EIRQ (RW) */
#define RBA_REG_GTM_CMP_EIRQ_EN_ABWC8_EN_EIRQ_POS                          RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_CMP_EIRQ_EN_ABWC8_EN_EIRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EIRQ_EN_ABWC9_EN_EIRQ (RW) */
#define RBA_REG_GTM_CMP_EIRQ_EN_ABWC9_EN_EIRQ_POS                          RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_CMP_EIRQ_EN_ABWC9_EN_EIRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EIRQ_EN_ABWC10_EN_EIRQ (RW) */
#define RBA_REG_GTM_CMP_EIRQ_EN_ABWC10_EN_EIRQ_POS                         RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_CMP_EIRQ_EN_ABWC10_EN_EIRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EIRQ_EN_ABWC11_EN_EIRQ (RW) */
#define RBA_REG_GTM_CMP_EIRQ_EN_ABWC11_EN_EIRQ_POS                         RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_CMP_EIRQ_EN_ABWC11_EN_EIRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EIRQ_EN_TBWC0_EN_EIRQ (RW) */
#define RBA_REG_GTM_CMP_EIRQ_EN_TBWC0_EN_EIRQ_POS                          RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_CMP_EIRQ_EN_TBWC0_EN_EIRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EIRQ_EN_TBWC1_EN_EIRQ (RW) */
#define RBA_REG_GTM_CMP_EIRQ_EN_TBWC1_EN_EIRQ_POS                          RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_CMP_EIRQ_EN_TBWC1_EN_EIRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EIRQ_EN_TBWC2_EN_EIRQ (RW) */
#define RBA_REG_GTM_CMP_EIRQ_EN_TBWC2_EN_EIRQ_POS                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_CMP_EIRQ_EN_TBWC2_EN_EIRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EIRQ_EN_TBWC3_EN_EIRQ (RW) */
#define RBA_REG_GTM_CMP_EIRQ_EN_TBWC3_EN_EIRQ_POS                          RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_CMP_EIRQ_EN_TBWC3_EN_EIRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EIRQ_EN_TBWC4_EN_EIRQ (RW) */
#define RBA_REG_GTM_CMP_EIRQ_EN_TBWC4_EN_EIRQ_POS                          RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_CMP_EIRQ_EN_TBWC4_EN_EIRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EIRQ_EN_TBWC5_EN_EIRQ (RW) */
#define RBA_REG_GTM_CMP_EIRQ_EN_TBWC5_EN_EIRQ_POS                          RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_CMP_EIRQ_EN_TBWC5_EN_EIRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EIRQ_EN_TBWC6_EN_EIRQ (RW) */
#define RBA_REG_GTM_CMP_EIRQ_EN_TBWC6_EN_EIRQ_POS                          RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_CMP_EIRQ_EN_TBWC6_EN_EIRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EIRQ_EN_TBWC7_EN_EIRQ (RW) */
#define RBA_REG_GTM_CMP_EIRQ_EN_TBWC7_EN_EIRQ_POS                          RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_CMP_EIRQ_EN_TBWC7_EN_EIRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EIRQ_EN_TBWC8_EN_EIRQ (RW) */
#define RBA_REG_GTM_CMP_EIRQ_EN_TBWC8_EN_EIRQ_POS                          RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_CMP_EIRQ_EN_TBWC8_EN_EIRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EIRQ_EN_TBWC9_EN_EIRQ (RW) */
#define RBA_REG_GTM_CMP_EIRQ_EN_TBWC9_EN_EIRQ_POS                          RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_CMP_EIRQ_EN_TBWC9_EN_EIRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EIRQ_EN_TBWC10_EN_EIRQ (RW) */
#define RBA_REG_GTM_CMP_EIRQ_EN_TBWC10_EN_EIRQ_POS                         RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_CMP_EIRQ_EN_TBWC10_EN_EIRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EIRQ_EN_TBWC11_EN_EIRQ (RW) */
#define RBA_REG_GTM_CMP_EIRQ_EN_TBWC11_EN_EIRQ_POS                         RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_CMP_EIRQ_EN_TBWC11_EN_EIRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_ACCESS_ADDR (RW) */
#define RBA_REG_GTM_ARU_ACCESS_ADDR_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_ACCESS_ADDR_LEN                                    RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_ARU_ACCESS_RREQ (RW) */
#define RBA_REG_GTM_ARU_ACCESS_RREQ_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ARU_ACCESS_RREQ_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_ACCESS_WREQ (RW) */
#define RBA_REG_GTM_ARU_ACCESS_WREQ_POS                                    RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ARU_ACCESS_WREQ_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_DATA_H_DATA (RW) */
#define RBA_REG_GTM_ARU_DATA_H_DATA_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DATA_H_DATA_LEN                                    RBA_REG_GTM_UL(29)

/* RBA_REG_GTM_ARU_DATA_L_DATA (RW) */
#define RBA_REG_GTM_ARU_DATA_L_DATA_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DATA_L_DATA_LEN                                    RBA_REG_GTM_UL(29)

/* RBA_REG_GTM_ARU_DBG_ACCESS0_ADDR (RW) */
#define RBA_REG_GTM_ARU_DBG_ACCESS0_ADDR_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DBG_ACCESS0_ADDR_LEN                               RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_ARU_DBG_DATA0_H_DATA (RW) */
#define RBA_REG_GTM_ARU_DBG_DATA0_H_DATA_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DBG_DATA0_H_DATA_LEN                               RBA_REG_GTM_UL(29)

/* RBA_REG_GTM_ARU_DBG_DATA0_L_DATA (RW) */
#define RBA_REG_GTM_ARU_DBG_DATA0_L_DATA_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DBG_DATA0_L_DATA_LEN                               RBA_REG_GTM_UL(29)

/* RBA_REG_GTM_ARU_DBG_ACCESS1_ADDR (RW) */
#define RBA_REG_GTM_ARU_DBG_ACCESS1_ADDR_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DBG_ACCESS1_ADDR_LEN                               RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_ARU_DBG_DATA1_H_DATA (RW) */
#define RBA_REG_GTM_ARU_DBG_DATA1_H_DATA_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DBG_DATA1_H_DATA_LEN                               RBA_REG_GTM_UL(29)

/* RBA_REG_GTM_ARU_DBG_DATA1_L_DATA (RW) */
#define RBA_REG_GTM_ARU_DBG_DATA1_L_DATA_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DBG_DATA1_L_DATA_LEN                               RBA_REG_GTM_UL(29)

/* RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA0 (RW) */
#define RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA0_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA0_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA1 (RW) */
#define RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA1_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA1_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_IRQ_NOTIFY_ACC_ACK (RW) */
#define RBA_REG_GTM_ARU_IRQ_NOTIFY_ACC_ACK_POS                             RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ARU_IRQ_NOTIFY_ACC_ACK_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_IRQ_EN_NEW_DATA0_IRQ_EN (RW) */
#define RBA_REG_GTM_ARU_IRQ_EN_NEW_DATA0_IRQ_EN_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_IRQ_EN_NEW_DATA0_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_IRQ_EN_NEW_DATA1_IRQ_EN (RW) */
#define RBA_REG_GTM_ARU_IRQ_EN_NEW_DATA1_IRQ_EN_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ARU_IRQ_EN_NEW_DATA1_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_IRQ_EN_ACC_ACK_IRQ_EN (RW) */
#define RBA_REG_GTM_ARU_IRQ_EN_ACC_ACK_IRQ_EN_POS                          RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ARU_IRQ_EN_ACC_ACK_IRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_NEW_DATA0 (RW) */
#define RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_NEW_DATA0_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_NEW_DATA0_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_NEW_DATA1 (RW) */
#define RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_NEW_DATA1_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_NEW_DATA1_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_ACC_ACK (RW) */
#define RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_ACC_ACK_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_ACC_ACK_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_IRQ_MODE_IRQ_MODE (RW) */
#define RBA_REG_GTM_ARU_IRQ_MODE_IRQ_MODE_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_IRQ_MODE_IRQ_MODE_LEN                              RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ARU_CADDR_END_CADDR_END (RW) */
#define RBA_REG_GTM_ARU_CADDR_END_CADDR_END_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_CADDR_END_CADDR_END_LEN                            RBA_REG_GTM_UL(7)

/* RBA_REG_GTM_ARU_CTRL_ARU_0_DYN_EN (RW) */
#define RBA_REG_GTM_ARU_CTRL_ARU_0_DYN_EN_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_CTRL_ARU_0_DYN_EN_LEN                              RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ARU_CTRL_ARU_1_DYN_EN (RW) */
#define RBA_REG_GTM_ARU_CTRL_ARU_1_DYN_EN_POS                              RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ARU_CTRL_ARU_1_DYN_EN_LEN                              RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ARU_DYN_CTRLx_DYN_ARU_UPDATE_EN (RW) */
#define RBA_REG_GTM_ARU_DYN_CTRLx_DYN_ARU_UPDATE_EN_POS                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DYN_CTRLx_DYN_ARU_UPDATE_EN_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_DYN_CTRLx_DYN_ROUTE_SWAP (RW) */
#define RBA_REG_GTM_ARU_DYN_CTRLx_DYN_ROUTE_SWAP_POS                       RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ARU_DYN_CTRLx_DYN_ROUTE_SWAP_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_DYN_ROUTE_LOWx_DYN_READ_ID0 (RW) */
#define RBA_REG_GTM_ARU_DYN_ROUTE_LOWx_DYN_READ_ID0_POS                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DYN_ROUTE_LOWx_DYN_READ_ID0_LEN                    RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_ARU_DYN_ROUTE_LOWx_DYN_READ_ID1 (RW) */
#define RBA_REG_GTM_ARU_DYN_ROUTE_LOWx_DYN_READ_ID1_POS                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ARU_DYN_ROUTE_LOWx_DYN_READ_ID1_LEN                    RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_ARU_DYN_ROUTE_LOWx_DYN_READ_ID2 (RW) */
#define RBA_REG_GTM_ARU_DYN_ROUTE_LOWx_DYN_READ_ID2_POS                    RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ARU_DYN_ROUTE_LOWx_DYN_READ_ID2_LEN                    RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_ARU_DYN_ROUTE_HIGHx_DYN_READ_ID3 (RW) */
#define RBA_REG_GTM_ARU_DYN_ROUTE_HIGHx_DYN_READ_ID3_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DYN_ROUTE_HIGHx_DYN_READ_ID3_LEN                   RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_ARU_DYN_ROUTE_HIGHx_DYN_READ_ID4 (RW) */
#define RBA_REG_GTM_ARU_DYN_ROUTE_HIGHx_DYN_READ_ID4_POS                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ARU_DYN_ROUTE_HIGHx_DYN_READ_ID4_LEN                   RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_ARU_DYN_ROUTE_HIGHx_DYN_READ_ID5 (RW) */
#define RBA_REG_GTM_ARU_DYN_ROUTE_HIGHx_DYN_READ_ID5_POS                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ARU_DYN_ROUTE_HIGHx_DYN_READ_ID5_LEN                   RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_ARU_DYN_ROUTE_HIGHx_DYN_CLK_WAIT (RW) */
#define RBA_REG_GTM_ARU_DYN_ROUTE_HIGHx_DYN_CLK_WAIT_POS                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ARU_DYN_ROUTE_HIGHx_DYN_CLK_WAIT_LEN                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ARU_DYN_ROUTE_SR_LOWx_DYN_READ_ID6 (RW) */
#define RBA_REG_GTM_ARU_DYN_ROUTE_SR_LOWx_DYN_READ_ID6_POS                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DYN_ROUTE_SR_LOWx_DYN_READ_ID6_LEN                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_ARU_DYN_ROUTE_SR_LOWx_DYN_READ_ID7 (RW) */
#define RBA_REG_GTM_ARU_DYN_ROUTE_SR_LOWx_DYN_READ_ID7_POS                 RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ARU_DYN_ROUTE_SR_LOWx_DYN_READ_ID7_LEN                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_ARU_DYN_ROUTE_SR_LOWx_DYN_READ_ID8 (RW) */
#define RBA_REG_GTM_ARU_DYN_ROUTE_SR_LOWx_DYN_READ_ID8_POS                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ARU_DYN_ROUTE_SR_LOWx_DYN_READ_ID8_LEN                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_ARU_DYN_ROUTE_SR_HIGHx_DYN_READ_ID9 (RW) */
#define RBA_REG_GTM_ARU_DYN_ROUTE_SR_HIGHx_DYN_READ_ID9_POS                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DYN_ROUTE_SR_HIGHx_DYN_READ_ID9_LEN                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_ARU_DYN_ROUTE_SR_HIGHx_DYN_READ_ID10 (RW) */
#define RBA_REG_GTM_ARU_DYN_ROUTE_SR_HIGHx_DYN_READ_ID10_POS               RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ARU_DYN_ROUTE_SR_HIGHx_DYN_READ_ID10_LEN               RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_ARU_DYN_ROUTE_SR_HIGHx_DYN_READ_ID11 (RW) */
#define RBA_REG_GTM_ARU_DYN_ROUTE_SR_HIGHx_DYN_READ_ID11_POS               RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ARU_DYN_ROUTE_SR_HIGHx_DYN_READ_ID11_LEN               RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_ARU_DYN_ROUTE_SR_HIGHx_DYN_CLK_WAIT (RW) */
#define RBA_REG_GTM_ARU_DYN_ROUTE_SR_HIGHx_DYN_CLK_WAIT_POS                RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ARU_DYN_ROUTE_SR_HIGHx_DYN_CLK_WAIT_LEN                RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ARU_DYN_ROUTE_SR_HIGHx_DYN_UPDATE_EN (RW) */
#define RBA_REG_GTM_ARU_DYN_ROUTE_SR_HIGHx_DYN_UPDATE_EN_POS               RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ARU_DYN_ROUTE_SR_HIGHx_DYN_UPDATE_EN_LEN               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_DYN_RDADDRx_DYN_ARU_RDADDR (RW) */
#define RBA_REG_GTM_ARU_DYN_RDADDRx_DYN_ARU_RDADDR_POS                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DYN_RDADDRx_DYN_ARU_RDADDR_LEN                     RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_ARU_CADDR_CADDR_0 (RW) */
#define RBA_REG_GTM_ARU_CADDR_CADDR_0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_CADDR_CADDR_0_LEN                                  RBA_REG_GTM_UL(7)

/* RBA_REG_GTM_ARU_CADDR_CADDR_1 (RW) */
#define RBA_REG_GTM_ARU_CADDR_CADDR_1_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ARU_CADDR_CADDR_1_LEN                                  RBA_REG_GTM_UL(7)

/* RBA_REG_GTM_CMU_CLK_EN_EN_CLK0 (RW) */
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK0_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK0_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_CLK_EN_EN_CLK1 (RW) */
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK1_POS                                 RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK1_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_CLK_EN_EN_CLK2 (RW) */
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK2_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK2_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_CLK_EN_EN_CLK3 (RW) */
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK3_POS                                 RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK3_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_CLK_EN_EN_CLK4 (RW) */
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK4_POS                                 RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK4_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_CLK_EN_EN_CLK5 (RW) */
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK5_POS                                 RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK5_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_CLK_EN_EN_CLK6 (RW) */
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK6_POS                                 RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK6_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_CLK_EN_EN_CLK7 (RW) */
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK7_POS                                 RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK7_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_CLK_EN_EN_ECLK0 (RW) */
#define RBA_REG_GTM_CMU_CLK_EN_EN_ECLK0_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_CMU_CLK_EN_EN_ECLK0_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_CLK_EN_EN_ECLK1 (RW) */
#define RBA_REG_GTM_CMU_CLK_EN_EN_ECLK1_POS                                RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_CMU_CLK_EN_EN_ECLK1_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_CLK_EN_EN_ECLK2 (RW) */
#define RBA_REG_GTM_CMU_CLK_EN_EN_ECLK2_POS                                RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_CMU_CLK_EN_EN_ECLK2_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_CLK_EN_EN_FXCLK (RW) */
#define RBA_REG_GTM_CMU_CLK_EN_EN_FXCLK_POS                                RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_CMU_CLK_EN_EN_FXCLK_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_GCLK_NUM_GCLK_NUM (RW) */
#define RBA_REG_GTM_CMU_GCLK_NUM_GCLK_NUM_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_GCLK_NUM_GCLK_NUM_LEN                              RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_GCLK_DEN_GCLK_DEN (RW) */
#define RBA_REG_GTM_CMU_GCLK_DEN_GCLK_DEN_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_GCLK_DEN_GCLK_DEN_LEN                              RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_CLK_0_CTRL_CLK_CNT (RW) */
#define RBA_REG_GTM_CMU_CLK_0_CTRL_CLK_CNT_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_CLK_0_CTRL_CLK_CNT_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_CLK_1_CTRL_CLK_CNT (RW) */
#define RBA_REG_GTM_CMU_CLK_1_CTRL_CLK_CNT_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_CLK_1_CTRL_CLK_CNT_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_CLK_2_CTRL_CLK_CNT (RW) */
#define RBA_REG_GTM_CMU_CLK_2_CTRL_CLK_CNT_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_CLK_2_CTRL_CLK_CNT_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_CLK_3_CTRL_CLK_CNT (RW) */
#define RBA_REG_GTM_CMU_CLK_3_CTRL_CLK_CNT_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_CLK_3_CTRL_CLK_CNT_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_CLK_4_CTRL_CLK_CNT (RW) */
#define RBA_REG_GTM_CMU_CLK_4_CTRL_CLK_CNT_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_CLK_4_CTRL_CLK_CNT_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_CLK_5_CTRL_CLK_CNT (RW) */
#define RBA_REG_GTM_CMU_CLK_5_CTRL_CLK_CNT_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_CLK_5_CTRL_CLK_CNT_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_CLK_6_CTRL_CLK_CNT (RW) */
#define RBA_REG_GTM_CMU_CLK_6_CTRL_CLK_CNT_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_CLK_6_CTRL_CLK_CNT_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_CLK_6_CTRL_CLK6_SEL (RW) */
#define RBA_REG_GTM_CMU_CLK_6_CTRL_CLK6_SEL_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_CMU_CLK_6_CTRL_CLK6_SEL_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMU_CLK_7_CTRL_CLK_CNT (RW) */
#define RBA_REG_GTM_CMU_CLK_7_CTRL_CLK_CNT_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_CLK_7_CTRL_CLK_CNT_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_CLK_7_CTRL_CLK7_SEL (RW) */
#define RBA_REG_GTM_CMU_CLK_7_CTRL_CLK7_SEL_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_CMU_CLK_7_CTRL_CLK7_SEL_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMU_ECLK_0_NUM_ECLK_NUM (RW) */
#define RBA_REG_GTM_CMU_ECLK_0_NUM_ECLK_NUM_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_ECLK_0_NUM_ECLK_NUM_LEN                            RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_ECLK_0_DEN_ECLK_DEN (RW) */
#define RBA_REG_GTM_CMU_ECLK_0_DEN_ECLK_DEN_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_ECLK_0_DEN_ECLK_DEN_LEN                            RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_ECLK_1_NUM_ECLK_NUM (RW) */
#define RBA_REG_GTM_CMU_ECLK_1_NUM_ECLK_NUM_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_ECLK_1_NUM_ECLK_NUM_LEN                            RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_ECLK_1_DEN_ECLK_DEN (RW) */
#define RBA_REG_GTM_CMU_ECLK_1_DEN_ECLK_DEN_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_ECLK_1_DEN_ECLK_DEN_LEN                            RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_ECLK_2_NUM_ECLK_NUM (RW) */
#define RBA_REG_GTM_CMU_ECLK_2_NUM_ECLK_NUM_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_ECLK_2_NUM_ECLK_NUM_LEN                            RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_ECLK_2_DEN_ECLK_DEN (RW) */
#define RBA_REG_GTM_CMU_ECLK_2_DEN_ECLK_DEN_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_ECLK_2_DEN_ECLK_DEN_LEN                            RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_FXCLK_CTRL_FXCLK_SEL (RW) */
#define RBA_REG_GTM_CMU_FXCLK_CTRL_FXCLK_SEL_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_FXCLK_CTRL_FXCLK_SEL_LEN                           RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_CMU_GLB_CTRL_ARU_ADDR_RSTGLB (RW) */
#define RBA_REG_GTM_CMU_GLB_CTRL_ARU_ADDR_RSTGLB_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_GLB_CTRL_ARU_ADDR_RSTGLB_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_ADDR_ADDR (RW) */
#define RBA_REG_GTM_BRC_SRCx_ADDR_ADDR_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRC_SRCx_ADDR_ADDR_LEN                                 RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_BRC_SRCx_ADDR_BRC_MODE (RW) */
#define RBA_REG_GTM_BRC_SRCx_ADDR_BRC_MODE_POS                             RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_BRC_SRCx_ADDR_BRC_MODE_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST0 (RW) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST0_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST1 (RW) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST1_POS                             RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST1_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST2 (RW) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST2_POS                             RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST2_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST3 (RW) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST3_POS                             RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST3_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST4 (RW) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST4_POS                             RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST4_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST5 (RW) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST5_POS                             RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST5_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST6 (RW) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST6_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST6_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST7 (RW) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST7_POS                             RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST7_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST8 (RW) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST8_POS                             RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST8_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST9 (RW) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST9_POS                             RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST9_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST10 (RW) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST10_POS                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST10_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST11 (RW) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST11_POS                            RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST11_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST12 (RW) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST12_POS                            RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST12_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST13 (RW) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST13_POS                            RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST13_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST14 (RW) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST14_POS                            RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST14_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST15 (RW) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST15_POS                            RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST15_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST16 (RW) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST16_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST16_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST17 (RW) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST17_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST17_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST18 (RW) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST18_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST18_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST19 (RW) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST19_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST19_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST20 (RW) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST20_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST20_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST21 (RW) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST21_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST21_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_TRASHBIN (RW) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_TRASHBIN_POS                          RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_TRASHBIN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_NOTIFY_DEST_ERR (RW) */
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DEST_ERR_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DEST_ERR_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_NOTIFY_DIDx (RW) */
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DIDx_POS                                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DIDx_LEN                                RBA_REG_GTM_UL(12)

/* RBA_REG_GTM_BRC_IRQ_EN_DEST_ERR_IRQ_EN (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DEST_ERR_IRQ_EN_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRC_IRQ_EN_DEST_ERR_IRQ_EN_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN0 (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN0_POS                             RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN1 (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN1_POS                             RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN1_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN2 (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN2_POS                             RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN2_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN3 (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN3_POS                             RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN3_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN4 (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN4_POS                             RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN4_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN5 (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN5_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN5_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN6 (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN6_POS                             RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN6_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN7 (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN7_POS                             RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN7_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN8 (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN8_POS                             RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN8_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN9 (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN9_POS                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN9_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN10 (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN10_POS                            RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN10_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN11 (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN11_POS                            RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_EN11_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DEST_ERR (RW) */
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DEST_ERR_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DEST_ERR_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DIDx (RW) */
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DIDx_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DIDx_LEN                           RBA_REG_GTM_UL(12)

/* RBA_REG_GTM_BRC_IRQ_MODE_IRQ_MODE (RW) */
#define RBA_REG_GTM_BRC_IRQ_MODE_IRQ_MODE_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRC_IRQ_MODE_IRQ_MODE_LEN                              RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_BRC_RST_RST (RW) */
#define RBA_REG_GTM_BRC_RST_RST_POS                                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRC_RST_RST_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DEST_ERR_EIRQ_EN (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DEST_ERR_EIRQ_EN_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRC_EIRQ_EN_DEST_ERR_EIRQ_EN_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN0 (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN0_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN0_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN1 (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN1_POS                           RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN1_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN2 (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN2_POS                           RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN2_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN3 (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN3_POS                           RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN3_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN4 (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN4_POS                           RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN4_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN5 (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN5_POS                           RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN5_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN6 (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN6_POS                           RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN6_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN7 (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN7_POS                           RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN7_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN8 (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN8_POS                           RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN8_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN9 (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN9_POS                           RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN9_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN10 (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN10_POS                          RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN10_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN11 (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN11_POS                          RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_EN11_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_ARU_NEW_DATA0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_ARU_NEW_DATA0_IRQ_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_0_ARU_NEW_DATA0_IRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_ARU_NEW_DATA1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_ARU_NEW_DATA1_IRQ_POS                       RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_0_ARU_NEW_DATA1_IRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_ARU_ACC_ACK_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_ARU_ACC_ACK_IRQ_POS                         RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_0_ARU_ACC_ACK_IRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_BRC_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_BRC_IRQ_POS                                 RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_0_BRC_IRQ_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_AEI_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_AEI_IRQ_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_0_AEI_IRQ_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_CMP_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_CMP_IRQ_POS                                 RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_0_CMP_IRQ_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_SPE0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_SPE0_IRQ_POS                                RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_0_SPE0_IRQ_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_SPE1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_SPE1_IRQ_POS                                RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_0_SPE1_IRQ_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_SPE2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_SPE2_IRQ_POS                                RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_0_SPE2_IRQ_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_SPE3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_SPE3_IRQ_POS                                RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_0_SPE3_IRQ_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH0_IRQ_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH1_IRQ_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH2_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH3_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH4_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH5_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH6_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH7_IRQ_POS                            RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM1_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH0_IRQ_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM1_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH1_IRQ_POS                            RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM1_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH2_IRQ_POS                            RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM1_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH3_IRQ_POS                            RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM1_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH4_IRQ_POS                            RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM1_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH5_IRQ_POS                            RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM1_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH6_IRQ_POS                            RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM1_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH7_IRQ_POS                            RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_DCG_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_DCG_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_DCG_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_EDI_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_EDI_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_EDI_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TIN_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TIN_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TIN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TAX_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TAX_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TAX_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_SIS_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SIS_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SIS_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TIS_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TIS_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TIS_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_MSI_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_MSI_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_MSI_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_MTI_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_MTI_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_MTI_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_SAS_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SAS_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SAS_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TAS_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TAS_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TAS_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_PWI_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_PWI_IRQ_POS                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_PWI_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_W2I_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_W2I_IRQ_POS                            RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_W2I_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_W1I_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_W1I_IRQ_POS                            RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_W1I_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_GLI_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_GLI_IRQ_POS                            RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_GLI_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_LLI_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_LLI_IRQ_POS                            RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_LLI_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_EI_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_EI_IRQ_POS                             RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_EI_IRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_GL2I_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_GL2I_IRQ_POS                           RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_GL2I_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_LL2I_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_LL2I_IRQ_POS                           RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_LL2I_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE0_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE1_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE2_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE3_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE4_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_CDIT_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_CDIT_IRQ_POS                           RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_CDIT_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_CDIS_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_CDIS_IRQ_POS                           RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_CDIS_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TORI_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TORI_IRQ_POS                           RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TORI_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_SORI_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SORI_IRQ_POS                           RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SORI_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH0_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH1_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH2_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH3_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH4_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH5_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH6_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH7_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH0_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH1_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH2_IRQ_POS                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH3_IRQ_POS                            RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH4_IRQ_POS                            RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH5_IRQ_POS                            RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH6_IRQ_POS                            RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH7_IRQ_POS                            RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH0_IRQ_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH1_IRQ_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH2_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH3_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH4_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH5_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH6_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH7_IRQ_POS                            RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH0_IRQ_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH1_IRQ_POS                            RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH2_IRQ_POS                            RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH3_IRQ_POS                            RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH4_IRQ_POS                            RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH5_IRQ_POS                            RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH6_IRQ_POS                            RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH7_IRQ_POS                            RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM4_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH0_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM4_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH1_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM4_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH2_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM4_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH3_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM4_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH4_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM4_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH5_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM4_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH6_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM4_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH7_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM5_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH0_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM5_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH1_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM5_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH2_IRQ_POS                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM5_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH3_IRQ_POS                            RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM5_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH4_IRQ_POS                            RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM5_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH5_IRQ_POS                            RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM5_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH6_IRQ_POS                            RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM5_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH7_IRQ_POS                            RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM6_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM6_CH0_IRQ_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_3_TIM6_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM6_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM6_CH1_IRQ_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_3_TIM6_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM6_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM6_CH2_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_3_TIM6_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM6_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM6_CH3_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_3_TIM6_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM6_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM6_CH4_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_3_TIM6_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM6_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM6_CH5_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_3_TIM6_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM6_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM6_CH6_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_3_TIM6_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM6_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM6_CH7_IRQ_POS                            RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_3_TIM6_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH0_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH1_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH2_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH3_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH4_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH5_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH6_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH7_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH0_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH1_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH2_IRQ_POS                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH3_IRQ_POS                            RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH4_IRQ_POS                            RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH5_IRQ_POS                            RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH6_IRQ_POS                            RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH7_IRQ_POS                            RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH0_IRQ_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH1_IRQ_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH2_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH3_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH4_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH5_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH6_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH7_IRQ_POS                            RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH0_IRQ_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH1_IRQ_POS                            RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH2_IRQ_POS                            RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH3_IRQ_POS                            RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH4_IRQ_POS                            RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH5_IRQ_POS                            RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH6_IRQ_POS                            RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH7_IRQ_POS                            RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS4_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH0_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS4_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH1_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS4_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH2_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS4_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH3_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS4_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH4_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS4_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH5_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS4_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH6_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS4_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH7_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS5_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH0_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS5_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH1_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS5_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH2_IRQ_POS                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS5_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH3_IRQ_POS                            RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS5_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH4_IRQ_POS                            RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS5_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH5_IRQ_POS                            RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS5_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH6_IRQ_POS                            RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS5_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH7_IRQ_POS                            RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS6_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS6_CH0_IRQ_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_5_MCS6_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS6_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS6_CH1_IRQ_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_5_MCS6_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS6_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS6_CH2_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_5_MCS6_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS6_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS6_CH3_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_5_MCS6_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS6_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS6_CH4_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_5_MCS6_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS6_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS6_CH5_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_5_MCS6_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS6_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS6_CH6_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_5_MCS6_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS6_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS6_CH7_IRQ_POS                            RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_5_MCS6_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH0_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH1_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH2_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH3_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH4_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH5_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH6_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH7_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH8_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH8_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH8_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH9_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH9_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH9_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH10_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH10_IRQ_POS                           RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH10_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH11_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH11_IRQ_POS                           RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH11_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH12_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH12_IRQ_POS                           RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH12_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH13_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH13_IRQ_POS                           RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH13_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH14_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH14_IRQ_POS                           RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH14_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH15_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH15_IRQ_POS                           RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH15_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH0_IRQ_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH1_IRQ_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH2_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH3_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH4_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH5_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH6_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH7_IRQ_POS                            RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH8_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH8_IRQ_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH8_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH9_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH9_IRQ_POS                            RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH9_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH10_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH10_IRQ_POS                           RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH10_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH11_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH11_IRQ_POS                           RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH11_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH12_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH12_IRQ_POS                           RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH12_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH13_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH13_IRQ_POS                           RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH13_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH14_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH14_IRQ_POS                           RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH14_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH15_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH15_IRQ_POS                           RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH15_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH0_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH1_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH2_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH3_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH4_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH5_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH6_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH7_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH8_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH8_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH8_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH9_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH9_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH9_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH10_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH10_IRQ_POS                           RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH10_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH11_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH11_IRQ_POS                           RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH11_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH12_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH12_IRQ_POS                           RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH12_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH13_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH13_IRQ_POS                           RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH13_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH14_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH14_IRQ_POS                           RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH14_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH15_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH15_IRQ_POS                           RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH15_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH0_IRQ_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH1_IRQ_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH2_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH3_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH4_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH5_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH6_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH7_IRQ_POS                            RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH8_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH8_IRQ_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH8_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH9_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH9_IRQ_POS                            RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH9_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH10_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH10_IRQ_POS                           RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH10_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH11_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH11_IRQ_POS                           RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH11_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH12_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH12_IRQ_POS                           RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH12_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH13_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH13_IRQ_POS                           RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH13_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH14_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH14_IRQ_POS                           RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH14_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH15_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH15_IRQ_POS                           RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH15_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH0_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH1_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH2_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH3_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH4_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH5_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH6_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH7_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH8_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH8_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH8_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH9_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH9_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH9_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH10_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH10_IRQ_POS                           RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH10_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH11_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH11_IRQ_POS                           RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH11_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH12_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH12_IRQ_POS                           RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH12_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH13_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH13_IRQ_POS                           RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH13_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH14_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH14_IRQ_POS                           RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH14_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH15_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH15_IRQ_POS                           RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH15_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH0_IRQ_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH1_IRQ_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH2_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH3_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH4_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH5_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH6_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH7_IRQ_POS                            RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH8_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH8_IRQ_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH8_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH9_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH9_IRQ_POS                            RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH9_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH10_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH10_IRQ_POS                           RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH10_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH11_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH11_IRQ_POS                           RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH11_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH12_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH12_IRQ_POS                           RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH12_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH13_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH13_IRQ_POS                           RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH13_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH14_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH14_IRQ_POS                           RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH14_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH15_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH15_IRQ_POS                           RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH15_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH0_IRQ_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH0_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH1_IRQ_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH1_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH2_IRQ_POS                           RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH2_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH3_IRQ_POS                           RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH3_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH4_IRQ_POS                           RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH4_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH5_IRQ_POS                           RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH5_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH6_IRQ_POS                           RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH6_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH7_IRQ_POS                           RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH7_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH0_IRQ_POS                           RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH0_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH1_IRQ_POS                           RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH1_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH2_IRQ_POS                           RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH2_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH3_IRQ_POS                           RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH3_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH4_IRQ_POS                           RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH4_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH5_IRQ_POS                           RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH5_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH6_IRQ_POS                           RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH6_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH7_IRQ_POS                           RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH7_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH0_IRQ_POS                           RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH0_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH1_IRQ_POS                           RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH1_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH2_IRQ_POS                           RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH2_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH3_IRQ_POS                           RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH3_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH4_IRQ_POS                           RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH4_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH5_IRQ_POS                           RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH5_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH6_IRQ_POS                           RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH6_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH7_IRQ_POS                           RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH7_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH0_IRQ_POS                           RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH0_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH1_IRQ_POS                           RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH1_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH2_IRQ_POS                           RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH2_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH3_IRQ_POS                           RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH3_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH4_IRQ_POS                           RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH4_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH5_IRQ_POS                           RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH5_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH6_IRQ_POS                           RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH6_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH7_IRQ_POS                           RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH7_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH0_IRQ_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH0_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH1_IRQ_POS                          RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH1_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH2_IRQ_POS                          RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH2_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH3_IRQ_POS                          RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH3_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH4_IRQ_POS                          RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH4_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH5_IRQ_POS                          RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH5_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH6_IRQ_POS                          RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH6_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH7_IRQ_POS                          RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH7_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH0_IRQ_POS                          RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH0_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH1_IRQ_POS                          RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH1_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH2_IRQ_POS                          RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH2_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH3_IRQ_POS                          RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH3_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH4_IRQ_POS                          RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH4_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH5_IRQ_POS                          RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH5_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH6_IRQ_POS                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH6_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH7_IRQ_POS                          RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH7_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH0_IRQ_POS                          RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH0_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH1_IRQ_POS                          RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH1_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH2_IRQ_POS                          RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH2_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH3_IRQ_POS                          RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH3_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH4_IRQ_POS                          RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH4_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH5_IRQ_POS                          RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH5_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH6_IRQ_POS                          RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH6_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH7_IRQ_POS                          RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH7_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH0_IRQ_POS                          RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH0_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH1_IRQ_POS                          RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH1_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH2_IRQ_POS                          RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH2_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH3_IRQ_POS                          RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH3_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH4_IRQ_POS                          RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH4_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH5_IRQ_POS                          RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH5_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH6_IRQ_POS                          RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH6_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH7_IRQ_POS                          RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH7_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH0_IRQ_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH0_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH1_IRQ_POS                          RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH1_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH2_IRQ_POS                          RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH2_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH3_IRQ_POS                          RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH3_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH4_IRQ_POS                          RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH4_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH5_IRQ_POS                          RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH5_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH6_IRQ_POS                          RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH6_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH7_IRQ_POS                          RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH7_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM9_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM9_CH0_IRQ_POS                          RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM9_CH0_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM9_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM9_CH1_IRQ_POS                          RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM9_CH1_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM9_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM9_CH2_IRQ_POS                          RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM9_CH2_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM9_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM9_CH3_IRQ_POS                          RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM9_CH3_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM9_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM9_CH4_IRQ_POS                          RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM9_CH4_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM9_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM9_CH5_IRQ_POS                          RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM9_CH5_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM9_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM9_CH6_IRQ_POS                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM9_CH6_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM9_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM9_CH7_IRQ_POS                          RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM9_CH7_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM10_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM10_CH0_IRQ_POS                         RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM10_CH0_IRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM10_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM10_CH1_IRQ_POS                         RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM10_CH1_IRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM10_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM10_CH2_IRQ_POS                         RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM10_CH2_IRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM10_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM10_CH3_IRQ_POS                         RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM10_CH3_IRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM10_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM10_CH4_IRQ_POS                         RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM10_CH4_IRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM10_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM10_CH5_IRQ_POS                         RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM10_CH5_IRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM10_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM10_CH6_IRQ_POS                         RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM10_CH6_IRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM10_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM10_CH7_IRQ_POS                         RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM10_CH7_IRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM11_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM11_CH0_IRQ_POS                         RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM11_CH0_IRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM11_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM11_CH1_IRQ_POS                         RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM11_CH1_IRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM11_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM11_CH2_IRQ_POS                         RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM11_CH2_IRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM11_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM11_CH3_IRQ_POS                         RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM11_CH3_IRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM11_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM11_CH4_IRQ_POS                         RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM11_CH4_IRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM11_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM11_CH5_IRQ_POS                         RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM11_CH5_IRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM11_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM11_CH6_IRQ_POS                         RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM11_CH6_IRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM11_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM11_CH7_IRQ_POS                         RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM11_CH7_IRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_GTM_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MEI_GTM_EIRQ_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_MEI_GTM_EIRQ_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_BRC_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MEI_BRC_EIRQ_POS                              RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_MEI_BRC_EIRQ_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_FIFO0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MEI_FIFO0_EIRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_MEI_FIFO0_EIRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_FIFO1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MEI_FIFO1_EIRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_MEI_FIFO1_EIRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_TIM0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM0_EIRQ_POS                             RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM0_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_TIM1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM1_EIRQ_POS                             RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM1_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_TIM2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM2_EIRQ_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM2_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_TIM3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM3_EIRQ_POS                             RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM3_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_TIM4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM4_EIRQ_POS                             RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM4_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_TIM5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM5_EIRQ_POS                             RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM5_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_TIM6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM6_EIRQ_POS                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM6_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_MCS0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS0_EIRQ_POS                             RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS0_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_MCS1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS1_EIRQ_POS                             RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS1_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_MCS2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS2_EIRQ_POS                             RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS2_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_MCS3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS3_EIRQ_POS                             RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS3_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_MCS4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS4_EIRQ_POS                             RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS4_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_MCS5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS5_EIRQ_POS                             RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS5_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_MCS6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS6_EIRQ_POS                             RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS6_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_SPE0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MEI_SPE0_EIRQ_POS                             RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_MEI_SPE0_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_SPE1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MEI_SPE1_EIRQ_POS                             RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_MEI_SPE1_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_SPE2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MEI_SPE2_EIRQ_POS                             RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_MEI_SPE2_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_SPE3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MEI_SPE3_EIRQ_POS                             RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_MEI_SPE3_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_CMP_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MEI_CMP_EIRQ_POS                              RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_MEI_CMP_EIRQ_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_DPLL_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MEI_DPLL_EIRQ_POS                             RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_MEI_DPLL_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH0_EIRQ_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH0_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH1_EIRQ_POS                       RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH1_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH2_EIRQ_POS                       RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH2_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH3_EIRQ_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH3_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH4_EIRQ_POS                       RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH4_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH5_EIRQ_POS                       RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH5_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH6_EIRQ_POS                       RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH6_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH7_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH7_EIRQ_POS                       RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH7_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH0_EIRQ_POS                       RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH0_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH1_EIRQ_POS                       RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH1_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH2_EIRQ_POS                       RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH2_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH3_EIRQ_POS                       RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH3_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH4_EIRQ_POS                       RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH4_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH5_EIRQ_POS                       RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH5_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH6_EIRQ_POS                       RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH6_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH7_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH7_EIRQ_POS                       RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH7_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH0_EIRQ_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH1_EIRQ_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH2_EIRQ_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH3_EIRQ_POS                        RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH4_EIRQ_POS                        RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH5_EIRQ_POS                        RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH6_EIRQ_POS                        RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH7_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH7_EIRQ_POS                        RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH0_EIRQ_POS                        RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH1_EIRQ_POS                        RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH2_EIRQ_POS                        RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH3_EIRQ_POS                        RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH4_EIRQ_POS                        RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH5_EIRQ_POS                        RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH6_EIRQ_POS                        RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH7_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH7_EIRQ_POS                        RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH0_EIRQ_POS                        RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH1_EIRQ_POS                        RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH2_EIRQ_POS                        RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH3_EIRQ_POS                        RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH4_EIRQ_POS                        RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH5_EIRQ_POS                        RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH6_EIRQ_POS                        RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH7_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH7_EIRQ_POS                        RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH0_EIRQ_POS                        RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH1_EIRQ_POS                        RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH2_EIRQ_POS                        RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH3_EIRQ_POS                        RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH4_EIRQ_POS                        RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH5_EIRQ_POS                        RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH6_EIRQ_POS                        RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH7_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH7_EIRQ_POS                        RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH0_EIRQ_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH1_EIRQ_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH2_EIRQ_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH3_EIRQ_POS                        RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH4_EIRQ_POS                        RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH5_EIRQ_POS                        RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH6_EIRQ_POS                        RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH7_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH7_EIRQ_POS                        RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH0_EIRQ_POS                        RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH1_EIRQ_POS                        RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH2_EIRQ_POS                        RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH3_EIRQ_POS                        RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH4_EIRQ_POS                        RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH5_EIRQ_POS                        RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH6_EIRQ_POS                        RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH7_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH7_EIRQ_POS                        RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM6_CH0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM6_CH0_EIRQ_POS                        RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM6_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM6_CH1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM6_CH1_EIRQ_POS                        RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM6_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM6_CH2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM6_CH2_EIRQ_POS                        RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM6_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM6_CH3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM6_CH3_EIRQ_POS                        RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM6_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM6_CH4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM6_CH4_EIRQ_POS                        RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM6_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM6_CH5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM6_CH5_EIRQ_POS                        RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM6_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM6_CH6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM6_CH6_EIRQ_POS                        RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM6_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM6_CH7_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM6_CH7_EIRQ_POS                        RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM6_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH0_EIRQ_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH1_EIRQ_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH2_EIRQ_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH3_EIRQ_POS                        RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH4_EIRQ_POS                        RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH5_EIRQ_POS                        RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH6_EIRQ_POS                        RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH7_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH7_EIRQ_POS                        RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH0_EIRQ_POS                        RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH1_EIRQ_POS                        RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH2_EIRQ_POS                        RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH3_EIRQ_POS                        RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH4_EIRQ_POS                        RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH5_EIRQ_POS                        RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH6_EIRQ_POS                        RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH7_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH7_EIRQ_POS                        RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH0_EIRQ_POS                        RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH1_EIRQ_POS                        RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH2_EIRQ_POS                        RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH3_EIRQ_POS                        RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH4_EIRQ_POS                        RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH5_EIRQ_POS                        RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH6_EIRQ_POS                        RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH7_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH7_EIRQ_POS                        RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH0_EIRQ_POS                        RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH1_EIRQ_POS                        RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH2_EIRQ_POS                        RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH3_EIRQ_POS                        RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH4_EIRQ_POS                        RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH5_EIRQ_POS                        RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH6_EIRQ_POS                        RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH7_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH7_EIRQ_POS                        RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH0_EIRQ_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH1_EIRQ_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH2_EIRQ_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH3_EIRQ_POS                        RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH4_EIRQ_POS                        RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH5_EIRQ_POS                        RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH6_EIRQ_POS                        RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH7_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH7_EIRQ_POS                        RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH0_EIRQ_POS                        RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH1_EIRQ_POS                        RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH2_EIRQ_POS                        RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH3_EIRQ_POS                        RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH4_EIRQ_POS                        RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH5_EIRQ_POS                        RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH6_EIRQ_POS                        RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH7_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH7_EIRQ_POS                        RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH0_EIRQ_POS                        RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH1_EIRQ_POS                        RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH2_EIRQ_POS                        RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH3_EIRQ_POS                        RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH4_EIRQ_POS                        RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH5_EIRQ_POS                        RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH6_EIRQ_POS                        RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH7_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH7_EIRQ_POS                        RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH0_IRQ_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH0_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH1_IRQ_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH1_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH2_IRQ_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH2_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH3_IRQ_POS                      RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH3_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH4_IRQ_POS                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH4_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH5_IRQ_POS                      RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH5_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH6_IRQ_POS                      RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH6_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH7_IRQ_POS                      RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH7_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH8_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH8_IRQ_POS                      RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH8_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH9_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH9_IRQ_POS                      RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH9_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH10_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH10_IRQ_POS                     RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH10_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH11_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH11_IRQ_POS                     RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH11_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH12_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH12_IRQ_POS                     RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH12_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH13_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH13_IRQ_POS                     RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH13_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH14_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH14_IRQ_POS                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH14_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH15_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH15_IRQ_POS                     RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH15_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH16_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH16_IRQ_POS                     RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH16_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH17_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH17_IRQ_POS                     RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH17_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH18_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH18_IRQ_POS                     RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH18_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH19_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH19_IRQ_POS                     RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH19_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH20_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH20_IRQ_POS                     RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH20_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH21_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH21_IRQ_POS                     RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH21_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH22_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH22_IRQ_POS                     RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH22_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH23_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH23_IRQ_POS                     RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH23_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH24_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH24_IRQ_POS                     RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH24_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH25_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH25_IRQ_POS                     RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH25_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH26_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH26_IRQ_POS                     RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH26_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH27_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH27_IRQ_POS                     RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH27_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH28_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH28_IRQ_POS                     RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH28_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH29_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH29_IRQ_POS                     RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH29_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH30_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH30_IRQ_POS                     RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH30_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH31_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH31_IRQ_POS                     RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CI_MCS0_CH31_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH0_IRQ_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH0_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH1_IRQ_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH1_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH2_IRQ_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH2_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH3_IRQ_POS                      RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH3_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH4_IRQ_POS                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH4_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH5_IRQ_POS                      RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH5_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH6_IRQ_POS                      RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH6_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH7_IRQ_POS                      RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH7_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH8_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH8_IRQ_POS                      RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH8_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH9_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH9_IRQ_POS                      RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH9_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH10_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH10_IRQ_POS                     RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH10_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH11_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH11_IRQ_POS                     RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH11_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH12_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH12_IRQ_POS                     RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH12_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH13_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH13_IRQ_POS                     RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH13_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH14_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH14_IRQ_POS                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH14_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH15_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH15_IRQ_POS                     RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH15_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH16_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH16_IRQ_POS                     RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH16_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH17_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH17_IRQ_POS                     RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH17_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH18_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH18_IRQ_POS                     RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH18_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH19_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH19_IRQ_POS                     RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH19_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH20_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH20_IRQ_POS                     RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH20_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH21_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH21_IRQ_POS                     RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH21_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH22_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH22_IRQ_POS                     RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH22_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH23_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH23_IRQ_POS                     RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH23_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH24_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH24_IRQ_POS                     RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH24_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH25_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH25_IRQ_POS                     RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH25_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH26_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH26_IRQ_POS                     RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH26_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH27_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH27_IRQ_POS                     RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH27_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH28_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH28_IRQ_POS                     RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH28_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH29_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH29_IRQ_POS                     RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH29_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH30_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH30_IRQ_POS                     RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH30_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH31_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH31_IRQ_POS                     RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CI_MCS1_CH31_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH0_IRQ_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH0_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH1_IRQ_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH1_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH2_IRQ_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH2_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH3_IRQ_POS                      RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH3_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH4_IRQ_POS                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH4_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH5_IRQ_POS                      RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH5_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH6_IRQ_POS                      RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH6_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH7_IRQ_POS                      RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH7_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH8_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH8_IRQ_POS                      RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH8_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH9_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH9_IRQ_POS                      RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH9_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH10_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH10_IRQ_POS                     RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH10_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH11_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH11_IRQ_POS                     RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH11_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH12_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH12_IRQ_POS                     RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH12_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH13_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH13_IRQ_POS                     RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH13_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH14_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH14_IRQ_POS                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH14_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH15_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH15_IRQ_POS                     RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH15_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH16_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH16_IRQ_POS                     RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH16_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH17_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH17_IRQ_POS                     RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH17_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH18_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH18_IRQ_POS                     RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH18_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH19_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH19_IRQ_POS                     RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH19_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH20_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH20_IRQ_POS                     RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH20_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH21_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH21_IRQ_POS                     RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH21_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH22_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH22_IRQ_POS                     RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH22_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH23_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH23_IRQ_POS                     RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH23_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH24_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH24_IRQ_POS                     RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH24_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH25_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH25_IRQ_POS                     RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH25_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH26_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH26_IRQ_POS                     RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH26_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH27_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH27_IRQ_POS                     RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH27_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH28_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH28_IRQ_POS                     RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH28_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH29_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH29_IRQ_POS                     RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH29_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH30_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH30_IRQ_POS                     RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH30_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH31_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH31_IRQ_POS                     RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CI_MCS2_CH31_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH0_IRQ_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH0_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH1_IRQ_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH1_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH2_IRQ_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH2_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH3_IRQ_POS                      RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH3_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH4_IRQ_POS                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH4_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH5_IRQ_POS                      RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH5_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH6_IRQ_POS                      RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH6_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH7_IRQ_POS                      RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH7_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH8_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH8_IRQ_POS                      RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH8_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH9_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH9_IRQ_POS                      RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH9_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH10_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH10_IRQ_POS                     RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH10_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH11_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH11_IRQ_POS                     RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH11_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH12_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH12_IRQ_POS                     RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH12_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH13_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH13_IRQ_POS                     RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH13_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH14_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH14_IRQ_POS                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH14_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH15_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH15_IRQ_POS                     RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH15_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH16_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH16_IRQ_POS                     RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH16_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH17_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH17_IRQ_POS                     RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH17_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH18_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH18_IRQ_POS                     RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH18_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH19_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH19_IRQ_POS                     RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH19_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH20_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH20_IRQ_POS                     RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH20_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH21_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH21_IRQ_POS                     RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH21_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH22_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH22_IRQ_POS                     RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH22_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH23_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH23_IRQ_POS                     RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH23_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH24_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH24_IRQ_POS                     RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH24_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH25_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH25_IRQ_POS                     RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH25_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH26_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH26_IRQ_POS                     RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH26_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH27_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH27_IRQ_POS                     RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH27_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH28_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH28_IRQ_POS                     RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH28_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH29_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH29_IRQ_POS                     RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH29_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH30_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH30_IRQ_POS                     RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH30_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH31_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH31_IRQ_POS                     RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CI_MCS3_CH31_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH0_IRQ_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH0_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH1_IRQ_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH1_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH2_IRQ_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH2_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH3_IRQ_POS                      RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH3_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH4_IRQ_POS                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH4_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH5_IRQ_POS                      RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH5_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH6_IRQ_POS                      RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH6_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH7_IRQ_POS                      RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH7_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH8_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH8_IRQ_POS                      RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH8_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH9_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH9_IRQ_POS                      RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH9_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH10_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH10_IRQ_POS                     RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH10_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH11_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH11_IRQ_POS                     RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH11_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH12_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH12_IRQ_POS                     RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH12_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH13_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH13_IRQ_POS                     RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH13_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH14_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH14_IRQ_POS                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH14_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH15_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH15_IRQ_POS                     RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH15_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH16_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH16_IRQ_POS                     RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH16_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH17_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH17_IRQ_POS                     RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH17_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH18_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH18_IRQ_POS                     RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH18_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH19_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH19_IRQ_POS                     RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH19_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH20_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH20_IRQ_POS                     RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH20_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH21_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH21_IRQ_POS                     RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH21_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH22_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH22_IRQ_POS                     RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH22_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH23_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH23_IRQ_POS                     RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH23_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH24_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH24_IRQ_POS                     RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH24_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH25_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH25_IRQ_POS                     RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH25_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH26_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH26_IRQ_POS                     RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH26_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH27_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH27_IRQ_POS                     RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH27_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH28_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH28_IRQ_POS                     RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH28_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH29_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH29_IRQ_POS                     RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH29_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH30_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH30_IRQ_POS                     RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH30_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH31_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH31_IRQ_POS                     RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CI_MCS4_CH31_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH0_IRQ_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH0_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH1_IRQ_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH1_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH2_IRQ_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH2_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH3_IRQ_POS                      RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH3_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH4_IRQ_POS                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH4_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH5_IRQ_POS                      RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH5_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH6_IRQ_POS                      RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH6_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH7_IRQ_POS                      RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH7_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH8_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH8_IRQ_POS                      RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH8_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH9_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH9_IRQ_POS                      RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH9_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH10_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH10_IRQ_POS                     RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH10_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH11_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH11_IRQ_POS                     RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH11_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH12_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH12_IRQ_POS                     RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH12_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH13_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH13_IRQ_POS                     RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH13_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH14_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH14_IRQ_POS                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH14_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH15_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH15_IRQ_POS                     RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH15_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH16_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH16_IRQ_POS                     RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH16_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH17_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH17_IRQ_POS                     RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH17_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH18_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH18_IRQ_POS                     RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH18_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH19_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH19_IRQ_POS                     RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH19_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH20_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH20_IRQ_POS                     RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH20_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH21_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH21_IRQ_POS                     RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH21_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH22_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH22_IRQ_POS                     RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH22_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH23_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH23_IRQ_POS                     RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH23_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH24_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH24_IRQ_POS                     RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH24_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH25_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH25_IRQ_POS                     RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH25_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH26_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH26_IRQ_POS                     RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH26_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH27_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH27_IRQ_POS                     RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH27_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH28_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH28_IRQ_POS                     RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH28_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH29_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH29_IRQ_POS                     RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH29_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH30_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH30_IRQ_POS                     RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH30_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH31_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH31_IRQ_POS                     RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CI_MCS5_CH31_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH0_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH0_IRQ_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH0_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH1_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH1_IRQ_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH1_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH2_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH2_IRQ_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH2_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH3_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH3_IRQ_POS                      RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH3_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH4_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH4_IRQ_POS                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH4_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH5_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH5_IRQ_POS                      RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH5_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH6_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH6_IRQ_POS                      RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH6_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH7_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH7_IRQ_POS                      RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH7_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH8_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH8_IRQ_POS                      RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH8_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH9_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH9_IRQ_POS                      RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH9_IRQ_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH10_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH10_IRQ_POS                     RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH10_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH11_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH11_IRQ_POS                     RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH11_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH12_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH12_IRQ_POS                     RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH12_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH13_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH13_IRQ_POS                     RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH13_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH14_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH14_IRQ_POS                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH14_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH15_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH15_IRQ_POS                     RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH15_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH16_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH16_IRQ_POS                     RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH16_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH17_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH17_IRQ_POS                     RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH17_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH18_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH18_IRQ_POS                     RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH18_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH19_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH19_IRQ_POS                     RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH19_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH20_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH20_IRQ_POS                     RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH20_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH21_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH21_IRQ_POS                     RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH21_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH22_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH22_IRQ_POS                     RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH22_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH23_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH23_IRQ_POS                     RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH23_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH24_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH24_IRQ_POS                     RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH24_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH25_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH25_IRQ_POS                     RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH25_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH26_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH26_IRQ_POS                     RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH26_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH27_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH27_IRQ_POS                     RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH27_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH28_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH28_IRQ_POS                     RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH28_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH29_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH29_IRQ_POS                     RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH29_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH30_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH30_IRQ_POS                     RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH30_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH31_IRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH31_IRQ_POS                     RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CI_MCS6_CH31_IRQ_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH0_EIRQ_POS                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH0_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH1_EIRQ_POS                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH1_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH2_EIRQ_POS                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH2_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH3_EIRQ_POS                    RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH3_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH4_EIRQ_POS                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH4_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH5_EIRQ_POS                    RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH5_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH6_EIRQ_POS                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH6_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH7_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH7_EIRQ_POS                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH7_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH8_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH8_EIRQ_POS                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH8_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH9_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH9_EIRQ_POS                    RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH9_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH10_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH10_EIRQ_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH10_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH11_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH11_EIRQ_POS                   RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH11_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH12_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH12_EIRQ_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH12_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH13_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH13_EIRQ_POS                   RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH13_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH14_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH14_EIRQ_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH14_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH15_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH15_EIRQ_POS                   RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH15_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH16_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH16_EIRQ_POS                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH16_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH17_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH17_EIRQ_POS                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH17_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH18_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH18_EIRQ_POS                   RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH18_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH19_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH19_EIRQ_POS                   RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH19_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH20_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH20_EIRQ_POS                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH20_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH21_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH21_EIRQ_POS                   RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH21_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH22_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH22_EIRQ_POS                   RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH22_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH23_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH23_EIRQ_POS                   RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH23_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH24_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH24_EIRQ_POS                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH24_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH25_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH25_EIRQ_POS                   RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH25_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH26_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH26_EIRQ_POS                   RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH26_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH27_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH27_EIRQ_POS                   RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH27_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH28_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH28_EIRQ_POS                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH28_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH29_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH29_EIRQ_POS                   RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH29_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH30_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH30_EIRQ_POS                   RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH30_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH31_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH31_EIRQ_POS                   RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_MCS0_CEI_MCS0_CH31_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH0_EIRQ_POS                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH0_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH1_EIRQ_POS                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH1_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH2_EIRQ_POS                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH2_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH3_EIRQ_POS                    RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH3_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH4_EIRQ_POS                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH4_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH5_EIRQ_POS                    RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH5_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH6_EIRQ_POS                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH6_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH7_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH7_EIRQ_POS                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH7_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH8_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH8_EIRQ_POS                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH8_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH9_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH9_EIRQ_POS                    RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH9_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH10_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH10_EIRQ_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH10_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH11_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH11_EIRQ_POS                   RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH11_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH12_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH12_EIRQ_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH12_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH13_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH13_EIRQ_POS                   RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH13_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH14_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH14_EIRQ_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH14_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH15_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH15_EIRQ_POS                   RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH15_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH16_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH16_EIRQ_POS                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH16_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH17_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH17_EIRQ_POS                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH17_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH18_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH18_EIRQ_POS                   RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH18_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH19_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH19_EIRQ_POS                   RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH19_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH20_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH20_EIRQ_POS                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH20_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH21_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH21_EIRQ_POS                   RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH21_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH22_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH22_EIRQ_POS                   RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH22_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH23_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH23_EIRQ_POS                   RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH23_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH24_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH24_EIRQ_POS                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH24_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH25_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH25_EIRQ_POS                   RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH25_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH26_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH26_EIRQ_POS                   RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH26_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH27_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH27_EIRQ_POS                   RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH27_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH28_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH28_EIRQ_POS                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH28_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH29_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH29_EIRQ_POS                   RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH29_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH30_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH30_EIRQ_POS                   RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH30_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH31_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH31_EIRQ_POS                   RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_MCS1_CEI_MCS1_CH31_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH0_EIRQ_POS                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH0_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH1_EIRQ_POS                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH1_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH2_EIRQ_POS                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH2_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH3_EIRQ_POS                    RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH3_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH4_EIRQ_POS                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH4_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH5_EIRQ_POS                    RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH5_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH6_EIRQ_POS                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH6_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH7_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH7_EIRQ_POS                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH7_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH8_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH8_EIRQ_POS                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH8_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH9_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH9_EIRQ_POS                    RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH9_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH10_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH10_EIRQ_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH10_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH11_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH11_EIRQ_POS                   RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH11_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH12_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH12_EIRQ_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH12_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH13_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH13_EIRQ_POS                   RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH13_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH14_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH14_EIRQ_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH14_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH15_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH15_EIRQ_POS                   RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH15_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH16_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH16_EIRQ_POS                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH16_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH17_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH17_EIRQ_POS                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH17_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH18_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH18_EIRQ_POS                   RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH18_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH19_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH19_EIRQ_POS                   RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH19_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH20_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH20_EIRQ_POS                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH20_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH21_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH21_EIRQ_POS                   RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH21_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH22_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH22_EIRQ_POS                   RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH22_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH23_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH23_EIRQ_POS                   RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH23_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH24_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH24_EIRQ_POS                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH24_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH25_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH25_EIRQ_POS                   RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH25_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH26_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH26_EIRQ_POS                   RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH26_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH27_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH27_EIRQ_POS                   RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH27_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH28_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH28_EIRQ_POS                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH28_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH29_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH29_EIRQ_POS                   RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH29_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH30_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH30_EIRQ_POS                   RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH30_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH31_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH31_EIRQ_POS                   RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_MCS2_CEI_MCS2_CH31_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH0_EIRQ_POS                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH0_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH1_EIRQ_POS                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH1_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH2_EIRQ_POS                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH2_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH3_EIRQ_POS                    RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH3_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH4_EIRQ_POS                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH4_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH5_EIRQ_POS                    RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH5_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH6_EIRQ_POS                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH6_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH7_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH7_EIRQ_POS                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH7_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH8_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH8_EIRQ_POS                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH8_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH9_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH9_EIRQ_POS                    RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH9_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH10_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH10_EIRQ_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH10_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH11_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH11_EIRQ_POS                   RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH11_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH12_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH12_EIRQ_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH12_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH13_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH13_EIRQ_POS                   RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH13_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH14_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH14_EIRQ_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH14_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH15_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH15_EIRQ_POS                   RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH15_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH16_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH16_EIRQ_POS                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH16_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH17_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH17_EIRQ_POS                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH17_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH18_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH18_EIRQ_POS                   RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH18_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH19_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH19_EIRQ_POS                   RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH19_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH20_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH20_EIRQ_POS                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH20_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH21_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH21_EIRQ_POS                   RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH21_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH22_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH22_EIRQ_POS                   RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH22_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH23_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH23_EIRQ_POS                   RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH23_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH24_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH24_EIRQ_POS                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH24_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH25_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH25_EIRQ_POS                   RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH25_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH26_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH26_EIRQ_POS                   RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH26_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH27_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH27_EIRQ_POS                   RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH27_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH28_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH28_EIRQ_POS                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH28_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH29_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH29_EIRQ_POS                   RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH29_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH30_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH30_EIRQ_POS                   RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH30_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH31_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH31_EIRQ_POS                   RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_MCS3_CEI_MCS3_CH31_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH0_EIRQ_POS                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH0_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH1_EIRQ_POS                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH1_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH2_EIRQ_POS                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH2_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH3_EIRQ_POS                    RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH3_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH4_EIRQ_POS                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH4_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH5_EIRQ_POS                    RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH5_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH6_EIRQ_POS                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH6_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH7_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH7_EIRQ_POS                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH7_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH8_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH8_EIRQ_POS                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH8_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH9_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH9_EIRQ_POS                    RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH9_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH10_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH10_EIRQ_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH10_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH11_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH11_EIRQ_POS                   RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH11_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH12_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH12_EIRQ_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH12_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH13_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH13_EIRQ_POS                   RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH13_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH14_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH14_EIRQ_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH14_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH15_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH15_EIRQ_POS                   RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH15_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH16_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH16_EIRQ_POS                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH16_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH17_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH17_EIRQ_POS                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH17_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH18_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH18_EIRQ_POS                   RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH18_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH19_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH19_EIRQ_POS                   RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH19_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH20_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH20_EIRQ_POS                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH20_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH21_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH21_EIRQ_POS                   RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH21_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH22_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH22_EIRQ_POS                   RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH22_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH23_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH23_EIRQ_POS                   RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH23_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH24_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH24_EIRQ_POS                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH24_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH25_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH25_EIRQ_POS                   RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH25_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH26_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH26_EIRQ_POS                   RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH26_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH27_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH27_EIRQ_POS                   RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH27_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH28_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH28_EIRQ_POS                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH28_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH29_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH29_EIRQ_POS                   RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH29_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH30_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH30_EIRQ_POS                   RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH30_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH31_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH31_EIRQ_POS                   RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_MCS4_CEI_MCS4_CH31_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH0_EIRQ_POS                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH0_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH1_EIRQ_POS                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH1_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH2_EIRQ_POS                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH2_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH3_EIRQ_POS                    RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH3_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH4_EIRQ_POS                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH4_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH5_EIRQ_POS                    RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH5_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH6_EIRQ_POS                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH6_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH7_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH7_EIRQ_POS                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH7_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH8_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH8_EIRQ_POS                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH8_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH9_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH9_EIRQ_POS                    RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH9_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH10_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH10_EIRQ_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH10_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH11_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH11_EIRQ_POS                   RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH11_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH12_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH12_EIRQ_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH12_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH13_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH13_EIRQ_POS                   RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH13_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH14_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH14_EIRQ_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH14_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH15_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH15_EIRQ_POS                   RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH15_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH16_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH16_EIRQ_POS                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH16_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH17_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH17_EIRQ_POS                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH17_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH18_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH18_EIRQ_POS                   RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH18_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH19_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH19_EIRQ_POS                   RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH19_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH20_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH20_EIRQ_POS                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH20_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH21_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH21_EIRQ_POS                   RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH21_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH22_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH22_EIRQ_POS                   RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH22_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH23_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH23_EIRQ_POS                   RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH23_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH24_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH24_EIRQ_POS                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH24_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH25_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH25_EIRQ_POS                   RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH25_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH26_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH26_EIRQ_POS                   RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH26_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH27_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH27_EIRQ_POS                   RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH27_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH28_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH28_EIRQ_POS                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH28_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH29_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH29_EIRQ_POS                   RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH29_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH30_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH30_EIRQ_POS                   RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH30_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH31_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH31_EIRQ_POS                   RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_MCS5_CEI_MCS5_CH31_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH0_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH0_EIRQ_POS                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH0_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH1_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH1_EIRQ_POS                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH1_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH2_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH2_EIRQ_POS                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH2_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH3_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH3_EIRQ_POS                    RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH3_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH4_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH4_EIRQ_POS                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH4_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH5_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH5_EIRQ_POS                    RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH5_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH6_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH6_EIRQ_POS                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH6_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH7_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH7_EIRQ_POS                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH7_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH8_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH8_EIRQ_POS                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH8_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH9_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH9_EIRQ_POS                    RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH9_EIRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH10_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH10_EIRQ_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH10_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH11_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH11_EIRQ_POS                   RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH11_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH12_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH12_EIRQ_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH12_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH13_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH13_EIRQ_POS                   RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH13_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH14_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH14_EIRQ_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH14_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH15_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH15_EIRQ_POS                   RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH15_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH16_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH16_EIRQ_POS                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH16_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH17_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH17_EIRQ_POS                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH17_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH18_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH18_EIRQ_POS                   RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH18_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH19_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH19_EIRQ_POS                   RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH19_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH20_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH20_EIRQ_POS                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH20_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH21_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH21_EIRQ_POS                   RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH21_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH22_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH22_EIRQ_POS                   RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH22_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH23_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH23_EIRQ_POS                   RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH23_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH24_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH24_EIRQ_POS                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH24_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH25_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH25_EIRQ_POS                   RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH25_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH26_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH26_EIRQ_POS                   RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH26_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH27_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH27_EIRQ_POS                   RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH27_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH28_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH28_EIRQ_POS                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH28_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH29_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH29_EIRQ_POS                   RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH29_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH30_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH30_EIRQ_POS                   RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH30_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH31_EIRQ (RW) */
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH31_EIRQ_POS                   RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_MCS6_CEI_MCS6_CH31_EIRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_CTRL_STAT_EN (RW) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_EN_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE0_CTRL_STAT_EN_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_CTRL_STAT_SIE0 (RW) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_SIE0_POS                                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE0_CTRL_STAT_SIE0_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_CTRL_STAT_SIE1 (RW) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_SIE1_POS                                RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE0_CTRL_STAT_SIE1_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_CTRL_STAT_SIE2 (RW) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_SIE2_POS                                RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE0_CTRL_STAT_SIE2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_CTRL_STAT_TRIG_SEL (RW) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_TRIG_SEL_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE0_CTRL_STAT_TRIG_SEL_LEN                            RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_SPE0_CTRL_STAT_TIM_SEL (RW) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_TIM_SEL_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_SPE0_CTRL_STAT_TIM_SEL_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_CTRL_STAT_FSOM (RW) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_FSOM_POS                                RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_SPE0_CTRL_STAT_FSOM_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_CTRL_STAT_SPE_PAT_PTR (RW) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_SPE_PAT_PTR_POS                         RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_SPE0_CTRL_STAT_SPE_PAT_PTR_LEN                         RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE0_CTRL_STAT_AIP (RW) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_AIP_POS                                 RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_SPE0_CTRL_STAT_AIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE0_CTRL_STAT_ADIR (RW) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_ADIR_POS                                RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_SPE0_CTRL_STAT_ADIR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_CTRL_STAT_PIP (RW) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_PIP_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_SPE0_CTRL_STAT_PIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE0_CTRL_STAT_PDIR (RW) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_PDIR_POS                                RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_SPE0_CTRL_STAT_PDIR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_CTRL_STAT_NIP (RW) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_NIP_POS                                 RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_SPE0_CTRL_STAT_NIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE0_CTRL_STAT_FSOL (RW) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_FSOL_POS                                RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_SPE0_CTRL_STAT_FSOL_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_SPE0_PAT_IP0_VAL (RW) */
#define RBA_REG_GTM_SPE0_PAT_IP0_VAL_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE0_PAT_IP0_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_PAT_IP0_PAT (RW) */
#define RBA_REG_GTM_SPE0_PAT_IP0_PAT_POS                                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE0_PAT_IP0_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE0_PAT_IP1_VAL (RW) */
#define RBA_REG_GTM_SPE0_PAT_IP1_VAL_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE0_PAT_IP1_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_PAT_IP1_PAT (RW) */
#define RBA_REG_GTM_SPE0_PAT_IP1_PAT_POS                                   RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_SPE0_PAT_IP1_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE0_PAT_IP2_VAL (RW) */
#define RBA_REG_GTM_SPE0_PAT_IP2_VAL_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_SPE0_PAT_IP2_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_PAT_IP2_PAT (RW) */
#define RBA_REG_GTM_SPE0_PAT_IP2_PAT_POS                                   RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_SPE0_PAT_IP2_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE0_PAT_IP3_VAL (RW) */
#define RBA_REG_GTM_SPE0_PAT_IP3_VAL_POS                                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_SPE0_PAT_IP3_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_PAT_IP3_PAT (RW) */
#define RBA_REG_GTM_SPE0_PAT_IP3_PAT_POS                                   RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_SPE0_PAT_IP3_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE0_PAT_IP4_VAL (RW) */
#define RBA_REG_GTM_SPE0_PAT_IP4_VAL_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_SPE0_PAT_IP4_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_PAT_IP4_PAT (RW) */
#define RBA_REG_GTM_SPE0_PAT_IP4_PAT_POS                                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_SPE0_PAT_IP4_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE0_PAT_IP5_VAL (RW) */
#define RBA_REG_GTM_SPE0_PAT_IP5_VAL_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_SPE0_PAT_IP5_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_PAT_IP5_PAT (RW) */
#define RBA_REG_GTM_SPE0_PAT_IP5_PAT_POS                                   RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_SPE0_PAT_IP5_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE0_PAT_IP6_VAL (RW) */
#define RBA_REG_GTM_SPE0_PAT_IP6_VAL_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_SPE0_PAT_IP6_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_PAT_IP6_PAT (RW) */
#define RBA_REG_GTM_SPE0_PAT_IP6_PAT_POS                                   RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_SPE0_PAT_IP6_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE0_PAT_IP7_VAL (RW) */
#define RBA_REG_GTM_SPE0_PAT_IP7_VAL_POS                                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_SPE0_PAT_IP7_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_PAT_IP7_PAT (RW) */
#define RBA_REG_GTM_SPE0_PAT_IP7_PAT_POS                                   RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_SPE0_PAT_IP7_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE0_OUT_PATx_SPE_OUT_PAT (RW) */
#define RBA_REG_GTM_SPE0_OUT_PATx_SPE_OUT_PAT_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE0_OUT_PATx_SPE_OUT_PAT_LEN                          RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE0_OUT_CTRL_SPE_OUT_CTRL (RW) */
#define RBA_REG_GTM_SPE0_OUT_CTRL_SPE_OUT_CTRL_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE0_OUT_CTRL_SPE_OUT_CTRL_LEN                         RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_NIPD (RW) */
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_NIPD_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_NIPD_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_DCHG (RW) */
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_DCHG_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_DCHG_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_PERR (RW) */
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_PERR_POS                           RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_PERR_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_BIS (RW) */
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_BIS_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_BIS_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_RCMP (RW) */
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_RCMP_POS                           RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_RCMP_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_EN_SPE_NIPD_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE0_IRQ_EN_SPE_NIPD_IRQ_EN_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE0_IRQ_EN_SPE_NIPD_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_EN_SPE_DCHG_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE0_IRQ_EN_SPE_DCHG_IRQ_EN_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE0_IRQ_EN_SPE_DCHG_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_EN_SPE_PERR_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE0_IRQ_EN_SPE_PERR_IRQ_EN_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE0_IRQ_EN_SPE_PERR_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_EN_SPE_BIS_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE0_IRQ_EN_SPE_BIS_IRQ_EN_POS                         RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE0_IRQ_EN_SPE_BIS_IRQ_EN_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_EN_SPE_RCMP_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE0_IRQ_EN_SPE_RCMP_IRQ_EN_POS                        RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE0_IRQ_EN_SPE_RCMP_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_NIPD (RW) */
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_NIPD_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_NIPD_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_DCHG (RW) */
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_DCHG_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_DCHG_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_PERR (RW) */
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_PERR_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_PERR_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_BIS (RW) */
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_BIS_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_BIS_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_RCMP (RW) */
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_RCMP_POS                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_RCMP_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_MODE_IRQ_MODE (RW) */
#define RBA_REG_GTM_SPE0_IRQ_MODE_IRQ_MODE_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE0_IRQ_MODE_IRQ_MODE_LEN                             RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_SPE0_EIRQ_EN_SPE_NIPD_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE0_EIRQ_EN_SPE_NIPD_EIRQ_EN_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE0_EIRQ_EN_SPE_NIPD_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_EIRQ_EN_SPE_DCHG_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE0_EIRQ_EN_SPE_DCHG_EIRQ_EN_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE0_EIRQ_EN_SPE_DCHG_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_EIRQ_EN_SPE_PERR_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE0_EIRQ_EN_SPE_PERR_EIRQ_EN_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE0_EIRQ_EN_SPE_PERR_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_EIRQ_EN_SPE_BIS_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE0_EIRQ_EN_SPE_BIS_EIRQ_EN_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE0_EIRQ_EN_SPE_BIS_EIRQ_EN_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_EIRQ_EN_SPE_RCMP_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE0_EIRQ_EN_SPE_RCMP_EIRQ_EN_POS                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE0_EIRQ_EN_SPE_RCMP_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_REV_CNT_REV_CNT (RW) */
#define RBA_REG_GTM_SPE0_REV_CNT_REV_CNT_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE0_REV_CNT_REV_CNT_LEN                               RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_SPE0_REV_CMP_REV_CMP (RW) */
#define RBA_REG_GTM_SPE0_REV_CMP_REV_CMP_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE0_REV_CMP_REV_CMP_LEN                               RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_SPE1_CTRL_STAT_EN (RW) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_EN_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_CTRL_STAT_EN_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_CTRL_STAT_SIE0 (RW) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_SIE0_POS                                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE1_CTRL_STAT_SIE0_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_CTRL_STAT_SIE1 (RW) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_SIE1_POS                                RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE1_CTRL_STAT_SIE1_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_CTRL_STAT_SIE2 (RW) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_SIE2_POS                                RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE1_CTRL_STAT_SIE2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_CTRL_STAT_TRIG_SEL (RW) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_TRIG_SEL_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE1_CTRL_STAT_TRIG_SEL_LEN                            RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_SPE1_CTRL_STAT_TIM_SEL (RW) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_TIM_SEL_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_SPE1_CTRL_STAT_TIM_SEL_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_CTRL_STAT_FSOM (RW) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_FSOM_POS                                RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_SPE1_CTRL_STAT_FSOM_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_CTRL_STAT_SPE_PAT_PTR (RW) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_SPE_PAT_PTR_POS                         RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_SPE1_CTRL_STAT_SPE_PAT_PTR_LEN                         RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE1_CTRL_STAT_AIP (RW) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_AIP_POS                                 RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_SPE1_CTRL_STAT_AIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE1_CTRL_STAT_ADIR (RW) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_ADIR_POS                                RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_SPE1_CTRL_STAT_ADIR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_CTRL_STAT_PIP (RW) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_PIP_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_SPE1_CTRL_STAT_PIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE1_CTRL_STAT_PDIR (RW) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_PDIR_POS                                RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_SPE1_CTRL_STAT_PDIR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_CTRL_STAT_NIP (RW) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_NIP_POS                                 RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_SPE1_CTRL_STAT_NIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE1_CTRL_STAT_FSOL (RW) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_FSOL_POS                                RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_SPE1_CTRL_STAT_FSOL_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_SPE1_PAT_IP0_VAL (RW) */
#define RBA_REG_GTM_SPE1_PAT_IP0_VAL_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_PAT_IP0_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_PAT_IP0_PAT (RW) */
#define RBA_REG_GTM_SPE1_PAT_IP0_PAT_POS                                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE1_PAT_IP0_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE1_PAT_IP1_VAL (RW) */
#define RBA_REG_GTM_SPE1_PAT_IP1_VAL_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE1_PAT_IP1_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_PAT_IP1_PAT (RW) */
#define RBA_REG_GTM_SPE1_PAT_IP1_PAT_POS                                   RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_SPE1_PAT_IP1_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE1_PAT_IP2_VAL (RW) */
#define RBA_REG_GTM_SPE1_PAT_IP2_VAL_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_SPE1_PAT_IP2_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_PAT_IP2_PAT (RW) */
#define RBA_REG_GTM_SPE1_PAT_IP2_PAT_POS                                   RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_SPE1_PAT_IP2_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE1_PAT_IP3_VAL (RW) */
#define RBA_REG_GTM_SPE1_PAT_IP3_VAL_POS                                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_SPE1_PAT_IP3_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_PAT_IP3_PAT (RW) */
#define RBA_REG_GTM_SPE1_PAT_IP3_PAT_POS                                   RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_SPE1_PAT_IP3_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE1_PAT_IP4_VAL (RW) */
#define RBA_REG_GTM_SPE1_PAT_IP4_VAL_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_SPE1_PAT_IP4_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_PAT_IP4_PAT (RW) */
#define RBA_REG_GTM_SPE1_PAT_IP4_PAT_POS                                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_SPE1_PAT_IP4_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE1_PAT_IP5_VAL (RW) */
#define RBA_REG_GTM_SPE1_PAT_IP5_VAL_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_SPE1_PAT_IP5_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_PAT_IP5_PAT (RW) */
#define RBA_REG_GTM_SPE1_PAT_IP5_PAT_POS                                   RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_SPE1_PAT_IP5_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE1_PAT_IP6_VAL (RW) */
#define RBA_REG_GTM_SPE1_PAT_IP6_VAL_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_SPE1_PAT_IP6_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_PAT_IP6_PAT (RW) */
#define RBA_REG_GTM_SPE1_PAT_IP6_PAT_POS                                   RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_SPE1_PAT_IP6_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE1_PAT_IP7_VAL (RW) */
#define RBA_REG_GTM_SPE1_PAT_IP7_VAL_POS                                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_SPE1_PAT_IP7_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_PAT_IP7_PAT (RW) */
#define RBA_REG_GTM_SPE1_PAT_IP7_PAT_POS                                   RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_SPE1_PAT_IP7_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE1_OUT_PATx_SPE_OUT_PAT (RW) */
#define RBA_REG_GTM_SPE1_OUT_PATx_SPE_OUT_PAT_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_OUT_PATx_SPE_OUT_PAT_LEN                          RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE1_OUT_CTRL_SPE_OUT_CTRL (RW) */
#define RBA_REG_GTM_SPE1_OUT_CTRL_SPE_OUT_CTRL_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_OUT_CTRL_SPE_OUT_CTRL_LEN                         RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_NIPD (RW) */
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_NIPD_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_NIPD_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_DCHG (RW) */
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_DCHG_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_DCHG_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_PERR (RW) */
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_PERR_POS                           RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_PERR_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_BIS (RW) */
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_BIS_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_BIS_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_RCMP (RW) */
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_RCMP_POS                           RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_RCMP_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_EN_SPE_NIPD_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE1_IRQ_EN_SPE_NIPD_IRQ_EN_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_IRQ_EN_SPE_NIPD_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_EN_SPE_DCHG_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE1_IRQ_EN_SPE_DCHG_IRQ_EN_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE1_IRQ_EN_SPE_DCHG_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_EN_SPE_PERR_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE1_IRQ_EN_SPE_PERR_IRQ_EN_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE1_IRQ_EN_SPE_PERR_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_EN_SPE_BIS_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE1_IRQ_EN_SPE_BIS_IRQ_EN_POS                         RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE1_IRQ_EN_SPE_BIS_IRQ_EN_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_EN_SPE_RCMP_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE1_IRQ_EN_SPE_RCMP_IRQ_EN_POS                        RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE1_IRQ_EN_SPE_RCMP_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_NIPD (RW) */
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_NIPD_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_NIPD_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_DCHG (RW) */
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_DCHG_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_DCHG_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_PERR (RW) */
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_PERR_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_PERR_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_BIS (RW) */
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_BIS_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_BIS_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_RCMP (RW) */
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_RCMP_POS                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_RCMP_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_MODE_IRQ_MODE (RW) */
#define RBA_REG_GTM_SPE1_IRQ_MODE_IRQ_MODE_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_IRQ_MODE_IRQ_MODE_LEN                             RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_SPE1_EIRQ_EN_SPE_NIPD_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE1_EIRQ_EN_SPE_NIPD_EIRQ_EN_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_EIRQ_EN_SPE_NIPD_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_EIRQ_EN_SPE_DCHG_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE1_EIRQ_EN_SPE_DCHG_EIRQ_EN_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE1_EIRQ_EN_SPE_DCHG_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_EIRQ_EN_SPE_PERR_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE1_EIRQ_EN_SPE_PERR_EIRQ_EN_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE1_EIRQ_EN_SPE_PERR_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_EIRQ_EN_SPE_BIS_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE1_EIRQ_EN_SPE_BIS_EIRQ_EN_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE1_EIRQ_EN_SPE_BIS_EIRQ_EN_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_EIRQ_EN_SPE_RCMP_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE1_EIRQ_EN_SPE_RCMP_EIRQ_EN_POS                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE1_EIRQ_EN_SPE_RCMP_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_REV_CNT_REV_CNT (RW) */
#define RBA_REG_GTM_SPE1_REV_CNT_REV_CNT_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_REV_CNT_REV_CNT_LEN                               RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_SPE1_REV_CMP_REV_CMP (RW) */
#define RBA_REG_GTM_SPE1_REV_CMP_REV_CMP_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_REV_CMP_REV_CMP_LEN                               RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_SPE2_CTRL_STAT_EN (RW) */
#define RBA_REG_GTM_SPE2_CTRL_STAT_EN_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE2_CTRL_STAT_EN_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_CTRL_STAT_SIE0 (RW) */
#define RBA_REG_GTM_SPE2_CTRL_STAT_SIE0_POS                                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE2_CTRL_STAT_SIE0_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_CTRL_STAT_SIE1 (RW) */
#define RBA_REG_GTM_SPE2_CTRL_STAT_SIE1_POS                                RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE2_CTRL_STAT_SIE1_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_CTRL_STAT_SIE2 (RW) */
#define RBA_REG_GTM_SPE2_CTRL_STAT_SIE2_POS                                RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE2_CTRL_STAT_SIE2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_CTRL_STAT_TRIG_SEL (RW) */
#define RBA_REG_GTM_SPE2_CTRL_STAT_TRIG_SEL_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE2_CTRL_STAT_TRIG_SEL_LEN                            RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_SPE2_CTRL_STAT_TIM_SEL (RW) */
#define RBA_REG_GTM_SPE2_CTRL_STAT_TIM_SEL_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_SPE2_CTRL_STAT_TIM_SEL_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_CTRL_STAT_FSOM (RW) */
#define RBA_REG_GTM_SPE2_CTRL_STAT_FSOM_POS                                RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_SPE2_CTRL_STAT_FSOM_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_CTRL_STAT_SPE_PAT_PTR (RW) */
#define RBA_REG_GTM_SPE2_CTRL_STAT_SPE_PAT_PTR_POS                         RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_SPE2_CTRL_STAT_SPE_PAT_PTR_LEN                         RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE2_CTRL_STAT_AIP (RW) */
#define RBA_REG_GTM_SPE2_CTRL_STAT_AIP_POS                                 RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_SPE2_CTRL_STAT_AIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE2_CTRL_STAT_ADIR (RW) */
#define RBA_REG_GTM_SPE2_CTRL_STAT_ADIR_POS                                RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_SPE2_CTRL_STAT_ADIR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_CTRL_STAT_PIP (RW) */
#define RBA_REG_GTM_SPE2_CTRL_STAT_PIP_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_SPE2_CTRL_STAT_PIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE2_CTRL_STAT_PDIR (RW) */
#define RBA_REG_GTM_SPE2_CTRL_STAT_PDIR_POS                                RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_SPE2_CTRL_STAT_PDIR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_CTRL_STAT_NIP (RW) */
#define RBA_REG_GTM_SPE2_CTRL_STAT_NIP_POS                                 RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_SPE2_CTRL_STAT_NIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE2_CTRL_STAT_FSOL (RW) */
#define RBA_REG_GTM_SPE2_CTRL_STAT_FSOL_POS                                RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_SPE2_CTRL_STAT_FSOL_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_SPE2_PAT_IP0_VAL (RW) */
#define RBA_REG_GTM_SPE2_PAT_IP0_VAL_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE2_PAT_IP0_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_PAT_IP0_PAT (RW) */
#define RBA_REG_GTM_SPE2_PAT_IP0_PAT_POS                                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE2_PAT_IP0_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE2_PAT_IP1_VAL (RW) */
#define RBA_REG_GTM_SPE2_PAT_IP1_VAL_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE2_PAT_IP1_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_PAT_IP1_PAT (RW) */
#define RBA_REG_GTM_SPE2_PAT_IP1_PAT_POS                                   RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_SPE2_PAT_IP1_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE2_PAT_IP2_VAL (RW) */
#define RBA_REG_GTM_SPE2_PAT_IP2_VAL_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_SPE2_PAT_IP2_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_PAT_IP2_PAT (RW) */
#define RBA_REG_GTM_SPE2_PAT_IP2_PAT_POS                                   RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_SPE2_PAT_IP2_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE2_PAT_IP3_VAL (RW) */
#define RBA_REG_GTM_SPE2_PAT_IP3_VAL_POS                                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_SPE2_PAT_IP3_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_PAT_IP3_PAT (RW) */
#define RBA_REG_GTM_SPE2_PAT_IP3_PAT_POS                                   RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_SPE2_PAT_IP3_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE2_PAT_IP4_VAL (RW) */
#define RBA_REG_GTM_SPE2_PAT_IP4_VAL_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_SPE2_PAT_IP4_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_PAT_IP4_PAT (RW) */
#define RBA_REG_GTM_SPE2_PAT_IP4_PAT_POS                                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_SPE2_PAT_IP4_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE2_PAT_IP5_VAL (RW) */
#define RBA_REG_GTM_SPE2_PAT_IP5_VAL_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_SPE2_PAT_IP5_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_PAT_IP5_PAT (RW) */
#define RBA_REG_GTM_SPE2_PAT_IP5_PAT_POS                                   RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_SPE2_PAT_IP5_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE2_PAT_IP6_VAL (RW) */
#define RBA_REG_GTM_SPE2_PAT_IP6_VAL_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_SPE2_PAT_IP6_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_PAT_IP6_PAT (RW) */
#define RBA_REG_GTM_SPE2_PAT_IP6_PAT_POS                                   RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_SPE2_PAT_IP6_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE2_PAT_IP7_VAL (RW) */
#define RBA_REG_GTM_SPE2_PAT_IP7_VAL_POS                                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_SPE2_PAT_IP7_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_PAT_IP7_PAT (RW) */
#define RBA_REG_GTM_SPE2_PAT_IP7_PAT_POS                                   RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_SPE2_PAT_IP7_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE2_OUT_PATy_SPE_OUT_PAT (RW) */
#define RBA_REG_GTM_SPE2_OUT_PATy_SPE_OUT_PAT_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE2_OUT_PATy_SPE_OUT_PAT_LEN                          RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE2_OUT_CTRL_SPE_OUT_CTRL (RW) */
#define RBA_REG_GTM_SPE2_OUT_CTRL_SPE_OUT_CTRL_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE2_OUT_CTRL_SPE_OUT_CTRL_LEN                         RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_NIPD (RW) */
#define RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_NIPD_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_NIPD_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_DCHG (RW) */
#define RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_DCHG_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_DCHG_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_PERR (RW) */
#define RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_PERR_POS                           RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_PERR_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_BIS (RW) */
#define RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_BIS_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_BIS_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_RCMP (RW) */
#define RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_RCMP_POS                           RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_RCMP_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_IRQ_EN_SPE_NIPD_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE2_IRQ_EN_SPE_NIPD_IRQ_EN_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE2_IRQ_EN_SPE_NIPD_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_IRQ_EN_SPE_DCHG_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE2_IRQ_EN_SPE_DCHG_IRQ_EN_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE2_IRQ_EN_SPE_DCHG_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_IRQ_EN_SPE_PERR_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE2_IRQ_EN_SPE_PERR_IRQ_EN_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE2_IRQ_EN_SPE_PERR_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_IRQ_EN_SPE_BIS_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE2_IRQ_EN_SPE_BIS_IRQ_EN_POS                         RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE2_IRQ_EN_SPE_BIS_IRQ_EN_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_IRQ_EN_SPE_RCMP_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE2_IRQ_EN_SPE_RCMP_IRQ_EN_POS                        RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE2_IRQ_EN_SPE_RCMP_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_NIPD (RW) */
#define RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_NIPD_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_NIPD_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_DCHG (RW) */
#define RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_DCHG_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_DCHG_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_PERR (RW) */
#define RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_PERR_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_PERR_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_BIS (RW) */
#define RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_BIS_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_BIS_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_RCMP (RW) */
#define RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_RCMP_POS                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_RCMP_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_IRQ_MODE_IRQ_MODE (RW) */
#define RBA_REG_GTM_SPE2_IRQ_MODE_IRQ_MODE_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE2_IRQ_MODE_IRQ_MODE_LEN                             RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_SPE2_EIRQ_EN_SPE_NIPD_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE2_EIRQ_EN_SPE_NIPD_EIRQ_EN_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE2_EIRQ_EN_SPE_NIPD_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_EIRQ_EN_SPE_DCHG_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE2_EIRQ_EN_SPE_DCHG_EIRQ_EN_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE2_EIRQ_EN_SPE_DCHG_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_EIRQ_EN_SPE_PERR_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE2_EIRQ_EN_SPE_PERR_EIRQ_EN_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE2_EIRQ_EN_SPE_PERR_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_EIRQ_EN_SPE_BIS_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE2_EIRQ_EN_SPE_BIS_EIRQ_EN_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE2_EIRQ_EN_SPE_BIS_EIRQ_EN_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_EIRQ_EN_SPE_RCMP_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE2_EIRQ_EN_SPE_RCMP_EIRQ_EN_POS                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE2_EIRQ_EN_SPE_RCMP_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_REV_CNT_REV_CNT (RW) */
#define RBA_REG_GTM_SPE2_REV_CNT_REV_CNT_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE2_REV_CNT_REV_CNT_LEN                               RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_SPE2_REV_CMP_REV_CMP (RW) */
#define RBA_REG_GTM_SPE2_REV_CMP_REV_CMP_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE2_REV_CMP_REV_CMP_LEN                               RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_SPE3_CTRL_STAT_EN (RW) */
#define RBA_REG_GTM_SPE3_CTRL_STAT_EN_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE3_CTRL_STAT_EN_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_CTRL_STAT_SIE0 (RW) */
#define RBA_REG_GTM_SPE3_CTRL_STAT_SIE0_POS                                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE3_CTRL_STAT_SIE0_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_CTRL_STAT_SIE1 (RW) */
#define RBA_REG_GTM_SPE3_CTRL_STAT_SIE1_POS                                RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE3_CTRL_STAT_SIE1_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_CTRL_STAT_SIE2 (RW) */
#define RBA_REG_GTM_SPE3_CTRL_STAT_SIE2_POS                                RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE3_CTRL_STAT_SIE2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_CTRL_STAT_TRIG_SEL (RW) */
#define RBA_REG_GTM_SPE3_CTRL_STAT_TRIG_SEL_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE3_CTRL_STAT_TRIG_SEL_LEN                            RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_SPE3_CTRL_STAT_TIM_SEL (RW) */
#define RBA_REG_GTM_SPE3_CTRL_STAT_TIM_SEL_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_SPE3_CTRL_STAT_TIM_SEL_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_CTRL_STAT_FSOM (RW) */
#define RBA_REG_GTM_SPE3_CTRL_STAT_FSOM_POS                                RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_SPE3_CTRL_STAT_FSOM_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_CTRL_STAT_SPE_PAT_PTR (RW) */
#define RBA_REG_GTM_SPE3_CTRL_STAT_SPE_PAT_PTR_POS                         RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_SPE3_CTRL_STAT_SPE_PAT_PTR_LEN                         RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE3_CTRL_STAT_AIP (RW) */
#define RBA_REG_GTM_SPE3_CTRL_STAT_AIP_POS                                 RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_SPE3_CTRL_STAT_AIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE3_CTRL_STAT_ADIR (RW) */
#define RBA_REG_GTM_SPE3_CTRL_STAT_ADIR_POS                                RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_SPE3_CTRL_STAT_ADIR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_CTRL_STAT_PIP (RW) */
#define RBA_REG_GTM_SPE3_CTRL_STAT_PIP_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_SPE3_CTRL_STAT_PIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE3_CTRL_STAT_PDIR (RW) */
#define RBA_REG_GTM_SPE3_CTRL_STAT_PDIR_POS                                RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_SPE3_CTRL_STAT_PDIR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_CTRL_STAT_NIP (RW) */
#define RBA_REG_GTM_SPE3_CTRL_STAT_NIP_POS                                 RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_SPE3_CTRL_STAT_NIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE3_CTRL_STAT_FSOL (RW) */
#define RBA_REG_GTM_SPE3_CTRL_STAT_FSOL_POS                                RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_SPE3_CTRL_STAT_FSOL_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_SPE3_PAT_IP0_VAL (RW) */
#define RBA_REG_GTM_SPE3_PAT_IP0_VAL_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE3_PAT_IP0_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_PAT_IP0_PAT (RW) */
#define RBA_REG_GTM_SPE3_PAT_IP0_PAT_POS                                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE3_PAT_IP0_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE3_PAT_IP1_VAL (RW) */
#define RBA_REG_GTM_SPE3_PAT_IP1_VAL_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE3_PAT_IP1_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_PAT_IP1_PAT (RW) */
#define RBA_REG_GTM_SPE3_PAT_IP1_PAT_POS                                   RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_SPE3_PAT_IP1_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE3_PAT_IP2_VAL (RW) */
#define RBA_REG_GTM_SPE3_PAT_IP2_VAL_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_SPE3_PAT_IP2_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_PAT_IP2_PAT (RW) */
#define RBA_REG_GTM_SPE3_PAT_IP2_PAT_POS                                   RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_SPE3_PAT_IP2_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE3_PAT_IP3_VAL (RW) */
#define RBA_REG_GTM_SPE3_PAT_IP3_VAL_POS                                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_SPE3_PAT_IP3_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_PAT_IP3_PAT (RW) */
#define RBA_REG_GTM_SPE3_PAT_IP3_PAT_POS                                   RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_SPE3_PAT_IP3_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE3_PAT_IP4_VAL (RW) */
#define RBA_REG_GTM_SPE3_PAT_IP4_VAL_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_SPE3_PAT_IP4_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_PAT_IP4_PAT (RW) */
#define RBA_REG_GTM_SPE3_PAT_IP4_PAT_POS                                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_SPE3_PAT_IP4_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE3_PAT_IP5_VAL (RW) */
#define RBA_REG_GTM_SPE3_PAT_IP5_VAL_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_SPE3_PAT_IP5_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_PAT_IP5_PAT (RW) */
#define RBA_REG_GTM_SPE3_PAT_IP5_PAT_POS                                   RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_SPE3_PAT_IP5_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE3_PAT_IP6_VAL (RW) */
#define RBA_REG_GTM_SPE3_PAT_IP6_VAL_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_SPE3_PAT_IP6_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_PAT_IP6_PAT (RW) */
#define RBA_REG_GTM_SPE3_PAT_IP6_PAT_POS                                   RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_SPE3_PAT_IP6_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE3_PAT_IP7_VAL (RW) */
#define RBA_REG_GTM_SPE3_PAT_IP7_VAL_POS                                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_SPE3_PAT_IP7_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_PAT_IP7_PAT (RW) */
#define RBA_REG_GTM_SPE3_PAT_IP7_PAT_POS                                   RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_SPE3_PAT_IP7_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE3_OUT_PATy_SPE_OUT_PAT (RW) */
#define RBA_REG_GTM_SPE3_OUT_PATy_SPE_OUT_PAT_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE3_OUT_PATy_SPE_OUT_PAT_LEN                          RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE3_OUT_CTRL_SPE_OUT_CTRL (RW) */
#define RBA_REG_GTM_SPE3_OUT_CTRL_SPE_OUT_CTRL_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE3_OUT_CTRL_SPE_OUT_CTRL_LEN                         RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_NIPD (RW) */
#define RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_NIPD_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_NIPD_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_DCHG (RW) */
#define RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_DCHG_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_DCHG_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_PERR (RW) */
#define RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_PERR_POS                           RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_PERR_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_BIS (RW) */
#define RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_BIS_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_BIS_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_RCMP (RW) */
#define RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_RCMP_POS                           RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_RCMP_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_IRQ_EN_SPE_NIPD_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE3_IRQ_EN_SPE_NIPD_IRQ_EN_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE3_IRQ_EN_SPE_NIPD_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_IRQ_EN_SPE_DCHG_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE3_IRQ_EN_SPE_DCHG_IRQ_EN_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE3_IRQ_EN_SPE_DCHG_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_IRQ_EN_SPE_PERR_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE3_IRQ_EN_SPE_PERR_IRQ_EN_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE3_IRQ_EN_SPE_PERR_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_IRQ_EN_SPE_BIS_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE3_IRQ_EN_SPE_BIS_IRQ_EN_POS                         RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE3_IRQ_EN_SPE_BIS_IRQ_EN_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_IRQ_EN_SPE_RCMP_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE3_IRQ_EN_SPE_RCMP_IRQ_EN_POS                        RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE3_IRQ_EN_SPE_RCMP_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_NIPD (RW) */
#define RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_NIPD_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_NIPD_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_DCHG (RW) */
#define RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_DCHG_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_DCHG_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_PERR (RW) */
#define RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_PERR_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_PERR_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_BIS (RW) */
#define RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_BIS_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_BIS_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_RCMP (RW) */
#define RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_RCMP_POS                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_RCMP_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_IRQ_MODE_IRQ_MODE (RW) */
#define RBA_REG_GTM_SPE3_IRQ_MODE_IRQ_MODE_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE3_IRQ_MODE_IRQ_MODE_LEN                             RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_SPE3_EIRQ_EN_SPE_NIPD_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE3_EIRQ_EN_SPE_NIPD_EIRQ_EN_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE3_EIRQ_EN_SPE_NIPD_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_EIRQ_EN_SPE_DCHG_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE3_EIRQ_EN_SPE_DCHG_EIRQ_EN_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE3_EIRQ_EN_SPE_DCHG_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_EIRQ_EN_SPE_PERR_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE3_EIRQ_EN_SPE_PERR_EIRQ_EN_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE3_EIRQ_EN_SPE_PERR_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_EIRQ_EN_SPE_BIS_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE3_EIRQ_EN_SPE_BIS_EIRQ_EN_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE3_EIRQ_EN_SPE_BIS_EIRQ_EN_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_EIRQ_EN_SPE_RCMP_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE3_EIRQ_EN_SPE_RCMP_EIRQ_EN_POS                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE3_EIRQ_EN_SPE_RCMP_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_REV_CNT_REV_CNT (RW) */
#define RBA_REG_GTM_SPE3_REV_CNT_REV_CNT_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE3_REV_CNT_REV_CNT_LEN                               RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_SPE3_REV_CMP_REV_CMP (RW) */
#define RBA_REG_GTM_SPE3_REV_CMP_REV_CMP_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE3_REV_CMP_REV_CMP_LEN                               RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_SPE4_CTRL_STAT_EN (RW) */
#define RBA_REG_GTM_SPE4_CTRL_STAT_EN_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE4_CTRL_STAT_EN_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_CTRL_STAT_SIE0 (RW) */
#define RBA_REG_GTM_SPE4_CTRL_STAT_SIE0_POS                                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE4_CTRL_STAT_SIE0_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_CTRL_STAT_SIE1 (RW) */
#define RBA_REG_GTM_SPE4_CTRL_STAT_SIE1_POS                                RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE4_CTRL_STAT_SIE1_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_CTRL_STAT_SIE2 (RW) */
#define RBA_REG_GTM_SPE4_CTRL_STAT_SIE2_POS                                RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE4_CTRL_STAT_SIE2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_CTRL_STAT_TRIG_SEL (RW) */
#define RBA_REG_GTM_SPE4_CTRL_STAT_TRIG_SEL_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE4_CTRL_STAT_TRIG_SEL_LEN                            RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_SPE4_CTRL_STAT_TIM_SEL (RW) */
#define RBA_REG_GTM_SPE4_CTRL_STAT_TIM_SEL_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_SPE4_CTRL_STAT_TIM_SEL_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_CTRL_STAT_FSOM (RW) */
#define RBA_REG_GTM_SPE4_CTRL_STAT_FSOM_POS                                RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_SPE4_CTRL_STAT_FSOM_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_CTRL_STAT_SPE_PAT_PTR (RW) */
#define RBA_REG_GTM_SPE4_CTRL_STAT_SPE_PAT_PTR_POS                         RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_SPE4_CTRL_STAT_SPE_PAT_PTR_LEN                         RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE4_CTRL_STAT_AIP (RW) */
#define RBA_REG_GTM_SPE4_CTRL_STAT_AIP_POS                                 RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_SPE4_CTRL_STAT_AIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE4_CTRL_STAT_ADIR (RW) */
#define RBA_REG_GTM_SPE4_CTRL_STAT_ADIR_POS                                RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_SPE4_CTRL_STAT_ADIR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_CTRL_STAT_PIP (RW) */
#define RBA_REG_GTM_SPE4_CTRL_STAT_PIP_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_SPE4_CTRL_STAT_PIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE4_CTRL_STAT_PDIR (RW) */
#define RBA_REG_GTM_SPE4_CTRL_STAT_PDIR_POS                                RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_SPE4_CTRL_STAT_PDIR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_CTRL_STAT_NIP (RW) */
#define RBA_REG_GTM_SPE4_CTRL_STAT_NIP_POS                                 RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_SPE4_CTRL_STAT_NIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE4_CTRL_STAT_FSOL (RW) */
#define RBA_REG_GTM_SPE4_CTRL_STAT_FSOL_POS                                RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_SPE4_CTRL_STAT_FSOL_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_SPE4_PAT_IP0_VAL (RW) */
#define RBA_REG_GTM_SPE4_PAT_IP0_VAL_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE4_PAT_IP0_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_PAT_IP0_PAT (RW) */
#define RBA_REG_GTM_SPE4_PAT_IP0_PAT_POS                                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE4_PAT_IP0_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE4_PAT_IP1_VAL (RW) */
#define RBA_REG_GTM_SPE4_PAT_IP1_VAL_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE4_PAT_IP1_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_PAT_IP1_PAT (RW) */
#define RBA_REG_GTM_SPE4_PAT_IP1_PAT_POS                                   RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_SPE4_PAT_IP1_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE4_PAT_IP2_VAL (RW) */
#define RBA_REG_GTM_SPE4_PAT_IP2_VAL_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_SPE4_PAT_IP2_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_PAT_IP2_PAT (RW) */
#define RBA_REG_GTM_SPE4_PAT_IP2_PAT_POS                                   RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_SPE4_PAT_IP2_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE4_PAT_IP3_VAL (RW) */
#define RBA_REG_GTM_SPE4_PAT_IP3_VAL_POS                                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_SPE4_PAT_IP3_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_PAT_IP3_PAT (RW) */
#define RBA_REG_GTM_SPE4_PAT_IP3_PAT_POS                                   RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_SPE4_PAT_IP3_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE4_PAT_IP4_VAL (RW) */
#define RBA_REG_GTM_SPE4_PAT_IP4_VAL_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_SPE4_PAT_IP4_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_PAT_IP4_PAT (RW) */
#define RBA_REG_GTM_SPE4_PAT_IP4_PAT_POS                                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_SPE4_PAT_IP4_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE4_PAT_IP5_VAL (RW) */
#define RBA_REG_GTM_SPE4_PAT_IP5_VAL_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_SPE4_PAT_IP5_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_PAT_IP5_PAT (RW) */
#define RBA_REG_GTM_SPE4_PAT_IP5_PAT_POS                                   RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_SPE4_PAT_IP5_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE4_PAT_IP6_VAL (RW) */
#define RBA_REG_GTM_SPE4_PAT_IP6_VAL_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_SPE4_PAT_IP6_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_PAT_IP6_PAT (RW) */
#define RBA_REG_GTM_SPE4_PAT_IP6_PAT_POS                                   RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_SPE4_PAT_IP6_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE4_PAT_IP7_VAL (RW) */
#define RBA_REG_GTM_SPE4_PAT_IP7_VAL_POS                                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_SPE4_PAT_IP7_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_PAT_IP7_PAT (RW) */
#define RBA_REG_GTM_SPE4_PAT_IP7_PAT_POS                                   RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_SPE4_PAT_IP7_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE4_OUT_PATy_SPE_OUT_PAT (RW) */
#define RBA_REG_GTM_SPE4_OUT_PATy_SPE_OUT_PAT_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE4_OUT_PATy_SPE_OUT_PAT_LEN                          RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE4_OUT_CTRL_SPE_OUT_CTRL (RW) */
#define RBA_REG_GTM_SPE4_OUT_CTRL_SPE_OUT_CTRL_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE4_OUT_CTRL_SPE_OUT_CTRL_LEN                         RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE4_IRQ_NOTIFY_SPE_NIPD (RW) */
#define RBA_REG_GTM_SPE4_IRQ_NOTIFY_SPE_NIPD_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE4_IRQ_NOTIFY_SPE_NIPD_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_IRQ_NOTIFY_SPE_DCHG (RW) */
#define RBA_REG_GTM_SPE4_IRQ_NOTIFY_SPE_DCHG_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE4_IRQ_NOTIFY_SPE_DCHG_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_IRQ_NOTIFY_SPE_PERR (RW) */
#define RBA_REG_GTM_SPE4_IRQ_NOTIFY_SPE_PERR_POS                           RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE4_IRQ_NOTIFY_SPE_PERR_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_IRQ_NOTIFY_SPE_BIS (RW) */
#define RBA_REG_GTM_SPE4_IRQ_NOTIFY_SPE_BIS_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE4_IRQ_NOTIFY_SPE_BIS_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_IRQ_NOTIFY_SPE_RCMP (RW) */
#define RBA_REG_GTM_SPE4_IRQ_NOTIFY_SPE_RCMP_POS                           RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE4_IRQ_NOTIFY_SPE_RCMP_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_IRQ_EN_SPE_NIPD_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE4_IRQ_EN_SPE_NIPD_IRQ_EN_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE4_IRQ_EN_SPE_NIPD_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_IRQ_EN_SPE_DCHG_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE4_IRQ_EN_SPE_DCHG_IRQ_EN_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE4_IRQ_EN_SPE_DCHG_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_IRQ_EN_SPE_PERR_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE4_IRQ_EN_SPE_PERR_IRQ_EN_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE4_IRQ_EN_SPE_PERR_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_IRQ_EN_SPE_BIS_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE4_IRQ_EN_SPE_BIS_IRQ_EN_POS                         RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE4_IRQ_EN_SPE_BIS_IRQ_EN_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_IRQ_EN_SPE_RCMP_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE4_IRQ_EN_SPE_RCMP_IRQ_EN_POS                        RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE4_IRQ_EN_SPE_RCMP_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_IRQ_FORCINT_TRG_SPE_NIPD (RW) */
#define RBA_REG_GTM_SPE4_IRQ_FORCINT_TRG_SPE_NIPD_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE4_IRQ_FORCINT_TRG_SPE_NIPD_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_IRQ_FORCINT_TRG_SPE_DCHG (RW) */
#define RBA_REG_GTM_SPE4_IRQ_FORCINT_TRG_SPE_DCHG_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE4_IRQ_FORCINT_TRG_SPE_DCHG_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_IRQ_FORCINT_TRG_SPE_PERR (RW) */
#define RBA_REG_GTM_SPE4_IRQ_FORCINT_TRG_SPE_PERR_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE4_IRQ_FORCINT_TRG_SPE_PERR_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_IRQ_FORCINT_TRG_SPE_BIS (RW) */
#define RBA_REG_GTM_SPE4_IRQ_FORCINT_TRG_SPE_BIS_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE4_IRQ_FORCINT_TRG_SPE_BIS_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_IRQ_FORCINT_TRG_SPE_RCMP (RW) */
#define RBA_REG_GTM_SPE4_IRQ_FORCINT_TRG_SPE_RCMP_POS                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE4_IRQ_FORCINT_TRG_SPE_RCMP_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_IRQ_MODE_IRQ_MODE (RW) */
#define RBA_REG_GTM_SPE4_IRQ_MODE_IRQ_MODE_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE4_IRQ_MODE_IRQ_MODE_LEN                             RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_SPE4_EIRQ_EN_SPE_NIPD_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE4_EIRQ_EN_SPE_NIPD_EIRQ_EN_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE4_EIRQ_EN_SPE_NIPD_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_EIRQ_EN_SPE_DCHG_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE4_EIRQ_EN_SPE_DCHG_EIRQ_EN_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE4_EIRQ_EN_SPE_DCHG_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_EIRQ_EN_SPE_PERR_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE4_EIRQ_EN_SPE_PERR_EIRQ_EN_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE4_EIRQ_EN_SPE_PERR_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_EIRQ_EN_SPE_BIS_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE4_EIRQ_EN_SPE_BIS_EIRQ_EN_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE4_EIRQ_EN_SPE_BIS_EIRQ_EN_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_EIRQ_EN_SPE_RCMP_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE4_EIRQ_EN_SPE_RCMP_EIRQ_EN_POS                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE4_EIRQ_EN_SPE_RCMP_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE4_REV_CNT_REV_CNT (RW) */
#define RBA_REG_GTM_SPE4_REV_CNT_REV_CNT_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE4_REV_CNT_REV_CNT_LEN                               RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_SPE4_REV_CMP_REV_CMP (RW) */
#define RBA_REG_GTM_SPE4_REV_CMP_REV_CMP_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE4_REV_CMP_REV_CMP_LEN                               RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_SPE5_CTRL_STAT_EN (RW) */
#define RBA_REG_GTM_SPE5_CTRL_STAT_EN_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE5_CTRL_STAT_EN_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_CTRL_STAT_SIE0 (RW) */
#define RBA_REG_GTM_SPE5_CTRL_STAT_SIE0_POS                                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE5_CTRL_STAT_SIE0_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_CTRL_STAT_SIE1 (RW) */
#define RBA_REG_GTM_SPE5_CTRL_STAT_SIE1_POS                                RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE5_CTRL_STAT_SIE1_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_CTRL_STAT_SIE2 (RW) */
#define RBA_REG_GTM_SPE5_CTRL_STAT_SIE2_POS                                RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE5_CTRL_STAT_SIE2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_CTRL_STAT_TRIG_SEL (RW) */
#define RBA_REG_GTM_SPE5_CTRL_STAT_TRIG_SEL_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE5_CTRL_STAT_TRIG_SEL_LEN                            RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_SPE5_CTRL_STAT_TIM_SEL (RW) */
#define RBA_REG_GTM_SPE5_CTRL_STAT_TIM_SEL_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_SPE5_CTRL_STAT_TIM_SEL_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_CTRL_STAT_FSOM (RW) */
#define RBA_REG_GTM_SPE5_CTRL_STAT_FSOM_POS                                RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_SPE5_CTRL_STAT_FSOM_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_CTRL_STAT_SPE_PAT_PTR (RW) */
#define RBA_REG_GTM_SPE5_CTRL_STAT_SPE_PAT_PTR_POS                         RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_SPE5_CTRL_STAT_SPE_PAT_PTR_LEN                         RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE5_CTRL_STAT_AIP (RW) */
#define RBA_REG_GTM_SPE5_CTRL_STAT_AIP_POS                                 RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_SPE5_CTRL_STAT_AIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE5_CTRL_STAT_ADIR (RW) */
#define RBA_REG_GTM_SPE5_CTRL_STAT_ADIR_POS                                RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_SPE5_CTRL_STAT_ADIR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_CTRL_STAT_PIP (RW) */
#define RBA_REG_GTM_SPE5_CTRL_STAT_PIP_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_SPE5_CTRL_STAT_PIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE5_CTRL_STAT_PDIR (RW) */
#define RBA_REG_GTM_SPE5_CTRL_STAT_PDIR_POS                                RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_SPE5_CTRL_STAT_PDIR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_CTRL_STAT_NIP (RW) */
#define RBA_REG_GTM_SPE5_CTRL_STAT_NIP_POS                                 RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_SPE5_CTRL_STAT_NIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE5_CTRL_STAT_FSOL (RW) */
#define RBA_REG_GTM_SPE5_CTRL_STAT_FSOL_POS                                RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_SPE5_CTRL_STAT_FSOL_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_SPE5_PAT_IP0_VAL (RW) */
#define RBA_REG_GTM_SPE5_PAT_IP0_VAL_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE5_PAT_IP0_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_PAT_IP0_PAT (RW) */
#define RBA_REG_GTM_SPE5_PAT_IP0_PAT_POS                                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE5_PAT_IP0_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE5_PAT_IP1_VAL (RW) */
#define RBA_REG_GTM_SPE5_PAT_IP1_VAL_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE5_PAT_IP1_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_PAT_IP1_PAT (RW) */
#define RBA_REG_GTM_SPE5_PAT_IP1_PAT_POS                                   RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_SPE5_PAT_IP1_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE5_PAT_IP2_VAL (RW) */
#define RBA_REG_GTM_SPE5_PAT_IP2_VAL_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_SPE5_PAT_IP2_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_PAT_IP2_PAT (RW) */
#define RBA_REG_GTM_SPE5_PAT_IP2_PAT_POS                                   RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_SPE5_PAT_IP2_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE5_PAT_IP3_VAL (RW) */
#define RBA_REG_GTM_SPE5_PAT_IP3_VAL_POS                                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_SPE5_PAT_IP3_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_PAT_IP3_PAT (RW) */
#define RBA_REG_GTM_SPE5_PAT_IP3_PAT_POS                                   RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_SPE5_PAT_IP3_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE5_PAT_IP4_VAL (RW) */
#define RBA_REG_GTM_SPE5_PAT_IP4_VAL_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_SPE5_PAT_IP4_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_PAT_IP4_PAT (RW) */
#define RBA_REG_GTM_SPE5_PAT_IP4_PAT_POS                                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_SPE5_PAT_IP4_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE5_PAT_IP5_VAL (RW) */
#define RBA_REG_GTM_SPE5_PAT_IP5_VAL_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_SPE5_PAT_IP5_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_PAT_IP5_PAT (RW) */
#define RBA_REG_GTM_SPE5_PAT_IP5_PAT_POS                                   RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_SPE5_PAT_IP5_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE5_PAT_IP6_VAL (RW) */
#define RBA_REG_GTM_SPE5_PAT_IP6_VAL_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_SPE5_PAT_IP6_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_PAT_IP6_PAT (RW) */
#define RBA_REG_GTM_SPE5_PAT_IP6_PAT_POS                                   RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_SPE5_PAT_IP6_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE5_PAT_IP7_VAL (RW) */
#define RBA_REG_GTM_SPE5_PAT_IP7_VAL_POS                                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_SPE5_PAT_IP7_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_PAT_IP7_PAT (RW) */
#define RBA_REG_GTM_SPE5_PAT_IP7_PAT_POS                                   RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_SPE5_PAT_IP7_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE5_OUT_PATy_SPE_OUT_PAT (RW) */
#define RBA_REG_GTM_SPE5_OUT_PATy_SPE_OUT_PAT_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE5_OUT_PATy_SPE_OUT_PAT_LEN                          RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE5_OUT_CTRL_SPE_OUT_CTRL (RW) */
#define RBA_REG_GTM_SPE5_OUT_CTRL_SPE_OUT_CTRL_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE5_OUT_CTRL_SPE_OUT_CTRL_LEN                         RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE5_IRQ_NOTIFY_SPE_NIPD (RW) */
#define RBA_REG_GTM_SPE5_IRQ_NOTIFY_SPE_NIPD_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE5_IRQ_NOTIFY_SPE_NIPD_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_IRQ_NOTIFY_SPE_DCHG (RW) */
#define RBA_REG_GTM_SPE5_IRQ_NOTIFY_SPE_DCHG_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE5_IRQ_NOTIFY_SPE_DCHG_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_IRQ_NOTIFY_SPE_PERR (RW) */
#define RBA_REG_GTM_SPE5_IRQ_NOTIFY_SPE_PERR_POS                           RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE5_IRQ_NOTIFY_SPE_PERR_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_IRQ_NOTIFY_SPE_BIS (RW) */
#define RBA_REG_GTM_SPE5_IRQ_NOTIFY_SPE_BIS_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE5_IRQ_NOTIFY_SPE_BIS_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_IRQ_NOTIFY_SPE_RCMP (RW) */
#define RBA_REG_GTM_SPE5_IRQ_NOTIFY_SPE_RCMP_POS                           RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE5_IRQ_NOTIFY_SPE_RCMP_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_IRQ_EN_SPE_NIPD_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE5_IRQ_EN_SPE_NIPD_IRQ_EN_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE5_IRQ_EN_SPE_NIPD_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_IRQ_EN_SPE_DCHG_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE5_IRQ_EN_SPE_DCHG_IRQ_EN_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE5_IRQ_EN_SPE_DCHG_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_IRQ_EN_SPE_PERR_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE5_IRQ_EN_SPE_PERR_IRQ_EN_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE5_IRQ_EN_SPE_PERR_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_IRQ_EN_SPE_BIS_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE5_IRQ_EN_SPE_BIS_IRQ_EN_POS                         RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE5_IRQ_EN_SPE_BIS_IRQ_EN_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_IRQ_EN_SPE_RCMP_IRQ_EN (RW) */
#define RBA_REG_GTM_SPE5_IRQ_EN_SPE_RCMP_IRQ_EN_POS                        RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE5_IRQ_EN_SPE_RCMP_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_IRQ_FORCINT_TRG_SPE_NIPD (RW) */
#define RBA_REG_GTM_SPE5_IRQ_FORCINT_TRG_SPE_NIPD_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE5_IRQ_FORCINT_TRG_SPE_NIPD_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_IRQ_FORCINT_TRG_SPE_DCHG (RW) */
#define RBA_REG_GTM_SPE5_IRQ_FORCINT_TRG_SPE_DCHG_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE5_IRQ_FORCINT_TRG_SPE_DCHG_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_IRQ_FORCINT_TRG_SPE_PERR (RW) */
#define RBA_REG_GTM_SPE5_IRQ_FORCINT_TRG_SPE_PERR_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE5_IRQ_FORCINT_TRG_SPE_PERR_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_IRQ_FORCINT_TRG_SPE_BIS (RW) */
#define RBA_REG_GTM_SPE5_IRQ_FORCINT_TRG_SPE_BIS_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE5_IRQ_FORCINT_TRG_SPE_BIS_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_IRQ_FORCINT_TRG_SPE_RCMP (RW) */
#define RBA_REG_GTM_SPE5_IRQ_FORCINT_TRG_SPE_RCMP_POS                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE5_IRQ_FORCINT_TRG_SPE_RCMP_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_IRQ_MODE_IRQ_MODE (RW) */
#define RBA_REG_GTM_SPE5_IRQ_MODE_IRQ_MODE_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE5_IRQ_MODE_IRQ_MODE_LEN                             RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_SPE5_EIRQ_EN_SPE_NIPD_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE5_EIRQ_EN_SPE_NIPD_EIRQ_EN_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE5_EIRQ_EN_SPE_NIPD_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_EIRQ_EN_SPE_DCHG_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE5_EIRQ_EN_SPE_DCHG_EIRQ_EN_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE5_EIRQ_EN_SPE_DCHG_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_EIRQ_EN_SPE_PERR_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE5_EIRQ_EN_SPE_PERR_EIRQ_EN_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE5_EIRQ_EN_SPE_PERR_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_EIRQ_EN_SPE_BIS_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE5_EIRQ_EN_SPE_BIS_EIRQ_EN_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE5_EIRQ_EN_SPE_BIS_EIRQ_EN_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_EIRQ_EN_SPE_RCMP_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPE5_EIRQ_EN_SPE_RCMP_EIRQ_EN_POS                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE5_EIRQ_EN_SPE_RCMP_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE5_REV_CNT_REV_CNT (RW) */
#define RBA_REG_GTM_SPE5_REV_CNT_REV_CNT_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE5_REV_CNT_REV_CNT_LEN                               RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_SPE5_REV_CMP_REV_CMP (RW) */
#define RBA_REG_GTM_SPE5_REV_CMP_REV_CMP_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE5_REV_CMP_REV_CMP_LEN                               RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MAP_CTRL_TSEL (RW) */
#define RBA_REG_GTM_MAP_CTRL_TSEL_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MAP_CTRL_TSEL_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MAP_CTRL_SSL (RW) */
#define RBA_REG_GTM_MAP_CTRL_SSL_POS                                       RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MAP_CTRL_SSL_LEN                                       RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_MAP_CTRL_LSEL (RW) */
#define RBA_REG_GTM_MAP_CTRL_LSEL_POS                                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MAP_CTRL_LSEL_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MAP_CTRL_TSPP0_EN (RW) */
#define RBA_REG_GTM_MAP_CTRL_TSPP0_EN_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MAP_CTRL_TSPP0_EN_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MAP_CTRL_TSPP0_DLD (RW) */
#define RBA_REG_GTM_MAP_CTRL_TSPP0_DLD_POS                                 RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_MAP_CTRL_TSPP0_DLD_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MAP_CTRL_TSPP0_I0V (RW) */
#define RBA_REG_GTM_MAP_CTRL_TSPP0_I0V_POS                                 RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_MAP_CTRL_TSPP0_I0V_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MAP_CTRL_TSPP0_I1V (RW) */
#define RBA_REG_GTM_MAP_CTRL_TSPP0_I1V_POS                                 RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_MAP_CTRL_TSPP0_I1V_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MAP_CTRL_TSPP0_I2V (RW) */
#define RBA_REG_GTM_MAP_CTRL_TSPP0_I2V_POS                                 RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_MAP_CTRL_TSPP0_I2V_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MAP_CTRL_TSPP1_EN (RW) */
#define RBA_REG_GTM_MAP_CTRL_TSPP1_EN_POS                                  RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_MAP_CTRL_TSPP1_EN_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MAP_CTRL_TSPP1_DLD (RW) */
#define RBA_REG_GTM_MAP_CTRL_TSPP1_DLD_POS                                 RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_MAP_CTRL_TSPP1_DLD_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MAP_CTRL_TSPP1_I0V (RW) */
#define RBA_REG_GTM_MAP_CTRL_TSPP1_I0V_POS                                 RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_MAP_CTRL_TSPP1_I0V_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MAP_CTRL_TSPP1_I1V (RW) */
#define RBA_REG_GTM_MAP_CTRL_TSPP1_I1V_POS                                 RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_MAP_CTRL_TSPP1_I1V_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MAP_CTRL_TSPP1_I2V (RW) */
#define RBA_REG_GTM_MAP_CTRL_TSPP1_I2V_POS                                 RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_MAP_CTRL_TSPP1_I2V_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCFG_CTRL_MEM0 (RW) */
#define RBA_REG_GTM_MCFG_CTRL_MEM0_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCFG_CTRL_MEM0_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MCFG_CTRL_MEM1 (RW) */
#define RBA_REG_GTM_MCFG_CTRL_MEM1_POS                                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCFG_CTRL_MEM1_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MCFG_CTRL_MEM2 (RW) */
#define RBA_REG_GTM_MCFG_CTRL_MEM2_POS                                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCFG_CTRL_MEM2_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MCFG_CTRL_MEM3 (RW) */
#define RBA_REG_GTM_MCFG_CTRL_MEM3_POS                                     RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MCFG_CTRL_MEM3_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MCFG_CTRL_MEM4 (RW) */
#define RBA_REG_GTM_MCFG_CTRL_MEM4_POS                                     RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MCFG_CTRL_MEM4_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MCFG_CTRL_MEM5 (RW) */
#define RBA_REG_GTM_MCFG_CTRL_MEM5_POS                                     RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MCFG_CTRL_MEM5_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MCFG_CTRL_MEM6 (RW) */
#define RBA_REG_GTM_MCFG_CTRL_MEM6_POS                                     RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MCFG_CTRL_MEM6_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_CHy_GPR0_GPR0 (RO) */
#define RBA_REG_GTM_TIMx_CHy_GPR0_GPR0_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_GPR0_GPR0_LEN                                 RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHy_GPR0_ECNT (RO) */
#define RBA_REG_GTM_TIMx_CHy_GPR0_ECNT_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMx_CHy_GPR0_ECNT_LEN                                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHy_GPR1_GPR1 (RW) */
#define RBA_REG_GTM_TIMx_CHy_GPR1_GPR1_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_GPR1_GPR1_LEN                                 RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHy_GPR1_ECNT (RW) */
#define RBA_REG_GTM_TIMx_CHy_GPR1_ECNT_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMx_CHy_GPR1_ECNT_LEN                                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHy_CNT_CNT (RW) */
#define RBA_REG_GTM_TIMx_CHy_CNT_CNT_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_CNT_CNT_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHy_ECNT_ECNT (RW) */
#define RBA_REG_GTM_TIMx_CHy_ECNT_ECNT_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_ECNT_ECNT_LEN                                 RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TIMx_CHy_CNTS_CNTS (RW) */
#define RBA_REG_GTM_TIMx_CHy_CNTS_CNTS_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_CNTS_CNTS_LEN                                 RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHy_CNTS_ECNT (RW) */
#define RBA_REG_GTM_TIMx_CHy_CNTS_ECNT_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMx_CHy_CNTS_ECNT_LEN                                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHy_TDUC_TO_CNT (RW) */
#define RBA_REG_GTM_TIMx_CHy_TDUC_TO_CNT_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_TDUC_TO_CNT_LEN                               RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHy_TDUC_TO_CNT1 (RW) */
#define RBA_REG_GTM_TIMx_CHy_TDUC_TO_CNT1_POS                              RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TIMx_CHy_TDUC_TO_CNT1_LEN                              RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHy_TDUC_TO_CNT2 (RW) */
#define RBA_REG_GTM_TIMx_CHy_TDUC_TO_CNT2_POS                              RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TIMx_CHy_TDUC_TO_CNT2_LEN                              RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHy_TDUV_TOV (RW) */
#define RBA_REG_GTM_TIMx_CHy_TDUV_TOV_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_TDUV_TOV_LEN                                  RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHy_TDUV_TOV1 (RW) */
#define RBA_REG_GTM_TIMx_CHy_TDUV_TOV1_POS                                 RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TIMx_CHy_TDUV_TOV1_LEN                                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHy_TDUV_TOV2 (RW) */
#define RBA_REG_GTM_TIMx_CHy_TDUV_TOV2_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TIMx_CHy_TDUV_TOV2_LEN                                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHy_TDUV_SLICING (RW) */
#define RBA_REG_GTM_TIMx_CHy_TDUV_SLICING_POS                              RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMx_CHy_TDUV_SLICING_LEN                              RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_CHy_TDUV_TCS_USE_SAMPLE_EVT (RW) */
#define RBA_REG_GTM_TIMx_CHy_TDUV_TCS_USE_SAMPLE_EVT_POS                   RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_TIMx_CHy_TDUV_TCS_USE_SAMPLE_EVT_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_TDUV_TDU_SAME_CNT_CLK (RW) */
#define RBA_REG_GTM_TIMx_CHy_TDUV_TDU_SAME_CNT_CLK_POS                     RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_TIMx_CHy_TDUV_TDU_SAME_CNT_CLK_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_TDUV_TCS (RW) */
#define RBA_REG_GTM_TIMx_CHy_TDUV_TCS_POS                                  RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_TIMx_CHy_TDUV_TCS_LEN                                  RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TIMx_CHy_FLT_RE_FLT_RE (RW) */
#define RBA_REG_GTM_TIMx_CHy_FLT_RE_FLT_RE_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_FLT_RE_FLT_RE_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHy_FLT_FE_FLT_FE (RW) */
#define RBA_REG_GTM_TIMx_CHy_FLT_FE_FLT_FE_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_FLT_FE_FLT_FE_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHy_CTRL_TIM_EN (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_TIM_EN_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_CTRL_TIM_EN_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_TIM_MODE (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_TIM_MODE_POS                             RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_CHy_CTRL_TIM_MODE_LEN                             RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TIMx_CHy_CTRL_OSM (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_OSM_POS                                  RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_CHy_CTRL_OSM_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_ARU_EN (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_ARU_EN_POS                               RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIMx_CHy_CTRL_ARU_EN_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_CICTRL (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_CICTRL_POS                               RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TIMx_CHy_CTRL_CICTRL_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_TBU0_SEL (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_TBU0_SEL_POS                             RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_TIMx_CHy_CTRL_TBU0_SEL_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_GPR0_SEL (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_GPR0_SEL_POS                             RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TIMx_CHy_CTRL_GPR0_SEL_LEN                             RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_CHy_CTRL_GPR1_SEL (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_GPR1_SEL_POS                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TIMx_CHy_CTRL_GPR1_SEL_LEN                             RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_CHy_CTRL_CNTS_SEL (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_CNTS_SEL_POS                             RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TIMx_CHy_CTRL_CNTS_SEL_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_DSL (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_DSL_POS                                  RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_TIMx_CHy_CTRL_DSL_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_ISL (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_ISL_POS                                  RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TIMx_CHy_CTRL_ISL_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_ECNT_RESET (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_ECNT_RESET_POS                           RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_TIMx_CHy_CTRL_ECNT_RESET_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_FLT_EN (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_FLT_EN_POS                               RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TIMx_CHy_CTRL_FLT_EN_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_FLT_CNT_FRQ (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_FLT_CNT_FRQ_POS                          RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_TIMx_CHy_CTRL_FLT_CNT_FRQ_LEN                          RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_CHy_CTRL_EXT_CAP_EN (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_EXT_CAP_EN_POS                           RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_TIMx_CHy_CTRL_EXT_CAP_EN_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_FLT_MODE_RE (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_FLT_MODE_RE_POS                          RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_TIMx_CHy_CTRL_FLT_MODE_RE_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_FLT_CTR_RE (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_FLT_CTR_RE_POS                           RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_TIMx_CHy_CTRL_FLT_CTR_RE_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_FLT_MODE_FE (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_FLT_MODE_FE_POS                          RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_TIMx_CHy_CTRL_FLT_MODE_FE_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_FLT_CTR_FE (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_FLT_CTR_FE_POS                           RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_TIMx_CHy_CTRL_FLT_CTR_FE_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_CLK_SEL (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_CLK_SEL_POS                              RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMx_CHy_CTRL_CLK_SEL_LEN                              RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TIMx_CHy_CTRL_FR_ECNT_OFL (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_FR_ECNT_OFL_POS                          RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_TIMx_CHy_CTRL_FR_ECNT_OFL_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_EGPR0_SEL (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_EGPR0_SEL_POS                            RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_TIMx_CHy_CTRL_EGPR0_SEL_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_EGPR1_SEL (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_EGPR1_SEL_POS                            RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_TIMx_CHy_CTRL_EGPR1_SEL_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_TOCTRL (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_TOCTRL_POS                               RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_TIMx_CHy_CTRL_TOCTRL_LEN                               RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_CHy_ECTRL_EXT_CAP_SRC (RW) */
#define RBA_REG_GTM_TIMx_CHy_ECTRL_EXT_CAP_SRC_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_ECTRL_EXT_CAP_SRC_LEN                         RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TIMx_CHy_ECTRL_USE_PREV_TDU_IN (RW) */
#define RBA_REG_GTM_TIMx_CHy_ECTRL_USE_PREV_TDU_IN_POS                     RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIMx_CHy_ECTRL_USE_PREV_TDU_IN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_ECTRL_TODET_IRQ_SRC (RW) */
#define RBA_REG_GTM_TIMx_CHy_ECTRL_TODET_IRQ_SRC_POS                       RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TIMx_CHy_ECTRL_TODET_IRQ_SRC_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_CHy_ECTRL_TDU_START (RW) */
#define RBA_REG_GTM_TIMx_CHy_ECTRL_TDU_START_POS                           RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TIMx_CHy_ECTRL_TDU_START_LEN                           RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TIMx_CHy_ECTRL_TDU_STOP (RW) */
#define RBA_REG_GTM_TIMx_CHy_ECTRL_TDU_STOP_POS                            RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TIMx_CHy_ECTRL_TDU_STOP_LEN                            RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TIMx_CHy_ECTRL_TDU_RESYNC (RW) */
#define RBA_REG_GTM_TIMx_CHy_ECTRL_TDU_RESYNC_POS                          RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TIMx_CHy_ECTRL_TDU_RESYNC_LEN                          RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TIMx_CHy_ECTRL_ECLK_SEL (RW) */
#define RBA_REG_GTM_TIMx_CHy_ECTRL_ECLK_SEL_POS                            RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_TIMx_CHy_ECTRL_ECLK_SEL_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_ECTRL_USE_PREV_CH_IN (RW) */
#define RBA_REG_GTM_TIMx_CHy_ECTRL_USE_PREV_CH_IN_POS                      RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_TIMx_CHy_ECTRL_USE_PREV_CH_IN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL (RW) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_ECNTOFL (RW) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_ECNTOFL_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_ECNTOFL_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_CNTOFL (RW) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_CNTOFL_POS                         RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_CNTOFL_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GPROFL (RW) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GPROFL_POS                         RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GPROFL_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_TODET (RW) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_TODET_POS                          RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_TODET_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GLITCHDET (RW) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GLITCHDET_POS                      RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GLITCHDET_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_EN_NEWVAL_IRQ_EN (RW) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_NEWVAL_IRQ_EN_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_NEWVAL_IRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_EN_ECNTOFL_IRQ_EN (RW) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_ECNTOFL_IRQ_EN_POS                     RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_ECNTOFL_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_EN_CNTOFL_IRQ_EN (RW) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_CNTOFL_IRQ_EN_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_CNTOFL_IRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_EN_GPROFL_IRQ_EN (RW) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_GPROFL_IRQ_EN_POS                      RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_GPROFL_IRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_EN_TODET_IRQ_EN (RW) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_TODET_IRQ_EN_POS                       RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_TODET_IRQ_EN_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_EN_GLITCHDET_IRQ_EN (RW) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_GLITCHDET_IRQ_EN_POS                   RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_GLITCHDET_IRQ_EN_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_NEWVAL (RW) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_NEWVAL_POS                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_NEWVAL_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_ECNTOFL (RW) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_ECNTOFL_POS                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_ECNTOFL_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_CNTOFL (RW) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_CNTOFL_POS                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_CNTOFL_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_GPROFL (RW) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_GPROFL_POS                    RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_GPROFL_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_TODET (RW) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_TODET_POS                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_TODET_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_GLITCHDET (RW) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_GLITCHDET_POS                 RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_GLITCHDET_LEN                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_MODE_IRQ_MODE (RW) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_MODE_IRQ_MODE_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_IRQ_MODE_IRQ_MODE_LEN                         RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_CHy_EIRQ_EN_NEWVAL_EIRQ_EN (RW) */
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_NEWVAL_EIRQ_EN_POS                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_NEWVAL_EIRQ_EN_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_EIRQ_EN_ECNTOFL_EIRQ_EN (RW) */
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_ECNTOFL_EIRQ_EN_POS                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_ECNTOFL_EIRQ_EN_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_EIRQ_EN_CNTOFL_EIRQ_EN (RW) */
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_CNTOFL_EIRQ_EN_POS                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_CNTOFL_EIRQ_EN_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_EIRQ_EN_GPROFL_EIRQ_EN (RW) */
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_GPROFL_EIRQ_EN_POS                    RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_GPROFL_EIRQ_EN_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_EIRQ_EN_TODET_EIRQ_EN (RW) */
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_TODET_EIRQ_EN_POS                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_TODET_EIRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_EIRQ_EN_GLITCHDET_EIRQ_EN (RW) */
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_GLITCHDET_EIRQ_EN_POS                 RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_GLITCHDET_EIRQ_EN_LEN                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_INP_VAL_F_OUT (RW) */
#define RBA_REG_GTM_TIMx_INP_VAL_F_OUT_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_INP_VAL_F_OUT_LEN                                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_INP_VAL_F_IN (RW) */
#define RBA_REG_GTM_TIMx_INP_VAL_F_IN_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TIMx_INP_VAL_F_IN_LEN                                  RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_INP_VAL_TIM_IN (RW) */
#define RBA_REG_GTM_TIMx_INP_VAL_TIM_IN_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TIMx_INP_VAL_TIM_IN_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_IN_SRC_VAL_0 (RW) */
#define RBA_REG_GTM_TIMx_IN_SRC_VAL_0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_IN_SRC_VAL_0_LEN                                  RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_IN_SRC_MODE_0 (RW) */
#define RBA_REG_GTM_TIMx_IN_SRC_MODE_0_POS                                 RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIMx_IN_SRC_MODE_0_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_IN_SRC_VAL_1 (RW) */
#define RBA_REG_GTM_TIMx_IN_SRC_VAL_1_POS                                  RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_IN_SRC_VAL_1_LEN                                  RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_IN_SRC_MODE_1 (RW) */
#define RBA_REG_GTM_TIMx_IN_SRC_MODE_1_POS                                 RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TIMx_IN_SRC_MODE_1_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_IN_SRC_VAL_2 (RW) */
#define RBA_REG_GTM_TIMx_IN_SRC_VAL_2_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TIMx_IN_SRC_VAL_2_LEN                                  RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_IN_SRC_MODE_2 (RW) */
#define RBA_REG_GTM_TIMx_IN_SRC_MODE_2_POS                                 RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TIMx_IN_SRC_MODE_2_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_IN_SRC_VAL_3 (RW) */
#define RBA_REG_GTM_TIMx_IN_SRC_VAL_3_POS                                  RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TIMx_IN_SRC_VAL_3_LEN                                  RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_IN_SRC_MODE_3 (RW) */
#define RBA_REG_GTM_TIMx_IN_SRC_MODE_3_POS                                 RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TIMx_IN_SRC_MODE_3_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_IN_SRC_VAL_4 (RW) */
#define RBA_REG_GTM_TIMx_IN_SRC_VAL_4_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TIMx_IN_SRC_VAL_4_LEN                                  RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_IN_SRC_MODE_4 (RW) */
#define RBA_REG_GTM_TIMx_IN_SRC_MODE_4_POS                                 RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_TIMx_IN_SRC_MODE_4_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_IN_SRC_VAL_5 (RW) */
#define RBA_REG_GTM_TIMx_IN_SRC_VAL_5_POS                                  RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_TIMx_IN_SRC_VAL_5_LEN                                  RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_IN_SRC_MODE_5 (RW) */
#define RBA_REG_GTM_TIMx_IN_SRC_MODE_5_POS                                 RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_TIMx_IN_SRC_MODE_5_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_IN_SRC_VAL_6 (RW) */
#define RBA_REG_GTM_TIMx_IN_SRC_VAL_6_POS                                  RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMx_IN_SRC_VAL_6_LEN                                  RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_IN_SRC_MODE_6 (RW) */
#define RBA_REG_GTM_TIMx_IN_SRC_MODE_6_POS                                 RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_TIMx_IN_SRC_MODE_6_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_IN_SRC_VAL_7 (RW) */
#define RBA_REG_GTM_TIMx_IN_SRC_VAL_7_POS                                  RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_TIMx_IN_SRC_VAL_7_LEN                                  RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_IN_SRC_MODE_7 (RW) */
#define RBA_REG_GTM_TIMx_IN_SRC_MODE_7_POS                                 RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_TIMx_IN_SRC_MODE_7_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_RST_RST_CH0 (RW) */
#define RBA_REG_GTM_TIMx_RST_RST_CH0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_RST_RST_CH0_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_RST_RST_CH1 (RW) */
#define RBA_REG_GTM_TIMx_RST_RST_CH1_POS                                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_RST_RST_CH1_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_RST_RST_CH2 (RW) */
#define RBA_REG_GTM_TIMx_RST_RST_CH2_POS                                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIMx_RST_RST_CH2_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_RST_RST_CH3 (RW) */
#define RBA_REG_GTM_TIMx_RST_RST_CH3_POS                                   RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIMx_RST_RST_CH3_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_RST_RST_CH4 (RW) */
#define RBA_REG_GTM_TIMx_RST_RST_CH4_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_RST_RST_CH4_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_RST_RST_CH5 (RW) */
#define RBA_REG_GTM_TIMx_RST_RST_CH5_POS                                   RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIMx_RST_RST_CH5_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_RST_RST_CH6 (RW) */
#define RBA_REG_GTM_TIMx_RST_RST_CH6_POS                                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TIMx_RST_RST_CH6_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_RST_RST_CH7 (RW) */
#define RBA_REG_GTM_TIMx_RST_RST_CH7_POS                                   RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_TIMx_RST_RST_CH7_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_CTRL_SR0_TRIG (RW) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_SR0_TRIG_POS                             RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_TOMx_CHy_CTRL_SR0_TRIG_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_CTRL_SL (RW) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_SL_POS                                   RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_TOMx_CHy_CTRL_SL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_CTRL_CLK_SRC_SR (RW) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_CLK_SRC_SR_POS                           RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_CHy_CTRL_CLK_SRC_SR_LEN                           RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TOMx_CHy_CTRL_TRIG_PULSE (RW) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_TRIG_PULSE_POS                           RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_TOMx_CHy_CTRL_TRIG_PULSE_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_CTRL_RST_CCU0 (RW) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_RST_CCU0_POS                             RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_TOMx_CHy_CTRL_RST_CCU0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_CTRL_OSM_TRIG (RW) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_OSM_TRIG_POS                             RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_TOMx_CHy_CTRL_OSM_TRIG_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_CTRL_EXT_TRIG (RW) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_EXT_TRIG_POS                             RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_TOMx_CHy_CTRL_EXT_TRIG_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_CTRL_EXTTRIGOUT (RW) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_EXTTRIGOUT_POS                           RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_TOMx_CHy_CTRL_EXTTRIGOUT_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_CTRL_TRIGOUT (RW) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_TRIGOUT_POS                              RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TOMx_CHy_CTRL_TRIGOUT_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_CTRL_OSM (RW) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_OSM_POS                                  RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_TOMx_CHy_CTRL_OSM_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_CTRL_BITREV (RW) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_BITREV_POS                               RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_TOMx_CHy_CTRL_BITREV_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_CTRL_SPEM (RW) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_SPEM_POS                                 RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_TOMx_CHy_CTRL_SPEM_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_CTRL_GCM (RW) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_GCM_POS                                  RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_TOMx_CHy_CTRL_GCM_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_SR0_SR0 (RW) */
#define RBA_REG_GTM_TOMx_CHy_SR0_SR0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_SR0_SR0_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TOMx_CHy_SR1_SR1 (RW) */
#define RBA_REG_GTM_TOMx_CHy_SR1_SR1_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_SR1_SR1_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TOMx_CHy_CM0_CM0 (RW) */
#define RBA_REG_GTM_TOMx_CHy_CM0_CM0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_CM0_CM0_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TOMx_CHy_CM1_CM1 (RW) */
#define RBA_REG_GTM_TOMx_CHy_CM1_CM1_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_CM1_CM1_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TOMx_CHy_CN0_CN0 (RW) */
#define RBA_REG_GTM_TOMx_CHy_CN0_CN0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_CN0_CN0_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TOMx_CHy_STAT_OL (RW) */
#define RBA_REG_GTM_TOMx_CHy_STAT_OL_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_STAT_OL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_IRQ_NOTIFY_CCU0TC (RW) */
#define RBA_REG_GTM_TOMx_CHy_IRQ_NOTIFY_CCU0TC_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_IRQ_NOTIFY_CCU0TC_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_IRQ_NOTIFY_CCU1TC (RW) */
#define RBA_REG_GTM_TOMx_CHy_IRQ_NOTIFY_CCU1TC_POS                         RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TOMx_CHy_IRQ_NOTIFY_CCU1TC_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_IRQ_EN_CCU0TC_IRQ_EN (RW) */
#define RBA_REG_GTM_TOMx_CHy_IRQ_EN_CCU0TC_IRQ_EN_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_IRQ_EN_CCU0TC_IRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_IRQ_EN_CCU1TC_IRQ_EN (RW) */
#define RBA_REG_GTM_TOMx_CHy_IRQ_EN_CCU1TC_IRQ_EN_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TOMx_CHy_IRQ_EN_CCU1TC_IRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_IRQ_FORCINT_TRG_CCU0TC0 (RW) */
#define RBA_REG_GTM_TOMx_CHy_IRQ_FORCINT_TRG_CCU0TC0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_IRQ_FORCINT_TRG_CCU0TC0_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_IRQ_FORCINT_TRG_CCU1TC0 (RW) */
#define RBA_REG_GTM_TOMx_CHy_IRQ_FORCINT_TRG_CCU1TC0_POS                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TOMx_CHy_IRQ_FORCINT_TRG_CCU1TC0_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_IRQ_MODE_IRQ_MODE (RW) */
#define RBA_REG_GTM_TOMx_CHy_IRQ_MODE_IRQ_MODE_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_IRQ_MODE_IRQ_MODE_LEN                         RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_HOST_TRIG (RW) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_HOST_TRIG_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_HOST_TRIG_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH0 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH0_POS                         RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH0_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH1 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH1_POS                         RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH1_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH2 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH2_POS                         RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH2_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH3 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH3_POS                         RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH3_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH4 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH4_POS                         RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH4_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH5 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH5_POS                         RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH5_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH6 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH6_POS                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH6_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH7 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH7_POS                         RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH7_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL0 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL0_POS                      RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL0_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL1 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL1_POS                      RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL1_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL2 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL2_POS                      RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL2_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL3 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL3_POS                      RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL3_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL4 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL4_POS                      RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL4_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL5 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL5_POS                      RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL5_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL6 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL6_POS                      RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL6_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL7 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL7_POS                      RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL7_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ACT_TB_ACT_TB (RW) */
#define RBA_REG_GTM_TOMx_TGCy_ACT_TB_ACT_TB_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCy_ACT_TB_ACT_TB_LEN                            RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TOMx_TGCy_ACT_TB_TB_TRIG (RW) */
#define RBA_REG_GTM_TOMx_TGCy_ACT_TB_TB_TRIG_POS                           RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TOMx_TGCy_ACT_TB_TB_TRIG_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_ACT_TB_TBU_SEL (RW) */
#define RBA_REG_GTM_TOMx_TGCy_ACT_TB_TBU_SEL_POS                           RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_TOMx_TGCy_ACT_TB_TBU_SEL_LEN                           RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL0 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL0_POS                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL0_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL1 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL1_POS                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL1_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL2 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL2_POS                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL2_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL3 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL3_POS                     RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL3_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL4 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL4_POS                     RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL4_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL5 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL5_POS                     RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL5_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL6 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL6_POS                     RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL6_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL7 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL7_POS                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL7_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH0 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH0_POS                     RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH0_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH1 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH1_POS                     RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH1_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH2 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH2_POS                     RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH2_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH3 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH3_POS                     RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH3_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH4 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH4_POS                     RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH4_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH5 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH5_POS                     RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH5_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH6 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH6_POS                     RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH6_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH7 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH7_POS                     RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH7_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG0 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG0_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG0_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG1 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG1_POS                       RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG1_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG2 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG2_POS                       RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG2_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG3 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG3_POS                       RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG3_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG4 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG4_POS                       RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG4_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG5 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG5_POS                       RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG5_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG6 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG6_POS                       RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG6_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG7 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG7_POS                       RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG7_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL0 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL0_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL1 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL1_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL1_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL2 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL2_POS                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL2_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL3 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL3_POS                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL3_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL4 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL4_POS                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL4_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL5 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL5_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL5_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL6 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL6_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL6_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL7 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL7_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL7_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT0 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT0_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT1 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT1_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT1_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT2 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT2_POS                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT2_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT3 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT3_POS                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT3_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT4 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT4_POS                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT4_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT5 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT5_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT5_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT6 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT6_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT6_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT7 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT7_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT7_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL0 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL0_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL1 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL1_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL1_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL2 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL2_POS                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL2_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL3 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL3_POS                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL3_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL4 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL4_POS                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL4_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL5 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL5_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL5_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL6 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL6_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL6_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL7 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL7_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL7_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT0 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT0_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT1 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT1_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT1_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT2 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT2_POS                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT2_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT3 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT3_POS                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT3_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT4 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT4_POS                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT4_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT5 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT5_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT5_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT6 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT6_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT6_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT7 (RW) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT7_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT7_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_CHy_RDADDR_RDADDR0 (RW) */
#define RBA_REG_GTM_ATOMx_CHy_RDADDR_RDADDR0_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_RDADDR_RDADDR0_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_ATOMx_CHy_RDADDR_RDADDR1 (RW) */
#define RBA_REG_GTM_ATOMx_CHy_RDADDR_RDADDR1_POS                           RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ATOMx_CHy_RDADDR_RDADDR1_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_MODE (RW) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_MODE_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_MODE_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_TB12_SEL (RW) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_TB12_SEL_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_TB12_SEL_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_ARU_EN (RW) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_ARU_EN_POS                              RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_ARU_EN_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_ACB (RW) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_LEN                                 RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_CMP_CTRL (RW) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_CMP_CTRL_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_CMP_CTRL_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_SL (RW) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_SL_POS                                  RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_SL_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_CLK_SRC_SR (RW) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_CLK_SRC_SR_POS                          RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_CLK_SRC_SR_LEN                          RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_WR_REQ (RW) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_WR_REQ_POS                              RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_WR_REQ_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_TRIG_PULSE (RW) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_TRIG_PULSE_POS                          RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_TRIG_PULSE_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_RST_CCU0 (RW) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_RST_CCU0_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_RST_CCU0_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_OSM_TRIG (RW) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_OSM_TRIG_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_OSM_TRIG_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_EXT_TRIG (RW) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_EXT_TRIG_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_EXT_TRIG_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_EXTTRIGOUT (RW) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_EXTTRIGOUT_POS                          RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_EXTTRIGOUT_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_TRIGOUT (RW) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_TRIGOUT_POS                             RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_TRIGOUT_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_SLA (RW) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_SLA_POS                                 RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_SLA_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_OSM (RW) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_OSM_POS                                 RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_OSM_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_ABM (RW) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_ABM_POS                                 RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_ABM_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_SOMB (RW) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_SOMB_POS                                RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_SOMB_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_SR0_SR0 (RW) */
#define RBA_REG_GTM_ATOMx_CHy_SR0_SR0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_SR0_SR0_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ATOMx_CHy_SR1_SR1 (RW) */
#define RBA_REG_GTM_ATOMx_CHy_SR1_SR1_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_SR1_SR1_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ATOMx_CHy_CM0_CM0 (RW) */
#define RBA_REG_GTM_ATOMx_CHy_CM0_CM0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_CM0_CM0_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ATOMx_CHy_CM1_CM1 (RW) */
#define RBA_REG_GTM_ATOMx_CHy_CM1_CM1_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_CM1_CM1_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ATOMx_CHy_CN0_CN0 (RW) */
#define RBA_REG_GTM_ATOMx_CHy_CN0_CN0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_CN0_CN0_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ATOMx_CHy_STAT_OL (RW) */
#define RBA_REG_GTM_ATOMx_CHy_STAT_OL_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_STAT_OL_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_STAT_ACBI (RW) */
#define RBA_REG_GTM_ATOMx_CHy_STAT_ACBI_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ATOMx_CHy_STAT_ACBI_LEN                                RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_ATOMx_CHy_STAT_DV (RW) */
#define RBA_REG_GTM_ATOMx_CHy_STAT_DV_POS                                  RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ATOMx_CHy_STAT_DV_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_STAT_WRF (RW) */
#define RBA_REG_GTM_ATOMx_CHy_STAT_WRF_POS                                 RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ATOMx_CHy_STAT_WRF_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_STAT_ACBO (RW) */
#define RBA_REG_GTM_ATOMx_CHy_STAT_ACBO_POS                                RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ATOMx_CHy_STAT_ACBO_LEN                                RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU0TC (RW) */
#define RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU0TC_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU0TC_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU1TC (RW) */
#define RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU1TC_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU1TC_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_IRQ_EN_CCU0TC_IRQ_EN (RW) */
#define RBA_REG_GTM_ATOMx_CHy_IRQ_EN_CCU0TC_IRQ_EN_POS                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_IRQ_EN_CCU0TC_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_IRQ_EN_CCU1TC_IRQ_EN (RW) */
#define RBA_REG_GTM_ATOMx_CHy_IRQ_EN_CCU1TC_IRQ_EN_POS                     RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ATOMx_CHy_IRQ_EN_CCU1TC_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_IRQ_FORCINT_TRG_CCU0TC (RW) */
#define RBA_REG_GTM_ATOMx_CHy_IRQ_FORCINT_TRG_CCU0TC_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_IRQ_FORCINT_TRG_CCU0TC_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_IRQ_FORCINT_TRG_CCU1TC (RW) */
#define RBA_REG_GTM_ATOMx_CHy_IRQ_FORCINT_TRG_CCU1TC_POS                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ATOMx_CHy_IRQ_FORCINT_TRG_CCU1TC_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_IRQ_MODE_IRQ_MODE (RW) */
#define RBA_REG_GTM_ATOMx_CHy_IRQ_MODE_IRQ_MODE_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_IRQ_MODE_IRQ_MODE_LEN                        RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_HOST_TRIG (RW) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_HOST_TRIG_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_HOST_TRIG_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH0 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH0_POS                         RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH0_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH1 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH1_POS                         RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH1_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH2 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH2_POS                         RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH2_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH3 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH3_POS                         RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH3_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH4 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH4_POS                         RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH4_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH5 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH5_POS                         RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH5_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH6 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH6_POS                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH6_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH7 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH7_POS                         RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH7_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL0 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL0_POS                      RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL0_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL1 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL1_POS                      RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL1_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL2 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL2_POS                      RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL2_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL3 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL3_POS                      RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL3_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL4 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL4_POS                      RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL4_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL5 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL5_POS                      RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL5_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL6 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL6_POS                      RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL6_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL7 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL7_POS                      RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL7_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL0 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL0_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL1 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL1_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL1_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL2 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL2_POS                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL2_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL3 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL3_POS                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL3_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL4 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL4_POS                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL4_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL5 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL5_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL5_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL6 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL6_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL6_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL7 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL7_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL7_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT0 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT0_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT1 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT1_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT1_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT2 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT2_POS                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT2_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT3 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT3_POS                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT3_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT4 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT4_POS                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT4_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT5 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT5_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT5_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT6 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT6_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT6_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT7 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT7_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT7_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ACT_TB_ACT_TB (RW) */
#define RBA_REG_GTM_ATOMx_AGC_ACT_TB_ACT_TB_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_AGC_ACT_TB_ACT_TB_LEN                            RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ATOMx_AGC_ACT_TB_TB_TRIG (RW) */
#define RBA_REG_GTM_ATOMx_AGC_ACT_TB_TB_TRIG_POS                           RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ATOMx_AGC_ACT_TB_TB_TRIG_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_ACT_TB_TBU_SEL (RW) */
#define RBA_REG_GTM_ATOMx_AGC_ACT_TB_TBU_SEL_POS                           RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ATOMx_AGC_ACT_TB_TBU_SEL_LEN                           RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL0 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL0_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL1 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL1_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL1_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL2 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL2_POS                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL2_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL3 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL3_POS                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL3_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL4 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL4_POS                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL4_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL5 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL5_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL5_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL6 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL6_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL6_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL7 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL7_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL7_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT0 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT0_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT1 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT1_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT1_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT2 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT2_POS                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT2_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT3 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT3_POS                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT3_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT4 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT4_POS                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT4_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT5 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT5_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT5_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT6 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT6_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT6_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT7 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT7_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT7_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL0 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL0_POS                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL0_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL1 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL1_POS                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL1_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL2 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL2_POS                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL2_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL3 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL3_POS                     RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL3_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL4 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL4_POS                     RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL4_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL5 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL5_POS                     RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL5_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL6 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL6_POS                     RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL6_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL7 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL7_POS                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL7_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH0 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH0_POS                     RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH0_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH1 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH1_POS                     RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH1_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH2 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH2_POS                     RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH2_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH3 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH3_POS                     RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH3_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH4 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH4_POS                     RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH4_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH5 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH5_POS                     RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH5_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH6 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH6_POS                     RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH6_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH7 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH7_POS                     RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH7_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG0 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG0_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG0_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG1 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG1_POS                       RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG1_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG2 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG2_POS                       RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG2_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG3 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG3_POS                       RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG3_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG4 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG4_POS                       RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG4_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG5 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG5_POS                       RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG5_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG6 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG6_POS                       RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG6_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG7 (RW) */
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG7_POS                       RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG7_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DTMx_CTRL_CLK_SEL (RW) */
#define RBA_REG_GTM_DTMx_CTRL_CLK_SEL_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTMx_CTRL_CLK_SEL_LEN                                  RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DTMx_CTRL_DTM_SEL (RW) */
#define RBA_REG_GTM_DTMx_CTRL_DTM_SEL_POS                                  RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DTMx_CTRL_DTM_SEL_LEN                                  RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DTMx_CTRL_UPD_MODE (RW) */
#define RBA_REG_GTM_DTMx_CTRL_UPD_MODE_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DTMx_CTRL_UPD_MODE_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DTMx_CTRL_SR_UPD_EN (RW) */
#define RBA_REG_GTM_DTMx_CTRL_SR_UPD_EN_POS                                RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DTMx_CTRL_SR_UPD_EN_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CTRL_SHUT_OFF_RST (RW) */
#define RBA_REG_GTM_DTMx_CTRL_SHUT_OFF_RST_POS                             RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DTMx_CTRL_SHUT_OFF_RST_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL1_O1SEL_0 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL1_O1SEL_0_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTMx_CH_CTRL1_O1SEL_0_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL1_SWAP_0 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL1_SWAP_0_POS                               RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DTMx_CH_CTRL1_SWAP_0_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL1_O1F_0 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL1_O1F_0_POS                                RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DTMx_CH_CTRL1_O1F_0_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DTMx_CH_CTRL1_XDT_EN_0_1 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL1_XDT_EN_0_1_POS                           RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DTMx_CH_CTRL1_XDT_EN_0_1_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL1_O1SEL_1 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL1_O1SEL_1_POS                              RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DTMx_CH_CTRL1_O1SEL_1_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL1_I1SEL_1 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL1_I1SEL_1_POS                              RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DTMx_CH_CTRL1_I1SEL_1_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL1_SH_EN_1 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL1_SH_EN_1_POS                              RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DTMx_CH_CTRL1_SH_EN_1_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL1_SWAP_1 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL1_SWAP_1_POS                               RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DTMx_CH_CTRL1_SWAP_1_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL1_O1F_1 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL1_O1F_1_POS                                RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DTMx_CH_CTRL1_O1F_1_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DTMx_CH_CTRL1_O1SEL_2 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL1_O1SEL_2_POS                              RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DTMx_CH_CTRL1_O1SEL_2_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL1_I1SEL_2 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL1_I1SEL_2_POS                              RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DTMx_CH_CTRL1_I1SEL_2_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL1_SH_EN_2 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL1_SH_EN_2_POS                              RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DTMx_CH_CTRL1_SH_EN_2_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL1_SWAP_2 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL1_SWAP_2_POS                               RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DTMx_CH_CTRL1_SWAP_2_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL1_O1F_2 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL1_O1F_2_POS                                RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DTMx_CH_CTRL1_O1F_2_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DTMx_CH_CTRL1_XDT_EN_2_3 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL1_XDT_EN_2_3_POS                           RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DTMx_CH_CTRL1_XDT_EN_2_3_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL1_O1SEL_3 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL1_O1SEL_3_POS                              RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DTMx_CH_CTRL1_O1SEL_3_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL1_I1SEL_3 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL1_I1SEL_3_POS                              RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DTMx_CH_CTRL1_I1SEL_3_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL1_SH_EN_3 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL1_SH_EN_3_POS                              RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DTMx_CH_CTRL1_SH_EN_3_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL1_SWAP_3 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL1_SWAP_3_POS                               RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DTMx_CH_CTRL1_SWAP_3_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL1_O1F_3 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL1_O1F_3_POS                                RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DTMx_CH_CTRL1_O1F_3_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DTMx_CH_CTRL2_POL0_0 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_POL0_0_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTMx_CH_CTRL2_POL0_0_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_OC0_0 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_OC0_0_POS                                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DTMx_CH_CTRL2_OC0_0_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SL0_0 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SL0_0_POS                                RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SL0_0_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_DT0_0 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_DT0_0_POS                                RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DTMx_CH_CTRL2_DT0_0_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_POL1_0 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_POL1_0_POS                               RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DTMx_CH_CTRL2_POL1_0_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_OC1_0 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_OC1_0_POS                                RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DTMx_CH_CTRL2_OC1_0_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SL1_0 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SL1_0_POS                                RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SL1_0_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_DT1_0 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_DT1_0_POS                                RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DTMx_CH_CTRL2_DT1_0_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_POL0_1 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_POL0_1_POS                               RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DTMx_CH_CTRL2_POL0_1_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_OC0_1 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_OC0_1_POS                                RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DTMx_CH_CTRL2_OC0_1_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SL0_1 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SL0_1_POS                                RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SL0_1_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_DT0_1 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_DT0_1_POS                                RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DTMx_CH_CTRL2_DT0_1_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_POL1_1 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_POL1_1_POS                               RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DTMx_CH_CTRL2_POL1_1_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_OC1_1 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_OC1_1_POS                                RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DTMx_CH_CTRL2_OC1_1_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SL1_1 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SL1_1_POS                                RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SL1_1_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_DT1_1 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_DT1_1_POS                                RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_DTMx_CH_CTRL2_DT1_1_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_POL0_2 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_POL0_2_POS                               RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DTMx_CH_CTRL2_POL0_2_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_OC0_2 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_OC0_2_POS                                RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DTMx_CH_CTRL2_OC0_2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SL0_2 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SL0_2_POS                                RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SL0_2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_DT0_2 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_DT0_2_POS                                RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DTMx_CH_CTRL2_DT0_2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_POL1_2 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_POL1_2_POS                               RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DTMx_CH_CTRL2_POL1_2_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_OC1_2 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_OC1_2_POS                                RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DTMx_CH_CTRL2_OC1_2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SL1_2 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SL1_2_POS                                RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SL1_2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_DT1_2 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_DT1_2_POS                                RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DTMx_CH_CTRL2_DT1_2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_POL0_3 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_POL0_3_POS                               RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DTMx_CH_CTRL2_POL0_3_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_OC0_3 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_OC0_3_POS                                RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DTMx_CH_CTRL2_OC0_3_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SL0_3 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SL0_3_POS                                RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SL0_3_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_DT0_3 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_DT0_3_POS                                RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DTMx_CH_CTRL2_DT0_3_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_POL1_3 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_POL1_3_POS                               RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DTMx_CH_CTRL2_POL1_3_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_OC1_3 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_OC1_3_POS                                RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_DTMx_CH_CTRL2_OC1_3_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SL1_3 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SL1_3_POS                                RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SL1_3_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_DT1_3 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_DT1_3_POS                                RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_DTMx_CH_CTRL2_DT1_3_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_POL0_0_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_POL0_0_SR_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_POL0_0_SR_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_OC0_0_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_OC0_0_SR_POS                          RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_OC0_0_SR_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_SL0_0_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_SL0_0_SR_POS                          RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_SL0_0_SR_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_DT0_0_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_DT0_0_SR_POS                          RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_DT0_0_SR_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_POL1_0_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_POL1_0_SR_POS                         RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_POL1_0_SR_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_OC1_0_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_OC1_0_SR_POS                          RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_OC1_0_SR_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_SL1_0_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_SL1_0_SR_POS                          RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_SL1_0_SR_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_DT1_0_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_DT1_0_SR_POS                          RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_DT1_0_SR_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_POL0_1_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_POL0_1_SR_POS                         RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_POL0_1_SR_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_OC0_1_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_OC0_1_SR_POS                          RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_OC0_1_SR_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_SL0_1_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_SL0_1_SR_POS                          RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_SL0_1_SR_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_DT0_1_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_DT0_1_SR_POS                          RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_DT0_1_SR_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_POL1_1_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_POL1_1_SR_POS                         RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_POL1_1_SR_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_OC1_1_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_OC1_1_SR_POS                          RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_OC1_1_SR_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_SL1_1_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_SL1_1_SR_POS                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_SL1_1_SR_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_DT1_1_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_DT1_1_SR_POS                          RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_DT1_1_SR_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_POL0_2_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_POL0_2_SR_POS                         RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_POL0_2_SR_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_OC0_2_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_OC0_2_SR_POS                          RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_OC0_2_SR_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_SL0_2_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_SL0_2_SR_POS                          RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_SL0_2_SR_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_DT0_2_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_DT0_2_SR_POS                          RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_DT0_2_SR_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_POL1_2_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_POL1_2_SR_POS                         RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_POL1_2_SR_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_OC1_2_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_OC1_2_SR_POS                          RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_OC1_2_SR_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_SL1_2_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_SL1_2_SR_POS                          RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_SL1_2_SR_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_DT1_2_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_DT1_2_SR_POS                          RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_DT1_2_SR_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_POL0_3_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_POL0_3_SR_POS                         RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_POL0_3_SR_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_OC0_3_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_OC0_3_SR_POS                          RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_OC0_3_SR_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_SL0_3_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_SL0_3_SR_POS                          RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_SL0_3_SR_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_DT0_3_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_DT0_3_SR_POS                          RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_DT0_3_SR_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_POL1_3_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_POL1_3_SR_POS                         RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_POL1_3_SR_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_OC1_3_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_OC1_3_SR_POS                          RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_OC1_3_SR_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_SL1_3_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_SL1_3_SR_POS                          RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_SL1_3_SR_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL2_SR_DT1_3_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_DT1_3_SR_POS                          RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_DTMx_CH_CTRL2_SR_DT1_3_SR_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_PS_CTRL_RELBLK (RW) */
#define RBA_REG_GTM_DTMx_PS_CTRL_RELBLK_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTMx_PS_CTRL_RELBLK_LEN                                RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DTMx_PS_CTRL_PSU_IN_SEL (RW) */
#define RBA_REG_GTM_DTMx_PS_CTRL_PSU_IN_SEL_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DTMx_PS_CTRL_PSU_IN_SEL_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_PS_CTRL_IN_POL (RW) */
#define RBA_REG_GTM_DTMx_PS_CTRL_IN_POL_POS                                RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DTMx_PS_CTRL_IN_POL_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_PS_CTRL_SHIFT_SEL (RW) */
#define RBA_REG_GTM_DTMx_PS_CTRL_SHIFT_SEL_POS                             RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DTMx_PS_CTRL_SHIFT_SEL_LEN                             RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DTMx_CH0_DTV_RELRISE (RW) */
#define RBA_REG_GTM_DTMx_CH0_DTV_RELRISE_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTMx_CH0_DTV_RELRISE_LEN                               RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DTMx_CH0_DTV_RELFALL (RW) */
#define RBA_REG_GTM_DTMx_CH0_DTV_RELFALL_POS                               RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DTMx_CH0_DTV_RELFALL_LEN                               RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DTMx_CH1_DTV_RELRISE (RW) */
#define RBA_REG_GTM_DTMx_CH1_DTV_RELRISE_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTMx_CH1_DTV_RELRISE_LEN                               RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DTMx_CH1_DTV_RELFALL (RW) */
#define RBA_REG_GTM_DTMx_CH1_DTV_RELFALL_POS                               RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DTMx_CH1_DTV_RELFALL_LEN                               RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DTMx_CH2_DTV_RELRISE (RW) */
#define RBA_REG_GTM_DTMx_CH2_DTV_RELRISE_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTMx_CH2_DTV_RELRISE_LEN                               RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DTMx_CH2_DTV_RELFALL (RW) */
#define RBA_REG_GTM_DTMx_CH2_DTV_RELFALL_POS                               RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DTMx_CH2_DTV_RELFALL_LEN                               RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DTMx_CH3_DTV_RELRISE (RW) */
#define RBA_REG_GTM_DTMx_CH3_DTV_RELRISE_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTMx_CH3_DTV_RELRISE_LEN                               RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DTMx_CH3_DTV_RELFALL (RW) */
#define RBA_REG_GTM_DTMx_CH3_DTV_RELFALL_POS                               RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DTMx_CH3_DTV_RELFALL_LEN                               RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DTMx_CH_SR_SL0_0_SR_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_SR_SL0_0_SR_SR_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTMx_CH_SR_SL0_0_SR_SR_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_SR_SL1_0_SR_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_SR_SL1_0_SR_SR_POS                             RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DTMx_CH_SR_SL1_0_SR_SR_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_SR_SL0_1_SR_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_SR_SL0_1_SR_SR_POS                             RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DTMx_CH_SR_SL0_1_SR_SR_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_SR_SL1_1_SR_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_SR_SL1_1_SR_SR_POS                             RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DTMx_CH_SR_SL1_1_SR_SR_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_SR_SL0_2_SR_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_SR_SL0_2_SR_SR_POS                             RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DTMx_CH_SR_SL0_2_SR_SR_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_SR_SL1_2_SR_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_SR_SL1_2_SR_SR_POS                             RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DTMx_CH_SR_SL1_2_SR_SR_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_SR_SL0_3_SR_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_SR_SL0_3_SR_SR_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DTMx_CH_SR_SL0_3_SR_SR_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_SR_SL1_3_SR_SR (RW) */
#define RBA_REG_GTM_DTMx_CH_SR_SL1_3_SR_SR_POS                             RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DTMx_CH_SR_SL1_3_SR_SR_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL3_CII0 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL3_CII0_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTMx_CH_CTRL3_CII0_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL3_CIS0 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL3_CIS0_POS                                 RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DTMx_CH_CTRL3_CIS0_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL3_TSEL0_0 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL3_TSEL0_0_POS                              RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DTMx_CH_CTRL3_TSEL0_0_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL3_TSEL1_0 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL3_TSEL1_0_POS                              RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DTMx_CH_CTRL3_TSEL1_0_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL3_CII1 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL3_CII1_POS                                 RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DTMx_CH_CTRL3_CII1_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL3_CIS1 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL3_CIS1_POS                                 RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DTMx_CH_CTRL3_CIS1_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL3_TSEL0_1 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL3_TSEL0_1_POS                              RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DTMx_CH_CTRL3_TSEL0_1_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL3_TSEL1_1 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL3_TSEL1_1_POS                              RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DTMx_CH_CTRL3_TSEL1_1_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL3_CII2 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL3_CII2_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DTMx_CH_CTRL3_CII2_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL3_CIS2 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL3_CIS2_POS                                 RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DTMx_CH_CTRL3_CIS2_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL3_TSEL0_2 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL3_TSEL0_2_POS                              RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DTMx_CH_CTRL3_TSEL0_2_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL3_TSEL1_2 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL3_TSEL1_2_POS                              RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DTMx_CH_CTRL3_TSEL1_2_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL3_CII3 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL3_CII3_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DTMx_CH_CTRL3_CII3_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL3_CIS3 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL3_CIS3_POS                                 RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DTMx_CH_CTRL3_CIS3_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL3_TSEL0_3 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL3_TSEL0_3_POS                              RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DTMx_CH_CTRL3_TSEL0_3_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DTMx_CH_CTRL3_TSEL1_3 (RW) */
#define RBA_REG_GTM_DTMx_CH_CTRL3_TSEL1_3_POS                              RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DTMx_CH_CTRL3_TSEL1_3_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_F2Ax_CHy_ARU_RD_FIFO_ADDR (RW) */
#define RBA_REG_GTM_F2Ax_CHy_ARU_RD_FIFO_ADDR_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_F2Ax_CHy_ARU_RD_FIFO_ADDR_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_F2Ax_CHy_STR_CFG_TMODE (RW) */
#define RBA_REG_GTM_F2Ax_CHy_STR_CFG_TMODE_POS                             RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_F2Ax_CHy_STR_CFG_TMODE_LEN                             RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_F2Ax_CHy_STR_CFG_DIR (RW) */
#define RBA_REG_GTM_F2Ax_CHy_STR_CFG_DIR_POS                               RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_F2Ax_CHy_STR_CFG_DIR_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_F2Ax_ENABLE_STR0_EN (RW) */
#define RBA_REG_GTM_F2Ax_ENABLE_STR0_EN_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_F2Ax_ENABLE_STR0_EN_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_F2Ax_ENABLE_STR1_EN (RW) */
#define RBA_REG_GTM_F2Ax_ENABLE_STR1_EN_POS                                RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_F2Ax_ENABLE_STR1_EN_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_F2Ax_ENABLE_STR2_EN (RW) */
#define RBA_REG_GTM_F2Ax_ENABLE_STR2_EN_POS                                RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_F2Ax_ENABLE_STR2_EN_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_F2Ax_ENABLE_STR3_EN (RW) */
#define RBA_REG_GTM_F2Ax_ENABLE_STR3_EN_POS                                RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_F2Ax_ENABLE_STR3_EN_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_F2Ax_ENABLE_STR4_EN (RW) */
#define RBA_REG_GTM_F2Ax_ENABLE_STR4_EN_POS                                RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_F2Ax_ENABLE_STR4_EN_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_F2Ax_ENABLE_STR5_EN (RW) */
#define RBA_REG_GTM_F2Ax_ENABLE_STR5_EN_POS                                RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_F2Ax_ENABLE_STR5_EN_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_F2Ax_ENABLE_STR6_EN (RW) */
#define RBA_REG_GTM_F2Ax_ENABLE_STR6_EN_POS                                RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_F2Ax_ENABLE_STR6_EN_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_F2Ax_ENABLE_STR7_EN (RW) */
#define RBA_REG_GTM_F2Ax_ENABLE_STR7_EN_POS                                RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_F2Ax_ENABLE_STR7_EN_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_F2Ax_CTRL_STR4_CONF (RW) */
#define RBA_REG_GTM_F2Ax_CTRL_STR4_CONF_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_F2Ax_CTRL_STR4_CONF_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_F2Ax_CTRL_STR5_CONF (RW) */
#define RBA_REG_GTM_F2Ax_CTRL_STR5_CONF_POS                                RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_F2Ax_CTRL_STR5_CONF_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_F2Ax_CTRL_STR6_CONF (RW) */
#define RBA_REG_GTM_F2Ax_CTRL_STR6_CONF_POS                                RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_F2Ax_CTRL_STR6_CONF_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_F2Ax_CTRL_STR7_CONF (RW) */
#define RBA_REG_GTM_F2Ax_CTRL_STR7_CONF_POS                                RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_F2Ax_CTRL_STR7_CONF_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_AFDx_CHy_BUF_ACC_DATA (RW) */
#define RBA_REG_GTM_AFDx_CHy_BUF_ACC_DATA_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_AFDx_CHy_BUF_ACC_DATA_LEN                              RBA_REG_GTM_UL(29)

/* RBA_REG_GTM_FIFOx_CHy_CTRL_RBM (RW) */
#define RBA_REG_GTM_FIFOx_CHy_CTRL_RBM_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_CTRL_RBM_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_CTRL_RAP (RW) */
#define RBA_REG_GTM_FIFOx_CHy_CTRL_RAP_POS                                 RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_FIFOx_CHy_CTRL_RAP_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_CTRL_FLUSH (RW) */
#define RBA_REG_GTM_FIFOx_CHy_CTRL_FLUSH_POS                               RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHy_CTRL_FLUSH_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_CTRL_WULOCK (RW) */
#define RBA_REG_GTM_FIFOx_CHy_CTRL_WULOCK_POS                              RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_FIFOx_CHy_CTRL_WULOCK_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_END_ADDR_ADDR (RW) */
#define RBA_REG_GTM_FIFOx_CHy_END_ADDR_ADDR_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_END_ADDR_ADDR_LEN                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHy_START_ADDR_ADDR (RW) */
#define RBA_REG_GTM_FIFOx_CHy_START_ADDR_ADDR_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_START_ADDR_ADDR_LEN                          RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHy_UPPER_WM_ADDR (RW) */
#define RBA_REG_GTM_FIFOx_CHy_UPPER_WM_ADDR_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_UPPER_WM_ADDR_LEN                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHy_LOWER_WM_ADDR (RW) */
#define RBA_REG_GTM_FIFOx_CHy_LOWER_WM_ADDR_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_LOWER_WM_ADDR_LEN                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHy_STATUS_EMPTY (RW) */
#define RBA_REG_GTM_FIFOx_CHy_STATUS_EMPTY_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_STATUS_EMPTY_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_STATUS_FULL (RW) */
#define RBA_REG_GTM_FIFOx_CHy_STATUS_FULL_POS                              RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_FIFOx_CHy_STATUS_FULL_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_STATUS_LOW_WM (RW) */
#define RBA_REG_GTM_FIFOx_CHy_STATUS_LOW_WM_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHy_STATUS_LOW_WM_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_STATUS_UP_WM (RW) */
#define RBA_REG_GTM_FIFOx_CHy_STATUS_UP_WM_POS                             RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_FIFOx_CHy_STATUS_UP_WM_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_FILL_LEVEL_LEVEL (RW) */
#define RBA_REG_GTM_FIFOx_CHy_FILL_LEVEL_LEVEL_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_FILL_LEVEL_LEVEL_LEN                         RBA_REG_GTM_UL(11)

/* RBA_REG_GTM_FIFOx_CHy_WR_PTR_ADDR (RW) */
#define RBA_REG_GTM_FIFOx_CHy_WR_PTR_ADDR_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_WR_PTR_ADDR_LEN                              RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHy_RD_PTR_ADDR (RW) */
#define RBA_REG_GTM_FIFOx_CHy_RD_PTR_ADDR_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_RD_PTR_ADDR_LEN                              RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_EMPTY (RW) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_EMPTY_POS                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_EMPTY_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_FULL (RW) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_FULL_POS                     RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_FULL_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_LWM (RW) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_LWM_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_LWM_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_UWM (RW) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_UWM_POS                      RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_UWM_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_EN_FIFO_EMPTY_IRQ_EN (RW) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_EN_FIFO_EMPTY_IRQ_EN_POS                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_EN_FIFO_EMPTY_IRQ_EN_LEN                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_EN_FIFO_FULL_IRQ_EN (RW) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_EN_FIFO_FULL_IRQ_EN_POS                  RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_EN_FIFO_FULL_IRQ_EN_LEN                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_EN_FIFO_LWM_IRQ_EN (RW) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_EN_FIFO_LWM_IRQ_EN_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_EN_FIFO_LWM_IRQ_EN_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_EN_FIFO_UWM_IRQ_EN (RW) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_EN_FIFO_UWM_IRQ_EN_POS                   RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_EN_FIFO_UWM_IRQ_EN_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_EMPTY (RW) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_EMPTY_POS               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_EMPTY_LEN               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_FULL (RW) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_FULL_POS                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_FULL_LEN                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_LWM (RW) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_LWM_POS                 RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_LWM_LEN                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_UWM (RW) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_UWM_POS                 RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_UWM_LEN                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_MODE_IRQ_MODE (RW) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_MODE_IRQ_MODE_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_MODE_IRQ_MODE_LEN                        RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_MODE_DMA_HYSTERESIS (RW) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_MODE_DMA_HYSTERESIS_POS                  RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_MODE_DMA_HYSTERESIS_LEN                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_MODE_DMA_HYST_DIR (RW) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_MODE_DMA_HYST_DIR_POS                    RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_MODE_DMA_HYST_DIR_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_EIRQ_EN_FIFO_EMPTY_EIRQ_EN (RW) */
#define RBA_REG_GTM_FIFOx_CHy_EIRQ_EN_FIFO_EMPTY_EIRQ_EN_POS               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_EIRQ_EN_FIFO_EMPTY_EIRQ_EN_LEN               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_EIRQ_EN_FIFO_FULL_EIRQ_EN (RW) */
#define RBA_REG_GTM_FIFOx_CHy_EIRQ_EN_FIFO_FULL_EIRQ_EN_POS                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_FIFOx_CHy_EIRQ_EN_FIFO_FULL_EIRQ_EN_LEN                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_EIRQ_EN_FIFO_LWM_EIRQ_EN (RW) */
#define RBA_REG_GTM_FIFOx_CHy_EIRQ_EN_FIFO_LWM_EIRQ_EN_POS                 RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHy_EIRQ_EN_FIFO_LWM_EIRQ_EN_LEN                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_EIRQ_EN_FIFO_UWM_EIRQ_EN (RW) */
#define RBA_REG_GTM_FIFOx_CHy_EIRQ_EN_FIFO_UWM_EIRQ_EN_POS                 RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_FIFOx_CHy_EIRQ_EN_FIFO_UWM_EIRQ_EN_LEN                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_MLT (RW) */
#define RBA_REG_GTM_DPLL_CTRL_0_MLT_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_CTRL_0_MLT_LEN                                    RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_CTRL_0_IFP (RW) */
#define RBA_REG_GTM_DPLL_CTRL_0_IFP_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_CTRL_0_IFP_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SNU (RW) */
#define RBA_REG_GTM_DPLL_CTRL_0_SNU_POS                                    RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_CTRL_0_SNU_LEN                                    RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_CTRL_0_TNU (RW) */
#define RBA_REG_GTM_DPLL_CTRL_0_TNU_POS                                    RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_CTRL_0_TNU_LEN                                    RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_CTRL_0_AMS (RW) */
#define RBA_REG_GTM_DPLL_CTRL_0_AMS_POS                                    RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_CTRL_0_AMS_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_AMT (RW) */
#define RBA_REG_GTM_DPLL_CTRL_0_AMT_POS                                    RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_CTRL_0_AMT_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_IDS (RW) */
#define RBA_REG_GTM_DPLL_CTRL_0_IDS_POS                                    RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_CTRL_0_IDS_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_IDT (RW) */
#define RBA_REG_GTM_DPLL_CTRL_0_IDT_POS                                    RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DPLL_CTRL_0_IDT_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SEN (RW) */
#define RBA_REG_GTM_DPLL_CTRL_0_SEN_POS                                    RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_DPLL_CTRL_0_SEN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_TEN (RW) */
#define RBA_REG_GTM_DPLL_CTRL_0_TEN_POS                                    RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_DPLL_CTRL_0_TEN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_RMO (RW) */
#define RBA_REG_GTM_DPLL_CTRL_0_RMO_POS                                    RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_DPLL_CTRL_0_RMO_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_DMO (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_DMO_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_CTRL_1_DMO_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_DEN (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_DEN_POS                                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_CTRL_1_DEN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_IDDS (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_IDDS_POS                                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_CTRL_1_IDDS_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_COA (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_COA_POS                                    RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_CTRL_1_COA_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_PIT (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_PIT_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_CTRL_1_PIT_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SGE1 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_SGE1_POS                                   RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DPLL_CTRL_1_SGE1_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_DLM1 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_DLM1_POS                                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_CTRL_1_DLM1_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_PCM1 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_PCM1_POS                                   RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_CTRL_1_PCM1_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SGE2 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_SGE2_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_CTRL_1_SGE2_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_DLM2 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_DLM2_POS                                   RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_CTRL_1_DLM2_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_PCM2 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_PCM2_POS                                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_CTRL_1_PCM2_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SYN_NS (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_SYN_NS_POS                                 RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_CTRL_1_SYN_NS_LEN                                 RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_CTRL_1_SYN_NT (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_SYN_NT_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_CTRL_1_SYN_NT_LEN                                 RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_CTRL_1_LCD (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_LCD_POS                                    RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_CTRL_1_LCD_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SWR (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_SWR_POS                                    RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_CTRL_1_SWR_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SYSF (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_SYSF_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_CTRL_1_SYSF_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_TS0_HRS (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_TS0_HRS_POS                                RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_CTRL_1_TS0_HRS_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_TS0_HRT (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_TS0_HRT_POS                                RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_CTRL_1_TS0_HRT_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SMC (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_SMC_POS                                    RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_CTRL_1_SMC_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SSL (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_SSL_POS                                    RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DPLL_CTRL_1_SSL_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DPLL_CTRL_1_TSL (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_TSL_POS                                    RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_DPLL_CTRL_1_TSL_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DPLL_CTRL_2_AEN0 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_2_AEN0_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_CTRL_2_AEN0_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_AEN1 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_2_AEN1_POS                                   RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_CTRL_2_AEN1_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_AEN2 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_2_AEN2_POS                                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_CTRL_2_AEN2_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_AEN3 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_2_AEN3_POS                                   RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_CTRL_2_AEN3_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_AEN4 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_2_AEN4_POS                                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DPLL_CTRL_2_AEN4_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_AEN5 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_2_AEN5_POS                                   RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_CTRL_2_AEN5_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_AEN6 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_2_AEN6_POS                                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_CTRL_2_AEN6_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_AEN7 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_2_AEN7_POS                                   RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_DPLL_CTRL_2_AEN7_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_WAD0 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_2_WAD0_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_CTRL_2_WAD0_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_WAD1 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_2_WAD1_POS                                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_CTRL_2_WAD1_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_WAD2 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_2_WAD2_POS                                   RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_CTRL_2_WAD2_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_WAD3 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_2_WAD3_POS                                   RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_CTRL_2_WAD3_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_WAD4 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_2_WAD4_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_CTRL_2_WAD4_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_WAD5 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_2_WAD5_POS                                   RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_CTRL_2_WAD5_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_WAD6 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_2_WAD6_POS                                   RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_CTRL_2_WAD6_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_WAD7 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_2_WAD7_POS                                   RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_CTRL_2_WAD7_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_AEN8 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_3_AEN8_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_CTRL_3_AEN8_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_AEN9 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_3_AEN9_POS                                   RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_CTRL_3_AEN9_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_AEN10 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_3_AEN10_POS                                  RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_CTRL_3_AEN10_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_AEN11 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_3_AEN11_POS                                  RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_CTRL_3_AEN11_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_AEN12 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_3_AEN12_POS                                  RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DPLL_CTRL_3_AEN12_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_AEN13 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_3_AEN13_POS                                  RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_CTRL_3_AEN13_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_AEN14 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_3_AEN14_POS                                  RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_CTRL_3_AEN14_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_AEN15 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_3_AEN15_POS                                  RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_DPLL_CTRL_3_AEN15_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_WAD8 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_3_WAD8_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_CTRL_3_WAD8_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_WAD9 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_3_WAD9_POS                                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_CTRL_3_WAD9_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_WAD10 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_3_WAD10_POS                                  RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_CTRL_3_WAD10_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_WAD11 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_3_WAD11_POS                                  RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_CTRL_3_WAD11_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_WAD12 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_3_WAD12_POS                                  RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_CTRL_3_WAD12_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_WAD13 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_3_WAD13_POS                                  RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_CTRL_3_WAD13_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_WAD14 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_3_WAD14_POS                                  RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_CTRL_3_WAD14_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_WAD15 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_3_WAD15_POS                                  RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_CTRL_3_WAD15_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_AEN16 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_4_AEN16_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_CTRL_4_AEN16_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_AEN17 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_4_AEN17_POS                                  RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_CTRL_4_AEN17_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_AEN18 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_4_AEN18_POS                                  RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_CTRL_4_AEN18_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_AEN19 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_4_AEN19_POS                                  RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_CTRL_4_AEN19_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_AEN20 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_4_AEN20_POS                                  RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DPLL_CTRL_4_AEN20_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_AEN21 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_4_AEN21_POS                                  RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_CTRL_4_AEN21_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_AEN22 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_4_AEN22_POS                                  RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_CTRL_4_AEN22_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_AEN23 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_4_AEN23_POS                                  RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_DPLL_CTRL_4_AEN23_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_WAD16 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_4_WAD16_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_CTRL_4_WAD16_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_WAD17 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_4_WAD17_POS                                  RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_CTRL_4_WAD17_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_WAD18 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_4_WAD18_POS                                  RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_CTRL_4_WAD18_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_WAD19 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_4_WAD19_POS                                  RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_CTRL_4_WAD19_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_WAD20 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_4_WAD20_POS                                  RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_CTRL_4_WAD20_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_WAD21 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_4_WAD21_POS                                  RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_CTRL_4_WAD21_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_WAD22 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_4_WAD22_POS                                  RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_CTRL_4_WAD22_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_WAD23 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_4_WAD23_POS                                  RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_CTRL_4_WAD23_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_5_AEN24 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_5_AEN24_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_CTRL_5_AEN24_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_5_AEN25 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_5_AEN25_POS                                  RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_CTRL_5_AEN25_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_5_AEN26 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_5_AEN26_POS                                  RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_CTRL_5_AEN26_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_5_AEN27 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_5_AEN27_POS                                  RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_CTRL_5_AEN27_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_5_AEN28 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_5_AEN28_POS                                  RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DPLL_CTRL_5_AEN28_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_5_AEN29 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_5_AEN29_POS                                  RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_CTRL_5_AEN29_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_5_AEN30 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_5_AEN30_POS                                  RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_CTRL_5_AEN30_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_5_AEN31 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_5_AEN31_POS                                  RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_DPLL_CTRL_5_AEN31_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_5_WAD24 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_5_WAD24_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_CTRL_5_WAD24_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_5_WAD25 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_5_WAD25_POS                                  RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_CTRL_5_WAD25_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_5_WAD26 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_5_WAD26_POS                                  RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_CTRL_5_WAD26_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_5_WAD27 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_5_WAD27_POS                                  RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_CTRL_5_WAD27_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_5_WAD28 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_5_WAD28_POS                                  RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_CTRL_5_WAD28_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_5_WAD29 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_5_WAD29_POS                                  RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_CTRL_5_WAD29_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_5_WAD30 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_5_WAD30_POS                                  RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_CTRL_5_WAD30_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_5_WAD31 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_5_WAD31_POS                                  RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_CTRL_5_WAD31_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_ACT_STA_ACT_N (RW) */
#define RBA_REG_GTM_DPLL_ACT_STA_ACT_N_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACT_STA_ACT_N_LEN                                 RBA_REG_GTM_UL(32)

/* RBA_REG_GTM_DPLL_OSW_SWON_S (RW) */
#define RBA_REG_GTM_DPLL_OSW_SWON_S_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_OSW_SWON_S_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_OSW_SWON_T (RW) */
#define RBA_REG_GTM_DPLL_OSW_SWON_T_POS                                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_OSW_SWON_T_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_OSW_OSS (RW) */
#define RBA_REG_GTM_DPLL_OSW_OSS_POS                                       RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_OSW_OSS_LEN                                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DPLL_AOSV_2_AOSV_2A (RW) */
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2A_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2A_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_AOSV_2_AOSV_2B (RW) */
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2B_POS                                RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2B_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_AOSV_2_AOSV_2C (RW) */
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2C_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2C_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_AOSV_2_AOSV_2D (RW) */
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2D_POS                                RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2D_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_APT_WAPT (RW) */
#define RBA_REG_GTM_DPLL_APT_WAPT_POS                                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_APT_WAPT_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_APT_APT (RW) */
#define RBA_REG_GTM_DPLL_APT_APT_POS                                       RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_APT_APT_LEN                                       RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_APT_WAPT_2B (RW) */
#define RBA_REG_GTM_DPLL_APT_WAPT_2B_POS                                   RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_APT_WAPT_2B_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_APT_APT_2B (RW) */
#define RBA_REG_GTM_DPLL_APT_APT_2B_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_APT_APT_2B_LEN                                    RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_APS_WAPS (RW) */
#define RBA_REG_GTM_DPLL_APS_WAPS_POS                                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_APS_WAPS_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_APS_APS (RW) */
#define RBA_REG_GTM_DPLL_APS_APS_POS                                       RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_APS_APS_LEN                                       RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_APS_WAPS_1C2 (RW) */
#define RBA_REG_GTM_DPLL_APS_WAPS_1C2_POS                                  RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_APS_WAPS_1C2_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_APS_APS_1C2 (RW) */
#define RBA_REG_GTM_DPLL_APS_APS_1C2_POS                                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_APS_APS_1C2_LEN                                   RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_APT_2C_APT_2C (RW) */
#define RBA_REG_GTM_DPLL_APT_2C_APT_2C_POS                                 RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_APT_2C_APT_2C_LEN                                 RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_APS_1C3_APS_1C3 (RW) */
#define RBA_REG_GTM_DPLL_APS_1C3_APS_1C3_POS                               RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_APS_1C3_APS_1C3_LEN                               RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_NUTC_NUTE (RW) */
#define RBA_REG_GTM_DPLL_NUTC_NUTE_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_NUTC_NUTE_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_NUTC_FST (RW) */
#define RBA_REG_GTM_DPLL_NUTC_FST_POS                                      RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_NUTC_FST_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_NUTC_SYN_T (RW) */
#define RBA_REG_GTM_DPLL_NUTC_SYN_T_POS                                    RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_NUTC_SYN_T_LEN                                    RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DPLL_NUTC_SYN_T_OLD (RW) */
#define RBA_REG_GTM_DPLL_NUTC_SYN_T_OLD_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_NUTC_SYN_T_OLD_LEN                                RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DPLL_NUTC_VTN (RW) */
#define RBA_REG_GTM_DPLL_NUTC_VTN_POS                                      RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_NUTC_VTN_LEN                                      RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_NUTC_WNUT (RW) */
#define RBA_REG_GTM_DPLL_NUTC_WNUT_POS                                     RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_DPLL_NUTC_WNUT_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_NUTC_WSYN (RW) */
#define RBA_REG_GTM_DPLL_NUTC_WSYN_POS                                     RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_DPLL_NUTC_WSYN_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_NUTC_WVTN (RW) */
#define RBA_REG_GTM_DPLL_NUTC_WVTN_POS                                     RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_DPLL_NUTC_WVTN_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_NUSC_NUSE (RW) */
#define RBA_REG_GTM_DPLL_NUSC_NUSE_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_NUSC_NUSE_LEN                                     RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_NUSC_FSS (RW) */
#define RBA_REG_GTM_DPLL_NUSC_FSS_POS                                      RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_NUSC_FSS_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_NUSC_SYN_S (RW) */
#define RBA_REG_GTM_DPLL_NUSC_SYN_S_POS                                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_NUSC_SYN_S_LEN                                    RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_NUSC_SYN_S_OLD (RW) */
#define RBA_REG_GTM_DPLL_NUSC_SYN_S_OLD_POS                                RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_NUSC_SYN_S_OLD_LEN                                RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_NUSC_VSN (RW) */
#define RBA_REG_GTM_DPLL_NUSC_VSN_POS                                      RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_NUSC_VSN_LEN                                      RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_NUSC_WNUS (RW) */
#define RBA_REG_GTM_DPLL_NUSC_WNUS_POS                                     RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_DPLL_NUSC_WNUS_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_NUSC_WSYN (RW) */
#define RBA_REG_GTM_DPLL_NUSC_WSYN_POS                                     RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_DPLL_NUSC_WSYN_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_NUSC_WVSN (RW) */
#define RBA_REG_GTM_DPLL_NUSC_WVSN_POS                                     RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_DPLL_NUSC_WVSN_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_NTI_CNT_NTI_CNT (RW) */
#define RBA_REG_GTM_DPLL_NTI_CNT_NTI_CNT_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_NTI_CNT_NTI_CNT_LEN                               RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_PDI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_PDI_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_PDI_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_PEI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_PEI_POS                                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_PEI_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TINI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TINI_POS                               RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TINI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TAXI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TAXI_POS                               RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TAXI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_SISI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_SISI_POS                               RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_SISI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TISI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TISI_POS                               RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TISI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_MSI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_MSI_POS                                RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_MSI_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_MTI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_MTI_POS                                RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_MTI_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_SASI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_SASI_POS                               RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_SASI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TASI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TASI_POS                               RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TASI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_PWI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_PWI_POS                                RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_PWI_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_W2I (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_W2I_POS                                RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_W2I_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_W1I (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_W1I_POS                                RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_W1I_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_GL1I (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_GL1I_POS                               RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_GL1I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_LL1I (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_LL1I_POS                               RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_LL1I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_EI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_EI_POS                                 RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_EI_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_GL2I (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_GL2I_POS                               RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_GL2I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_LL2I (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_LL2I_POS                               RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_LL2I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE0I (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE0I_POS                               RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE0I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE1I (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE1I_POS                               RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE1I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE2I (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE2I_POS                               RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE2I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE3I (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE3I_POS                               RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE3I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE4I (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE4I_POS                               RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE4I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_CDTI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_CDTI_POS                               RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_CDTI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_CDSI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_CDSI_POS                               RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_CDSI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TORI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TORI_POS                               RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TORI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_SORI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_SORI_POS                               RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_SORI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_DCGI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_DCGI_POS                               RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_DCGI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_PDI_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_PDI_IRQ_EN_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_IRQ_EN_PDI_IRQ_EN_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_PEI_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_PEI_IRQ_EN_POS                             RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_IRQ_EN_PEI_IRQ_EN_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_TINI_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_TINI_IRQ_EN_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_IRQ_EN_TINI_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_TAXI_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_TAXI_IRQ_EN_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_IRQ_EN_TAXI_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_SISI_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_SISI_IRQ_EN_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_IRQ_EN_SISI_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_TISI_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_TISI_IRQ_EN_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DPLL_IRQ_EN_TISI_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_MSI_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_MSI_IRQ_EN_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_IRQ_EN_MSI_IRQ_EN_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_MTI_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_MTI_IRQ_EN_POS                             RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_IRQ_EN_MTI_IRQ_EN_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_SASI_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_SASI_IRQ_EN_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_IRQ_EN_SASI_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_TASI_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_TASI_IRQ_EN_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_IRQ_EN_TASI_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_PWI_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_PWI_IRQ_EN_POS                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_IRQ_EN_PWI_IRQ_EN_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_W2I_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_W2I_IRQ_EN_POS                             RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_IRQ_EN_W2I_IRQ_EN_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_W1I_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_W1I_IRQ_EN_POS                             RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DPLL_IRQ_EN_W1I_IRQ_EN_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_GL1I_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_GL1I_IRQ_EN_POS                            RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_IRQ_EN_GL1I_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_LL1I_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_LL1I_IRQ_EN_POS                            RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_IRQ_EN_LL1I_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_EI_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_EI_IRQ_EN_POS                              RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_DPLL_IRQ_EN_EI_IRQ_EN_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_GL2I_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_GL2I_IRQ_EN_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_IRQ_EN_GL2I_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_LL2I_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_LL2I_IRQ_EN_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_IRQ_EN_LL2I_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_TE0I_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_TE0I_IRQ_EN_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_IRQ_EN_TE0I_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_TE1I_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_TE1I_IRQ_EN_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_IRQ_EN_TE1I_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_TE2I_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_TE2I_IRQ_EN_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_IRQ_EN_TE2I_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_TE3I_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_TE3I_IRQ_EN_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_IRQ_EN_TE3I_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_TE4I_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_TE4I_IRQ_EN_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_IRQ_EN_TE4I_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_CDTI_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_CDTI_IRQ_EN_POS                            RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_IRQ_EN_CDTI_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_CDSI_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_CDSI_IRQ_EN_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_IRQ_EN_CDSI_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_TORI_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_TORI_IRQ_EN_POS                            RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_IRQ_EN_TORI_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_SORI_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_SORI_IRQ_EN_POS                            RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_IRQ_EN_SORI_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_DCGI_IRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_DCGI_IRQ_EN_POS                            RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_IRQ_EN_DCGI_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PDI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PDI_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PDI_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PEI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PEI_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PEI_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TINI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TINI_POS                          RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TINI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TAXI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TAXI_POS                          RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TAXI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SISI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SISI_POS                          RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SISI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TISI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TISI_POS                          RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TISI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_MSI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_MSI_POS                           RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_MSI_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_MTI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_MTI_POS                           RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_MTI_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SASI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SASI_POS                          RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SASI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TASI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TASI_POS                          RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TASI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PWI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PWI_POS                           RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PWI_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_W2I (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_W2I_POS                           RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_W2I_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_W1I (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_W1I_POS                           RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_W1I_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_GL1I (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_GL1I_POS                          RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_GL1I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_LL1I (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_LL1I_POS                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_LL1I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_EI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_EI_POS                            RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_EI_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_GL2I (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_GL2I_POS                          RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_GL2I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_LL2I (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_LL2I_POS                          RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_LL2I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE0I (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE0I_POS                          RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE0I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE1I (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE1I_POS                          RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE1I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE2I (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE2I_POS                          RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE2I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE3I (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE3I_POS                          RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE3I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE4I (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE4I_POS                          RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE4I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_CDTI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_CDTI_POS                          RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_CDTI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_CDSI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_CDSI_POS                          RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_CDSI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TORI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TORI_POS                          RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TORI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SORI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SORI_POS                          RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SORI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_DCGI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_DCGI_POS                          RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_DCGI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_MODE_IRQ_MODE (RW) */
#define RBA_REG_GTM_DPLL_IRQ_MODE_IRQ_MODE_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_IRQ_MODE_IRQ_MODE_LEN                             RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DPLL_EIRQ_EN_PDI_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_PDI_EIRQ_EN_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_EIRQ_EN_PDI_EIRQ_EN_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_PEI_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_PEI_EIRQ_EN_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_EIRQ_EN_PEI_EIRQ_EN_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_TINI_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_TINI_EIRQ_EN_POS                          RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_EIRQ_EN_TINI_EIRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_TAXI_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_TAXI_EIRQ_EN_POS                          RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_EIRQ_EN_TAXI_EIRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_SISI_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_SISI_EIRQ_EN_POS                          RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_EIRQ_EN_SISI_EIRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_TISI_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_TISI_EIRQ_EN_POS                          RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DPLL_EIRQ_EN_TISI_EIRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_MSI_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_MSI_EIRQ_EN_POS                           RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_EIRQ_EN_MSI_EIRQ_EN_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_MTI_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_MTI_EIRQ_EN_POS                           RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_EIRQ_EN_MTI_EIRQ_EN_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_SASI_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_SASI_EIRQ_EN_POS                          RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_EIRQ_EN_SASI_EIRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_TASI_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_TASI_EIRQ_EN_POS                          RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_EIRQ_EN_TASI_EIRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_PWI_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_PWI_EIRQ_EN_POS                           RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_EIRQ_EN_PWI_EIRQ_EN_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_W2I_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_W2I_EIRQ_EN_POS                           RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_EIRQ_EN_W2I_EIRQ_EN_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_W1I_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_W1I_EIRQ_EN_POS                           RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DPLL_EIRQ_EN_W1I_EIRQ_EN_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_GL1I_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_GL1I_EIRQ_EN_POS                          RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_EIRQ_EN_GL1I_EIRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_LL1I_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_LL1I_EIRQ_EN_POS                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_EIRQ_EN_LL1I_EIRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_EI_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_EI_EIRQ_EN_POS                            RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_DPLL_EIRQ_EN_EI_EIRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_GL2I_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_GL2I_EIRQ_EN_POS                          RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_EIRQ_EN_GL2I_EIRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_LL2I_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_LL2I_EIRQ_EN_POS                          RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_EIRQ_EN_LL2I_EIRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_TE0I_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_TE0I_EIRQ_EN_POS                          RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_EIRQ_EN_TE0I_EIRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_TE1I_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_TE1I_EIRQ_EN_POS                          RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_EIRQ_EN_TE1I_EIRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_TE2I_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_TE2I_EIRQ_EN_POS                          RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_EIRQ_EN_TE2I_EIRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_TE3I_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_TE3I_EIRQ_EN_POS                          RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_EIRQ_EN_TE3I_EIRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_TE4I_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_TE4I_EIRQ_EN_POS                          RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_EIRQ_EN_TE4I_EIRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_CDTI_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_CDTI_EIRQ_EN_POS                          RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_EIRQ_EN_CDTI_EIRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_CDSI_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_CDSI_EIRQ_EN_POS                          RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_EIRQ_EN_CDSI_EIRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_TORI_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_TORI_EIRQ_EN_POS                          RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_EIRQ_EN_TORI_EIRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_SORI_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_SORI_EIRQ_EN_POS                          RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_EIRQ_EN_SORI_EIRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_DCGI_EIRQ_EN (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_DCGI_EIRQ_EN_POS                          RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_EIRQ_EN_DCGI_EIRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_INC_CNT1_INC_CNT1 (RW) */
#define RBA_REG_GTM_DPLL_INC_CNT1_INC_CNT1_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_INC_CNT1_INC_CNT1_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_INC_CNT2_INC_CNT2 (RW) */
#define RBA_REG_GTM_DPLL_INC_CNT2_INC_CNT2_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_INC_CNT2_INC_CNT2_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_EXT (RW) */
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_EXT_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_EXT_LEN                           RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_STATUS (RW) */
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_STATUS_POS                        RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_STATUS_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_OLD (RW) */
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_OLD_POS                           RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_OLD_LEN                           RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_EXT (RW) */
#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_EXT_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_EXT_LEN                          RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_STATUS (RW) */
#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_STATUS_POS                       RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_STATUS_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_OLD (RW) */
#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_OLD_POS                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_OLD_LEN                          RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_TBU_TS0_T_TBU_TS0_T (RW) */
#define RBA_REG_GTM_DPLL_TBU_TS0_T_TBU_TS0_T_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TBU_TS0_T_TBU_TS0_T_LEN                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TBU_TS0_S_TBU_TS0_S (RW) */
#define RBA_REG_GTM_DPLL_TBU_TS0_S_TBU_TS0_S_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TBU_TS0_S_TBU_TS0_S_LEN                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_ADD_IN_LD1_ADD_IN_LD1 (RW) */
#define RBA_REG_GTM_DPLL_ADD_IN_LD1_ADD_IN_LD1_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ADD_IN_LD1_ADD_IN_LD1_LEN                         RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_ADD_IN_LD2_ADD_IN_LD2 (RW) */
#define RBA_REG_GTM_DPLL_ADD_IN_LD2_ADD_IN_LD2_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ADD_IN_LD2_ADD_IN_LD2_LEN                         RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_STATUS_CSO (RW) */
#define RBA_REG_GTM_DPLL_STATUS_CSO_POS                                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_STATUS_CSO_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CTO (RW) */
#define RBA_REG_GTM_DPLL_STATUS_CTO_POS                                    RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_STATUS_CTO_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CRO (RW) */
#define RBA_REG_GTM_DPLL_STATUS_CRO_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_STATUS_CRO_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_RCS (RW) */
#define RBA_REG_GTM_DPLL_STATUS_RCS_POS                                    RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DPLL_STATUS_RCS_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_RCT (RW) */
#define RBA_REG_GTM_DPLL_STATUS_RCT_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_STATUS_RCT_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_PSE (RW) */
#define RBA_REG_GTM_DPLL_STATUS_PSE_POS                                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_STATUS_PSE_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_SOR (RW) */
#define RBA_REG_GTM_DPLL_STATUS_SOR_POS                                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_STATUS_SOR_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_MS (RW) */
#define RBA_REG_GTM_DPLL_STATUS_MS_POS                                     RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_STATUS_MS_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_TOR (RW) */
#define RBA_REG_GTM_DPLL_STATUS_TOR_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_STATUS_TOR_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_MT (RW) */
#define RBA_REG_GTM_DPLL_STATUS_MT_POS                                     RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_STATUS_MT_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_RAM2_ERR (RW) */
#define RBA_REG_GTM_DPLL_STATUS_RAM2_ERR_POS                               RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DPLL_STATUS_RAM2_ERR_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_LOW_RES (RW) */
#define RBA_REG_GTM_DPLL_STATUS_LOW_RES_POS                                RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_DPLL_STATUS_LOW_RES_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CSVS (RW) */
#define RBA_REG_GTM_DPLL_STATUS_CSVS_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_STATUS_CSVS_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CSVT (RW) */
#define RBA_REG_GTM_DPLL_STATUS_CSVT_POS                                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_STATUS_CSVT_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CAIP2 (RW) */
#define RBA_REG_GTM_DPLL_STATUS_CAIP2_POS                                  RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_STATUS_CAIP2_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CAIP1 (RW) */
#define RBA_REG_GTM_DPLL_STATUS_CAIP1_POS                                  RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_STATUS_CAIP1_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_ISN (RW) */
#define RBA_REG_GTM_DPLL_STATUS_ISN_POS                                    RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_STATUS_ISN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_ITN (RW) */
#define RBA_REG_GTM_DPLL_STATUS_ITN_POS                                    RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_STATUS_ITN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_BWD2 (RW) */
#define RBA_REG_GTM_DPLL_STATUS_BWD2_POS                                   RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_STATUS_BWD2_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_BWD1 (RW) */
#define RBA_REG_GTM_DPLL_STATUS_BWD1_POS                                   RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_STATUS_BWD1_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_LOCK2 (RW) */
#define RBA_REG_GTM_DPLL_STATUS_LOCK2_POS                                  RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_STATUS_LOCK2_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_SYS (RW) */
#define RBA_REG_GTM_DPLL_STATUS_SYS_POS                                    RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_STATUS_SYS_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_SYT (RW) */
#define RBA_REG_GTM_DPLL_STATUS_SYT_POS                                    RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_STATUS_SYT_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_FSD (RW) */
#define RBA_REG_GTM_DPLL_STATUS_FSD_POS                                    RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DPLL_STATUS_FSD_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_FTD (RW) */
#define RBA_REG_GTM_DPLL_STATUS_FTD_POS                                    RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_DPLL_STATUS_FTD_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_LOCK1 (RW) */
#define RBA_REG_GTM_DPLL_STATUS_LOCK1_POS                                  RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_DPLL_STATUS_LOCK1_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_ERR (RW) */
#define RBA_REG_GTM_DPLL_STATUS_ERR_POS                                    RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_DPLL_STATUS_ERR_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_ID_PMTR_0_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_0_ID_PMTR_X_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_0_ID_PMTR_X_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_1_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_1_ID_PMTR_X_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_1_ID_PMTR_X_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_2_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_2_ID_PMTR_X_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_2_ID_PMTR_X_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_3_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_3_ID_PMTR_X_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_3_ID_PMTR_X_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_4_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_4_ID_PMTR_X_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_4_ID_PMTR_X_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_5_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_5_ID_PMTR_X_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_5_ID_PMTR_X_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_6_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_6_ID_PMTR_X_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_6_ID_PMTR_X_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_7_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_7_ID_PMTR_X_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_7_ID_PMTR_X_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_8_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_8_ID_PMTR_X_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_8_ID_PMTR_X_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_9_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_9_ID_PMTR_X_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_9_ID_PMTR_X_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_10_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_10_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_10_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_11_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_11_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_11_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_12_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_12_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_12_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_13_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_13_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_13_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_14_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_14_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_14_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_15_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_15_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_15_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_16_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_16_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_16_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_17_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_17_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_17_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_18_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_18_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_18_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_19_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_19_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_19_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_20_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_20_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_20_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_21_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_21_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_21_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_22_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_22_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_22_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_23_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_23_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_23_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_24_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_24_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_24_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_25_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_25_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_25_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_26_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_26_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_26_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_27_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_27_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_27_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_28_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_28_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_28_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_29_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_29_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_29_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_30_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_30_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_30_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_31_ID_PMTR_X (RW) */
#define RBA_REG_GTM_DPLL_ID_PMTR_31_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_31_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_MLT (RW) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_MLT_POS                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_MLT_LEN                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IFP (RW) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IFP_POS                     RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IFP_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_AMT (RW) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_AMT_POS                     RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_AMT_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IDT (RW) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IDT_POS                     RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IDT_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_RMO (RW) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_RMO_POS                     RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_RMO_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IFP (RW) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IFP_POS                       RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IFP_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_AMS (RW) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_AMS_POS                       RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_AMS_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IDS (RW) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IDS_POS                       RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IDS_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_RMO (RW) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_RMO_POS                       RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_RMO_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DMO (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DMO_POS                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DMO_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_COA (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_COA_POS                     RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_COA_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PIT (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PIT_POS                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PIT_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SGE1 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SGE1_POS                    RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SGE1_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DLM1 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DLM1_POS                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DLM1_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PCM1 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PCM1_POS                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PCM1_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_DMO (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_DMO_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_DMO_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_COA (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_COA_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_COA_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_SGE1 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_SGE1_POS                      RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_SGE1_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_DLM1 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_DLM1_POS                      RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_DLM1_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_PCM1 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_PCM1_POS                      RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_PCM1_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_SGE2 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_SGE2_POS                      RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_SGE2_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_DLM2 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_DLM2_POS                      RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_DLM2_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_PCM2 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_PCM2_POS                      RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_PCM2_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_RAM_INI_INIT_1A (RW) */
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_1A_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_1A_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_RAM_INI_INIT_1B (RW) */
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_1B_POS                               RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_1B_LEN                               RBA_REG_GTM_UL(1)

/* Compatibility macros */

/* RBA_REG_GTM_DPLL_RAM_INI_INIT_1b (RO) */
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_1b_POS                               RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_1b_LEN                               RBA_REG_GTM_UL(1)

/* End of Compatibility */

/* RBA_REG_GTM_DPLL_RAM_INI_INIT_2 (RW) */
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_2_POS                                RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_RAM_INI_INIT_RAM (RW) */
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_RAM_POS                              RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_RAM_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_TS_T_TRIGGER_TS (RW) */
#define RBA_REG_GTM_DPLL_TS_T_TRIGGER_TS_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TS_T_TRIGGER_TS_LEN                               RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TS_T_OLD_TRIGGER_TS_OLD (RW) */
#define RBA_REG_GTM_DPLL_TS_T_OLD_TRIGGER_TS_OLD_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TS_T_OLD_TRIGGER_TS_OLD_LEN                       RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_FTV_T_TRIGGER_FT (RW) */
#define RBA_REG_GTM_DPLL_FTV_T_TRIGGER_FT_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_FTV_T_TRIGGER_FT_LEN                              RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TS_S_STATE_TS (RW) */
#define RBA_REG_GTM_DPLL_TS_S_STATE_TS_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TS_S_STATE_TS_LEN                                 RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TS_S_OLD_STATE_TS_OLD (RW) */
#define RBA_REG_GTM_DPLL_TS_S_OLD_STATE_TS_OLD_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TS_S_OLD_STATE_TS_OLD_LEN                         RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_FTV_S_STATE_FT (RW) */
#define RBA_REG_GTM_DPLL_FTV_S_STATE_FT_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_FTV_S_STATE_FT_LEN                                RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_THMI_THMI (RW) */
#define RBA_REG_GTM_DPLL_THMI_THMI_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_THMI_THMI_LEN                                     RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_DPLL_THMI_NOT_USED (RW) */
#define RBA_REG_GTM_DPLL_THMI_NOT_USED_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_THMI_NOT_USED_LEN                                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_THMA_THMA (RW) */
#define RBA_REG_GTM_DPLL_THMA_THMA_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_THMA_THMA_LEN                                     RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_DPLL_THMA_NOT_USED (RW) */
#define RBA_REG_GTM_DPLL_THMA_NOT_USED_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_THMA_NOT_USED_LEN                                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_THVAL_THVAL (RW) */
#define RBA_REG_GTM_DPLL_THVAL_THVAL_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_THVAL_THVAL_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TOV_TOV_DB (RW) */
#define RBA_REG_GTM_DPLL_TOV_TOV_DB_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TOV_TOV_DB_LEN                                    RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_TOV_TOV_DW (RW) */
#define RBA_REG_GTM_DPLL_TOV_TOV_DW_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_TOV_TOV_DW_LEN                                    RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_TOV_NOT_USED (RW) */
#define RBA_REG_GTM_DPLL_TOV_NOT_USED_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_TOV_NOT_USED_LEN                                  RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_TOV_S_DB (RW) */
#define RBA_REG_GTM_DPLL_TOV_S_DB_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TOV_S_DB_LEN                                      RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_TOV_S_DW (RW) */
#define RBA_REG_GTM_DPLL_TOV_S_DW_POS                                      RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_TOV_S_DW_LEN                                      RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_TOV_S_NOT_USED (RW) */
#define RBA_REG_GTM_DPLL_TOV_S_NOT_USED_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_TOV_S_NOT_USED_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_ADD_IN_CAL1_ADD_IN_CAL1 (RW) */
#define RBA_REG_GTM_DPLL_ADD_IN_CAL1_ADD_IN_CAL1_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ADD_IN_CAL1_ADD_IN_CAL1_LEN                       RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_ADD_IN_CAL2_ADD_IN_CAL2 (RW) */
#define RBA_REG_GTM_DPLL_ADD_IN_CAL2_ADD_IN_CAL2_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ADD_IN_CAL2_ADD_IN_CAL2_LEN                       RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_MPVAL1_MPVAL1 (RW) */
#define RBA_REG_GTM_DPLL_MPVAL1_MPVAL1_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_MPVAL1_MPVAL1_LEN                                 RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_DPLL_MPVAL1_SIX1 (RW) */
#define RBA_REG_GTM_DPLL_MPVAL1_SIX1_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_MPVAL1_SIX1_LEN                                   RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_MPVAL2_MPVAL2 (RW) */
#define RBA_REG_GTM_DPLL_MPVAL2_MPVAL2_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_MPVAL2_MPVAL2_LEN                                 RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_DPLL_MPVAL2_SIX2 (RW) */
#define RBA_REG_GTM_DPLL_MPVAL2_SIX2_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_MPVAL2_SIX2_LEN                                   RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_NMB_T_TAR_NMB_T_TAR (RW) */
#define RBA_REG_GTM_DPLL_NMB_T_TAR_NMB_T_TAR_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_NMB_T_TAR_NMB_T_TAR_LEN                           RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_DPLL_NMB_T_TAR_NOT_USED (RW) */
#define RBA_REG_GTM_DPLL_NMB_T_TAR_NOT_USED_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_NMB_T_TAR_NOT_USED_LEN                            RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_NMB_T_TAR_OLD_NMB_T_TAR_OLD (RW) */
#define RBA_REG_GTM_DPLL_NMB_T_TAR_OLD_NMB_T_TAR_OLD_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_NMB_T_TAR_OLD_NMB_T_TAR_OLD_LEN                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_DPLL_NMB_T_TAR_OLD_NOT_USED (RW) */
#define RBA_REG_GTM_DPLL_NMB_T_TAR_OLD_NOT_USED_POS                        RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_NMB_T_TAR_OLD_NOT_USED_LEN                        RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_NMB_S_TAR_NMB_S_TAR (RW) */
#define RBA_REG_GTM_DPLL_NMB_S_TAR_NMB_S_TAR_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_NMB_S_TAR_NMB_S_TAR_LEN                           RBA_REG_GTM_UL(20)

/* RBA_REG_GTM_DPLL_NMB_S_TAR_NOT_USED (RW) */
#define RBA_REG_GTM_DPLL_NMB_S_TAR_NOT_USED_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_NMB_S_TAR_NOT_USED_LEN                            RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DPLL_NMB_S_TAR_OLD_NMB_S_TAR_OLD (RW) */
#define RBA_REG_GTM_DPLL_NMB_S_TAR_OLD_NMB_S_TAR_OLD_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_NMB_S_TAR_OLD_NMB_S_TAR_OLD_LEN                   RBA_REG_GTM_UL(20)

/* RBA_REG_GTM_DPLL_NMB_S_TAR_OLD_NOT_USED (RW) */
#define RBA_REG_GTM_DPLL_NMB_S_TAR_OLD_NOT_USED_POS                        RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_NMB_S_TAR_OLD_NOT_USED_LEN                        RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DPLL_RCDT_TX_RCDT_TX (RW) */
#define RBA_REG_GTM_DPLL_RCDT_TX_RCDT_TX_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_RCDT_TX_RCDT_TX_LEN                               RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_RCDT_SX_RCDT_SX (RW) */
#define RBA_REG_GTM_DPLL_RCDT_SX_RCDT_SX_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_RCDT_SX_RCDT_SX_LEN                               RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_RCDT_TX_NOM_RCDT_TX_NOM (RW) */
#define RBA_REG_GTM_DPLL_RCDT_TX_NOM_RCDT_TX_NOM_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_RCDT_TX_NOM_RCDT_TX_NOM_LEN                       RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_RCDT_SX_NOM_RCDT_SX_NOM (RW) */
#define RBA_REG_GTM_DPLL_RCDT_SX_NOM_RCDT_SX_NOM_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_RCDT_SX_NOM_RCDT_SX_NOM_LEN                       RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_RDT_T_ACT_RDT_T_ACT (RW) */
#define RBA_REG_GTM_DPLL_RDT_T_ACT_RDT_T_ACT_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_RDT_T_ACT_RDT_T_ACT_LEN                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_RDT_S_ACT_RDT_S_ACT (RW) */
#define RBA_REG_GTM_DPLL_RDT_S_ACT_RDT_S_ACT_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_RDT_S_ACT_RDT_S_ACT_LEN                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_DT_T_ACT_DT_T_ACT (RW) */
#define RBA_REG_GTM_DPLL_DT_T_ACT_DT_T_ACT_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_DT_T_ACT_DT_T_ACT_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_DT_S_ACT_DT_S_ACT (RW) */
#define RBA_REG_GTM_DPLL_DT_S_ACT_DT_S_ACT_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_DT_S_ACT_DT_S_ACT_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_EDT_T_EDT_T (RW) */
#define RBA_REG_GTM_DPLL_EDT_T_EDT_T_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_EDT_T_EDT_T_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_MEDT_T_MEDT_T (RW) */
#define RBA_REG_GTM_DPLL_MEDT_T_MEDT_T_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_MEDT_T_MEDT_T_LEN                                 RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_EDT_S_EDT_S (RW) */
#define RBA_REG_GTM_DPLL_EDT_S_EDT_S_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_EDT_S_EDT_S_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_MEDT_S_MEDT_S (RW) */
#define RBA_REG_GTM_DPLL_MEDT_S_MEDT_S_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_MEDT_S_MEDT_S_LEN                                 RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_CDT_TX_CDT_TX (RW) */
#define RBA_REG_GTM_DPLL_CDT_TX_CDT_TX_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_CDT_TX_CDT_TX_LEN                                 RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_CDT_SX_CDT_SX (RW) */
#define RBA_REG_GTM_DPLL_CDT_SX_CDT_SX_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_CDT_SX_CDT_SX_LEN                                 RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_CDT_TX_NOM_CDT_TX_NOM (RW) */
#define RBA_REG_GTM_DPLL_CDT_TX_NOM_CDT_TX_NOM_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_CDT_TX_NOM_CDT_TX_NOM_LEN                         RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_CDT_SX_NOM_CDT_SX_NOM (RW) */
#define RBA_REG_GTM_DPLL_CDT_SX_NOM_CDT_SX_NOM_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_CDT_SX_NOM_CDT_SX_NOM_LEN                         RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TLR_TLR (RW) */
#define RBA_REG_GTM_DPLL_TLR_TLR_POS                                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TLR_TLR_LEN                                       RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_TLR_NOT_USED (RW) */
#define RBA_REG_GTM_DPLL_TLR_NOT_USED_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_TLR_NOT_USED_LEN                                  RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_DPLL_SLR_SLR (RW) */
#define RBA_REG_GTM_DPLL_SLR_SLR_POS                                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_SLR_SLR_LEN                                       RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_SLR_NOT_USED (RW) */
#define RBA_REG_GTM_DPLL_SLR_NOT_USED_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_SLR_NOT_USED_LEN                                  RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_DPLL_PDT_0_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_0_DB_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_0_DB_LEN                                      RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_0_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_0_DW_POS                                      RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_0_DW_LEN                                      RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_1_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_1_DB_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_1_DB_LEN                                      RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_1_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_1_DW_POS                                      RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_1_DW_LEN                                      RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_2_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_2_DB_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_2_DB_LEN                                      RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_2_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_2_DW_POS                                      RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_2_DW_LEN                                      RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_3_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_3_DB_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_3_DB_LEN                                      RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_3_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_3_DW_POS                                      RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_3_DW_LEN                                      RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_4_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_4_DB_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_4_DB_LEN                                      RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_4_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_4_DW_POS                                      RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_4_DW_LEN                                      RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_5_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_5_DB_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_5_DB_LEN                                      RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_5_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_5_DW_POS                                      RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_5_DW_LEN                                      RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_6_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_6_DB_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_6_DB_LEN                                      RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_6_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_6_DW_POS                                      RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_6_DW_LEN                                      RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_7_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_7_DB_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_7_DB_LEN                                      RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_7_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_7_DW_POS                                      RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_7_DW_LEN                                      RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_8_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_8_DB_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_8_DB_LEN                                      RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_8_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_8_DW_POS                                      RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_8_DW_LEN                                      RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_9_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_9_DB_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_9_DB_LEN                                      RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_9_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_9_DW_POS                                      RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_9_DW_LEN                                      RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_10_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_10_DB_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_10_DB_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_10_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_10_DW_POS                                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_10_DW_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_11_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_11_DB_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_11_DB_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_11_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_11_DW_POS                                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_11_DW_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_12_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_12_DB_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_12_DB_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_12_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_12_DW_POS                                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_12_DW_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_13_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_13_DB_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_13_DB_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_13_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_13_DW_POS                                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_13_DW_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_14_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_14_DB_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_14_DB_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_14_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_14_DW_POS                                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_14_DW_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_15_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_15_DB_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_15_DB_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_15_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_15_DW_POS                                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_15_DW_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_16_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_16_DB_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_16_DB_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_16_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_16_DW_POS                                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_16_DW_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_17_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_17_DB_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_17_DB_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_17_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_17_DW_POS                                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_17_DW_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_18_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_18_DB_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_18_DB_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_18_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_18_DW_POS                                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_18_DW_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_19_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_19_DB_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_19_DB_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_19_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_19_DW_POS                                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_19_DW_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_20_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_20_DB_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_20_DB_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_20_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_20_DW_POS                                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_20_DW_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_21_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_21_DB_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_21_DB_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_21_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_21_DW_POS                                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_21_DW_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_22_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_22_DB_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_22_DB_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_22_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_22_DW_POS                                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_22_DW_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_23_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_23_DB_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_23_DB_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_23_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_23_DW_POS                                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_23_DW_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_24_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_24_DB_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_24_DB_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_24_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_24_DW_POS                                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_24_DW_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_25_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_25_DB_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_25_DB_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_25_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_25_DW_POS                                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_25_DW_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_26_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_26_DB_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_26_DB_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_26_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_26_DW_POS                                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_26_DW_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_27_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_27_DB_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_27_DB_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_27_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_27_DW_POS                                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_27_DW_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_28_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_28_DB_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_28_DB_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_28_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_28_DW_POS                                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_28_DW_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_29_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_29_DB_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_29_DB_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_29_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_29_DW_POS                                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_29_DW_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_30_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_30_DB_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_30_DB_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_30_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_30_DW_POS                                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_30_DW_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_PDT_31_DB (RW) */
#define RBA_REG_GTM_DPLL_PDT_31_DB_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PDT_31_DB_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_DPLL_PDT_31_DW (RW) */
#define RBA_REG_GTM_DPLL_PDT_31_DW_POS                                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_PDT_31_DW_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_MLS1_MLS1 (RW) */
#define RBA_REG_GTM_DPLL_MLS1_MLS1_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_MLS1_MLS1_LEN                                     RBA_REG_GTM_UL(18)

/* RBA_REG_GTM_DPLL_MLS1_NOT_USED (RW) */
#define RBA_REG_GTM_DPLL_MLS1_NOT_USED_POS                                 RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_MLS1_NOT_USED_LEN                                 RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_MLS2_MLS2 (RW) */
#define RBA_REG_GTM_DPLL_MLS2_MLS2_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_MLS2_MLS2_LEN                                     RBA_REG_GTM_UL(18)

/* RBA_REG_GTM_DPLL_MLS2_NOT_USED (RW) */
#define RBA_REG_GTM_DPLL_MLS2_NOT_USED_POS                                 RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_MLS2_NOT_USED_LEN                                 RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_CNT_NUM_1_CNT_NUM_1 (RW) */
#define RBA_REG_GTM_DPLL_CNT_NUM_1_CNT_NUM_1_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_CNT_NUM_1_CNT_NUM_1_LEN                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_CNT_NUM_2_CNT_NUM_2 (RW) */
#define RBA_REG_GTM_DPLL_CNT_NUM_2_CNT_NUM_2_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_CNT_NUM_2_CNT_NUM_2_LEN                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PVT_PVT (RW) */
#define RBA_REG_GTM_DPLL_PVT_PVT_POS                                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PVT_PVT_LEN                                       RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSTC_PSTC (RW) */
#define RBA_REG_GTM_DPLL_PSTC_PSTC_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSTC_PSTC_LEN                                     RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSSC_PSSC (RW) */
#define RBA_REG_GTM_DPLL_PSSC_PSSC_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSSC_PSSC_LEN                                     RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSTM_PSTM (RW) */
#define RBA_REG_GTM_DPLL_PSTM_PSTM_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSTM_PSTM_LEN                                     RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSTM_OLD_PSTM_OLD (RW) */
#define RBA_REG_GTM_DPLL_PSTM_OLD_PSTM_OLD_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSTM_OLD_PSTM_OLD_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSSM_PSSM (RW) */
#define RBA_REG_GTM_DPLL_PSSM_PSSM_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSSM_PSSM_LEN                                     RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSSM_OLD_PSSM_OLD (RW) */
#define RBA_REG_GTM_DPLL_PSSM_OLD_PSSM_OLD_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSSM_OLD_PSSM_OLD_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_NMB_T_NMB_T (RW) */
#define RBA_REG_GTM_DPLL_NMB_T_NMB_T_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_NMB_T_NMB_T_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_DPLL_NMB_T_NOT_USED (RW) */
#define RBA_REG_GTM_DPLL_NMB_T_NOT_USED_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_NMB_T_NOT_USED_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_NMB_S_NMB_S (RW) */
#define RBA_REG_GTM_DPLL_NMB_S_NMB_S_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_NMB_S_NMB_S_LEN                                   RBA_REG_GTM_UL(20)

/* RBA_REG_GTM_DPLL_NMB_S_NOT_USED (RW) */
#define RBA_REG_GTM_DPLL_NMB_S_NOT_USED_POS                                RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_NMB_S_NOT_USED_LEN                                RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DPLL_RDT_Sx_RDT_S (RW) */
#define RBA_REG_GTM_DPLL_RDT_Sx_RDT_S_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_RDT_Sx_RDT_S_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSF_Sx_TSF_S (RW) */
#define RBA_REG_GTM_DPLL_TSF_Sx_TSF_S_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSF_Sx_TSF_S_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_ADT_Sx_PD_S (RW) */
#define RBA_REG_GTM_DPLL_ADT_Sx_PD_S_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ADT_Sx_PD_S_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_DPLL_ADT_Sx_NS (RW) */
#define RBA_REG_GTM_DPLL_ADT_Sx_NS_POS                                     RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_ADT_Sx_NS_LEN                                     RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_ADT_Sx_NOT_USED (RW) */
#define RBA_REG_GTM_DPLL_ADT_Sx_NOT_USED_POS                               RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_ADT_Sx_NOT_USED_LEN                               RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DPLL_DT_Sx_DT_S (RW) */
#define RBA_REG_GTM_DPLL_DT_Sx_DT_S_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_DT_Sx_DT_S_LEN                                    RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSACx_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSACx_TSAC_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSACx_TSAC_LEN                                    RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSAC_0_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSAC_0_TSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSAC_0_TSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSAC_1_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSAC_1_TSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSAC_1_TSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSAC_2_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSAC_2_TSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSAC_2_TSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSAC_3_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSAC_3_TSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSAC_3_TSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSAC_4_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSAC_4_TSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSAC_4_TSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSAC_5_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSAC_5_TSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSAC_5_TSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSAC_6_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSAC_6_TSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSAC_6_TSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSAC_7_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSAC_7_TSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSAC_7_TSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSAC_8_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSAC_8_TSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSAC_8_TSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSAC_9_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSAC_9_TSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSAC_9_TSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSAC_10_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSAC_10_TSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSAC_10_TSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSAC_11_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSAC_11_TSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSAC_11_TSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSAC_12_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSAC_12_TSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSAC_12_TSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSAC_13_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSAC_13_TSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSAC_13_TSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSAC_14_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSAC_14_TSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSAC_14_TSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSAC_15_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSAC_15_TSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSAC_15_TSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSAC_16_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSAC_16_TSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSAC_16_TSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSAC_17_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSAC_17_TSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSAC_17_TSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSAC_18_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSAC_18_TSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSAC_18_TSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSAC_19_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSAC_19_TSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSAC_19_TSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSAC_20_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSAC_20_TSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSAC_20_TSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSAC_21_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSAC_21_TSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSAC_21_TSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSAC_22_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSAC_22_TSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSAC_22_TSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSAC_23_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSAC_23_TSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSAC_23_TSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSACx_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSACx_PSAC_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSACx_PSAC_LEN                                    RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_0_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSAC_0_PSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_0_PSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_1_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSAC_1_PSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_1_PSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_2_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSAC_2_PSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_2_PSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_3_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSAC_3_PSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_3_PSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_4_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSAC_4_PSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_4_PSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_5_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSAC_5_PSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_5_PSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_6_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSAC_6_PSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_6_PSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_7_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSAC_7_PSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_7_PSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_8_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSAC_8_PSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_8_PSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_9_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSAC_9_PSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_9_PSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_10_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSAC_10_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_10_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_11_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSAC_11_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_11_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_12_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSAC_12_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_12_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_13_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSAC_13_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_13_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_14_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSAC_14_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_14_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_15_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSAC_15_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_15_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_16_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSAC_16_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_16_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_17_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSAC_17_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_17_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_18_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSAC_18_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_18_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_19_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSAC_19_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_19_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_20_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSAC_20_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_20_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_21_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSAC_21_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_21_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_22_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSAC_22_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_22_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_23_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSAC_23_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_23_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_ACB_0_ACB_0 (RW) */
#define RBA_REG_GTM_DPLL_ACB_0_ACB_0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACB_0_ACB_0_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_0_ACB_1 (RW) */
#define RBA_REG_GTM_DPLL_ACB_0_ACB_1_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_ACB_0_ACB_1_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_0_ACB_2 (RW) */
#define RBA_REG_GTM_DPLL_ACB_0_ACB_2_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_ACB_0_ACB_2_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_0_ACB_3 (RW) */
#define RBA_REG_GTM_DPLL_ACB_0_ACB_3_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_ACB_0_ACB_3_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_1_ACB_0 (RW) */
#define RBA_REG_GTM_DPLL_ACB_1_ACB_0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACB_1_ACB_0_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_1_ACB_1 (RW) */
#define RBA_REG_GTM_DPLL_ACB_1_ACB_1_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_ACB_1_ACB_1_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_1_ACB_2 (RW) */
#define RBA_REG_GTM_DPLL_ACB_1_ACB_2_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_ACB_1_ACB_2_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_1_ACB_3 (RW) */
#define RBA_REG_GTM_DPLL_ACB_1_ACB_3_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_ACB_1_ACB_3_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_2_ACB_0 (RW) */
#define RBA_REG_GTM_DPLL_ACB_2_ACB_0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACB_2_ACB_0_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_2_ACB_1 (RW) */
#define RBA_REG_GTM_DPLL_ACB_2_ACB_1_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_ACB_2_ACB_1_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_2_ACB_2 (RW) */
#define RBA_REG_GTM_DPLL_ACB_2_ACB_2_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_ACB_2_ACB_2_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_2_ACB_3 (RW) */
#define RBA_REG_GTM_DPLL_ACB_2_ACB_3_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_ACB_2_ACB_3_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_3_ACB_0 (RW) */
#define RBA_REG_GTM_DPLL_ACB_3_ACB_0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACB_3_ACB_0_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_3_ACB_1 (RW) */
#define RBA_REG_GTM_DPLL_ACB_3_ACB_1_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_ACB_3_ACB_1_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_3_ACB_2 (RW) */
#define RBA_REG_GTM_DPLL_ACB_3_ACB_2_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_ACB_3_ACB_2_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_3_ACB_3 (RW) */
#define RBA_REG_GTM_DPLL_ACB_3_ACB_3_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_ACB_3_ACB_3_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_4_ACB_0 (RW) */
#define RBA_REG_GTM_DPLL_ACB_4_ACB_0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACB_4_ACB_0_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_4_ACB_1 (RW) */
#define RBA_REG_GTM_DPLL_ACB_4_ACB_1_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_ACB_4_ACB_1_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_4_ACB_2 (RW) */
#define RBA_REG_GTM_DPLL_ACB_4_ACB_2_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_ACB_4_ACB_2_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_4_ACB_3 (RW) */
#define RBA_REG_GTM_DPLL_ACB_4_ACB_3_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_ACB_4_ACB_3_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_5_ACB_0 (RW) */
#define RBA_REG_GTM_DPLL_ACB_5_ACB_0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACB_5_ACB_0_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_5_ACB_1 (RW) */
#define RBA_REG_GTM_DPLL_ACB_5_ACB_1_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_ACB_5_ACB_1_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_5_ACB_2 (RW) */
#define RBA_REG_GTM_DPLL_ACB_5_ACB_2_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_ACB_5_ACB_2_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_5_ACB_3 (RW) */
#define RBA_REG_GTM_DPLL_ACB_5_ACB_3_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_ACB_5_ACB_3_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_6_ACB_0 (RW) */
#define RBA_REG_GTM_DPLL_ACB_6_ACB_0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACB_6_ACB_0_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_6_ACB_1 (RW) */
#define RBA_REG_GTM_DPLL_ACB_6_ACB_1_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_ACB_6_ACB_1_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_6_ACB_2 (RW) */
#define RBA_REG_GTM_DPLL_ACB_6_ACB_2_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_ACB_6_ACB_2_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_6_ACB_3 (RW) */
#define RBA_REG_GTM_DPLL_ACB_6_ACB_3_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_ACB_6_ACB_3_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_7_ACB_0 (RW) */
#define RBA_REG_GTM_DPLL_ACB_7_ACB_0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACB_7_ACB_0_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_7_ACB_1 (RW) */
#define RBA_REG_GTM_DPLL_ACB_7_ACB_1_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_ACB_7_ACB_1_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_7_ACB_2 (RW) */
#define RBA_REG_GTM_DPLL_ACB_7_ACB_2_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_ACB_7_ACB_2_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_7_ACB_3 (RW) */
#define RBA_REG_GTM_DPLL_ACB_7_ACB_3_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_ACB_7_ACB_3_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_CTRL_11_SIP1 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_11_SIP1_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_CTRL_11_SIP1_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_11_ERZ1 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_11_ERZ1_POS                                  RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_CTRL_11_ERZ1_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_11_FSYL1 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_11_FSYL1_POS                                 RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_CTRL_11_FSYL1_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_11_SIP2 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_11_SIP2_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_CTRL_11_SIP2_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_11_ERZ2 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_11_ERZ2_POS                                  RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_CTRL_11_ERZ2_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_11_FSYL2 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_11_FSYL2_POS                                 RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_CTRL_11_FSYL2_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_11_WSIP1 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_11_WSIP1_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_CTRL_11_WSIP1_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_11_WERZ1 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_11_WERZ1_POS                                 RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_CTRL_11_WERZ1_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_11_WFSYL1 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_11_WFSYL1_POS                                RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_CTRL_11_WFSYL1_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_11_WSIP2 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_11_WSIP2_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_CTRL_11_WSIP2_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_11_WERZ2 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_11_WERZ2_POS                                 RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_CTRL_11_WERZ2_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_11_WFSYL2 (RW) */
#define RBA_REG_GTM_DPLL_CTRL_11_WFSYL2_POS                                RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_CTRL_11_WFSYL2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_THVAL2_THVAL (RW) */
#define RBA_REG_GTM_DPLL_THVAL2_THVAL_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_THVAL2_THVAL_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TIDEL_TIDEL (RW) */
#define RBA_REG_GTM_DPLL_TIDEL_TIDEL_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TIDEL_TIDEL_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_SIDEL_SIDEL (RW) */
#define RBA_REG_GTM_DPLL_SIDEL_SIDEL_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_SIDEL_SIDEL_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_STA_STA_T (RW) */
#define RBA_REG_GTM_DPLL_STA_STA_T_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_STA_STA_T_LEN                                     RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_STA_CNT_T (RW) */
#define RBA_REG_GTM_DPLL_STA_CNT_T_POS                                     RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_STA_CNT_T_LEN                                     RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DPLL_STA_STA_S (RW) */
#define RBA_REG_GTM_DPLL_STA_STA_S_POS                                     RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DPLL_STA_STA_S_LEN                                     RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_STA_CNT_S (RW) */
#define RBA_REG_GTM_DPLL_STA_CNT_S_POS                                     RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_STA_CNT_S_LEN                                     RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_MCS_CH_Rx_DATA (RW) */
#define RBA_REG_GTM_MCS_CH_Rx_DATA_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCS_CH_Rx_DATA_LEN                                     RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHy_R0_DATA (RW) */
#define RBA_REG_GTM_MCSx_CHy_R0_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_R0_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHy_R1_DATA (RW) */
#define RBA_REG_GTM_MCSx_CHy_R1_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_R1_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHy_R2_DATA (RW) */
#define RBA_REG_GTM_MCSx_CHy_R2_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_R2_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHy_R3_DATA (RW) */
#define RBA_REG_GTM_MCSx_CHy_R3_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_R3_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHy_R4_DATA (RW) */
#define RBA_REG_GTM_MCSx_CHy_R4_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_R4_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHy_R5_DATA (RW) */
#define RBA_REG_GTM_MCSx_CHy_R5_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_R5_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHy_R6_DATA (RW) */
#define RBA_REG_GTM_MCSx_CHy_R6_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_R6_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHy_R7_DATA (RW) */
#define RBA_REG_GTM_MCSx_CHy_R7_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_R7_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHy_CTRL_EN (RW) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_EN_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_CTRL_EN_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_IRQ (RW) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_IRQ_POS                                  RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHy_CTRL_IRQ_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_ERR (RW) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_ERR_POS                                  RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHy_CTRL_ERR_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_CY (RW) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_CY_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCSx_CHy_CTRL_CY_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_Z (RW) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_Z_POS                                    RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MCSx_CHy_CTRL_Z_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_V (RW) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_V_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MCSx_CHy_CTRL_V_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_N (RW) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_N_POS                                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MCSx_CHy_CTRL_N_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_CAT (RW) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_CAT_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MCSx_CHy_CTRL_CAT_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_CWT (RW) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_CWT_POS                                  RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MCSx_CHy_CTRL_CWT_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_SAT (RW) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_SAT_POS                                  RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MCSx_CHy_CTRL_SAT_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_SP_CNT (RW) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_SP_CNT_POS                               RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MCSx_CHy_CTRL_SP_CNT_LEN                               RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_MCSx_CHy_ACB_ACB0 (RW) */
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB0_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_ACB_ACB1 (RW) */
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB1_POS                                  RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB1_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_ACB_ACB2 (RW) */
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB2_POS                                  RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB2_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_ACB_ACB3 (RW) */
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB3_POS                                  RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB3_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_ACB_ACB4 (RW) */
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB4_POS                                  RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB4_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG0 (RW) */
#define RBA_REG_GTM_MCSx_CTRG_TRG0_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CTRG_TRG0_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG1 (RW) */
#define RBA_REG_GTM_MCSx_CTRG_TRG1_POS                                     RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CTRG_TRG1_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG2 (RW) */
#define RBA_REG_GTM_MCSx_CTRG_TRG2_POS                                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CTRG_TRG2_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG3 (RW) */
#define RBA_REG_GTM_MCSx_CTRG_TRG3_POS                                     RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MCSx_CTRG_TRG3_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG4 (RW) */
#define RBA_REG_GTM_MCSx_CTRG_TRG4_POS                                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCSx_CTRG_TRG4_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG5 (RW) */
#define RBA_REG_GTM_MCSx_CTRG_TRG5_POS                                     RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MCSx_CTRG_TRG5_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG6 (RW) */
#define RBA_REG_GTM_MCSx_CTRG_TRG6_POS                                     RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MCSx_CTRG_TRG6_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG7 (RW) */
#define RBA_REG_GTM_MCSx_CTRG_TRG7_POS                                     RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MCSx_CTRG_TRG7_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG8 (RW) */
#define RBA_REG_GTM_MCSx_CTRG_TRG8_POS                                     RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MCSx_CTRG_TRG8_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG9 (RW) */
#define RBA_REG_GTM_MCSx_CTRG_TRG9_POS                                     RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MCSx_CTRG_TRG9_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG10 (RW) */
#define RBA_REG_GTM_MCSx_CTRG_TRG10_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MCSx_CTRG_TRG10_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG11 (RW) */
#define RBA_REG_GTM_MCSx_CTRG_TRG11_POS                                    RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_MCSx_CTRG_TRG11_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG12 (RW) */
#define RBA_REG_GTM_MCSx_CTRG_TRG12_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MCSx_CTRG_TRG12_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG13 (RW) */
#define RBA_REG_GTM_MCSx_CTRG_TRG13_POS                                    RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_MCSx_CTRG_TRG13_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG14 (RW) */
#define RBA_REG_GTM_MCSx_CTRG_TRG14_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_MCSx_CTRG_TRG14_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG15 (RW) */
#define RBA_REG_GTM_MCSx_CTRG_TRG15_POS                                    RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_MCSx_CTRG_TRG15_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG0 (RW) */
#define RBA_REG_GTM_MCSx_STRG_TRG0_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_STRG_TRG0_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG1 (RW) */
#define RBA_REG_GTM_MCSx_STRG_TRG1_POS                                     RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_STRG_TRG1_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG2 (RW) */
#define RBA_REG_GTM_MCSx_STRG_TRG2_POS                                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_STRG_TRG2_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG3 (RW) */
#define RBA_REG_GTM_MCSx_STRG_TRG3_POS                                     RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MCSx_STRG_TRG3_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG4 (RW) */
#define RBA_REG_GTM_MCSx_STRG_TRG4_POS                                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCSx_STRG_TRG4_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG5 (RW) */
#define RBA_REG_GTM_MCSx_STRG_TRG5_POS                                     RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MCSx_STRG_TRG5_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG6 (RW) */
#define RBA_REG_GTM_MCSx_STRG_TRG6_POS                                     RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MCSx_STRG_TRG6_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG7 (RW) */
#define RBA_REG_GTM_MCSx_STRG_TRG7_POS                                     RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MCSx_STRG_TRG7_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG8 (RW) */
#define RBA_REG_GTM_MCSx_STRG_TRG8_POS                                     RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MCSx_STRG_TRG8_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG9 (RW) */
#define RBA_REG_GTM_MCSx_STRG_TRG9_POS                                     RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MCSx_STRG_TRG9_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG10 (RW) */
#define RBA_REG_GTM_MCSx_STRG_TRG10_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MCSx_STRG_TRG10_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG11 (RW) */
#define RBA_REG_GTM_MCSx_STRG_TRG11_POS                                    RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_MCSx_STRG_TRG11_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG12 (RW) */
#define RBA_REG_GTM_MCSx_STRG_TRG12_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MCSx_STRG_TRG12_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG13 (RW) */
#define RBA_REG_GTM_MCSx_STRG_TRG13_POS                                    RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_MCSx_STRG_TRG13_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG14 (RW) */
#define RBA_REG_GTM_MCSx_STRG_TRG14_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_MCSx_STRG_TRG14_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG15 (RW) */
#define RBA_REG_GTM_MCSx_STRG_TRG15_POS                                    RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_MCSx_STRG_TRG15_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_MHB_DATA (RW) */
#define RBA_REG_GTM_MCSx_CHy_MHB_DATA_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_MHB_DATA_LEN                                  RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_MCSx_CHy_PC0_PC (RW) */
#define RBA_REG_GTM_MCSx_CHy_PC0_PC_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_PC0_PC_LEN                                    RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_MCS_IRQ (RW) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_MCS_IRQ_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_MCS_IRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_STK_ERR_IRQ (RW) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_STK_ERR_IRQ_POS                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_STK_ERR_IRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_ERR_IRQ (RW) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_ERR_IRQ_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_ERR_IRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_EN_MCS_IRQ_EN (RW) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_EN_MCS_IRQ_EN_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_IRQ_EN_MCS_IRQ_EN_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_EN_STK_ERR_IRQ_EN (RW) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_EN_STK_ERR_IRQ_EN_POS                     RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHy_IRQ_EN_STK_ERR_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_EN_ERR_IRQ_EN (RW) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_EN_ERR_IRQ_EN_POS                         RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHy_IRQ_EN_ERR_IRQ_EN_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_MCS_IRQ (RW) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_MCS_IRQ_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_MCS_IRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_STK_ERR_IRQ (RW) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_STK_ERR_IRQ_POS               RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_STK_ERR_IRQ_LEN               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_ERR_IRQ (RW) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_ERR_IRQ_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_ERR_IRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_MODE_IRQ_MODE (RW) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_MODE_IRQ_MODE_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_IRQ_MODE_IRQ_MODE_LEN                         RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MCSx_CHy_EIRQ_EN_MCS_EIRQ_EN (RW) */
#define RBA_REG_GTM_MCSx_CHy_EIRQ_EN_MCS_EIRQ_EN_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_EIRQ_EN_MCS_EIRQ_EN_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_EIRQ_EN_STK_ERR_EIRQ_EN (RW) */
#define RBA_REG_GTM_MCSx_CHy_EIRQ_EN_STK_ERR_EIRQ_EN_POS                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHy_EIRQ_EN_STK_ERR_EIRQ_EN_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_EIRQ_EN_ERR_EIRQ_EN (RW) */
#define RBA_REG_GTM_MCSx_CHy_EIRQ_EN_ERR_EIRQ_EN_POS                       RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHy_EIRQ_EN_ERR_EIRQ_EN_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRL_STAT_SCD_MODE (RW) */
#define RBA_REG_GTM_MCSx_CTRL_STAT_SCD_MODE_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CTRL_STAT_SCD_MODE_LEN                            RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MCSx_CTRL_STAT_SCD_CH (RW) */
#define RBA_REG_GTM_MCSx_CTRL_STAT_SCD_CH_POS                              RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MCSx_CTRL_STAT_SCD_CH_LEN                              RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_MCSx_CTRL_STAT_RAM_RST (RW) */
#define RBA_REG_GTM_MCSx_CTRL_STAT_RAM_RST_POS                             RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MCSx_CTRL_STAT_RAM_RST_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRL_STAT_HLT_SP_OFL (RW) */
#define RBA_REG_GTM_MCSx_CTRL_STAT_HLT_SP_OFL_POS                          RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_MCSx_CTRL_STAT_HLT_SP_OFL_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRL_STAT_ERR_SRC_ID (RW) */
#define RBA_REG_GTM_MCSx_CTRL_STAT_ERR_SRC_ID_POS                          RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_MCSx_CTRL_STAT_ERR_SRC_ID_LEN                          RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MCSx_CTRL_STAT_EN_TIM_FOUT (RW) */
#define RBA_REG_GTM_MCSx_CTRL_STAT_EN_TIM_FOUT_POS                         RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_MCSx_CTRL_STAT_EN_TIM_FOUT_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RESET_RST0 (RW) */
#define RBA_REG_GTM_MCSx_RESET_RST0_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_RESET_RST0_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RESET_RST1 (RW) */
#define RBA_REG_GTM_MCSx_RESET_RST1_POS                                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_RESET_RST1_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RESET_RST2 (RW) */
#define RBA_REG_GTM_MCSx_RESET_RST2_POS                                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_RESET_RST2_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RESET_RST3 (RW) */
#define RBA_REG_GTM_MCSx_RESET_RST3_POS                                    RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MCSx_RESET_RST3_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RESET_RST4 (RW) */
#define RBA_REG_GTM_MCSx_RESET_RST4_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCSx_RESET_RST4_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RESET_RST5 (RW) */
#define RBA_REG_GTM_MCSx_RESET_RST5_POS                                    RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MCSx_RESET_RST5_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RESET_RST6 (RW) */
#define RBA_REG_GTM_MCSx_RESET_RST6_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MCSx_RESET_RST6_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RESET_RST7 (RW) */
#define RBA_REG_GTM_MCSx_RESET_RST7_POS                                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MCSx_RESET_RST7_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CAT_CAT0 (RW) */
#define RBA_REG_GTM_MCSx_CAT_CAT0_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CAT_CAT0_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CAT_CAT1 (RW) */
#define RBA_REG_GTM_MCSx_CAT_CAT1_POS                                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CAT_CAT1_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CAT_CAT2 (RW) */
#define RBA_REG_GTM_MCSx_CAT_CAT2_POS                                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CAT_CAT2_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CAT_CAT3 (RW) */
#define RBA_REG_GTM_MCSx_CAT_CAT3_POS                                      RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MCSx_CAT_CAT3_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CAT_CAT4 (RW) */
#define RBA_REG_GTM_MCSx_CAT_CAT4_POS                                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCSx_CAT_CAT4_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CAT_CAT5 (RW) */
#define RBA_REG_GTM_MCSx_CAT_CAT5_POS                                      RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MCSx_CAT_CAT5_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CAT_CAT6 (RW) */
#define RBA_REG_GTM_MCSx_CAT_CAT6_POS                                      RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MCSx_CAT_CAT6_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CAT_CAT7 (RW) */
#define RBA_REG_GTM_MCSx_CAT_CAT7_POS                                      RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MCSx_CAT_CAT7_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CWT_CWT0 (RW) */
#define RBA_REG_GTM_MCSx_CWT_CWT0_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CWT_CWT0_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CWT_CWT1 (RW) */
#define RBA_REG_GTM_MCSx_CWT_CWT1_POS                                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CWT_CWT1_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CWT_CWT2 (RW) */
#define RBA_REG_GTM_MCSx_CWT_CWT2_POS                                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CWT_CWT2_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CWT_CWT3 (RW) */
#define RBA_REG_GTM_MCSx_CWT_CWT3_POS                                      RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MCSx_CWT_CWT3_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CWT_CWT4 (RW) */
#define RBA_REG_GTM_MCSx_CWT_CWT4_POS                                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCSx_CWT_CWT4_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CWT_CWT5 (RW) */
#define RBA_REG_GTM_MCSx_CWT_CWT5_POS                                      RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MCSx_CWT_CWT5_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CWT_CWT6 (RW) */
#define RBA_REG_GTM_MCSx_CWT_CWT6_POS                                      RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MCSx_CWT_CWT6_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CWT_CWT7 (RW) */
#define RBA_REG_GTM_MCSx_CWT_CWT7_POS                                      RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MCSx_CWT_CWT7_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR0 (RW) */
#define RBA_REG_GTM_MCSx_ERR_ERR0_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_ERR_ERR0_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR1 (RW) */
#define RBA_REG_GTM_MCSx_ERR_ERR1_POS                                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_ERR_ERR1_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR2 (RW) */
#define RBA_REG_GTM_MCSx_ERR_ERR2_POS                                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_ERR_ERR2_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR3 (RW) */
#define RBA_REG_GTM_MCSx_ERR_ERR3_POS                                      RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MCSx_ERR_ERR3_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR4 (RW) */
#define RBA_REG_GTM_MCSx_ERR_ERR4_POS                                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCSx_ERR_ERR4_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR5 (RW) */
#define RBA_REG_GTM_MCSx_ERR_ERR5_POS                                      RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MCSx_ERR_ERR5_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR6 (RW) */
#define RBA_REG_GTM_MCSx_ERR_ERR6_POS                                      RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MCSx_ERR_ERR6_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR7 (RW) */
#define RBA_REG_GTM_MCSx_ERR_ERR7_POS                                      RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MCSx_ERR_ERR7_LEN                                      RBA_REG_GTM_UL(1)

/* To provide backward compatibility the below defines are used. It will be Removed soon */

/* RBA_REG_GTM_TIMx_CHx_CTRL_OSM (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_OSM_POS                                  RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_CHx_CTRL_OSM_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_GPR1_SEL (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_GPR1_SEL_POS                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TIMx_CHx_CTRL_GPR1_SEL_LEN                             RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_CHx_CTRL_DSL (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_DSL_POS                                  RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_TIMx_CHx_CTRL_DSL_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_TIM_MODE (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_TIM_MODE_POS                             RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_CHx_CTRL_TIM_MODE_LEN                             RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TIMx_CHx_CTRL_CLK_SEL (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_CLK_SEL_POS                              RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMx_CHx_CTRL_CLK_SEL_LEN                              RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TIMx_CHx_CTRL_CICTRL (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_CICTRL_POS                               RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TIMx_CHx_CTRL_CICTRL_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_ARU_EN (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_ARU_EN_POS                               RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIMx_CHx_CTRL_ARU_EN_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_TBU0x_SEL (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_TBU0x_SEL_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_TIMx_CHx_CTRL_TBU0x_SEL_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_GPR0_SEL (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_GPR0_SEL_POS                             RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TIMx_CHx_CTRL_GPR0_SEL_LEN                             RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_CHx_CTRL_CNTS_SEL (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_CNTS_SEL_POS                             RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TIMx_CHx_CTRL_CNTS_SEL_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_FLT_EN (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_FLT_EN_POS                               RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TIMx_CHx_CTRL_FLT_EN_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_FLT_MODE_RE (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_FLT_MODE_RE_POS                          RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_TIMx_CHx_CTRL_FLT_MODE_RE_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_TIM_EN (rwh) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_TIM_EN_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHx_CTRL_TIM_EN_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_FLT_CNT_FRQ (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_FLT_CNT_FRQ_POS                          RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_TIMx_CHx_CTRL_FLT_CNT_FRQ_LEN                          RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_CHx_CTRL_FLT_CTR_RE (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_FLT_CTR_RE_POS                           RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_TIMx_CHx_CTRL_FLT_CTR_RE_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_FLT_CTR_FE (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_FLT_CTR_FE_POS                           RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_TIMx_CHx_CTRL_FLT_CTR_FE_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_ISL (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_ISL_POS                                  RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TIMx_CHx_CTRL_ISL_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_FLT_MODE_FE (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_FLT_MODE_FE_POS                          RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_TIMx_CHx_CTRL_FLT_MODE_FE_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_FLT_RE_FLT_RE (rw) */
#define RBA_REG_GTM_TIMx_CHx_FLT_RE_FLT_RE_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHx_FLT_RE_FLT_RE_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHx_FLT_FE_FLT_FE (rw) */
#define RBA_REG_GTM_TIMx_CHx_FLT_FE_FLT_FE_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHx_FLT_FE_FLT_FE_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHx_TDU_TO_EN (rw) */
#define RBA_REG_GTM_TIMx_CHx_TDU_TO_EN_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHx_TDU_TO_EN_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_TDU_TO_CNT (r) */
#define RBA_REG_GTM_TIMx_CHx_TDU_TO_CNT_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TIMx_CHx_TDU_TO_CNT_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHx_GPR0_GPR0 (r) */
#define RBA_REG_GTM_TIMx_CHx_GPR0_GPR0_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHx_GPR0_GPR0_LEN                                 RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHx_TDU_TCS (rw) */
#define RBA_REG_GTM_TIMx_CHx_TDU_TCS_POS                                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_CHx_TDU_TCS_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TIMx_CHx_TDU_TOV (rw) */
#define RBA_REG_GTM_TIMx_CHx_TDU_TOV_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TIMx_CHx_TDU_TOV_LEN                                   RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHx_GPR0_ECNT (r) */
#define RBA_REG_GTM_TIMx_CHx_GPR0_ECNT_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMx_CHx_GPR0_ECNT_LEN                                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHx_GPR1_GPR1 (r) */
#define RBA_REG_GTM_TIMx_CHx_GPR1_GPR1_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHx_GPR1_GPR1_LEN                                 RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHx_GPR1_ECNT (r) */
#define RBA_REG_GTM_TIMx_CHx_GPR1_ECNT_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMx_CHx_GPR1_ECNT_LEN                                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHx_CNTS_CNTS (rw) */
#define RBA_REG_GTM_TIMx_CHx_CNTS_CNTS_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHx_CNTS_CNTS_LEN                                 RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHx_CNTS_ECNT (r) */
#define RBA_REG_GTM_TIMx_CHx_CNTS_ECNT_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMx_CHx_CNTS_ECNT_LEN                                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHx_IRQ_NOTIFY_NEWVAL (rwh) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_NOTIFY_NEWVAL_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHx_IRQ_NOTIFY_NEWVAL_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_IRQ_NOTIFY_ECNTOFL (rwh) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_NOTIFY_ECNTOFL_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_CHx_IRQ_NOTIFY_ECNTOFL_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_IRQ_NOTIFY_CNTOFL (rwh) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_NOTIFY_CNTOFL_POS                         RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIMx_CHx_IRQ_NOTIFY_CNTOFL_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_IRQ_NOTIFY_GPRxOFL (rwh) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_NOTIFY_GPRxOFL_POS                        RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIMx_CHx_IRQ_NOTIFY_GPRxOFL_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_IRQ_NOTIFY_TODET (rwh) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_NOTIFY_TODET_POS                          RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_CHx_IRQ_NOTIFY_TODET_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_IRQ_NOTIFY_GLITCHDET (rwh) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_NOTIFY_GLITCHDET_POS                      RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIMx_CHx_IRQ_NOTIFY_GLITCHDET_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_IRQ_EN_NEWVAL_IRQ_EN (rw) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_EN_NEWVAL_IRQ_EN_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHx_IRQ_EN_NEWVAL_IRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_IRQ_EN_ECNTOFL_IRQ_EN (rw) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_EN_ECNTOFL_IRQ_EN_POS                     RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_CHx_IRQ_EN_ECNTOFL_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_IRQ_EN_CNTOFL_IRQ_EN (rw) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_EN_CNTOFL_IRQ_EN_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIMx_CHx_IRQ_EN_CNTOFL_IRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_IRQ_EN_GPRxOFL_IRQ_EN (rw) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_EN_GPRxOFL_IRQ_EN_POS                     RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIMx_CHx_IRQ_EN_GPRxOFL_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_IRQ_EN_TODET_IRQ_EN (rw) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_EN_TODET_IRQ_EN_POS                       RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_CHx_IRQ_EN_TODET_IRQ_EN_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_IRQ_EN_GLITCHDET_IRQ_EN (rw) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_EN_GLITCHDET_IRQ_EN_POS                   RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIMx_CHx_IRQ_EN_GLITCHDET_IRQ_EN_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_NEWVAL (w) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_NEWVAL_POS                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_NEWVAL_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_ECNTOFL (w) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_ECNTOFL_POS                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_ECNTOFL_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_GPRxOFL (w) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_GPRxOFL_POS                   RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_GPRxOFL_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_TODET (w) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_TODET_POS                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_TODET_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_GLITCHDET (w) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_GLITCHDET_POS                 RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_GLITCHDET_LEN                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_CNTOFL (w) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_CNTOFL_POS                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_CNTOFL_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_IRQ_MODE_IRQ_MODE (rw) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_MODE_IRQ_MODE_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHx_IRQ_MODE_IRQ_MODE_LEN                         RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH0 (w) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH0_POS                         RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH0_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH3 (w) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH3_POS                         RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH3_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH4 (w) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH4_POS                         RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH4_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH7 (w) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH7_POS                         RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH7_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL1 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL1_POS                      RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL1_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL4 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL4_POS                      RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL4_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL6 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL6_POS                      RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL6_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_HOST_TRIG (w) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_HOST_TRIG_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_HOST_TRIG_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH1 (w) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH1_POS                         RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH1_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH2 (w) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH2_POS                         RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH2_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH5 (w) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH5_POS                         RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH5_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH6 (w) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH6_POS                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH6_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL0 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL0_POS                      RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL0_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL2 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL2_POS                      RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL2_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL3 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL3_POS                      RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL3_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL5 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL5_POS                      RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL5_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL7 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL7_POS                      RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL7_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL0 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL0_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL1 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL1_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL1_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL2 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL2_POS                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL2_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL3 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL3_POS                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL3_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL6 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL6_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL6_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT2 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT2_POS                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT2_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT3 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT3_POS                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT3_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL4 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL4_POS                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL4_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL5 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL5_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL5_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT6 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT6_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT6_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL7 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL7_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL7_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT4 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT4_POS                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT4_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT5 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT5_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT5_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT7 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT7_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT7_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT0 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT0_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT1 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT1_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT1_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ACT_TB_TB_VAL (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ACT_TB_TB_VAL_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCx_ACT_TB_TB_VAL_LEN                            RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TOMx_TGCx_ACT_TB_TB_TRIG (rwh) */
#define RBA_REG_GTM_TOMx_TGCx_ACT_TB_TB_TRIG_POS                           RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TOMx_TGCx_ACT_TB_TB_TRIG_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCx_ACT_TB_TBU_SEL (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ACT_TB_TBU_SEL_POS                           RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_TOMx_TGCx_ACT_TB_TBU_SEL_LEN                           RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_OUTEN_CTRL_OUTEN_CTRL0 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_CTRL_OUTEN_CTRL0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_CTRL_OUTEN_CTRL0_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_OUTEN_CTRL_OUTEN_CTRL1 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_CTRL_OUTEN_CTRL1_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_CTRL_OUTEN_CTRL1_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_OUTEN_CTRL_OUTEN_CTRL2 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_CTRL_OUTEN_CTRL2_POS                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_CTRL_OUTEN_CTRL2_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_OUTEN_CTRL_OUTEN_CTRL3 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_CTRL_OUTEN_CTRL3_POS                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_CTRL_OUTEN_CTRL3_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_OUTEN_CTRL_OUTEN_CTRL4 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_CTRL_OUTEN_CTRL4_POS                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_CTRL_OUTEN_CTRL4_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_OUTEN_CTRL_OUTEN_CTRL5 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_CTRL_OUTEN_CTRL5_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_CTRL_OUTEN_CTRL5_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_OUTEN_CTRL_OUTEN_CTRL6 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_CTRL_OUTEN_CTRL6_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_CTRL_OUTEN_CTRL6_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_OUTEN_CTRL_OUTEN_CTRL7 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_CTRL_OUTEN_CTRL7_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_CTRL_OUTEN_CTRL7_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT1 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT1_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT1_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT4 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT4_POS                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT4_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT0 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT0_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT2 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT2_POS                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT2_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT3 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT3_POS                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT3_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT5 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT5_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT5_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT6 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT6_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT6_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT7 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT7_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT7_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_FUPD_CTRL0 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_FUPD_CTRL0_POS                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_FUPD_CTRL0_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_FUPD_CTRL1 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_FUPD_CTRL1_POS                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_FUPD_CTRL1_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_FUPD_CTRL2 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_FUPD_CTRL2_POS                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_FUPD_CTRL2_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_FUPD_CTRL3 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_FUPD_CTRL3_POS                     RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_FUPD_CTRL3_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_FUPD_CTRL4 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_FUPD_CTRL4_POS                     RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_FUPD_CTRL4_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_FUPD_CTRL5 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_FUPD_CTRL5_POS                     RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_FUPD_CTRL5_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_FUPD_CTRL6 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_FUPD_CTRL6_POS                     RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_FUPD_CTRL6_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_FUPD_CTRL7 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_FUPD_CTRL7_POS                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_FUPD_CTRL7_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_RSTCN0_CH0 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_RSTCN0_CH0_POS                     RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_RSTCN0_CH0_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_RSTCN0_CH1 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_RSTCN0_CH1_POS                     RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_RSTCN0_CH1_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_RSTCN0_CH2 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_RSTCN0_CH2_POS                     RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_RSTCN0_CH2_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_RSTCN0_CH3 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_RSTCN0_CH3_POS                     RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_RSTCN0_CH3_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_RSTCN0_CH4 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_RSTCN0_CH4_POS                     RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_RSTCN0_CH4_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_RSTCN0_CH5 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_RSTCN0_CH5_POS                     RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_RSTCN0_CH5_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_RSTCN0_CH6 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_RSTCN0_CH6_POS                     RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_RSTCN0_CH6_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_RSTCN0_CH7 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_RSTCN0_CH7_POS                     RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_TOMx_TGCx_FUPD_CTRL_RSTCN0_CH7_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG4 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG4_POS                       RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG4_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG0 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG0_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG0_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG1 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG1_POS                       RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG1_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG2 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG2_POS                       RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG2_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG3 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG3_POS                       RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG3_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG5 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG5_POS                       RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG5_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG6 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG6_POS                       RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG6_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG7 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG7_POS                       RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG7_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_CHx_CTRL_TRIGOUT (rw) */
#define RBA_REG_GTM_TOMx_CHx_CTRL_TRIGOUT_POS                              RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TOMx_CHx_CTRL_TRIGOUT_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_CTRL_OSM (rw) */
#define RBA_REG_GTM_TOMx_CHx_CTRL_OSM_POS                                  RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_TOMx_CHx_CTRL_OSM_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_CTRL_CLK_SRC_SR (rw) */
#define RBA_REG_GTM_TOMx_CHx_CTRL_CLK_SRC_SR_POS                           RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_CHx_CTRL_CLK_SRC_SR_LEN                           RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TOMx_CHx_CTRL_SL (rw) */
#define RBA_REG_GTM_TOMx_CHx_CTRL_SL_POS                                   RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_TOMx_CHx_CTRL_SL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_CTRL_SPEM (rw) */
#define RBA_REG_GTM_TOMx_CHx_CTRL_SPEM_POS                                 RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_TOMx_CHx_CTRL_SPEM_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_CTRL_RST_CCU0 (rw) */
#define RBA_REG_GTM_TOMx_CHx_CTRL_RST_CCU0_POS                             RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_TOMx_CHx_CTRL_RST_CCU0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_CN0_CN0 (rw) */
#define RBA_REG_GTM_TOMx_CHx_CN0_CN0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHx_CN0_CN0_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TOMx_CHx_CTRL_GCM (rw) */
#define RBA_REG_GTM_TOMx_CHx_CTRL_GCM_POS                                  RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_TOMx_CHx_CTRL_GCM_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_CM0_CM0 (rw) */
#define RBA_REG_GTM_TOMx_CHx_CM0_CM0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHx_CM0_CM0_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TOMx_CHx_STAT_OL (r) */
#define RBA_REG_GTM_TOMx_CHx_STAT_OL_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHx_STAT_OL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_IRQ_NOTIFY_CCU0TC (rwh) */
#define RBA_REG_GTM_TOMx_CHx_IRQ_NOTIFY_CCU0TC_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHx_IRQ_NOTIFY_CCU0TC_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_IRQ_NOTIFY_CCU1TC (rwh) */
#define RBA_REG_GTM_TOMx_CHx_IRQ_NOTIFY_CCU1TC_POS                         RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TOMx_CHx_IRQ_NOTIFY_CCU1TC_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_IRQ_EN_CCU1TC_IRQ_EN (rw) */
#define RBA_REG_GTM_TOMx_CHx_IRQ_EN_CCU1TC_IRQ_EN_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TOMx_CHx_IRQ_EN_CCU1TC_IRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_IRQ_EN_CCU0TC_IRQ_EN (rw) */
#define RBA_REG_GTM_TOMx_CHx_IRQ_EN_CCU0TC_IRQ_EN_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHx_IRQ_EN_CCU0TC_IRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_IRQ_FORCINT_TRG_CCU0TC0 (w) */
#define RBA_REG_GTM_TOMx_CHx_IRQ_FORCINT_TRG_CCU0TC0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHx_IRQ_FORCINT_TRG_CCU0TC0_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_IRQ_FORCINT_TRG_CCU1TC0 (w) */
#define RBA_REG_GTM_TOMx_CHx_IRQ_FORCINT_TRG_CCU1TC0_POS                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TOMx_CHx_IRQ_FORCINT_TRG_CCU1TC0_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_IRQ_MODE_IRQ_MODE (rw) */
#define RBA_REG_GTM_TOMx_CHx_IRQ_MODE_IRQ_MODE_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHx_IRQ_MODE_IRQ_MODE_LEN                         RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_CHx_CTRL_ABM (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CTRL_ABM_POS                                 RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ATOMx_CHx_CTRL_ABM_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_CTRL_CLK_SRC (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CTRL_CLK_SRC_POS                             RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ATOMx_CHx_CTRL_CLK_SRC_LEN                             RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_ATOMx_CHx_CTRL_MODE (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CTRL_MODE_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHx_CTRL_MODE_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_CHx_CTRL_ACB (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CTRL_ACB_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ATOMx_CHx_CTRL_ACB_LEN                                 RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_ATOMx_CHx_CTRL_SL (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CTRL_SL_POS                                  RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ATOMx_CHx_CTRL_SL_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_CTRL_TRIGOUT (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CTRL_TRIGOUT_POS                             RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ATOMx_CHx_CTRL_TRIGOUT_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_CTRL_ARU_EN (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CTRL_ARU_EN_POS                              RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ATOMx_CHx_CTRL_ARU_EN_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_CTRL_WR_REQ (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CTRL_WR_REQ_POS                              RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ATOMx_CHx_CTRL_WR_REQ_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_CTRL_RST_CCU0 (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CTRL_RST_CCU0_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ATOMx_CHx_CTRL_RST_CCU0_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_CTRL_OSM (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CTRL_OSM_POS                                 RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ATOMx_CHx_CTRL_OSM_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_CTRL_CMP_CTRL (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CTRL_CMP_CTRL_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ATOMx_CHx_CTRL_CMP_CTRL_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_STAT_OL (r) */
#define RBA_REG_GTM_ATOMx_CHx_STAT_OL_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHx_STAT_OL_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_STAT_ACBI (r) */
#define RBA_REG_GTM_ATOMx_CHx_STAT_ACBI_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ATOMx_CHx_STAT_ACBI_LEN                                RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_ATOMx_CHx_STAT_DV (r) */
#define RBA_REG_GTM_ATOMx_CHx_STAT_DV_POS                                  RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ATOMx_CHx_STAT_DV_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_STAT_WRF (rwh) */
#define RBA_REG_GTM_ATOMx_CHx_STAT_WRF_POS                                 RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ATOMx_CHx_STAT_WRF_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_STAT_ACBO (r) */
#define RBA_REG_GTM_ATOMx_CHx_STAT_ACBO_POS                                RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ATOMx_CHx_STAT_ACBO_LEN                                RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_ATOMx_CHx_RDADDR_RDADDR0 (rw) */
#define RBA_REG_GTM_ATOMx_CHx_RDADDR_RDADDR0_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHx_RDADDR_RDADDR0_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_ATOMx_CHx_RDADDR_RDADDR1 (rw) */
#define RBA_REG_GTM_ATOMx_CHx_RDADDR_RDADDR1_POS                           RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ATOMx_CHx_RDADDR_RDADDR1_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_ATOMx_CHx_SR1_SR1 (rw) */
#define RBA_REG_GTM_ATOMx_CHx_SR1_SR1_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHx_SR1_SR1_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ATOMx_CHx_IRQ_NOTIFY_CCU0TC (rwh) */
#define RBA_REG_GTM_ATOMx_CHx_IRQ_NOTIFY_CCU0TC_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHx_IRQ_NOTIFY_CCU0TC_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_IRQ_NOTIFY_CCU1TC (rwh) */
#define RBA_REG_GTM_ATOMx_CHx_IRQ_NOTIFY_CCU1TC_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ATOMx_CHx_IRQ_NOTIFY_CCU1TC_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_IRQ_EN_CCU0TC_IRQ_EN (rw) */
#define RBA_REG_GTM_ATOMx_CHx_IRQ_EN_CCU0TC_IRQ_EN_POS                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHx_IRQ_EN_CCU0TC_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_IRQ_EN_CCU1TC_IRQ_EN (rw) */
#define RBA_REG_GTM_ATOMx_CHx_IRQ_EN_CCU1TC_IRQ_EN_POS                     RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ATOMx_CHx_IRQ_EN_CCU1TC_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_IRQ_FORCINT_TRG_CCU0TC (w) */
#define RBA_REG_GTM_ATOMx_CHx_IRQ_FORCINT_TRG_CCU0TC_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHx_IRQ_FORCINT_TRG_CCU0TC_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_F2Ax_CHx_ARU_RD_FIFO_ADDR (rw) */
#define RBA_REG_GTM_F2Ax_CHx_ARU_RD_FIFO_ADDR_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_F2Ax_CHx_ARU_RD_FIFO_ADDR_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_F2Ax_CHx_STR_CFG_TMODE (rw) */
#define RBA_REG_GTM_F2Ax_CHx_STR_CFG_TMODE_POS                             RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_F2Ax_CHx_STR_CFG_TMODE_LEN                             RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_F2Ax_CHx_STR_CFG_DIR (rw) */
#define RBA_REG_GTM_F2Ax_CHx_STR_CFG_DIR_POS                               RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_F2Ax_CHx_STR_CFG_DIR_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_AFDx_CHx_BUF_ACC_DATA (rw) */
#define RBA_REG_GTM_AFDx_CHx_BUF_ACC_DATA_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_AFDx_CHx_BUF_ACC_DATA_LEN                              RBA_REG_GTM_UL(29)

/* RBA_REG_GTM_FIFOx_CHx_CTRL_RBM (rw) */
#define RBA_REG_GTM_FIFOx_CHx_CTRL_RBM_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHx_CTRL_RBM_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_CTRL_RAP (rw) */
#define RBA_REG_GTM_FIFOx_CHx_CTRL_RAP_POS                                 RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_FIFOx_CHx_CTRL_RAP_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_CTRL_FLUSH (w) */
#define RBA_REG_GTM_FIFOx_CHx_CTRL_FLUSH_POS                               RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHx_CTRL_FLUSH_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_CTRL_WULOCK (rw) */
#define RBA_REG_GTM_FIFOx_CHx_CTRL_WULOCK_POS                              RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_FIFOx_CHx_CTRL_WULOCK_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_END_ADDR_ADDR (rw) */
#define RBA_REG_GTM_FIFOx_CHx_END_ADDR_ADDR_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHx_END_ADDR_ADDR_LEN                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHx_STATUS_LOW_WM (r) */
#define RBA_REG_GTM_FIFOx_CHx_STATUS_LOW_WM_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHx_STATUS_LOW_WM_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_STATUS_UP_WM (r) */
#define RBA_REG_GTM_FIFOx_CHx_STATUS_UP_WM_POS                             RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_FIFOx_CHx_STATUS_UP_WM_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_START_ADDR_ADDR (rw) */
#define RBA_REG_GTM_FIFOx_CHx_START_ADDR_ADDR_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHx_START_ADDR_ADDR_LEN                          RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHx_LOWER_WM_ADDR (rw) */
#define RBA_REG_GTM_FIFOx_CHx_LOWER_WM_ADDR_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHx_LOWER_WM_ADDR_LEN                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHx_STATUS_EMPTY (r) */
#define RBA_REG_GTM_FIFOx_CHx_STATUS_EMPTY_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHx_STATUS_EMPTY_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_STATUS_FULL (r) */
#define RBA_REG_GTM_FIFOx_CHx_STATUS_FULL_POS                              RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_FIFOx_CHx_STATUS_FULL_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_FILL_LEVEL_LEVEL (r) */
#define RBA_REG_GTM_FIFOx_CHx_FILL_LEVEL_LEVEL_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHx_FILL_LEVEL_LEVEL_LEN                         RBA_REG_GTM_UL(11)

/* RBA_REG_GTM_FIFOx_CHx_WR_PTR_ADDR (r) */
#define RBA_REG_GTM_FIFOx_CHx_WR_PTR_ADDR_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHx_WR_PTR_ADDR_LEN                              RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHx_RD_PTR_ADDR (r) */
#define RBA_REG_GTM_FIFOx_CHx_RD_PTR_ADDR_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHx_RD_PTR_ADDR_LEN                              RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHx_IRQ_NOTIFY_FIFO_FULL (rwh) */
#define RBA_REG_GTM_FIFOx_CHx_IRQ_NOTIFY_FIFO_FULL_POS                     RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_FIFOx_CHx_IRQ_NOTIFY_FIFO_FULL_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_IRQ_NOTIFY_FIFO_UWM (rwh) */
#define RBA_REG_GTM_FIFOx_CHx_IRQ_NOTIFY_FIFO_UWM_POS                      RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_FIFOx_CHx_IRQ_NOTIFY_FIFO_UWM_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_IRQ_NOTIFY_FIFO_EMPTY (rwh) */
#define RBA_REG_GTM_FIFOx_CHx_IRQ_NOTIFY_FIFO_EMPTY_POS                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHx_IRQ_NOTIFY_FIFO_EMPTY_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_IRQ_NOTIFY_FIFO_LWM (rwh) */
#define RBA_REG_GTM_FIFOx_CHx_IRQ_NOTIFY_FIFO_LWM_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHx_IRQ_NOTIFY_FIFO_LWM_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_IRQ_EN_FIFO_EMPTY_IRQ_EN (rw) */
#define RBA_REG_GTM_FIFOx_CHx_IRQ_EN_FIFO_EMPTY_IRQ_EN_POS                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHx_IRQ_EN_FIFO_EMPTY_IRQ_EN_LEN                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_IRQ_EN_FIFO_FULL_IRQ_EN (rw) */
#define RBA_REG_GTM_FIFOx_CHx_IRQ_EN_FIFO_FULL_IRQ_EN_POS                  RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_FIFOx_CHx_IRQ_EN_FIFO_FULL_IRQ_EN_LEN                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_IRQ_EN_FIFO_LWM_IRQ_EN (rw) */
#define RBA_REG_GTM_FIFOx_CHx_IRQ_EN_FIFO_LWM_IRQ_EN_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHx_IRQ_EN_FIFO_LWM_IRQ_EN_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_IRQ_EN_FIFO_UWM_IRQ_EN (rw) */
#define RBA_REG_GTM_FIFOx_CHx_IRQ_EN_FIFO_UWM_IRQ_EN_POS                   RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_FIFOx_CHx_IRQ_EN_FIFO_UWM_IRQ_EN_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_IRQ_FORCINT_TRG_FIFO_EMPTY (w) */
#define RBA_REG_GTM_FIFOx_CHx_IRQ_FORCINT_TRG_FIFO_EMPTY_POS               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHx_IRQ_FORCINT_TRG_FIFO_EMPTY_LEN               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_IRQ_FORCINT_TRG_FIFO_FULL (w) */
#define RBA_REG_GTM_FIFOx_CHx_IRQ_FORCINT_TRG_FIFO_FULL_POS                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_FIFOx_CHx_IRQ_FORCINT_TRG_FIFO_FULL_LEN                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_IRQ_FORCINT_TRG_FIFO_LWM (w) */
#define RBA_REG_GTM_FIFOx_CHx_IRQ_FORCINT_TRG_FIFO_LWM_POS                 RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHx_IRQ_FORCINT_TRG_FIFO_LWM_LEN                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_IRQ_FORCINT_TRG_FIFO_UWM (w) */
#define RBA_REG_GTM_FIFOx_CHx_IRQ_FORCINT_TRG_FIFO_UWM_POS                 RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_FIFOx_CHx_IRQ_FORCINT_TRG_FIFO_UWM_LEN                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_IRQ_MODE_DMA_HYST_DIR (rw) */
#define RBA_REG_GTM_FIFOx_CHx_IRQ_MODE_DMA_HYST_DIR_POS                    RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_FIFOx_CHx_IRQ_MODE_DMA_HYST_DIR_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_IRQ_MODE_IRQ_MODE (rw) */
#define RBA_REG_GTM_FIFOx_CHx_IRQ_MODE_IRQ_MODE_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHx_IRQ_MODE_IRQ_MODE_LEN                        RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_FIFOx_CHx_IRQ_MODE_DMA_HYSTERESIS (rw) */
#define RBA_REG_GTM_FIFOx_CHx_IRQ_MODE_DMA_HYSTERESIS_POS                  RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHx_IRQ_MODE_DMA_HYSTERESIS_LEN                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_CTRL_IRQ (r) */
#define RBA_REG_GTM_MCSx_CHx_CTRL_IRQ_POS                                  RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHx_CTRL_IRQ_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_CTRL_ERR (r) */
#define RBA_REG_GTM_MCSx_CHx_CTRL_ERR_POS                                  RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHx_CTRL_ERR_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_CTRL_CY (r) */
#define RBA_REG_GTM_MCSx_CHx_CTRL_CY_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCSx_CHx_CTRL_CY_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_CTRL_V (r) */
#define RBA_REG_GTM_MCSx_CHx_CTRL_V_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MCSx_CHx_CTRL_V_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_CTRL_N (r) */
#define RBA_REG_GTM_MCSx_CHx_CTRL_N_POS                                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MCSx_CHx_CTRL_N_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_CTRL_CAT (r) */
#define RBA_REG_GTM_MCSx_CHx_CTRL_CAT_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MCSx_CHx_CTRL_CAT_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_CTRL_CWT (r) */
#define RBA_REG_GTM_MCSx_CHx_CTRL_CWT_POS                                  RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MCSx_CHx_CTRL_CWT_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_CTRL_SP_CNT (r) */
#define RBA_REG_GTM_MCSx_CHx_CTRL_SP_CNT_POS                               RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MCSx_CHx_CTRL_SP_CNT_LEN                               RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_MCSx_CHx_CTRL_EN (rw) */
#define RBA_REG_GTM_MCSx_CHx_CTRL_EN_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHx_CTRL_EN_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_CTRL_Z (r) */
#define RBA_REG_GTM_MCSx_CHx_CTRL_Z_POS                                    RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MCSx_CHx_CTRL_Z_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_PC_PC (rw) */
#define RBA_REG_GTM_MCSx_CHx_PC_PC_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHx_PC_PC_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_MCSx_CHx_R0_DATA (rw) */
#define RBA_REG_GTM_MCSx_CHx_R0_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHx_R0_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHx_ACB_ACB1 (r) */
#define RBA_REG_GTM_MCSx_CHx_ACB_ACB1_POS                                  RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHx_ACB_ACB1_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_ACB_ACB2 (r) */
#define RBA_REG_GTM_MCSx_CHx_ACB_ACB2_POS                                  RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHx_ACB_ACB2_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_ACB_ACB3 (r) */
#define RBA_REG_GTM_MCSx_CHx_ACB_ACB3_POS                                  RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MCSx_CHx_ACB_ACB3_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_ACB_ACB4 (r) */
#define RBA_REG_GTM_MCSx_CHx_ACB_ACB4_POS                                  RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCSx_CHx_ACB_ACB4_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_R1_DATA (rw) */
#define RBA_REG_GTM_MCSx_CHx_R1_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHx_R1_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHx_ACB_ACB0 (r) */
#define RBA_REG_GTM_MCSx_CHx_ACB_ACB0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHx_ACB_ACB0_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_IRQ_NOTIFY_MEM_ERR_IRQ (rwh) */
#define RBA_REG_GTM_MCSx_CHx_IRQ_NOTIFY_MEM_ERR_IRQ_POS                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHx_IRQ_NOTIFY_MEM_ERR_IRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_IRQ_NOTIFY_MCS_IRQ (rwh) */
#define RBA_REG_GTM_MCSx_CHx_IRQ_NOTIFY_MCS_IRQ_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHx_IRQ_NOTIFY_MCS_IRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_IRQ_NOTIFY_STK_ERR_IRQ (rwh) */
#define RBA_REG_GTM_MCSx_CHx_IRQ_NOTIFY_STK_ERR_IRQ_POS                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHx_IRQ_NOTIFY_STK_ERR_IRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_IRQ_EN_MEM_ERR_IRQ_EN (rw) */
#define RBA_REG_GTM_MCSx_CHx_IRQ_EN_MEM_ERR_IRQ_EN_POS                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHx_IRQ_EN_MEM_ERR_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_IRQ_EN_STK_ERR_IRQ_EN (rw) */
#define RBA_REG_GTM_MCSx_CHx_IRQ_EN_STK_ERR_IRQ_EN_POS                     RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHx_IRQ_EN_STK_ERR_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_IRQ_EN_MCS_IRQ_EN (rw) */
#define RBA_REG_GTM_MCSx_CHx_IRQ_EN_MCS_IRQ_EN_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHx_IRQ_EN_MCS_IRQ_EN_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_IRQ_FORCINT_TRG_STK_ERR_IRQ (w) */
#define RBA_REG_GTM_MCSx_CHx_IRQ_FORCINT_TRG_STK_ERR_IRQ_POS               RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHx_IRQ_FORCINT_TRG_STK_ERR_IRQ_LEN               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_IRQ_FORCINT_TRG_MCS_IRQ (w) */
#define RBA_REG_GTM_MCSx_CHx_IRQ_FORCINT_TRG_MCS_IRQ_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHx_IRQ_FORCINT_TRG_MCS_IRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_IRQ_FORCINT_TRG_MEM_ERR_IRQ (w) */
#define RBA_REG_GTM_MCSx_CHx_IRQ_FORCINT_TRG_MEM_ERR_IRQ_POS               RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHx_IRQ_FORCINT_TRG_MEM_ERR_IRQ_LEN               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_IRQ_MODE_IRQ_MODE (rw) */
#define RBA_REG_GTM_MCSx_CHx_IRQ_MODE_IRQ_MODE_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHx_IRQ_MODE_IRQ_MODE_LEN                         RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMyINSEL_CH0SEL (rw) */
#define RBA_REG_GTM_TIMyINSEL_CH0SEL_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMyINSEL_CH0SEL_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TIMyINSEL_CH1SEL (rw) */
#define RBA_REG_GTM_TIMyINSEL_CH1SEL_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMyINSEL_CH1SEL_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TIMyINSEL_CH2SEL (rw) */
#define RBA_REG_GTM_TIMyINSEL_CH2SEL_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TIMyINSEL_CH2SEL_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TIMyINSEL_CH3SEL (rw) */
#define RBA_REG_GTM_TIMyINSEL_CH3SEL_POS                                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TIMyINSEL_CH3SEL_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TIMyINSEL_CH4SEL (rw) */
#define RBA_REG_GTM_TIMyINSEL_CH4SEL_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TIMyINSEL_CH4SEL_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TIMyINSEL_CH5SEL (rw) */
#define RBA_REG_GTM_TIMyINSEL_CH5SEL_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_TIMyINSEL_CH5SEL_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TIMyINSEL_CH6SEL (rw) */
#define RBA_REG_GTM_TIMyINSEL_CH6SEL_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMyINSEL_CH6SEL_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TIMyINSEL_CH7SEL (rw) */
#define RBA_REG_GTM_TIMyINSEL_CH7SEL_POS                                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_TIMyINSEL_CH7SEL_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TOUTSELy_SEL0 (rw) */
#define RBA_REG_GTM_TOUTSELy_SEL0_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOUTSELy_SEL0_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELy_SEL1 (rw) */
#define RBA_REG_GTM_TOUTSELy_SEL1_POS                                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TOUTSELy_SEL1_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELy_SEL2 (rw) */
#define RBA_REG_GTM_TOUTSELy_SEL2_POS                                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TOUTSELy_SEL2_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELy_SEL3 (rw) */
#define RBA_REG_GTM_TOUTSELy_SEL3_POS                                      RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TOUTSELy_SEL3_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELy_SEL4 (rw) */
#define RBA_REG_GTM_TOUTSELy_SEL4_POS                                      RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOUTSELy_SEL4_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELy_SEL5 (rw) */
#define RBA_REG_GTM_TOUTSELy_SEL5_POS                                      RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOUTSELy_SEL5_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELy_SEL6 (rw) */
#define RBA_REG_GTM_TOUTSELy_SEL6_POS                                      RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOUTSELy_SEL6_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELy_SEL7 (rw) */
#define RBA_REG_GTM_TOUTSELy_SEL7_POS                                      RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOUTSELy_SEL7_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELy_SEL8 (rw) */
#define RBA_REG_GTM_TOUTSELy_SEL8_POS                                      RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TOUTSELy_SEL8_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELy_SEL9 (rw) */
#define RBA_REG_GTM_TOUTSELy_SEL9_POS                                      RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_TOUTSELy_SEL9_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELy_SEL10 (rw) */
#define RBA_REG_GTM_TOUTSELy_SEL10_POS                                     RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_TOUTSELy_SEL10_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELy_SEL11 (rw) */
#define RBA_REG_GTM_TOUTSELy_SEL11_POS                                     RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_TOUTSELy_SEL11_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELy_SEL12 (rw) */
#define RBA_REG_GTM_TOUTSELy_SEL12_POS                                     RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TOUTSELy_SEL12_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELy_SEL13 (rw) */
#define RBA_REG_GTM_TOUTSELy_SEL13_POS                                     RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_TOUTSELy_SEL13_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELy_SEL14 (rw) */
#define RBA_REG_GTM_TOUTSELy_SEL14_POS                                     RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_TOUTSELy_SEL14_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELy_SEL15 (rw) */
#define RBA_REG_GTM_TOUTSELy_SEL15_POS                                     RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_TOUTSELy_SEL15_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM0_CH0_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM0_CH0_EIRQ_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM0_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM0_CH1_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM0_CH1_EIRQ_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM0_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM0_CH2_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM0_CH2_EIRQ_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM0_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM0_CH3_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM0_CH3_EIRQ_POS                        RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM0_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM0_CH4_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM0_CH4_EIRQ_POS                        RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM0_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM0_CH5_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM0_CH5_EIRQ_POS                        RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM0_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM0_CH6_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM0_CH6_EIRQ_POS                        RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM0_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM0_CH7_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM0_CH7_EIRQ_POS                        RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM0_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM1_CH0_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM1_CH0_EIRQ_POS                        RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM1_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM1_CH1_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM1_CH1_EIRQ_POS                        RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM1_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM1_CH2_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM1_CH2_EIRQ_POS                        RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM1_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM1_CH3_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM1_CH3_EIRQ_POS                        RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM1_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM1_CH4_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM1_CH4_EIRQ_POS                        RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM1_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM1_CH5_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM1_CH5_EIRQ_POS                        RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM1_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM1_CH6_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM1_CH6_EIRQ_POS                        RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM1_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM1_CH7_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM1_CH7_EIRQ_POS                        RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM1_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM2_CH0_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM2_CH0_EIRQ_POS                        RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM2_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM2_CH1_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM2_CH1_EIRQ_POS                        RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM2_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM2_CH2_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM2_CH2_EIRQ_POS                        RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM2_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM2_CH3_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM2_CH3_EIRQ_POS                        RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM2_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM2_CH4_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM2_CH4_EIRQ_POS                        RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM2_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM2_CH5_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM2_CH5_EIRQ_POS                        RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM2_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM2_CH6_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM2_CH6_EIRQ_POS                        RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM2_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM2_CH7_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM2_CH7_EIRQ_POS                        RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM2_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM3_CH0_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM3_CH0_EIRQ_POS                        RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM3_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM3_CH1_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM3_CH1_EIRQ_POS                        RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM3_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM3_CH2_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM3_CH2_EIRQ_POS                        RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM3_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM3_CH3_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM3_CH3_EIRQ_POS                        RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM3_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM3_CH4_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM3_CH4_EIRQ_POS                        RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM3_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM3_CH5_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM3_CH5_EIRQ_POS                        RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM3_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM3_CH6_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM3_CH6_EIRQ_POS                        RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM3_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEIx_TIM3_CH7_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM3_CH7_EIRQ_POS                        RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_CEIx_TIM3_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT (RW) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT_POS                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT_LEN                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MCSx_ERR_ERR (W1C) */
#define RBA_REG_GTM_MCSx_ERR_ERR_POS                                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_ERR_ERR_LEN                                       RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_MEM_ERR_IRQ (W1C) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_MEM_ERR_IRQ_POS                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_MEM_ERR_IRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_EN_MEM_ERR_IRQ_EN (RW) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_EN_MEM_ERR_IRQ_EN_POS                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHy_IRQ_EN_MEM_ERR_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_MEM_ERR_IRQ (RW) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_MEM_ERR_IRQ_POS               RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_MEM_ERR_IRQ_LEN               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_EIRQ_EN_MEM_ERR_EIRQ_EN (RW) */
#define RBA_REG_GTM_MCSx_CHy_EIRQ_EN_MEM_ERR_EIRQ_EN_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHy_EIRQ_EN_MEM_ERR_EIRQ_EN_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRL_RAM_RST (RW) */
#define RBA_REG_GTM_MCSx_CTRL_RAM_RST_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MCSx_CTRL_RAM_RST_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_DCGI_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_DCGI_IRQ_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_DCGI_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TINI_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TINI_IRQ_POS                           RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TINI_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TAXI_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TAXI_IRQ_POS                           RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TAXI_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_SISI_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SISI_IRQ_POS                           RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SISI_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TISI_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TISI_IRQ_POS                           RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TISI_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_SASI_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SASI_IRQ_POS                           RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SASI_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TASI_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TASI_IRQ_POS                           RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TASI_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_GL1I_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_GL1I_IRQ_POS                           RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_GL1I_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_LL1I_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_LL1I_IRQ_POS                           RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_LL1I_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE0I_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE0I_IRQ_POS                           RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE0I_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE1I_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE1I_IRQ_POS                           RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE1I_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE2I_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE2I_IRQ_POS                           RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE2I_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE3I_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE3I_IRQ_POS                           RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE3I_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE4I_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE4I_IRQ_POS                           RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE4I_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_CDTI_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_CDTI_IRQ_POS                           RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_CDTI_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_CDSI_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_CDSI_IRQ_POS                           RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_CDSI_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_PC_PC_ (rw) */
#define RBA_REG_GTM_MCSx_CHy_PC_PC_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_PC_PC_LEN                                     RBA_REG_GTM_UL(14)

#define RBA_REG_GTM_DPLL_ACT_STA_ACT_Ni_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACT_STA_ACT_Ni_LEN                                RBA_REG_GTM_UL(24)

#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2b_POS                                RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2b_LEN                                RBA_REG_GTM_UL(8)

#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2c_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2c_LEN                                RBA_REG_GTM_UL(8)

#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2d_POS                                RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2d_LEN                                RBA_REG_GTM_UL(8)

#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2b_ext_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2b_ext_LEN                           RBA_REG_GTM_UL(6)

#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2b_old_POS                           RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2b_old_LEN                           RBA_REG_GTM_UL(10)

#define RBA_REG_GTM_DPLL_APT_WAPT_2b_POS                                   RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_APT_WAPT_2b_LEN                                   RBA_REG_GTM_UL(1)

#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2b_status_POS                        RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2b_status_LEN                        RBA_REG_GTM_UL(1)

#define RBA_REG_GTM_DPLL_APT_APT_2b_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_APT_APT_2b_LEN                                    RBA_REG_GTM_UL(10)

#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_ext_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_ext_LEN                          RBA_REG_GTM_UL(6)

#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_status_POS                       RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_status_LEN                       RBA_REG_GTM_UL(1)

#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_old_POS                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_old_LEN                          RBA_REG_GTM_UL(6)

#define RBA_REG_GTM_DPLL_NUTC_SYN_T_old_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_NUTC_SYN_T_old_LEN                                RBA_REG_GTM_UL(3)

#define RBA_REG_GTM_DPLL_NUSC_SYN_S_old_POS                                RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_NUSC_SYN_S_old_LEN                                RBA_REG_GTM_UL(6)

#define RBA_REG_GTM_DPLL_ACB_0_ACBj_1_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_ACB_0_ACBj_1_LEN                                  RBA_REG_GTM_UL(5)

#define RBA_REG_GTM_DPLL_ACB_0_ACBj_0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACB_0_ACBj_0_LEN                                  RBA_REG_GTM_UL(5)

#define RBA_REG_GTM_DPLL_ACB_1_ACBj_1_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_ACB_1_ACBj_1_LEN                                  RBA_REG_GTM_UL(5)

#define RBA_REG_GTM_DPLL_ACB_0_ACBj_2_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_ACB_0_ACBj_2_LEN                                  RBA_REG_GTM_UL(5)

#define RBA_REG_GTM_DPLL_ACB_0_ACBj_3_POS                                  RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_ACB_0_ACBj_3_LEN                                  RBA_REG_GTM_UL(5)

#define RBA_REG_GTM_DPLL_ACB_1_ACBj_0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACB_1_ACBj_0_LEN                                  RBA_REG_GTM_UL(5)

#define RBA_REG_GTM_DPLL_ACB_1_ACBj_2_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_ACB_1_ACBj_2_LEN                                  RBA_REG_GTM_UL(5)

#define RBA_REG_GTM_DPLL_ACB_1_ACBj_3_POS                                  RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_ACB_1_ACBj_3_LEN                                  RBA_REG_GTM_UL(5)

#define RBA_REG_GTM_DPLL_ACB_2_ACBj_0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACB_2_ACBj_0_LEN                                  RBA_REG_GTM_UL(5)

#define RBA_REG_GTM_DPLL_ACB_2_ACBj_1_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_ACB_2_ACBj_1_LEN                                  RBA_REG_GTM_UL(5)

#define RBA_REG_GTM_DPLL_ACB_2_ACBj_2_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_ACB_2_ACBj_2_LEN                                  RBA_REG_GTM_UL(5)

#define RBA_REG_GTM_DPLL_ACB_2_ACBj_3_POS                                  RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_ACB_2_ACBj_3_LEN                                  RBA_REG_GTM_UL(5)

#define RBA_REG_GTM_DPLL_ACB_3_ACBj_0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACB_3_ACBj_0_LEN                                  RBA_REG_GTM_UL(5)

#define RBA_REG_GTM_DPLL_ACB_3_ACBj_1_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_ACB_3_ACBj_1_LEN                                  RBA_REG_GTM_UL(5)

#define RBA_REG_GTM_DPLL_ACB_3_ACBj_2_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_ACB_3_ACBj_2_LEN                                  RBA_REG_GTM_UL(5)

#define RBA_REG_GTM_DPLL_ACB_3_ACBj_3_POS                                  RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_ACB_3_ACBj_3_LEN                                  RBA_REG_GTM_UL(5)

#define RBA_REG_GTM_DPLL_ACB_4_ACBj_0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACB_4_ACBj_0_LEN                                  RBA_REG_GTM_UL(5)

#define RBA_REG_GTM_DPLL_ACB_5_ACBj_0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACB_5_ACBj_0_LEN                                  RBA_REG_GTM_UL(5)

#define RBA_REG_GTM_DPLL_ACB_4_ACBj_1_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_ACB_4_ACBj_1_LEN                                  RBA_REG_GTM_UL(5)

#define RBA_REG_GTM_DPLL_ACB_4_ACBj_2_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_ACB_4_ACBj_2_LEN                                  RBA_REG_GTM_UL(5)

#define RBA_REG_GTM_DPLL_ACB_4_ACBj_3_POS                                  RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_ACB_4_ACBj_3_LEN                                  RBA_REG_GTM_UL(5)

#define RBA_REG_GTM_DPLL_ACB_5_ACBj_1_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_ACB_5_ACBj_1_LEN                                  RBA_REG_GTM_UL(5)

#define RBA_REG_GTM_DPLL_ACB_5_ACBj_2_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_ACB_5_ACBj_2_LEN                                  RBA_REG_GTM_UL(5)

#define RBA_REG_GTM_DPLL_ACB_5_ACBj_3_POS                                  RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_ACB_5_ACBj_3_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACT_STA_ACT_NI (rw) */
#define RBA_REG_GTM_DPLL_ACT_STA_ACT_NI_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACT_STA_ACT_NI_LEN                                RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_AOSV_2_AOSV_2B (RW) */
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2B_POS                                RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2B_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_ACBx_ACBJ_0 (RW) */
#define RBA_REG_GTM_DPLL_ACBx_ACBJ_0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACBx_ACBJ_0_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACBx_ACBJ_1 (RW) */
#define RBA_REG_GTM_DPLL_ACBx_ACBJ_1_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_ACBx_ACBJ_1_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACBx_ACBJ_2 (RW) */
#define RBA_REG_GTM_DPLL_ACBx_ACBJ_2_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_ACBx_ACBJ_2_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACBx_ACBJ_3 (RW) */
#define RBA_REG_GTM_DPLL_ACBx_ACBJ_3_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_ACBx_ACBJ_3_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_TIMx_AUX_IN_SRC_SRC_CH0 (RW) */
#define RBA_REG_GTM_TIMx_AUX_IN_SRC_SRC_CH0_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_AUX_IN_SRC_SRC_CH0_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_AUX_IN_SRC_SRC_CH1 (RW) */
#define RBA_REG_GTM_TIMx_AUX_IN_SRC_SRC_CH1_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_AUX_IN_SRC_SRC_CH1_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_AUX_IN_SRC_SRC_CH2 (RW) */
#define RBA_REG_GTM_TIMx_AUX_IN_SRC_SRC_CH2_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIMx_AUX_IN_SRC_SRC_CH2_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_AUX_IN_SRC_SRC_CH3 (RW) */
#define RBA_REG_GTM_TIMx_AUX_IN_SRC_SRC_CH3_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIMx_AUX_IN_SRC_SRC_CH3_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_AUX_IN_SRC_SRC_CH4 (RW) */
#define RBA_REG_GTM_TIMx_AUX_IN_SRC_SRC_CH4_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_AUX_IN_SRC_SRC_CH4_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_AUX_IN_SRC_SRC_CH5 (RW) */
#define RBA_REG_GTM_TIMx_AUX_IN_SRC_SRC_CH5_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIMx_AUX_IN_SRC_SRC_CH5_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_AUX_IN_SRC_SRC_CH6 (RW) */
#define RBA_REG_GTM_TIMx_AUX_IN_SRC_SRC_CH6_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TIMx_AUX_IN_SRC_SRC_CH6_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_AUX_IN_SRC_SRC_CH7 (RW) */
#define RBA_REG_GTM_TIMx_AUX_IN_SRC_SRC_CH7_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_TIMx_AUX_IN_SRC_SRC_CH7_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_CTRL_STAT_EN (RW) */
#define RBA_REG_GTM_SPEx_CTRL_STAT_EN_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPEx_CTRL_STAT_EN_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_CTRL_STAT_SIE0 (RW) */
#define RBA_REG_GTM_SPEx_CTRL_STAT_SIE0_POS                                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPEx_CTRL_STAT_SIE0_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_CTRL_STAT_SIE1 (RW) */
#define RBA_REG_GTM_SPEx_CTRL_STAT_SIE1_POS                                RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPEx_CTRL_STAT_SIE1_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_CTRL_STAT_SIE2 (RW) */
#define RBA_REG_GTM_SPEx_CTRL_STAT_SIE2_POS                                RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPEx_CTRL_STAT_SIE2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_CTRL_STAT_TRIG_SEL (RW) */
#define RBA_REG_GTM_SPEx_CTRL_STAT_TRIG_SEL_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPEx_CTRL_STAT_TRIG_SEL_LEN                            RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_SPEx_CTRL_STAT_TIM_SEL (RW) */
#define RBA_REG_GTM_SPEx_CTRL_STAT_TIM_SEL_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_SPEx_CTRL_STAT_TIM_SEL_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_CTRL_STAT_FSOM (RW) */
#define RBA_REG_GTM_SPEx_CTRL_STAT_FSOM_POS                                RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_SPEx_CTRL_STAT_FSOM_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_CTRL_STAT_SPE_PAT_PTR (RW) */
#define RBA_REG_GTM_SPEx_CTRL_STAT_SPE_PAT_PTR_POS                         RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_SPEx_CTRL_STAT_SPE_PAT_PTR_LEN                         RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPEx_CTRL_STAT_AIP (RW) */
#define RBA_REG_GTM_SPEx_CTRL_STAT_AIP_POS                                 RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_SPEx_CTRL_STAT_AIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPEx_CTRL_STAT_ADIR (RW) */
#define RBA_REG_GTM_SPEx_CTRL_STAT_ADIR_POS                                RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_SPEx_CTRL_STAT_ADIR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_CTRL_STAT_PIP (RW) */
#define RBA_REG_GTM_SPEx_CTRL_STAT_PIP_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_SPEx_CTRL_STAT_PIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPEx_CTRL_STAT_PDIR (RW) */
#define RBA_REG_GTM_SPEx_CTRL_STAT_PDIR_POS                                RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_SPEx_CTRL_STAT_PDIR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_CTRL_STAT_NIP (RW) */
#define RBA_REG_GTM_SPEx_CTRL_STAT_NIP_POS                                 RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_SPEx_CTRL_STAT_NIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPEx_CTRL_STAT_FSOL (RW) */
#define RBA_REG_GTM_SPEx_CTRL_STAT_FSOL_POS                                RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_SPEx_CTRL_STAT_FSOL_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_SPEx_PAT_IP0_VAL (RW) */
#define RBA_REG_GTM_SPEx_PAT_IP0_VAL_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPEx_PAT_IP0_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_PAT_IP0_PAT (RW) */
#define RBA_REG_GTM_SPEx_PAT_IP0_PAT_POS                                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPEx_PAT_IP0_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPEx_PAT_IP1_VAL (RW) */
#define RBA_REG_GTM_SPEx_PAT_IP1_VAL_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPEx_PAT_IP1_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_PAT_IP1_PAT (RW) */
#define RBA_REG_GTM_SPEx_PAT_IP1_PAT_POS                                   RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_SPEx_PAT_IP1_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPEx_PAT_IP2_VAL (RW) */
#define RBA_REG_GTM_SPEx_PAT_IP2_VAL_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_SPEx_PAT_IP2_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_PAT_IP2_PAT (RW) */
#define RBA_REG_GTM_SPEx_PAT_IP2_PAT_POS                                   RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_SPEx_PAT_IP2_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPEx_PAT_IP3_VAL (RW) */
#define RBA_REG_GTM_SPEx_PAT_IP3_VAL_POS                                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_SPEx_PAT_IP3_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_PAT_IP3_PAT (RW) */
#define RBA_REG_GTM_SPEx_PAT_IP3_PAT_POS                                   RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_SPEx_PAT_IP3_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPEx_PAT_IP4_VAL (RW) */
#define RBA_REG_GTM_SPEx_PAT_IP4_VAL_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_SPEx_PAT_IP4_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_PAT_IP4_PAT (RW) */
#define RBA_REG_GTM_SPEx_PAT_IP4_PAT_POS                                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_SPEx_PAT_IP4_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPEx_PAT_IP5_VAL (RW) */
#define RBA_REG_GTM_SPEx_PAT_IP5_VAL_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_SPEx_PAT_IP5_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_PAT_IP5_PAT (RW) */
#define RBA_REG_GTM_SPEx_PAT_IP5_PAT_POS                                   RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_SPEx_PAT_IP5_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPEx_PAT_IP6_VAL (RW) */
#define RBA_REG_GTM_SPEx_PAT_IP6_VAL_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_SPEx_PAT_IP6_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_PAT_IP6_PAT (RW) */
#define RBA_REG_GTM_SPEx_PAT_IP6_PAT_POS                                   RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_SPEx_PAT_IP6_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPEx_PAT_IP7_VAL (RW) */
#define RBA_REG_GTM_SPEx_PAT_IP7_VAL_POS                                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_SPEx_PAT_IP7_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_PAT_IP7_PAT (RW) */
#define RBA_REG_GTM_SPEx_PAT_IP7_PAT_POS                                   RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_SPEx_PAT_IP7_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPEx_OUT_PATx_SPE_OUT_PAT (RW) */
#define RBA_REG_GTM_SPEx_OUT_PATx_SPE_OUT_PAT_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPEx_OUT_PATx_SPE_OUT_PAT_LEN                          RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPEx_OUT_CTRL_SPE_OUT_CTRL (RW) */
#define RBA_REG_GTM_SPEx_OUT_CTRL_SPE_OUT_CTRL_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPEx_OUT_CTRL_SPE_OUT_CTRL_LEN                         RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPEx_IRQ_NOTIFY_SPE_NIPD (RW) */
#define RBA_REG_GTM_SPEx_IRQ_NOTIFY_SPE_NIPD_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPEx_IRQ_NOTIFY_SPE_NIPD_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_IRQ_NOTIFY_SPE_DCHG (RW) */
#define RBA_REG_GTM_SPEx_IRQ_NOTIFY_SPE_DCHG_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPEx_IRQ_NOTIFY_SPE_DCHG_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_IRQ_NOTIFY_SPE_PERR (RW) */
#define RBA_REG_GTM_SPEx_IRQ_NOTIFY_SPE_PERR_POS                           RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPEx_IRQ_NOTIFY_SPE_PERR_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_IRQ_NOTIFY_SPE_BIS (RW) */
#define RBA_REG_GTM_SPEx_IRQ_NOTIFY_SPE_BIS_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPEx_IRQ_NOTIFY_SPE_BIS_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_IRQ_NOTIFY_SPE_RCMP (RW) */
#define RBA_REG_GTM_SPEx_IRQ_NOTIFY_SPE_RCMP_POS                           RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPEx_IRQ_NOTIFY_SPE_RCMP_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_IRQ_EN_SPE_NIPD_IRQ_EN (RW) */
#define RBA_REG_GTM_SPEx_IRQ_EN_SPE_NIPD_IRQ_EN_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPEx_IRQ_EN_SPE_NIPD_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_IRQ_EN_SPE_DCHG_IRQ_EN (RW) */
#define RBA_REG_GTM_SPEx_IRQ_EN_SPE_DCHG_IRQ_EN_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPEx_IRQ_EN_SPE_DCHG_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_IRQ_EN_SPE_PERR_IRQ_EN (RW) */
#define RBA_REG_GTM_SPEx_IRQ_EN_SPE_PERR_IRQ_EN_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPEx_IRQ_EN_SPE_PERR_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_IRQ_EN_SPE_BIS_IRQ_EN (RW) */
#define RBA_REG_GTM_SPEx_IRQ_EN_SPE_BIS_IRQ_EN_POS                         RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPEx_IRQ_EN_SPE_BIS_IRQ_EN_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_IRQ_EN_SPE_RCMP_IRQ_EN (RW) */
#define RBA_REG_GTM_SPEx_IRQ_EN_SPE_RCMP_IRQ_EN_POS                        RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPEx_IRQ_EN_SPE_RCMP_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_IRQ_FORCINT_TRG_SPE_NIPD (RW) */
#define RBA_REG_GTM_SPEx_IRQ_FORCINT_TRG_SPE_NIPD_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPEx_IRQ_FORCINT_TRG_SPE_NIPD_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_IRQ_FORCINT_TRG_SPE_DCHG (RW) */
#define RBA_REG_GTM_SPEx_IRQ_FORCINT_TRG_SPE_DCHG_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPEx_IRQ_FORCINT_TRG_SPE_DCHG_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_IRQ_FORCINT_TRG_SPE_PERR (RW) */
#define RBA_REG_GTM_SPEx_IRQ_FORCINT_TRG_SPE_PERR_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPEx_IRQ_FORCINT_TRG_SPE_PERR_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_IRQ_FORCINT_TRG_SPE_BIS (RW) */
#define RBA_REG_GTM_SPEx_IRQ_FORCINT_TRG_SPE_BIS_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPEx_IRQ_FORCINT_TRG_SPE_BIS_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_IRQ_FORCINT_TRG_SPE_RCMP (RW) */
#define RBA_REG_GTM_SPEx_IRQ_FORCINT_TRG_SPE_RCMP_POS                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPEx_IRQ_FORCINT_TRG_SPE_RCMP_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_IRQ_MODE_IRQ_MODE (RW) */
#define RBA_REG_GTM_SPEx_IRQ_MODE_IRQ_MODE_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPEx_IRQ_MODE_IRQ_MODE_LEN                             RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_SPEx_EIRQ_EN_SPE_NIPD_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPEx_EIRQ_EN_SPE_NIPD_EIRQ_EN_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPEx_EIRQ_EN_SPE_NIPD_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_EIRQ_EN_SPE_DCHG_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPEx_EIRQ_EN_SPE_DCHG_EIRQ_EN_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPEx_EIRQ_EN_SPE_DCHG_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_EIRQ_EN_SPE_PERR_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPEx_EIRQ_EN_SPE_PERR_EIRQ_EN_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPEx_EIRQ_EN_SPE_PERR_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_EIRQ_EN_SPE_BIS_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPEx_EIRQ_EN_SPE_BIS_EIRQ_EN_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPEx_EIRQ_EN_SPE_BIS_EIRQ_EN_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_EIRQ_EN_SPE_RCMP_EIRQ_EN (RW) */
#define RBA_REG_GTM_SPEx_EIRQ_EN_SPE_RCMP_EIRQ_EN_POS                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPEx_EIRQ_EN_SPE_RCMP_EIRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPEx_REV_CNT_REV_CNT (RW) */
#define RBA_REG_GTM_SPEx_REV_CNT_REV_CNT_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPEx_REV_CNT_REV_CNT_LEN                               RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_SPEx_REV_CMP_REV_CMP (RW) */
#define RBA_REG_GTM_SPEx_REV_CMP_REV_CMP_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPEx_REV_CMP_REV_CMP_LEN                               RBA_REG_GTM_UL(24)

/* backward compatibility part ends here */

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
