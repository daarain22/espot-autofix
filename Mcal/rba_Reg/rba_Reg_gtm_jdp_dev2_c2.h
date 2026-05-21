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

#ifndef RBA_GTM_JDP_DEV2_C2_H
#define RBA_GTM_JDP_DEV2_C2_H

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
} rba_Reg_GTM_Cmu_Clk_tst;

typedef struct
{
    volatile uint32 ADDR;
    volatile uint32 DEST;
} rba_Reg_GTM_Brc_Src_tst;

typedef struct
{
    volatile uint32 GPR0;                                            //[0xFFD01000]
    volatile uint32 GPR1;                                            //[0xFFD01004]
    volatile uint32 CNT;                                             //[0xFFD01008]
    volatile uint32 ECNT;                                            //[0xFFD0100C]
    volatile uint32 CNTS;                                            //[0xFFD01010]
    volatile uint32 TDUC;                                            //[0xFFD01014]
    volatile uint32 TDUV;                                            //[0xFFD01018]
    volatile uint32 FLT_RE;                                          //[0xFFD0101C]
    volatile uint32 FLT_FE;                                          //[0xFFD01020]
    volatile uint32 CTRL;                                            //[0xFFD01024]
    volatile uint32 ECTRL;                                           //[0xFFD01028]
    volatile uint32 IRQ_NOTIFY;                                      //[0xFFD0102C]
    volatile uint32 IRQ_EN;                                          //[0xFFD01030]
    volatile uint32 IRQ_FORCINT;                                     //[0xFFD01034]
    volatile uint32 IRQ_MODE;                                        //[0xFFD01038]
    volatile uint32 EIRQ_EN;                                         //[0xFFD0103C]
    volatile uint32 RESERVED0[16];                                   //[0xFFD01040...0xFFD0107F]
} rba_Reg_GTM_Tim_Channel_tst;

typedef struct
{
    volatile uint32 RESERVED0[30];                                   //[0xFFD01000...0xFFD01077]
    volatile uint32 IN_SRC;                                          //[0xFFD01078]
    volatile uint32 RST;                                             //[0xFFD0107C]
    volatile uint32 RESERVED1[480];                                  //[0xFFD01080...0xFFD017FF]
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
    volatile uint32 ARU_RD[8];
    volatile uint32 STR_CFG[8];
} rba_Reg_GTM_F2a_Ch_tst;

typedef struct
{
    rba_Reg_GTM_F2a_Ch_tst         CH;
    volatile uint32 ENABLE;
    volatile uint32 RESERVED[2031];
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
    volatile uint32 RESERVED1[1984];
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
    volatile uint32                      RESERVED1[640];             //[0xFFD18600...0xFFD18FFF]
    volatile uint32                      MEM[1024];                  //[0xFFD19000]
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
    volatile uint32 RESERVED0[6];                                    //0xFFD30028...0xFFD3003F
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
    volatile uint32 RESERVED1[17];                                   //0xFFD30030...0xFFD30073
    volatile uint32 CTRL;                                            //0xFFD30074
    volatile uint32 RST;                                             //0xFFD30078
    volatile uint32 ERR;                                             //0xFFD3007C
    volatile uint32 RESERVED2[992];                                  //0xFFD30080...0xFFD30FFF
} rba_Reg_GTM_McsGc_tst;

/* Multiplicity of MCS resources depends on device type and implementation by semic. supplier.
   So, these values will be defined by GTM BSW configuration.
   These values acc. to reference model spec. */

#define GTM_MCSRAM_GAP  7931        /* length of gap between MCS[n]-register area to MCS[n]-RAM area */
#define GTM_MCSRAM_LEN  1536    /* length of whole MCS RAM in longs; depends on host variant */
#define GTM_MCS_GAP     6656   /* length of gap between MCS[n]-RAM area to MCS[n+1] */

typedef union
{
    rba_Reg_GTM_Mcs_Channel_tst    CH[32];
    rba_Reg_GTM_McsGc_tst          GC;
} rba_Reg_GTM_Mcs_tun;

typedef struct
{
    volatile uint32 INLCON;
    volatile uint32 INHCON;
} rba_Reg_GTM_Msc_InputReg_tst;

typedef struct
{
    volatile uint32 CON[4];
} rba_Reg_GTM_Msc_SetReg_tst;

typedef struct
{
    volatile uint32 MEM[4096];
    volatile uint32 RESERVED[4096];
} rba_Reg_GTM_Mcs_Mem_tst;

/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 REV;                                             //[0xFFD00000] : GTM Revision Register
    volatile uint32 RST;                                             //[0xFFD00004] : GTM Reset Register
    volatile uint32 CTRL;                                            //[0xFFD00008] : GTM Control Register
    volatile uint32 AEI_ADDR_XPT;                                    //[0xFFD0000C] : GTM AEI Address Pointer Register
    volatile uint32 IRQ_NOTIFY;                                      //[0xFFD00010] : GTM Interrupt Request Notification Register
    volatile uint32 IRQ_EN;                                          //[0xFFD00014] : GTM Interrupt Request Enable Register
    volatile uint32 IRQ_FORCINT;                                     //[0xFFD00018] : GTM Force Interrupt Request Register
    volatile uint32 IRQ_MODE;                                        //[0xFFD0001C] : GTM Interrupt Request Mode Register
    volatile uint32 EIRQ_EN;                                         //[0xFFD00020] : GTM Error Interrupt Request Enable register
    volatile uint32 RESERVED0[3];                                    //[0xFFD00024...0xFFD0002F] : reserved space
    volatile uint32 BRIDGE_MODE;                                     //[0xFFD00030] : GTM Bridge Mode Register
    volatile uint32 BRIDGE_PTR1;                                     //[0xFFD00034] : GTM Bridge Pointer 1 Register
    volatile uint32 BRIDGE_PTR2;                                     //[0xFFD00038] : GTM Bridge Pointer 2 Register
    volatile uint32 RESERVED1[1];                                    //[0xFFD0003C...0xFFD0003F] : reserved space
    volatile uint32 TIMx_AUX_IN_SRC[3];                              //[0xFFD00040...0xFFD00048] : GTM TIM0 Auxiliary Input Source register
    volatile uint32 RESERVED2[29];                                   //[0xFFD0004C...0xFFD000BF] : reserved space
    volatile uint32 MCR;                                             //[0xFFD000C0] : GTM Module Configuration Register
    volatile uint32 RESERVED3a[1];                                   //[0xFFD000C4...0xFFD000C7] : reserved space
    volatile uint32 INTCLR;                                          //[0xFFD000C8] : GTM Interrupts Clear Register
    volatile uint32 AEICR;                                           //[0xFFD000CC] : GTM AEI Control Register
    volatile uint32 RESERVED3b[12];                                  // [0xFFD000D0...0xFFD000FF] : reserved space
    volatile uint32 TBU_CHEN;                                        // [0xFFD00100] : TBU Global Channel Enable Register
    volatile uint32 TBU_CH0_CTRL;                                    // [0xFFD00104] : TBU Channel 0 Control Register
    volatile uint32 TBU_CH0_BASE;                                    // [0xFFD00108] : TBU Channel 0 Base Register
    volatile uint32 TBU_CH1_CTRL;                                    // [0xFFD0010C] : TBU Channel 1 Control Register
    volatile uint32 TBU_CH1_BASE;                                    // [0xFFD00110] : TBU Channel 1 Base Register
    volatile uint32 TBU_CH2_CTRL;                                    // [0xFFD00114] : TBU Channel 2 Control Register
    volatile uint32 TBU_CH2_BASE;                                    // [0xFFD00118] : TBU Channel 2 Base Register
    volatile uint32 RESERVED4[25];                                   // [0xFFD0011C...0xFFD0017F] : reserved space
    volatile uint32 MON_STATUS;                                      // [0xFFD00180] : Monitor Status Register
    volatile uint32 MON_ACTIVITY_0;                                  // [0xFFD00184] : Monitor Activity Register 0
    volatile uint32 RESERVED5[30];                                   // [0xFFD00188...0xFFD001FF] : reserved space
    volatile uint32 CMP_EN;                                          // [0xFFD00200] : CMP Comparator Enable Register
    volatile uint32 CMP_IRQ_NOTIFY;                                  // [0xFFD00204] : CMP Event Notification Register
    volatile uint32 CMP_IRQ_EN;                                      // [0xFFD00208] : CMP Interrupt Enable Register
    volatile uint32 CMP_IRQ_FORCINT;                                 // [0xFFD0020C] : CMP Interrupt Force Register
    volatile uint32 CMP_IRQ_MODE;                                    // [0xFFD00210] : CMP IRQ Mode Configuration Register
    volatile uint32 CMP_EIRQ_EN;                                     // [0xFFD00214] : IRQ mode configuration register
    volatile uint32 RESERVED6[26];                                   // [0xFFD00218...0xFFD0027F] : reserved space
    volatile uint32 ARU_ACCESS;                                      // [0xFFD00280] : ARU Access Register
    volatile uint32 ARU_DATA_H;                                      // [0xFFD00284] : ARU Access Register Upper Data Word
    volatile uint32 ARU_DATA_L;                                      // [0xFFD00288] : ARU Access Register Lower Data Word
    volatile uint32 ARU_DBG_ACCESS0;                                 // [0xFFD0028C] : Debug Access Channel 0
    volatile uint32 ARU_DBG_DATA0_H;                                 // [0xFFD00290] : Debug Access 0 Transfer Register Upper Data Word
    volatile uint32 ARU_DBG_DATA0_L;                                 // [0xFFD00294] : Debug Access 0 Transfer Register Lower Data Word
    volatile uint32 ARU_DBG_ACCESS1;                                 // [0xFFD00298] : Debug Access Channel 0
    volatile uint32 ARU_DBG_DATA1_H;                                 // [0xFFD0029C] : Debug Access 1 Transfer Register Upper Data Word
    volatile uint32 ARU_DBG_DATA1_L;                                 // [0xFFD002A0] : Debug Access 1 Transfer Register Lower Data Word
    volatile uint32 ARU_IRQ_NOTIFY;                                  // [0xFFD002A4] : ARU Interrupt Notification Register
    volatile uint32 ARU_IRQ_EN;                                      // [0xFFD002A8] : ARU Interrupt Enable Register
    volatile uint32 ARU_IRQ_FORCINT;                                 // [0xFFD002AC] : ARU_NEW_DATA_IRQ Forcing Interrupt Register
    volatile uint32 ARU_IRQ_MODE;                                    // [0xFFD002B0] : IRQ Mode Configuration Register
    volatile uint32 RESERVED7[19];                                   // [0xFFD002B4...0xFFD002FF] : reserved space
    rba_Reg_GTM_Cmu_Clk_tst        CMU;
    volatile uint32 RESERVED8[46];                                   // [0xFFD00348...0xFFD003FF] : reserved space
    rba_Reg_GTM_Brc_Src_tst        BRC_SRC[12];
    volatile uint32 BRC_IRQ_NOTIFY;                                  // [0xFFD00460] : BRC Interrupt Notification Register
    volatile uint32 BRC_IRQ_EN;                                      // [0xFFD00464] : BRC Interrupt Enable Register
    volatile uint32 BRC_IRQ_FORCINT;                                 // [0xFFD00468] : BRC_DEST_ERR Forcing Interrupt Register
    volatile uint32 BRC_IRQ_MODE;                                    // [0xFFD0046C] : BRC IRQ Mode Configuration Register
    volatile uint32 BRC_RST;                                         // [0xFFD00470] : BRC Software Reset Register
    volatile uint32 BRC_EIRQ_EN;                                     // [0xFFD00474] : S/w Reset Register
    volatile uint32 RESERVED9[98];                                   // [0xFFD00478...0xFFD005FF] : reserved space
    volatile uint32 ICM_IRQG_0;                                      // [0xFFD00600] : GTM Infrastructure Interrupt Group
    volatile uint32 ICM_IRQG_1;                                      // [0xFFD00604] : GTM DPLL Interrupt Group
    volatile uint32 ICM_IRQG_2;                                      // [0xFFD00608] : TIM Interrupt Group 0
    volatile uint32 RESERVED10[1];                                   // [0xFFD0060C...0xFFD0060F] : reserved space
    volatile uint32 ICM_IRQG_4;                                      // [0xFFD00610] : MCS Interrupt Group 0
    volatile uint32 RESERVED11[1];                                   // [0xFFD00614] : reserved space
    volatile uint32 ICM_IRQG_6;                                      // [0xFFD00618] : TOM Interrupt Group 0
    volatile uint32 RESERVED12[2];                                   // [0xFFD0061C...0xFFD00623] : reserved space
    volatile uint32 ICM_IRQG_9;                                      // [0xFFD00624] : ATOM Interrupt Group 0
    volatile uint32 RESERVED13[2];                                   // [0xFFD00628...0xFFD0062F] : ATOM Interrupt Group 0
    volatile uint32 ICM_IRQG_MEI;                                    // [0xFFD00630] : ICM interrupt Group Register
    volatile uint32 ICM_IRQG_CEI0;                                   // [0xFFD00634] : ICM interrupt Group Register
    volatile uint32 ICM_IRQG_CEI1;                                   // [0xFFD00638] : ICM interrupt Group Register
    volatile uint32 RESERVED14[1];                                   //[0xFFD0063C...0xFFD0063F] : reserved space
    volatile uint32 ICM_IRQG_CEI3;                                   // [0xFFD00640] : ICM interrupt Group Register
    volatile uint32 ICM_IRQG_CEI4;                                   // [0xFFD00644] : ICM interrupt Group Register
    volatile uint32 RESERVED15[110];                                 // [0xFFD00644...0xFFD007FF] : reserved space
    volatile uint32 SPE0_CTRL_STAT;                                  // [0xFFD00800] : SPE0 Control Status Register
    volatile uint32 SPE0_PAT;                                        // [0xFFD00804] : SPE0 Input Pattern Definition Register
    volatile uint32 SPE0_OUT_PAT[8];                                 // [0xFFD00808] : SPE0 Output Definition Register r0
    volatile uint32 SPE0_OUT_CTRL;                                   // [0xFFD00828] : SPE0 Output Control Register
    volatile uint32 SPE0_IRQ_NOTIFY;                                 // [0xFFD0082C] : SPE0 Interrupt Notification Register
    volatile uint32 SPE0_IRQ_EN;                                     // [0xFFD00830] : SPE0 Interrupt Enable Register
    volatile uint32 SPE0_IRQ_FORCINT;                                // [0xFFD00834] : SPE0 Interrupt Generation by Software
    volatile uint32 SPE0_IRQ_MODE;                                   // [0xFFD00838] : SPE0 IRQ Mode Configuration Register
    volatile uint32 SPE0_EIRQ_EN;                                    // [0xFFD0083C] : SPE0 Interrupt enable register
    volatile uint32 SPE0_REV_CNT;                                    // [0xFFD00840] : SPE0 Interrupt enable register
    volatile uint32 SPE0_REV_CMP;                                    // [0xFFD00844] : SPE0 Interrupt enable register
    volatile uint32 RESERVED16[14];                                  // [0xFFD00848...0xFFD0087F]
    volatile uint32 SPE1_CTRL_STAT;                                  // [0xFFD00880] : SPE0 Control Status Register
    volatile uint32 SPE1_PAT;                                        // [0xFFD00884] : SPE0 Input Pattern Definition Register
    volatile uint32 SPE1_OUT_PAT[8];                                 // [0xFFD00888...0xFFD008A7] : SPE0 Output Definition Register r0
    volatile uint32 SPE1_OUT_CTRL;                                   // [0xFFD008A8] : SPE0 Output Control Register
    volatile uint32 SPE1_IRQ_NOTIFY;                                 // [0xFFD008AC] : SPE0 Interrupt Notification Register
    volatile uint32 SPE1_IRQ_EN;                                     // [0xFFD008B0] : SPE0 Interrupt Enable Register
    volatile uint32 SPE1_IRQ_FORCINT;                                // [0xFFD008B4] : SPE0 Interrupt Generation by Software
    volatile uint32 SPE1_IRQ_MODE;                                   // [0xFFD008B8] : SPE0 IRQ Mode Configuration Register
    volatile uint32 SPE1_EIRQ_EN;                                    // [0xFFD008BC] : SPE0 Interrupt enable register
    volatile uint32 SPE1_REV_CNT;                                    // [0xFFD008C0] : SPE0 Interrupt enable register
    volatile uint32 SPE1_REV_CMP;                                    // [0xFFD008C4] : SPE0 Interrupt enable register
    volatile uint32 RESERVED17a[398];                                // [0xFFD008C8...0xFFD00EFF] : reserved space
    volatile uint32 MAP_CTRL;                                        // [0xFFD00F00] : Map Control Register
    volatile uint32 RESERVED17b[15];                                 // [0xFFD00F04...0xFFD00F3F] Reserved Space
    volatile uint32 MCFG_CTRL;                                       // [0xFFD00F40] Memory Layout Configuration
    volatile uint32 RESERVED17c[47];                                 // [0xFFD00F44...0xFFD00FFF] : Reserved Space
    rba_Reg_GTM_Tim_tun            TIM[3];
    volatile uint32 RESERVED18a[5632];                               // [0xFFD02800...0xFFD07FFF] Reserved space
    rba_Reg_GTM_Tom_tun            TOM[2];
    volatile uint32  RESERVED18b[4096];                              // [0xFFD09000...0xFFD0CFFF]
    rba_Reg_GTM_Atom_tun           ATOM[4];
    volatile uint32  RESERVED19[9216];                               // [0xFFD0F000...0xFFD17FFF]
    rba_Reg_GTM_F2aAfdFifo_tun     F2A_AFD_FIFO[1];
    volatile uint32 RESERVED21[14336];                               // [0xFFD1A000...0xFFD27FFF] : reserved space
    volatile uint32 DPLL_CTRL[5];                                    // [0xFFD28000...0xFFD28013] : DPLL Control Register 0
    volatile uint32 RESERVED21a[1];                                  // [0xFFD28014]
    volatile uint32 DPLL_ACT_STA;                                    // [0xFFD28018] : DPLL ACTION Status Register With Shadow Register
    volatile uint32 DPLL_OSW;                                        // [0xFFD2801C] : DPLL Offset And Switch Old/New Address Register
    volatile uint32 DPLL_AOSV_2;                                     // [0xFFD28020] : DPLL Address Offset Register For APT In RAM Region 2
    volatile uint32 DPLL_APT;                                        // [0xFFD28024] : DPLL Actual RAM Pointer to RAM Regions 2a, b and d
    volatile uint32 DPLL_APS;                                        // [0xFFD28028] : DPLL Actual RAM Pointer to RAM Regions 1c1, 1c2 and 1c4
    volatile uint32 DPLL_APT_2C;                                     // [0xFFD2802C] : DPLL Actual RAM Pointer to RAM Region 2c
    volatile uint32 DPLL_APS_1C3;                                    // [0xFFD28030] : DPLL Actual RAM Pointer to RAM Region 1c3
    volatile uint32 DPLL_NUTC;                                       // [0xFFD28034] : DPLL Number of Recent TRIGGER Events Used for Calculations
    volatile uint32 DPLL_NUSC;                                       // [0xFFD28038] : DPLL Number of Recent STATE Events Used for Calculations
    volatile uint32 DPLL_NTI_CNT;                                    // [0xFFD2803C] : DPLL Number of Active TRIGGER Events to Interrupt
    volatile uint32 DPLL_IRQ_NOTIFY;                                 // [0xFFD28040] : DPLL Interrupt Notification Register
    volatile uint32 DPLL_IRQ_EN;                                     // [0xFFD28044] : DPLL Interrupt Enable Register
    volatile uint32 DPLL_IRQ_FORCINT;                                // [0xFFD28048] : DPLL Interrupt Force Register
    volatile uint32 DPLL_IRQ_MODE;                                   // [0xFFD2804C] : DPLL Interrupt Mode Register
    volatile uint32 DPLL_EIRQ_EN;                                    // [0xFFD28050]
    volatile uint32 RESERVED22[23];                                  // [0xFFD28054...0xFFD280AF]
    volatile uint32 DPLL_INC_CNT1;                                   // [0xFFD280B0] : DPLL Counter for Pulses for TBU_TS1 to be sent in Automatic End Mode
    volatile uint32 DPLL_INC_CNT2;                                   // [0xFFD280B4] : DPLL Counter for Pulses for TBU_TS2 to be sent in Automatic End Mode when SMC=RMO=1
    volatile uint32 DPLL_APT_SYNC;                                   // [0xFFD280B8] : DPLL Old RAM Pointer and Offset Value for TRIGGER
    volatile uint32 DPLL_APS_SYNC;                                   // [0xFFD280BC] : DPLL Old RAM Pointer and Offset Value for STATE
    volatile uint32 TBU_TS0_T;                                       // [0xFFD280C0] : DPLL TBU_TS0 Value at last TRIGGER Event
    volatile uint32 TBU_TS0_S;                                       // [0xFFD280C4] : DPLL TBU_TS0 Value at last STATE Event
    volatile uint32 ADD_IN_LD1;                                      // [0xFFD280C8] : DPLL Direct Load Input Value for SUB_INC1
    volatile uint32 ADD_IN_LD2;                                      // [0xFFD280CC] : DPLL Direct Load Input Value for SUB_INC1
    volatile uint32 RESERVED22a[11];                                 // [0xFFD280D0...0xFFD280FB] : reserved space
    volatile uint32 DPLL_STATUS;                                     // [0xFFD280FC]
    volatile uint32 DPLL_ID_PMTR[24];                                // [0xFFD28100...0xFFD2817C] DPLL ID Information For Input Signal PMTR 0 Register
    volatile uint32 RESERVED23[32];                                  // [0xFFD28180...0xFFD281DF]
    volatile uint32 DPLL_CTRL_0_SHADOW_TRIGGER;                      //[0xFFD281E0]
    volatile uint32 DPLL_CTRL_0_SHADOW_STATE;                        //[0xFFD281E4]
    volatile uint32 DPLL_CTRL_1_SHADOW_TRIGGER;                      //[0xFFD281E8]
    volatile uint32 DPLL_CTRL_1_SHADOW_STATE;                        //[0xFFD281EC]
    volatile uint32 RESERVED24[3];                                   // [0x000281F0...0x000281FB]
    volatile uint32 DPLL_RAM_INI;                                    // [0xFFD281FC] : DPLL RAM Initatlisation Register
    volatile uint32 DPLL_RR1A[128];                                  // [0xFFD28200...0xFFD283FC] : DPLL RAM A
      /* DPLL_RR1B:  DPLL RAM B */
    volatile uint32 DPLL_TS_T;                                       // (0xFFD28400 + 0x00000); &DPLL_RR1B = 0xFFD28400
    volatile uint32 DPLL_TS_T_OLD;                                   // (0xFFD28400 + 0x00004)
    volatile uint32 DPLL_FTV_T;                                      // (0xFFD28400 + 0x00008)
    volatile uint32 Res_NMB_T_TAR;                                   // (0xFFD28400 + 0x0000C)
    volatile uint32 DPLL_TS_S;                                       // (0xFFD28400 + 0x00010)
    volatile uint32 DPLL_TS_S_OLD;                                   // (0xFFD28400 + 0x00014)
    volatile uint32 DPLL_FTV_S;                                      // (0xFFD28400 + 0x00018)
    volatile uint32 Res_NMB_S_TAR;                                   // (0xFFD28400 + 0x0001C)
    volatile uint32 DPLL_THMI;                                       // (0xFFD28400 + 0x00020)
    volatile uint32 DPLL_THMA;                                       // (0xFFD28400 + 0x00024)
    volatile uint32 DPLL_THVAL;                                      // (0xFFD28400 + 0x00028)
    volatile uint32 RESERVED26[1];                                   // [0xFFD283C0...0xFFD2FFFF] : reserved space
    volatile uint32 DPLL_TOV;                                        // (0xFFD28400 + 0x00030)
    volatile uint32 DPLL_TOV_S;                                      // (0xFFD28400 + 0x00034)
    volatile uint32 DPLL_ADD_IN_CAL1;                                // (0xFFD28400 + 0x00038)
    volatile uint32 DPLL_ADD_IN_CAL2;                                // (0xFFD28400 + 0x0003C)
    volatile uint32 DPLL_MPVAL1;                                     // (0xFFD28400 + 0x00040)
    volatile uint32 DPLL_MPVAL2;                                     // (0xFFD28400 + 0x00044)
    volatile uint32 DPLL_NMB_T_TAR;                                  //[0xFFD28448] : Target number of Trigger pulses
    volatile uint32 DPLL_NMB_T_TAR_OLD;                              //[0xFFD2844C] : Target number of Trigger pulses
    volatile uint32 DPLL_NMB_S_TAR;                                  //[0xFFD28450] : Target number of State pulses
    volatile uint32 DPLL_NMB_S_TAR_OLD;                              //[0xFFD28454] : Target number of State pulses
    volatile uint32 RESERVED27[2];                                   // (0xFFD28400 + 0x00048...0x0005C)
    volatile uint32 DPLL_RCDT_TX;                                    // (0xFFD28400 + 0x00060)
    volatile uint32 DPLL_RCDT_SX;                                    // (0xFFD28400 + 0x00064)
    volatile uint32 DPLL_RCDT_TX_NOM;                                // (0xFFD28400 + 0x00068)
    volatile uint32 DPLL_RCDT_SX_NOM;                                // (0xFFD28400 + 0x0006C)
    volatile uint32 DPLL_RDT_T_ACTUAL;                               // (0xFFD28400 + 0x00070)
    volatile uint32 DPLL_RDT_S_ACTUAL;                               // (0xFFD28400 + 0x00074)
    volatile uint32 DPLL_DT_T_ACTUAL;                                // (0xFFD28400 + 0x00078)
    volatile uint32 DPLL_DT_S_ACTUAL;                                // (0xFFD28400 + 0x0007C)
    volatile uint32 DPLL_EDT_T;                                      // (0xFFD28400 + 0x00080)
    volatile uint32 DPLL_MEDT_T;                                     // (0xFFD28400 + 0x00084)
    volatile uint32 DPLL_EDT_S;                                      // (0xFFD28400 + 0x00088)
    volatile uint32 DPLL_MEDT_S;                                     // (0xFFD28400 + 0x0008C)
    volatile uint32 DPLL_CDT_TX;                                     // (0xFFD28400 + 0x00090)
    volatile uint32 DPLL_CDT_SX;                                     // (0xFFD28400 + 0x00094)
    volatile uint32 DPLL_CDT_TX_NOM;                                 // (0xFFD28400 + 0x00098)
    volatile uint32 DPLL_CDT_SX_NOM;                                 // (0xFFD28400 + 0x0009C)
    volatile uint32 DPLL_TLR;                                        // (0xFFD28400 + 0x000A0)
    volatile uint32 DPLL_SLR;                                        // (0xFFD28400 + 0x000A4)
    volatile uint32 RESERVED28[22];                                  // (0xFFD28400 + 0x000A8...0x000FC)
    volatile uint32 DPLL_PDT_T[24];                                  // (0xFFD28400 + 0x00100...0x0015C)
    volatile uint32 DPLL_PDT_S[24];                                  // (0xFFD28400 + 0x00160...0x001BC)
    volatile uint32 DPLL_MLS1;                                       // (0xFFD28400 + 0x001C0)
    volatile uint32 DPLL_MLS2;                                       // (0xFFD28400 + 0x001C4)
    volatile uint32 DPLL_CNT_NUM_1;                                  // (0xFFD28400 + 0x001C8)
    volatile uint32 DPLL_CNT_NUM_2;                                  // (0xFFD28400 + 0x001CC)
    volatile uint32 DPLL_PVT;                                        // (0xFFD28400 + 0x001D0)
    volatile uint32 RESERVED29[3];                                   // (0xFFD28400 + 0x001D4...0x001DC)
    volatile uint32 DPLL_PSTC;                                       // (0xFFD28400 + 0x001E0)
    volatile uint32 DPLL_PSSC;                                       // (0xFFD28400 + 0x001E4)
    volatile uint32 DPLL_PSTM;                                       // (0xFFD28400 + 0x001E8)
    volatile uint32 DPLL_PSTM_OLD;                                   // (0xFFD28400 + 0x001EC)
    volatile uint32 DPLL_PSSM;                                       // (0xFFD28400 + 0x001F0)
    volatile uint32 DPLL_PSSM_OLD;                                   // (0xFFD28400 + 0x001F4)
    volatile uint32 DPLL_NMB_T;                                      // (0xFFD28400 + 0x001F8)
    volatile uint32 DPLL_NMB_S;                                      // (0xFFD28400 + 0x001FC)
    /* RR1C */
    volatile uint32 DPLL_RR1C[128];                                  // 0xFFD28600
    volatile uint32 DPLL_RR1C_part2[128];                            // 0xFFD28800
    volatile uint32 RESERVED30[256];
    volatile uint32 DPLL_TSA[24];                                    //[0xFFD28E00...0xFFD28E5C] : DPLL Calculated Time Stamp ACTION n Register, n[0:31]
    volatile uint32 RESERVED31[8];                                   //[0xFFD28E60...0xFFD28E7F] : reserved space
    volatile uint32 DPLL_PSAC[24];                                   //[0xFFD28E80...0xFFD28EDC] : DPLL Calculated Position Value ACTION n Register, n[0:31]
    volatile uint32 RESERVED32[8];                                   //[0xFFD28EE0...0xFFD28EFF] : reserved space
    volatile uint32 DPLL_ACB[8];                                     //[0xFFD28F00...0xFFD28F18] : DPLL ACTION Control Bits i Register, i=0:7
    volatile uint32 RESERVED33[3128];                                // 0xFFD28F20...0xFFD2BFFC
    /* RR2 */
    volatile uint32 DPLL_RR2[2048];                                  // 0xFFD2C000...0xFFD2DFFC
    volatile uint32 RESERVED34[2048];                                // 0xFFD2E000...0xFFD2FFFC
    rba_Reg_GTM_Mcs_tun            MCS[3];
    volatile uint32 RESERVED35[5120];                                //  0xFFD33000...0xFFD38000
    rba_Reg_GTM_Mcs_Mem_tst        MCS_MEM[3];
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

/* RBA_REG_GTM_REV_STEP (RO) */
#define RBA_REG_GTM_REV_STEP_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_REV_STEP_LEN                                           RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_REV_NO (RO) */
#define RBA_REG_GTM_REV_NO_POS                                             RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_REV_NO_LEN                                             RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_REV_MINOR (RO) */
#define RBA_REG_GTM_REV_MINOR_POS                                          RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_REV_MINOR_LEN                                          RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_REV_MAJOR (RO) */
#define RBA_REG_GTM_REV_MAJOR_POS                                          RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_REV_MAJOR_LEN                                          RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_REV_DEV_CODE0 (RO) */
#define RBA_REG_GTM_REV_DEV_CODE0_POS                                      RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_REV_DEV_CODE0_LEN                                      RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_REV_DEV_CODE1 (RO) */
#define RBA_REG_GTM_REV_DEV_CODE1_POS                                      RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_REV_DEV_CODE1_LEN                                      RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_REV_DEV_CODE2 (RO) */
#define RBA_REG_GTM_REV_DEV_CODE2_POS                                      RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_REV_DEV_CODE2_LEN                                      RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_RST_RST (RW) */
#define RBA_REG_GTM_RST_RST_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_RST_RST_LEN                                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CTRL_RF_PROT (RW) */
#define RBA_REG_GTM_CTRL_RF_PROT_POS                                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CTRL_RF_PROT_LEN                                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CTRL_TO_MODE (RW) */
#define RBA_REG_GTM_CTRL_TO_MODE_POS                                       RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_CTRL_TO_MODE_LEN                                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CTRL_TO_VAL (RW) */
#define RBA_REG_GTM_CTRL_TO_VAL_POS                                        RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_CTRL_TO_VAL_LEN                                        RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_AEI_ADDR_XPT_TO_ADDR (RO) */
#define RBA_REG_GTM_AEI_ADDR_XPT_TO_ADDR_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_AEI_ADDR_XPT_TO_ADDR_LEN                               RBA_REG_GTM_UL(20)

/* RBA_REG_GTM_AEI_ADDR_XPT_TO_W1R0 (RO) */
#define RBA_REG_GTM_AEI_ADDR_XPT_TO_W1R0_POS                               RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_AEI_ADDR_XPT_TO_W1R0_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_NOTIFY_AEI_TO_XPT (W1C) */
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_TO_XPT_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_TO_XPT_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_NOTIFY_AEI_USP_ADDR (W1C) */
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_USP_ADDR_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_USP_ADDR_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_NOTIFY_AEI_IM_ADDR (W1C) */
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_IM_ADDR_POS                             RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_IM_ADDR_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_NOTIFY_AEI_USP_BE (W1C) */
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_USP_BE_POS                              RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_USP_BE_LEN                              RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_BRIDGE_MODE_BRG_MODE (RW) */
#define RBA_REG_GTM_BRIDGE_MODE_BRG_MODE_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRIDGE_MODE_BRG_MODE_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRIDGE_MODE_MSK_WR_RSP (RW) */
#define RBA_REG_GTM_BRIDGE_MODE_MSK_WR_RSP_POS                             RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_BRIDGE_MODE_MSK_WR_RSP_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRIDGE_MODE_MODE_UP_PGR (RO) */
#define RBA_REG_GTM_BRIDGE_MODE_MODE_UP_PGR_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_BRIDGE_MODE_MODE_UP_PGR_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRIDGE_MODE_BUFF_OVL (W1C) */
#define RBA_REG_GTM_BRIDGE_MODE_BUFF_OVL_POS                               RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_BRIDGE_MODE_BUFF_OVL_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRIDGE_MODE_SYNC_INPUT_REG (RO) */
#define RBA_REG_GTM_BRIDGE_MODE_SYNC_INPUT_REG_POS                         RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_BRIDGE_MODE_SYNC_INPUT_REG_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRIDGE_MODE_BRG_RST (RW) */
#define RBA_REG_GTM_BRIDGE_MODE_BRG_RST_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_BRIDGE_MODE_BRG_RST_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRIDGE_MODE_BUFF_DPT (RO) */
#define RBA_REG_GTM_BRIDGE_MODE_BUFF_DPT_POS                               RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_BRIDGE_MODE_BUFF_DPT_LEN                               RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_BRIDGE_PTR1_NEW_TRAN_PTR (RO) */
#define RBA_REG_GTM_BRIDGE_PTR1_NEW_TRAN_PTR_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRIDGE_PTR1_NEW_TRAN_PTR_LEN                           RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_BRIDGE_PTR1_FIRST_RSP_PTR (RO) */
#define RBA_REG_GTM_BRIDGE_PTR1_FIRST_RSP_PTR_POS                          RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_BRIDGE_PTR1_FIRST_RSP_PTR_LEN                          RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_BRIDGE_PTR1_TRAN_IN_PGR (RO) */
#define RBA_REG_GTM_BRIDGE_PTR1_TRAN_IN_PGR_POS                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_BRIDGE_PTR1_TRAN_IN_PGR_LEN                            RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_BRIDGE_PTR1_ABT_TRAN_PGR (RO) */
#define RBA_REG_GTM_BRIDGE_PTR1_ABT_TRAN_PGR_POS                           RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_BRIDGE_PTR1_ABT_TRAN_PGR_LEN                           RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_BRIDGE_PTR1_FBC (RO) */
#define RBA_REG_GTM_BRIDGE_PTR1_FBC_POS                                    RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_BRIDGE_PTR1_FBC_LEN                                    RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_BRIDGE_PTR1_RSP_TRAN_RDY (RO) */
#define RBA_REG_GTM_BRIDGE_PTR1_RSP_TRAN_RDY_POS                           RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_BRIDGE_PTR1_RSP_TRAN_RDY_LEN                           RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_BRIDGE_PTR2_TRAN_IN_PGR2 (RO) */
#define RBA_REG_GTM_BRIDGE_PTR2_TRAN_IN_PGR2_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRIDGE_PTR2_TRAN_IN_PGR2_LEN                           RBA_REG_GTM_UL(5)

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

/* RBA_REG_GTM_MCR_STPS (RO) */
#define RBA_REG_GTM_MCR_STPS_POS                                           RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_MCR_STPS_LEN                                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCR_AEISREN (RW) */
#define RBA_REG_GTM_MCR_AEISREN_POS                                        RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MCR_AEISREN_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCR_MDIS (RW) */
#define RBA_REG_GTM_MCR_MDIS_POS                                           RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_MCR_MDIS_LEN                                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CLR_INTCLR_PTR (WORZ) */
#define RBA_REG_GTM_CLR_INTCLR_PTR_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CLR_INTCLR_PTR_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_AEICR_AEISRST (WORZ) */
#define RBA_REG_GTM_AEICR_AEISRST_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_AEICR_AEISRST_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TBU_CHEN_ENDIS_CH0 (RW) */
#define RBA_REG_GTM_TBU_CHEN_ENDIS_CH0_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_CHEN_ENDIS_CH0_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TBU_CHEN_ENDIS_CH1 (RW) */
#define RBA_REG_GTM_TBU_CHEN_ENDIS_CH1_POS                                 RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TBU_CHEN_ENDIS_CH1_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TBU_CHEN_ENDIS_CH2 (RW) */
#define RBA_REG_GTM_TBU_CHEN_ENDIS_CH2_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TBU_CHEN_ENDIS_CH2_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TBU_CH0_CTRL_CH_CLK_SRC (rw) */
#define RBA_REG_GTM_TBU_CH0_CTRL_CH_CLK_SRC_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TBU_CH0_CTRL_CH_CLK_SRC_LEN                            RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TBU_CH0_CTRL_LOW_RES (rw) */
#define RBA_REG_GTM_TBU_CH0_CTRL_LOW_RES_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_CH0_CTRL_LOW_RES_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TBU_CH0_BASE_BASE (RW) */
#define RBA_REG_GTM_TBU_CH0_BASE_BASE_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_CH0_BASE_BASE_LEN                                  RBA_REG_GTM_UL(27)

/* RBA_REG_GTM_TBU_CH1_CTRL_CH_CLK_SRC (rw) */
#define RBA_REG_GTM_TBU_CH1_CTRL_CH_CLK_SRC_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TBU_CH1_CTRL_CH_CLK_SRC_LEN                            RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TBU_CH1_CTRL_CH_MODE (rw) */
#define RBA_REG_GTM_TBU_CH1_CTRL_CH_MODE_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_CH1_CTRL_CH_MODE_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TBU_CH1_BASE_BASE (RW) */
#define RBA_REG_GTM_TBU_CH1_BASE_BASE_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_CH1_BASE_BASE_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TBU_CH2_CTRL_CH_CLK_SRC (rw) */
#define RBA_REG_GTM_TBU_CH2_CTRL_CH_CLK_SRC_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TBU_CH2_CTRL_CH_CLK_SRC_LEN                            RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TBU_CH2_CTRL_CH_MODE (rw) */
#define RBA_REG_GTM_TBU_CH2_CTRL_CH_MODE_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_CH2_CTRL_CH_MODE_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TBU_CH2_BASE_BASE (RW) */
#define RBA_REG_GTM_TBU_CH2_BASE_BASE_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_CH2_BASE_BASE_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU0 (W1C) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU0_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU0_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU1 (W1C) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU1_POS                                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU1_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU2 (W1C) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU2_POS                                RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU3 (W1C) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU3_POS                                RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU3_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU4 (W1C) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU4_POS                                RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU4_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU5 (W1C) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU5_POS                                RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU5_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU6 (W1C) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU6_POS                                RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU6_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU7 (W1C) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU7_POS                                RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU7_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMUFX0 (W1C) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX0_POS                              RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX0_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMUFX1 (W1C) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX1_POS                              RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX1_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMUFX2 (W1C) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX2_POS                              RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX2_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMUFX3 (W1C) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX3_POS                              RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX3_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMUFX4 (W1C) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX4_POS                              RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX4_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_CMP_ERR (RO) */
#define RBA_REG_GTM_MON_STATUS_CMP_ERR_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MON_STATUS_CMP_ERR_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_MCS0_ERR (RO) */
#define RBA_REG_GTM_MON_STATUS_MCS0_ERR_POS                                RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_MON_STATUS_MCS0_ERR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_MCS1_ERR (RO) */
#define RBA_REG_GTM_MON_STATUS_MCS1_ERR_POS                                RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_MON_STATUS_MCS1_ERR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_MCS2_ERR (RO) */
#define RBA_REG_GTM_MON_STATUS_MCS2_ERR_POS                                RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_MON_STATUS_MCS2_ERR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_MCS3_ERR (RO) */
#define RBA_REG_GTM_MON_STATUS_MCS3_ERR_POS                                RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_MON_STATUS_MCS3_ERR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_MCS4_ERR (RO) */
#define RBA_REG_GTM_MON_STATUS_MCS4_ERR_POS                                RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_MON_STATUS_MCS4_ERR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_MCS5_ERR (RO) */
#define RBA_REG_GTM_MON_STATUS_MCS5_ERR_POS                                RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_MON_STATUS_MCS5_ERR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_MCS6_ERR (RO) */
#define RBA_REG_GTM_MON_STATUS_MCS6_ERR_POS                                RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_MON_STATUS_MCS6_ERR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_0 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_0_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_1 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_1_POS                             RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_1_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_2 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_2_POS                             RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_2_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_3 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_3_POS                             RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_3_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_4 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_4_POS                             RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_4_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_5 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_5_POS                             RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_5_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_6 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_6_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_6_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_7 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_7_POS                             RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_7_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_0 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_0_POS                             RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_1 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_1_POS                             RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_1_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_2 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_2_POS                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_2_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_3 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_3_POS                             RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_3_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_4 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_4_POS                             RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_4_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_5 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_5_POS                             RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_5_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_6 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_6_POS                             RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_6_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_7 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_7_POS                             RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_7_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_0 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_0_POS                             RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_1 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_1_POS                             RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_1_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_2 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_2_POS                             RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_2_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_3 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_3_POS                             RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_3_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_4 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_4_POS                             RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_4_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_5 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_5_POS                             RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_5_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_6 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_6_POS                             RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_6_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_7 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_7_POS                             RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_7_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_0 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_0_POS                             RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_1 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_1_POS                             RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_1_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_2 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_2_POS                             RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_2_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_3 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_3_POS                             RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_3_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_4 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_4_POS                             RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_4_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_5 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_5_POS                             RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_5_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_6 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_6_POS                             RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_6_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_7 (W1C) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_7_POS                             RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_7_LEN                             RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC0 (W1C) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC0_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC0_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC1 (W1C) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC1_POS                               RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC1_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC2 (W1C) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC2_POS                               RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC2_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC3 (W1C) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC3_POS                               RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC3_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC4 (W1C) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC4_POS                               RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC4_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC5 (W1C) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC5_POS                               RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC5_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC6 (W1C) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC6_POS                               RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC6_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC7 (W1C) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC7_POS                               RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC7_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC8 (W1C) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC8_POS                               RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC8_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC9 (W1C) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC9_POS                               RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC9_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC10 (W1C) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC10_POS                              RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC10_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC11 (W1C) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC11_POS                              RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC11_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC0 (W1C) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC0_POS                               RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC0_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC1 (W1C) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC1_POS                               RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC1_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC2 (W1C) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC2_POS                               RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC2_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC3 (W1C) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC3_POS                               RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC3_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC4 (W1C) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC4_POS                               RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC4_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC5 (W1C) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC5_POS                               RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC5_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC6 (W1C) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC6_POS                               RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC6_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBCW7 (W1C) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBCW7_POS                               RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBCW7_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC8 (W1C) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC8_POS                               RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC8_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC9 (W1C) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC9_POS                               RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC9_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC10 (W1C) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC10_POS                              RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC10_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC11 (W1C) */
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

/* RBA_REG_GTM_ARU_DBG_DATA0_H_DATA (RO) */
#define RBA_REG_GTM_ARU_DBG_DATA0_H_DATA_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DBG_DATA0_H_DATA_LEN                               RBA_REG_GTM_UL(29)

/* RBA_REG_GTM_ARU_DBG_DATA0_L_DATA (RO) */
#define RBA_REG_GTM_ARU_DBG_DATA0_L_DATA_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DBG_DATA0_L_DATA_LEN                               RBA_REG_GTM_UL(29)

/* RBA_REG_GTM_ARU_DBG_ACCESS1_ADDR (RW) */
#define RBA_REG_GTM_ARU_DBG_ACCESS1_ADDR_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DBG_ACCESS1_ADDR_LEN                               RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_ARU_DBG_DATA1_H_DATA (RO) */
#define RBA_REG_GTM_ARU_DBG_DATA1_H_DATA_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DBG_DATA1_H_DATA_LEN                               RBA_REG_GTM_UL(29)

/* RBA_REG_GTM_ARU_DBG_DATA1_L_DATA (RO) */
#define RBA_REG_GTM_ARU_DBG_DATA1_L_DATA_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DBG_DATA1_L_DATA_LEN                               RBA_REG_GTM_UL(29)

/* RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA0 (W1C) */
#define RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA0_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA0_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA1 (W1C) */
#define RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA1_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA1_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_IRQ_NOTIFY_ACC_ACK (W1C) */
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

/* RBA_REG_GTM_CMU_FXCLK_CTRL_FXCLK_SEL (RW) */
#define RBA_REG_GTM_CMU_FXCLK_CTRL_FXCLK_SEL_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_FXCLK_CTRL_FXCLK_SEL_LEN                           RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_CMU_GCLK_NUM_GCLK_NUM (RW) */
#define RBA_REG_GTM_CMU_GCLK_NUM_GCLK_NUM_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_GCLK_NUM_GCLK_NUM_LEN                              RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_GCLK_DEN_GCLK_DEN (RW) */
#define RBA_REG_GTM_CMU_GCLK_DEN_GCLK_DEN_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_GCLK_DEN_GCLK_DEN_LEN                              RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_CLK_0_CTRL_CLK_CNT (rw) */
#define RBA_REG_GTM_CMU_CLK_0_CTRL_CLK_CNT_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_CLK_0_CTRL_CLK_CNT_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_CLK_1_CTRL_CLK_CNT (rw) */
#define RBA_REG_GTM_CMU_CLK_1_CTRL_CLK_CNT_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_CLK_1_CTRL_CLK_CNT_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_CLK_2_CTRL_CLK_CNT (rw) */
#define RBA_REG_GTM_CMU_CLK_2_CTRL_CLK_CNT_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_CLK_2_CTRL_CLK_CNT_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_CLK_3_CTRL_CLK_CNT (rw) */
#define RBA_REG_GTM_CMU_CLK_3_CTRL_CLK_CNT_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_CLK_3_CTRL_CLK_CNT_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_CLK_4_CTRL_CLK_CNT (rw) */
#define RBA_REG_GTM_CMU_CLK_4_CTRL_CLK_CNT_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_CLK_4_CTRL_CLK_CNT_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_CLK_5_CTRL_CLK_CNT (rw) */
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

/* RBA_REG_GTM_CMU_ECLK_NUM0_ECLK_NUM (RW) */
#define RBA_REG_GTM_CMU_ECLK_NUM0_ECLK_NUM_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_ECLK_NUM0_ECLK_NUM_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_ECLK_DEN0_ECLK_DEN (RW) */
#define RBA_REG_GTM_CMU_ECLK_DEN0_ECLK_DEN_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_ECLK_DEN0_ECLK_DEN_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_ECLK_NUM1_ECLK_NUM (RW) */
#define RBA_REG_GTM_CMU_ECLK_NUM1_ECLK_NUM_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_ECLK_NUM1_ECLK_NUM_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_ECLK_DEN1_ECLK_DEN (RW) */
#define RBA_REG_GTM_CMU_ECLK_DEN1_ECLK_DEN_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_ECLK_DEN1_ECLK_DEN_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_ECLK_NUM2_ECLK_NUM (RW) */
#define RBA_REG_GTM_CMU_ECLK_NUM2_ECLK_NUM_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_ECLK_NUM2_ECLK_NUM_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_ECLK_DEN2_ECLK_DEN (RW) */
#define RBA_REG_GTM_CMU_ECLK_DEN2_ECLK_DEN_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_ECLK_DEN2_ECLK_DEN_LEN                             RBA_REG_GTM_UL(24)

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

/* RBA_REG_GTM_BRC_IRQ_NOTIFY_DIDx (rwh) */
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DIDx_POS                                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DIDx_LEN                                RBA_REG_GTM_UL(12)

/* RBA_REG_GTM_BRC_IRQ_NOTIFY_DEST_ERR (W1C) */
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DEST_ERR_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DEST_ERR_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DEST_ERR_IRQ_EN (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DEST_ERR_IRQ_EN_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRC_IRQ_EN_DEST_ERR_IRQ_EN_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_ENx (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_ENx_POS                             RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_IRQ_ENx_LEN                             RBA_REG_GTM_UL(12)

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

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_ENx (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_ENx_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EIRQ_ENx_LEN                           RBA_REG_GTM_UL(12)

/* RBA_REG_ICM_IRQG_0_ARU_NEW_DATA0_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_ARU_NEW_DATA0_IRQ_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_0_ARU_NEW_DATA0_IRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_ARU_NEW_DATA1_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_ARU_NEW_DATA1_IRQ_POS                       RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_0_ARU_NEW_DATA1_IRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_ARU_ACC_ACK_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_ARU_ACC_ACK_IRQ_POS                         RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_0_ARU_ACC_ACK_IRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_BRC_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_BRC_IRQ_POS                                 RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_0_BRC_IRQ_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_AEI_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_AEI_IRQ_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_0_AEI_IRQ_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_CMP_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_CMP_IRQ_POS                                 RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_0_CMP_IRQ_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_SPE0_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_SPE0_IRQ_POS                                RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_0_SPE0_IRQ_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_SPE1_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_SPE1_IRQ_POS                                RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_0_SPE1_IRQ_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_SPE2_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_SPE2_IRQ_POS                                RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_0_SPE2_IRQ_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_SPE3_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_SPE3_IRQ_POS                                RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_0_SPE3_IRQ_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH0_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH0_IRQ_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH1_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH1_IRQ_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH2_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH2_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH3_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH3_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH4_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH4_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH5_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH5_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH6_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH6_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH7_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH7_IRQ_POS                            RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM1_CH0_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH0_IRQ_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM1_CH1_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH1_IRQ_POS                            RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM1_CH2_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH2_IRQ_POS                            RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM1_CH3_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH3_IRQ_POS                            RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM1_CH4_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH4_IRQ_POS                            RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM1_CH5_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH5_IRQ_POS                            RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM1_CH6_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH6_IRQ_POS                            RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM1_CH7_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH7_IRQ_POS                            RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_DCG_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_DCG_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_DCG_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_EDI_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_EDI_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_EDI_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TIN_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TIN_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TIN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TAX_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TAX_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TAX_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_SIS_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SIS_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SIS_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TIS_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TIS_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TIS_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_MSI_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_MSI_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_MSI_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_MTI_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_MTI_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_MTI_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_SAS_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SAS_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SAS_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TAS_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TAS_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TAS_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_PWI_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_PWI_IRQ_POS                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_PWI_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_W2I_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_W2I_IRQ_POS                            RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_W2I_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_W1I_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_W1I_IRQ_POS                            RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_W1I_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_GLI_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_GLI_IRQ_POS                            RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_GLI_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_LLI_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_LLI_IRQ_POS                            RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_LLI_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_EI_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_EI_IRQ_POS                             RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_EI_IRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_GL2I_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_GL2I_IRQ_POS                           RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_GL2I_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_LL2I_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_LL2I_IRQ_POS                           RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_LL2I_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE0_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE0_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE1_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE1_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE2_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE2_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE3_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE3_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE4_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE4_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_CDIT_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_CDIT_IRQ_POS                           RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_CDIT_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_CDIS_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_CDIS_IRQ_POS                           RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_CDIS_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TORI_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TORI_IRQ_POS                           RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TORI_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_SORI_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SORI_IRQ_POS                           RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SORI_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH0_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH0_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH1_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH1_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH2_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH2_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH3_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH3_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH4_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH4_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH5_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH5_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH6_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH6_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH7_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH7_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH0_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH0_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH1_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH1_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH2_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH2_IRQ_POS                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH3_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH3_IRQ_POS                            RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH4_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH4_IRQ_POS                            RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH5_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH5_IRQ_POS                            RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH6_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH6_IRQ_POS                            RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH7_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH7_IRQ_POS                            RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH0_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH0_IRQ_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH1_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH1_IRQ_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH2_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH2_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH3_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH3_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH4_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH4_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH5_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH5_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH6_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH6_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH7_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH7_IRQ_POS                            RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH0_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH0_IRQ_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH1_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH1_IRQ_POS                            RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH2_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH2_IRQ_POS                            RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH3_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH3_IRQ_POS                            RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH4_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH4_IRQ_POS                            RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH5_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH5_IRQ_POS                            RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH6_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH6_IRQ_POS                            RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH7_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH7_IRQ_POS                            RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH0_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH0_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH1_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH1_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH2_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH2_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH3_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH3_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH4_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH4_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH5_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH5_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH6_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH6_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH7_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH7_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH0_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH0_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH1_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH1_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH2_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH2_IRQ_POS                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH3_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH3_IRQ_POS                            RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH4_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH4_IRQ_POS                            RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH5_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH5_IRQ_POS                            RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH6_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH6_IRQ_POS                            RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH7_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH7_IRQ_POS                            RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH0_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH0_IRQ_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH1_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH1_IRQ_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH2_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH2_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH3_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH3_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH4_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH4_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH5_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH5_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH6_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH6_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH7_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH7_IRQ_POS                            RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH0_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH0_IRQ_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH1_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH1_IRQ_POS                            RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH2_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH2_IRQ_POS                            RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH3_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH3_IRQ_POS                            RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH4_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH4_IRQ_POS                            RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH5_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH5_IRQ_POS                            RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH6_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH6_IRQ_POS                            RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH7_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH7_IRQ_POS                            RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH0_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH0_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH1_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH1_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH2_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH2_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH3_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH3_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH4_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH4_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH5_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH5_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH6_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH6_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH7_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH7_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH8_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH8_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH8_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH9_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH9_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH9_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH10_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH10_IRQ_POS                           RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH10_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH11_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH11_IRQ_POS                           RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH11_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH12_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH12_IRQ_POS                           RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH12_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH13_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH13_IRQ_POS                           RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH13_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH14_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH14_IRQ_POS                           RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH14_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH15_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH15_IRQ_POS                           RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH15_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH0_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH0_IRQ_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH1_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH1_IRQ_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH2_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH2_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH3_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH3_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH4_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH4_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH5_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH5_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH6_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH6_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH7_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH7_IRQ_POS                            RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH8_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH8_IRQ_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH8_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH9_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH9_IRQ_POS                            RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH9_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH10_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH10_IRQ_POS                           RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH10_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH11_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH11_IRQ_POS                           RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH11_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH12_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH12_IRQ_POS                           RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH12_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH13_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH13_IRQ_POS                           RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH13_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH14_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH14_IRQ_POS                           RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH14_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH15_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH15_IRQ_POS                           RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH15_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH0_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH0_IRQ_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH0_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH1_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH1_IRQ_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH1_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH2_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH2_IRQ_POS                           RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH2_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH3_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH3_IRQ_POS                           RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH3_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH4_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH4_IRQ_POS                           RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH4_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH5_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH5_IRQ_POS                           RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH5_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH6_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH6_IRQ_POS                           RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH6_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH7_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH7_IRQ_POS                           RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH7_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH0_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH0_IRQ_POS                           RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH0_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH1_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH1_IRQ_POS                           RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH1_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH2_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH2_IRQ_POS                           RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH2_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH3_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH3_IRQ_POS                           RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH3_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH4_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH4_IRQ_POS                           RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH4_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH5_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH5_IRQ_POS                           RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH5_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH6_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH6_IRQ_POS                           RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH6_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH7_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH7_IRQ_POS                           RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH7_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH0_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH0_IRQ_POS                           RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH0_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH1_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH1_IRQ_POS                           RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH1_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH2_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH2_IRQ_POS                           RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH2_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH3_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH3_IRQ_POS                           RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH3_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH4_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH4_IRQ_POS                           RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH4_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH5_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH5_IRQ_POS                           RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH5_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH6_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH6_IRQ_POS                           RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH6_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH7_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH7_IRQ_POS                           RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH7_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH0_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH0_IRQ_POS                           RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH0_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH1_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH1_IRQ_POS                           RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH1_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH2_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH2_IRQ_POS                           RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH2_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH3_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH3_IRQ_POS                           RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH3_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH4_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH4_IRQ_POS                           RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH4_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH5_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH5_IRQ_POS                           RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH5_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH6_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH6_IRQ_POS                           RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH6_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH7_IRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH7_IRQ_POS                           RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH7_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_GTM_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_MEI_GTM_EIRQ_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_MEI_GTM_EIRQ_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_BRC_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_MEI_BRC_EIRQ_POS                              RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_MEI_BRC_EIRQ_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_FIFO0_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_MEI_FIFO0_EIRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_MEI_FIFO0_EIRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_FIFO1_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_MEI_FIFO1_EIRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_MEI_FIFO1_EIRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_TIM0_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM0_EIRQ_POS                             RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM0_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_TIM1_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM1_EIRQ_POS                             RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM1_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_TIM2_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM2_EIRQ_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM2_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_TIM3_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM3_EIRQ_POS                             RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM3_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_TIM4_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM4_EIRQ_POS                             RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM4_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_TIM5_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM5_EIRQ_POS                             RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM5_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_TIM6_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM6_EIRQ_POS                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM6_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_MCS0_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS0_EIRQ_POS                             RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS0_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_MCS1_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS1_EIRQ_POS                             RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS1_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_MCS2_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS2_EIRQ_POS                             RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS2_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_MCS3_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS3_EIRQ_POS                             RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS3_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_MCS4_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS4_EIRQ_POS                             RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS4_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_MCS5_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS5_EIRQ_POS                             RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS5_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_MCS6_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS6_EIRQ_POS                             RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS6_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_SPE0_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_MEI_SPE0_EIRQ_POS                             RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_MEI_SPE0_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_SPE1_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_MEI_SPE1_EIRQ_POS                             RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_MEI_SPE1_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_SPE2_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_MEI_SPE2_EIRQ_POS                             RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_MEI_SPE2_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_SPE3_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_MEI_SPE3_EIRQ_POS                             RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_MEI_SPE3_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_CMP_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_MEI_CMP_EIRQ_POS                              RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_MEI_CMP_EIRQ_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_DPLL_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_MEI_DPLL_EIRQ_POS                             RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_MEI_DPLL_EIRQ_LEN                             RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH0_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH0_EIRQ_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH1_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH1_EIRQ_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH2_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH2_EIRQ_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH3_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH3_EIRQ_POS                        RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH4_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH4_EIRQ_POS                        RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH5_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH5_EIRQ_POS                        RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH6_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH6_EIRQ_POS                        RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH7_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH7_EIRQ_POS                        RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH0_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH0_EIRQ_POS                        RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH1_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH1_EIRQ_POS                        RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH2_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH2_EIRQ_POS                        RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH3_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH3_EIRQ_POS                        RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH4_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH4_EIRQ_POS                        RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH5_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH5_EIRQ_POS                        RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH6_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH6_EIRQ_POS                        RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH7_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH7_EIRQ_POS                        RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH0_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH0_EIRQ_POS                        RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH1_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH1_EIRQ_POS                        RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH2_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH2_EIRQ_POS                        RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH3_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH3_EIRQ_POS                        RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH4_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH4_EIRQ_POS                        RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH5_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH5_EIRQ_POS                        RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH6_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH6_EIRQ_POS                        RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH7_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH7_EIRQ_POS                        RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH0_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH0_EIRQ_POS                        RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH1_EIRQ (RO) */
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

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH0_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH0_EIRQ_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH1_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH1_EIRQ_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH2_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH2_EIRQ_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH3_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH3_EIRQ_POS                        RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH4_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH4_EIRQ_POS                        RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH5_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH5_EIRQ_POS                        RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH6_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH6_EIRQ_POS                        RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH7_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH7_EIRQ_POS                        RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH0_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH0_EIRQ_POS                        RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH1_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH1_EIRQ_POS                        RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH2_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH2_EIRQ_POS                        RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH3_EIRQ (ROZ) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH3_EIRQ_POS                        RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH4_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH4_EIRQ_POS                        RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH5_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH5_EIRQ_POS                        RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH6_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH6_EIRQ_POS                        RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH7_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH7_EIRQ_POS                        RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH0_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH0_EIRQ_POS                        RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH1_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH1_EIRQ_POS                        RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH2_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH2_EIRQ_POS                        RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH3_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH3_EIRQ_POS                        RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH4_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH4_EIRQ_POS                        RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH5_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH5_EIRQ_POS                        RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH6_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH6_EIRQ_POS                        RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH7_EIRQ (RO) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH7_EIRQ_POS                        RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS6_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_SPE0_CTRL_STAT_NIP (RO) */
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

/* RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_NIPD (W1C) */
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_NIPD_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_NIPD_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_DCHG (W1C) */
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_DCHG_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_DCHG_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_PERR (W1C) */
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_PERR_POS                           RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_PERR_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_BIS (W1C) */
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_BIS_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_BIS_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_RCMP (W1C) */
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

/* RBA_REG_GTM_SPE1_CTRL_STAT_NIP (RO) */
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

/* RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_NIPD (W1C) */
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_NIPD_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_NIPD_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_DCHG (W1C) */
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_DCHG_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_DCHG_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_PERR (W1C) */
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_PERR_POS                           RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_PERR_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_BIS (W1C) */
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_BIS_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_BIS_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_RCMP (W1C) */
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

/* RBA_REG_GTM_TIMx_CHy_GPR0_GPR0 (RO) */
#define RBA_REG_GTM_TIMx_CHy_GPR0_GPR0_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_GPR0_GPR0_LEN                                 RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHy_GPR0_ECNT (RO) */
#define RBA_REG_GTM_TIMx_CHy_GPR0_ECNT_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMx_CHy_GPR0_ECNT_LEN                                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHy_GPR1_GPR1 (RW) */
#define RBA_REG_GTM_TIMx_CHy_GPR1_GPR1_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_GPR1_GPR1_LEN                                 RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHy_GPR1_ECNT (RO) */
#define RBA_REG_GTM_TIMx_CHy_GPR1_ECNT_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMx_CHy_GPR1_ECNT_LEN                                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHy_CNT_CNT (RO) */
#define RBA_REG_GTM_TIMx_CHy_CNT_CNT_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_CNT_CNT_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHy_ECNT_ECNT (RO) */
#define RBA_REG_GTM_TIMx_CHy_ECNT_ECNT_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_ECNT_ECNT_LEN                                 RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TIMx_CHy_CNTS_CNTS (RW) */
#define RBA_REG_GTM_TIMx_CHy_CNTS_CNTS_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_CNTS_CNTS_LEN                                 RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHy_CNTS_ECNT (RO) */
#define RBA_REG_GTM_TIMx_CHy_CNTS_ECNT_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMx_CHy_CNTS_ECNT_LEN                                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHy_TDUC_TO_CNT (RO) */
#define RBA_REG_GTM_TIMx_CHy_TDUC_TO_CNT_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_TDUC_TO_CNT_LEN                               RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHy_TDUV_TOV (RW) */
#define RBA_REG_GTM_TIMx_CHy_TDUV_TOV_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_TDUV_TOV_LEN                                  RBA_REG_GTM_UL(8)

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
#define RBA_REG_GTM_TIMx_CHy_ECTRL_EXT_CAP_SRC_LEN                         RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL (W1C) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_ECNTOFL (W1C) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_ECNTOFL_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_ECNTOFL_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_CNTOFL (W1C) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_CNTOFL_POS                         RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_CNTOFL_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GPROFL (W1C) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GPROFL_POS                         RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GPROFL_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_TODET (W1C) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_TODET_POS                          RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_TODET_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GLITCHDET (W1C) */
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

/* RBA_REG_GTM_TIMx_CHy_EIRQ_EN_NEWVAL_EIRQ_EN (W1C) */
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_NEWVAL_EIRQ_EN_POS                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_NEWVAL_EIRQ_EN_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_EIRQ_EN_ECNTOFL_EIRQ_EN (W1C) */
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_ECNTOFL_EIRQ_EN_POS                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_ECNTOFL_EIRQ_EN_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_EIRQ_EN_CNTOFL_EIRQ_EN (W1C) */
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_CNTOFL_EIRQ_EN_POS                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_CNTOFL_EIRQ_EN_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_EIRQ_EN_GPROFL_EIRQ_EN (W1C) */
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_GPROFL_EIRQ_EN_POS                    RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_GPROFL_EIRQ_EN_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_EIRQ_EN_TODET_EIRQ_EN (W1C) */
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_TODET_EIRQ_EN_POS                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_TODET_EIRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_EIRQ_EN_GLITCHDET_EIRQ_EN (W1C) */
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_GLITCHDET_EIRQ_EN_POS                 RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_GLITCHDET_EIRQ_EN_LEN                 RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_TOMx_CHy_CTRL_SL (RW) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_SL_POS                                   RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_TOMx_CHy_CTRL_SL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_CTRL_CLK_SRC_SR (RW) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_CLK_SRC_SR_POS                           RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_CHy_CTRL_CLK_SRC_SR_LEN                           RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TOMx_CHy_CTRL_RST_CCU0 (RW) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_RST_CCU0_POS                             RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_TOMx_CHy_CTRL_RST_CCU0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_CTRL_TRIGOUT (RW) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_TRIGOUT_POS                              RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TOMx_CHy_CTRL_TRIGOUT_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_CTRL_OSM (RW) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_OSM_POS                                  RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_TOMx_CHy_CTRL_OSM_LEN                                  RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_TOMx_CHy_STAT_OL (RO) */
#define RBA_REG_GTM_TOMx_CHy_STAT_OL_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_STAT_OL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_IRQ_NOTIFY_CCU0TC (W1C) */
#define RBA_REG_GTM_TOMx_CHy_IRQ_NOTIFY_CCU0TC_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_IRQ_NOTIFY_CCU0TC_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_IRQ_NOTIFY_CCU1TC (W1C) */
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

/* RBA_REG_GTM_ATOMx_CHy_RDADDR0_RDADDR0 (RW) */
#define RBA_REG_GTM_ATOMx_CHy_RDADDR0_RDADDR0_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_RDADDR0_RDADDR0_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_ATOMx_CHy_RDADDR0_RDADDR1 (RW) */
#define RBA_REG_GTM_ATOMx_CHy_RDADDR0_RDADDR1_POS                          RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ATOMx_CHy_RDADDR0_RDADDR1_LEN                          RBA_REG_GTM_UL(9)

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

/* RBA_REG_GTM_ATOMx_CHy_CTRL_RST_CCU0 (RW) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_RST_CCU0_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_RST_CCU0_LEN                            RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_ATOMx_CHy_STAT_OL (RO) */
#define RBA_REG_GTM_ATOMx_CHy_STAT_OL_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_STAT_OL_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_STAT_ACBI (RO) */
#define RBA_REG_GTM_ATOMx_CHy_STAT_ACBI_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ATOMx_CHy_STAT_ACBI_LEN                                RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_ATOMx_CHy_STAT_DV (RO) */
#define RBA_REG_GTM_ATOMx_CHy_STAT_DV_POS                                  RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ATOMx_CHy_STAT_DV_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_STAT_WRF (W1C) */
#define RBA_REG_GTM_ATOMx_CHy_STAT_WRF_POS                                 RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ATOMx_CHy_STAT_WRF_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_STAT_ACBO (RO) */
#define RBA_REG_GTM_ATOMx_CHy_STAT_ACBO_POS                                RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ATOMx_CHy_STAT_ACBO_LEN                                RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU0TC (W1C) */
#define RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU0TC_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU0TC_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU1TC (W1C) */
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

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT (RW) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT_POS                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT_LEN                    RBA_REG_GTM_UL(2)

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

/* RBA_REG_GTM_F2Ax_CHy_ARU_RD_FIFO_ADDR (rw) */
#define RBA_REG_GTM_F2Ax_CHy_ARU_RD_FIFO_ADDR_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_F2Ax_CHy_ARU_RD_FIFO_ADDR_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_F2Ax_CHy_STR_CFG_TMODE (rw) */
#define RBA_REG_GTM_F2Ax_CHy_STR_CFG_TMODE_POS                             RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_F2Ax_CHy_STR_CFG_TMODE_LEN                             RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_F2Ax_CHy_STR_CFG_DIR (rw) */
#define RBA_REG_GTM_F2Ax_CHy_STR_CFG_DIR_POS                               RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_F2Ax_CHy_STR_CFG_DIR_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_F2Ax_ENABLE_STR0_EN (rw) */
#define RBA_REG_GTM_F2Ax_ENABLE_STR0_EN_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_F2Ax_ENABLE_STR0_EN_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_F2Ax_ENABLE_STR1_EN (rw) */
#define RBA_REG_GTM_F2Ax_ENABLE_STR1_EN_POS                                RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_F2Ax_ENABLE_STR1_EN_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_F2Ax_ENABLE_STR2_EN (rw) */
#define RBA_REG_GTM_F2Ax_ENABLE_STR2_EN_POS                                RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_F2Ax_ENABLE_STR2_EN_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_F2Ax_ENABLE_STR3_EN (rw) */
#define RBA_REG_GTM_F2Ax_ENABLE_STR3_EN_POS                                RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_F2Ax_ENABLE_STR3_EN_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_F2Ax_ENABLE_STR4_EN (rw) */
#define RBA_REG_GTM_F2Ax_ENABLE_STR4_EN_POS                                RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_F2Ax_ENABLE_STR4_EN_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_F2Ax_ENABLE_STR5_EN (rw) */
#define RBA_REG_GTM_F2Ax_ENABLE_STR5_EN_POS                                RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_F2Ax_ENABLE_STR5_EN_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_F2Ax_ENABLE_STR6_EN (rw) */
#define RBA_REG_GTM_F2Ax_ENABLE_STR6_EN_POS                                RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_F2Ax_ENABLE_STR6_EN_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_F2Ax_ENABLE_STR7_EN (rw) */
#define RBA_REG_GTM_F2Ax_ENABLE_STR7_EN_POS                                RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_F2Ax_ENABLE_STR7_EN_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_AFDx_CHy_BUF_ACC_DATA (rw) */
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

/* RBA_REG_GTM_FIFOx_CHy_STATUS_EMPTY (RO) */
#define RBA_REG_GTM_FIFOx_CHy_STATUS_EMPTY_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_STATUS_EMPTY_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_STATUS_FULL (RO) */
#define RBA_REG_GTM_FIFOx_CHy_STATUS_FULL_POS                              RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_FIFOx_CHy_STATUS_FULL_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_STATUS_LOW_WM (RO) */
#define RBA_REG_GTM_FIFOx_CHy_STATUS_LOW_WM_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHy_STATUS_LOW_WM_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_STATUS_UP_WM (RO) */
#define RBA_REG_GTM_FIFOx_CHy_STATUS_UP_WM_POS                             RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_FIFOx_CHy_STATUS_UP_WM_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_FILL_LEVEL_LEVEL (RO) */
#define RBA_REG_GTM_FIFOx_CHy_FILL_LEVEL_LEVEL_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_FILL_LEVEL_LEVEL_LEN                         RBA_REG_GTM_UL(11)

/* RBA_REG_GTM_FIFOx_CHy_WR_PTR_ADDR (RO) */
#define RBA_REG_GTM_FIFOx_CHy_WR_PTR_ADDR_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_WR_PTR_ADDR_LEN                              RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHy_RD_PTR_ADDR (RO) */
#define RBA_REG_GTM_FIFOx_CHy_RD_PTR_ADDR_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_RD_PTR_ADDR_LEN                              RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_EMPTY (W1C) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_EMPTY_POS                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_EMPTY_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_FULL (W1C) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_FULL_POS                     RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_FULL_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_LWM (W1C) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_LWM_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_LWM_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_UWM (W1C) */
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

/* RBA_REG_GTM_DPLL_ACT_STA_ACT_N (RW) */
#define RBA_REG_GTM_DPLL_ACT_STA_ACT_N_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACT_STA_ACT_N_LEN                                 RBA_REG_GTM_UL(32)

/* RBA_REG_GTM_DPLL_OSW_SWON_S (RO) */
#define RBA_REG_GTM_DPLL_OSW_SWON_S_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_OSW_SWON_S_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_OSW_SWON_T (RO) */
#define RBA_REG_GTM_DPLL_OSW_SWON_T_POS                                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_OSW_SWON_T_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_OSW_OSS (RW) */
#define RBA_REG_GTM_DPLL_OSW_OSS_POS                                       RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_OSW_OSS_LEN                                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DPLL_AOSV_2_AOSV_2A (RO) */
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2A_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2A_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_AOSV_2_AOSV_2B (RO) */
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2B_POS                                RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2B_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_AOSV_2_AOSV_2C (RO) */
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2C_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2C_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_AOSV_2_AOSV_2D (RO) */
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

/* RBA_REG_GTM_DPLL_NUTC_WVTN (WORZ) */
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

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_PDI (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_PDI_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_PDI_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_PEI (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_PEI_POS                                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_PEI_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TINI (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TINI_POS                               RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TINI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TAXI (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TAXI_POS                               RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TAXI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_SISI (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_SISI_POS                               RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_SISI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TISI (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TISI_POS                               RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TISI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_MSI (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_MSI_POS                                RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_MSI_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_MTI (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_MTI_POS                                RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_MTI_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_SASI (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_SASI_POS                               RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_SASI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TASI (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TASI_POS                               RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TASI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_PWI (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_PWI_POS                                RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_PWI_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_W2I (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_W2I_POS                                RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_W2I_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_W1I (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_W1I_POS                                RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_W1I_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_GL1I (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_GL1I_POS                               RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_GL1I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_LL1I (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_LL1I_POS                               RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_LL1I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_EI (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_EI_POS                                 RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_EI_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_GL2I (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_GL2I_POS                               RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_GL2I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_LL2I (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_LL2I_POS                               RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_LL2I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE0I (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE0I_POS                               RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE0I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE1I (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE1I_POS                               RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE1I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE2I (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE2I_POS                               RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE2I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE3I (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE3I_POS                               RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE3I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE4I (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE4I_POS                               RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE4I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_CDTI (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_CDTI_POS                               RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_CDTI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_CDSI (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_CDSI_POS                               RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_CDSI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TORI (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TORI_POS                               RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TORI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_SORI (W1C) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_SORI_POS                               RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_SORI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_DCGI (W1C) */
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

/* RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_STATUS (RO) */
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_STATUS_POS                        RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_STATUS_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_OLD (RW) */
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_OLD_POS                           RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_OLD_LEN                           RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_EXT (RW) */
#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_EXT_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_EXT_LEN                          RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_STATUS (RO) */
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

/* RBA_REG_GTM_DPLL_STATUS_CSO (W1C) */
#define RBA_REG_GTM_DPLL_STATUS_CSO_POS                                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_STATUS_CSO_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CTO (W1C) */
#define RBA_REG_GTM_DPLL_STATUS_CTO_POS                                    RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_STATUS_CTO_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CRO (W1C) */
#define RBA_REG_GTM_DPLL_STATUS_CRO_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_STATUS_CRO_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_RCS (RO) */
#define RBA_REG_GTM_DPLL_STATUS_RCS_POS                                    RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DPLL_STATUS_RCS_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_RCT (RO) */
#define RBA_REG_GTM_DPLL_STATUS_RCT_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_STATUS_RCT_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_PSE (RO) */
#define RBA_REG_GTM_DPLL_STATUS_PSE_POS                                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_STATUS_PSE_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_SOR (W1C) */
#define RBA_REG_GTM_DPLL_STATUS_SOR_POS                                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_STATUS_SOR_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_MS (W1C) */
#define RBA_REG_GTM_DPLL_STATUS_MS_POS                                     RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_STATUS_MS_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_TOR (W1C) */
#define RBA_REG_GTM_DPLL_STATUS_TOR_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_STATUS_TOR_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_MT (W1C) */
#define RBA_REG_GTM_DPLL_STATUS_MT_POS                                     RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_STATUS_MT_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_RAM2_ERR (W1C) */
#define RBA_REG_GTM_DPLL_STATUS_RAM2_ERR_POS                               RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DPLL_STATUS_RAM2_ERR_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_LOW_RES (RO) */
#define RBA_REG_GTM_DPLL_STATUS_LOW_RES_POS                                RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_DPLL_STATUS_LOW_RES_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CSVS (RO) */
#define RBA_REG_GTM_DPLL_STATUS_CSVS_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_STATUS_CSVS_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CSVT (RO) */
#define RBA_REG_GTM_DPLL_STATUS_CSVT_POS                                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_STATUS_CSVT_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CAIP2 (RO) */
#define RBA_REG_GTM_DPLL_STATUS_CAIP2_POS                                  RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_STATUS_CAIP2_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CAIP1 (RO) */
#define RBA_REG_GTM_DPLL_STATUS_CAIP1_POS                                  RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_STATUS_CAIP1_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_ISN (RO) */
#define RBA_REG_GTM_DPLL_STATUS_ISN_POS                                    RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_STATUS_ISN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_ITN (RO) */
#define RBA_REG_GTM_DPLL_STATUS_ITN_POS                                    RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_STATUS_ITN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_BWD2 (RO) */
#define RBA_REG_GTM_DPLL_STATUS_BWD2_POS                                   RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_STATUS_BWD2_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_BWD1 (RO) */
#define RBA_REG_GTM_DPLL_STATUS_BWD1_POS                                   RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_STATUS_BWD1_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_LOCK2 (RO) */
#define RBA_REG_GTM_DPLL_STATUS_LOCK2_POS                                  RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_STATUS_LOCK2_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_SYS (RO) */
#define RBA_REG_GTM_DPLL_STATUS_SYS_POS                                    RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_STATUS_SYS_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_SYT (RO) */
#define RBA_REG_GTM_DPLL_STATUS_SYT_POS                                    RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_STATUS_SYT_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_FSD (RO) */
#define RBA_REG_GTM_DPLL_STATUS_FSD_POS                                    RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DPLL_STATUS_FSD_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_FTD (RO) */
#define RBA_REG_GTM_DPLL_STATUS_FTD_POS                                    RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_DPLL_STATUS_FTD_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_LOCK1 (RO) */
#define RBA_REG_GTM_DPLL_STATUS_LOCK1_POS                                  RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_DPLL_STATUS_LOCK1_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_ERR (RO) */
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

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_MLT (RO) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_MLT_POS                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_MLT_LEN                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IFP (RO) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IFP_POS                     RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IFP_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_AMT (RO) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_AMT_POS                     RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_AMT_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IDT (RO) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IDT_POS                     RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IDT_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_RMO (RO) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_RMO_POS                     RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_RMO_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IFP (RO) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IFP_POS                       RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IFP_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_AMS (RO) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_AMS_POS                       RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_AMS_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IDS (RO) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IDS_POS                       RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IDS_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_RMO (RO) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_RMO_POS                       RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_RMO_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DMO (RO) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DMO_POS                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DMO_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_COA (RO) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_COA_POS                     RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_COA_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PIT (RO) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PIT_POS                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PIT_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SGE1 (RO) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SGE1_POS                    RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SGE1_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DLM1 (RO) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DLM1_POS                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DLM1_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PCM1 (RO) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PCM1_POS                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PCM1_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_DMO (RO) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_DMO_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_DMO_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_COA (RO) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_COA_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_COA_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_SGE1 (RO) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_SGE1_POS                      RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_SGE1_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_DLM1 (RO) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_DLM1_POS                      RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_DLM1_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_PCM1 (RO) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_PCM1_POS                      RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_PCM1_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_SGE2 (RO) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_SGE2_POS                      RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_SGE2_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_DLM2 (RO) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_DLM2_POS                      RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_DLM2_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_PCM2 (RO) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_PCM2_POS                      RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_PCM2_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_SYN_NS (RO) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_SYN_NS_POS                    RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_STATE_SYN_NS_LEN                    RBA_REG_GTM_UL(21)

/* RBA_REG_GTM_DPLL_RAM_INI_INIT_1A (RO) */
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_1A_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_1A_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_RAM_INI_INIT_1B (RO) */
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_1B_POS                               RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_1B_LEN                               RBA_REG_GTM_UL(1)

/* Compatibility macros */

/* RBA_REG_GTM_DPLL_RAM_INI_INIT_1b (RO) */
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_1b_POS                               RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_1b_LEN                               RBA_REG_GTM_UL(1)

/* End of Compatibility */

/* RBA_REG_GTM_DPLL_RAM_INI_INIT_2 (RO) */
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_2_POS                                RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_RAM_INI_INIT_RAM (RW) */
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_RAM_POS                              RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_RAM_LEN                              RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_MCSx_CHy_CTRL_IRQ (RO) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_IRQ_POS                                  RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHy_CTRL_IRQ_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_ERR (RO) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_ERR_POS                                  RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHy_CTRL_ERR_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_CY (RO) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_CY_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCSx_CHy_CTRL_CY_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_Z (RO) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_Z_POS                                    RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MCSx_CHy_CTRL_Z_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_V (RO) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_V_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MCSx_CHy_CTRL_V_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_N (RO) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_N_POS                                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MCSx_CHy_CTRL_N_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_CAT (RO) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_CAT_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MCSx_CHy_CTRL_CAT_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_CWT (RO) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_CWT_POS                                  RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MCSx_CHy_CTRL_CWT_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_SAT (RO) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_SAT_POS                                  RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MCSx_CHy_CTRL_SAT_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_SP_CNT (RO) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_SP_CNT_POS                               RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MCSx_CHy_CTRL_SP_CNT_LEN                               RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_MCSx_CHy_ACB_ACB0 (RO) */
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB0_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_ACB_ACB1 (RO) */
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB1_POS                                  RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB1_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_ACB_ACB2 (RO) */
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB2_POS                                  RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB2_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_ACB_ACB3 (RO) */
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB3_POS                                  RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB3_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_ACB_ACB4 (RO) */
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

/* RBA_REG_GTM_MCSx_STRG_TRG (RW) */
#define RBA_REG_GTM_MCSx_STRG_TRG_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_STRG_TRG_LEN                                      RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_MCSx_CHy_PC0_PC (RW) */
#define RBA_REG_GTM_MCSx_CHy_PC0_PC_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_PC0_PC_LEN                                    RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_MCS_IRQ (W1C) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_MCS_IRQ_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_MCS_IRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_STK_ERR_IRQ (W1C) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_STK_ERR_IRQ_POS                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_STK_ERR_IRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_MEM_ERR_IRQ (W1C) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_MEM_ERR_IRQ_POS                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_MEM_ERR_IRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_EN_MCS_IRQ_EN (RW) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_EN_MCS_IRQ_EN_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_IRQ_EN_MCS_IRQ_EN_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_EN_STK_ERR_IRQ_EN (RW) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_EN_STK_ERR_IRQ_EN_POS                     RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHy_IRQ_EN_STK_ERR_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_EN_MEM_ERR_IRQ_EN (RW) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_EN_MEM_ERR_IRQ_EN_POS                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHy_IRQ_EN_MEM_ERR_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_MCS_IRQ (RW) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_MCS_IRQ_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_MCS_IRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_STK_ERR_IRQ (RW) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_STK_ERR_IRQ_POS               RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_STK_ERR_IRQ_LEN               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_MEM_ERR_IRQ (RW) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_MEM_ERR_IRQ_POS               RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_MEM_ERR_IRQ_LEN               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_MODE_IRQ_MODE (RW) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_MODE_IRQ_MODE_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_IRQ_MODE_IRQ_MODE_LEN                         RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MCSx_CHy_EIRQ_EN_MCS_EIRQ_EN (RW) */
#define RBA_REG_GTM_MCSx_CHy_EIRQ_EN_MCS_EIRQ_EN_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_EIRQ_EN_MCS_EIRQ_EN_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_EIRQ_EN_STK_ERR_EIRQ_EN (RW) */
#define RBA_REG_GTM_MCSx_CHy_EIRQ_EN_STK_ERR_EIRQ_EN_POS                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHy_EIRQ_EN_STK_ERR_EIRQ_EN_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_EIRQ_EN_MEM_ERR_EIRQ_EN (RW) */
#define RBA_REG_GTM_MCSx_CHy_EIRQ_EN_MEM_ERR_EIRQ_EN_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHy_EIRQ_EN_MEM_ERR_EIRQ_EN_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRL_SCHED (RW) */
#define RBA_REG_GTM_MCSx_CTRL_SCHED_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CTRL_SCHED_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRL_HLT_SP_OFL (RW) */
#define RBA_REG_GTM_MCSx_CTRL_HLT_SP_OFL_POS                               RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CTRL_HLT_SP_OFL_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRL_RAM_RST (RW) */
#define RBA_REG_GTM_MCSx_CTRL_RAM_RST_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MCSx_CTRL_RAM_RST_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_RST0 (RW) */
#define RBA_REG_GTM_MCSx_RST_RST0_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_RST_RST0_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_RST1 (RW) */
#define RBA_REG_GTM_MCSx_RST_RST1_POS                                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_RST_RST1_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_RST2 (RW) */
#define RBA_REG_GTM_MCSx_RST_RST2_POS                                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_RST_RST2_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_RST3 (RW) */
#define RBA_REG_GTM_MCSx_RST_RST3_POS                                      RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MCSx_RST_RST3_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_RST4 (RW) */
#define RBA_REG_GTM_MCSx_RST_RST4_POS                                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCSx_RST_RST4_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_RST5 (RW) */
#define RBA_REG_GTM_MCSx_RST_RST5_POS                                      RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MCSx_RST_RST5_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_RST6 (RW) */
#define RBA_REG_GTM_MCSx_RST_RST6_POS                                      RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MCSx_RST_RST6_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_RST7 (RW) */
#define RBA_REG_GTM_MCSx_RST_RST7_POS                                      RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MCSx_RST_RST7_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CAT0 (RW) */
#define RBA_REG_GTM_MCSx_RST_CAT0_POS                                      RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MCSx_RST_CAT0_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CAT1 (RW) */
#define RBA_REG_GTM_MCSx_RST_CAT1_POS                                      RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MCSx_RST_CAT1_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CAT2 (RW) */
#define RBA_REG_GTM_MCSx_RST_CAT2_POS                                      RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MCSx_RST_CAT2_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CAT3 (RW) */
#define RBA_REG_GTM_MCSx_RST_CAT3_POS                                      RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_MCSx_RST_CAT3_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CAT4 (RW) */
#define RBA_REG_GTM_MCSx_RST_CAT4_POS                                      RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MCSx_RST_CAT4_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CAT5 (RW) */
#define RBA_REG_GTM_MCSx_RST_CAT5_POS                                      RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_MCSx_RST_CAT5_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CAT6 (RW) */
#define RBA_REG_GTM_MCSx_RST_CAT6_POS                                      RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_MCSx_RST_CAT6_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CAT7 (RW) */
#define RBA_REG_GTM_MCSx_RST_CAT7_POS                                      RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_MCSx_RST_CAT7_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CWT0 (RW) */
#define RBA_REG_GTM_MCSx_RST_CWT0_POS                                      RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MCSx_RST_CWT0_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CWT1 (RW) */
#define RBA_REG_GTM_MCSx_RST_CWT1_POS                                      RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_MCSx_RST_CWT1_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CWT2 (RW) */
#define RBA_REG_GTM_MCSx_RST_CWT2_POS                                      RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_MCSx_RST_CWT2_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CWT3 (RW) */
#define RBA_REG_GTM_MCSx_RST_CWT3_POS                                      RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_MCSx_RST_CWT3_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CWT4 (RW) */
#define RBA_REG_GTM_MCSx_RST_CWT4_POS                                      RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_MCSx_RST_CWT4_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CWT5 (RW) */
#define RBA_REG_GTM_MCSx_RST_CWT5_POS                                      RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_MCSx_RST_CWT5_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CWT6 (RW) */
#define RBA_REG_GTM_MCSx_RST_CWT6_POS                                      RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_MCSx_RST_CWT6_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CWT7 (RW) */
#define RBA_REG_GTM_MCSx_RST_CWT7_POS                                      RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_MCSx_RST_CWT7_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR (W1C) */
#define RBA_REG_GTM_MCSx_ERR_ERR_POS                                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_ERR_ERR_LEN                                       RBA_REG_GTM_UL(8)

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

/* RBA_REG_GTM_CLC_DISR (rw) */
#define RBA_REG_GTM_CLC_DISR_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CLC_DISR_LEN                                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CLC_DISS (r) */
#define RBA_REG_GTM_CLC_DISS_POS                                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_CLC_DISS_LEN                                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CLC_EDIS (rw) */
#define RBA_REG_GTM_CLC_EDIS_POS                                           RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_CLC_EDIS_LEN                                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMxINSEL_CH0SEL (rw) */
#define RBA_REG_GTM_TIMxINSEL_CH0SEL_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMxINSEL_CH0SEL_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TIMxINSEL_CH1SEL (rw) */
#define RBA_REG_GTM_TIMxINSEL_CH1SEL_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMxINSEL_CH1SEL_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TIMxINSEL_CH2SEL (rw) */
#define RBA_REG_GTM_TIMxINSEL_CH2SEL_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TIMxINSEL_CH2SEL_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TIMxINSEL_CH3SEL (rw) */
#define RBA_REG_GTM_TIMxINSEL_CH3SEL_POS                                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TIMxINSEL_CH3SEL_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TIMxINSEL_CH4SEL (rw) */
#define RBA_REG_GTM_TIMxINSEL_CH4SEL_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TIMxINSEL_CH4SEL_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TIMxINSEL_CH5SEL (rw) */
#define RBA_REG_GTM_TIMxINSEL_CH5SEL_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_TIMxINSEL_CH5SEL_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TIMxINSEL_CH6SEL (rw) */
#define RBA_REG_GTM_TIMxINSEL_CH6SEL_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMxINSEL_CH6SEL_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TIMxINSEL_CH7SEL (rw) */
#define RBA_REG_GTM_TIMxINSEL_CH7SEL_POS                                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_TIMxINSEL_CH7SEL_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TOUTSELx_SEL0 (rw) */
#define RBA_REG_GTM_TOUTSELx_SEL0_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOUTSELx_SEL0_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL1 (rw) */
#define RBA_REG_GTM_TOUTSELx_SEL1_POS                                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TOUTSELx_SEL1_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL2 (rw) */
#define RBA_REG_GTM_TOUTSELx_SEL2_POS                                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TOUTSELx_SEL2_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL3 (rw) */
#define RBA_REG_GTM_TOUTSELx_SEL3_POS                                      RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TOUTSELx_SEL3_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL4 (rw) */
#define RBA_REG_GTM_TOUTSELx_SEL4_POS                                      RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOUTSELx_SEL4_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL5 (rw) */
#define RBA_REG_GTM_TOUTSELx_SEL5_POS                                      RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOUTSELx_SEL5_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL6 (rw) */
#define RBA_REG_GTM_TOUTSELx_SEL6_POS                                      RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOUTSELx_SEL6_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL7 (rw) */
#define RBA_REG_GTM_TOUTSELx_SEL7_POS                                      RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOUTSELx_SEL7_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL8 (rw) */
#define RBA_REG_GTM_TOUTSELx_SEL8_POS                                      RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TOUTSELx_SEL8_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL9 (rw) */
#define RBA_REG_GTM_TOUTSELx_SEL9_POS                                      RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_TOUTSELx_SEL9_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL10 (rw) */
#define RBA_REG_GTM_TOUTSELx_SEL10_POS                                     RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_TOUTSELx_SEL10_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL11 (rw) */
#define RBA_REG_GTM_TOUTSELx_SEL11_POS                                     RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_TOUTSELx_SEL11_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL12 (rw) */
#define RBA_REG_GTM_TOUTSELx_SEL12_POS                                     RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TOUTSELx_SEL12_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL13 (rw) */
#define RBA_REG_GTM_TOUTSELx_SEL13_POS                                     RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_TOUTSELx_SEL13_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL14 (rw) */
#define RBA_REG_GTM_TOUTSELx_SEL14_POS                                     RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_TOUTSELx_SEL14_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL15 (rw) */
#define RBA_REG_GTM_TOUTSELx_SEL15_POS                                     RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_TOUTSELx_SEL15_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DSADCINSEL1_INSEL0 (rw) */
#define RBA_REG_GTM_DSADCINSEL1_INSEL0_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DSADCINSEL1_INSEL0_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL1_INSEL1 (rw) */
#define RBA_REG_GTM_DSADCINSEL1_INSEL1_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DSADCINSEL1_INSEL1_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL1_INSEL2 (rw) */
#define RBA_REG_GTM_DSADCINSEL1_INSEL2_POS                                 RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DSADCINSEL1_INSEL2_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL1_INSEL3 (rw) */
#define RBA_REG_GTM_DSADCINSEL1_INSEL3_POS                                 RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DSADCINSEL1_INSEL3_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL1_INSEL4 (rw) */
#define RBA_REG_GTM_DSADCINSEL1_INSEL4_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DSADCINSEL1_INSEL4_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL1_INSEL5 (rw) */
#define RBA_REG_GTM_DSADCINSEL1_INSEL5_POS                                 RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DSADCINSEL1_INSEL5_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL1_INSEL6 (rw) */
#define RBA_REG_GTM_DSADCINSEL1_INSEL6_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DSADCINSEL1_INSEL6_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL1_INSEL7 (rw) */
#define RBA_REG_GTM_DSADCINSEL1_INSEL7_POS                                 RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DSADCINSEL1_INSEL7_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL2_INSEL0 (rw) */
#define RBA_REG_GTM_DSADCINSEL2_INSEL0_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DSADCINSEL2_INSEL0_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL2_INSEL1 (rw) */
#define RBA_REG_GTM_DSADCINSEL2_INSEL1_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DSADCINSEL2_INSEL1_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL2_INSEL2 (rw) */
#define RBA_REG_GTM_DSADCINSEL2_INSEL2_POS                                 RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DSADCINSEL2_INSEL2_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL2_INSEL3 (rw) */
#define RBA_REG_GTM_DSADCINSEL2_INSEL3_POS                                 RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DSADCINSEL2_INSEL3_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL2_INSEL4 (rw) */
#define RBA_REG_GTM_DSADCINSEL2_INSEL4_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DSADCINSEL2_INSEL4_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL2_INSEL5 (rw) */
#define RBA_REG_GTM_DSADCINSEL2_INSEL5_POS                                 RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DSADCINSEL2_INSEL5_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL2_INSEL6 (rw) */
#define RBA_REG_GTM_DSADCINSEL2_INSEL6_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DSADCINSEL2_INSEL6_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL2_INSEL7 (rw) */
#define RBA_REG_GTM_DSADCINSEL2_INSEL7_POS                                 RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DSADCINSEL2_INSEL7_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCOUTSEL00_SEL0 (rw) */
#define RBA_REG_GTM_DSADCOUTSEL00_SEL0_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DSADCOUTSEL00_SEL0_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL00_SEL1 (rw) */
#define RBA_REG_GTM_DSADCOUTSEL00_SEL1_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DSADCOUTSEL00_SEL1_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL00_SEL2 (rw) */
#define RBA_REG_GTM_DSADCOUTSEL00_SEL2_POS                                 RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DSADCOUTSEL00_SEL2_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL00_SEL3 (rw) */
#define RBA_REG_GTM_DSADCOUTSEL00_SEL3_POS                                 RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DSADCOUTSEL00_SEL3_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL00_SEL4 (rw) */
#define RBA_REG_GTM_DSADCOUTSEL00_SEL4_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DSADCOUTSEL00_SEL4_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL00_SEL5 (rw) */
#define RBA_REG_GTM_DSADCOUTSEL00_SEL5_POS                                 RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DSADCOUTSEL00_SEL5_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL10_SEL0 (rw) */
#define RBA_REG_GTM_DSADCOUTSEL10_SEL0_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DSADCOUTSEL10_SEL0_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL10_SEL1 (rw) */
#define RBA_REG_GTM_DSADCOUTSEL10_SEL1_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DSADCOUTSEL10_SEL1_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL10_SEL2 (rw) */
#define RBA_REG_GTM_DSADCOUTSEL10_SEL2_POS                                 RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DSADCOUTSEL10_SEL2_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL10_SEL3 (rw) */
#define RBA_REG_GTM_DSADCOUTSEL10_SEL3_POS                                 RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DSADCOUTSEL10_SEL3_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL10_SEL4 (rw) */
#define RBA_REG_GTM_DSADCOUTSEL10_SEL4_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DSADCOUTSEL10_SEL4_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL10_SEL5 (rw) */
#define RBA_REG_GTM_DSADCOUTSEL10_SEL5_POS                                 RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DSADCOUTSEL10_SEL5_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TTCANOUTSEL_SEL0 (rw) */
#define RBA_REG_GTM_TTCANOUTSEL_SEL0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TTCANOUTSEL_SEL0_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TTCANOUTSEL_SEL1 (rw) */
#define RBA_REG_GTM_TTCANOUTSEL_SEL1_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TTCANOUTSEL_SEL1_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TTCANOUTSEL_SEL2 (rw) */
#define RBA_REG_GTM_TTCANOUTSEL_SEL2_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TTCANOUTSEL_SEL2_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TTCANOUTSEL_SEL3 (rw) */
#define RBA_REG_GTM_TTCANOUTSEL_SEL3_POS                                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TTCANOUTSEL_SEL3_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TTCANOUTSEL_SEL4 (rw) */
#define RBA_REG_GTM_TTCANOUTSEL_SEL4_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TTCANOUTSEL_SEL4_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TTCANOUTSEL_SEL5 (rw) */
#define RBA_REG_GTM_TTCANOUTSEL_SEL5_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_TTCANOUTSEL_SEL5_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TTCANOUTSEL_SEL6 (rw) */
#define RBA_REG_GTM_TTCANOUTSEL_SEL6_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TTCANOUTSEL_SEL6_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TTCANOUTSEL_SEL7 (rw) */
#define RBA_REG_GTM_TTCANOUTSEL_SEL7_POS                                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_TTCANOUTSEL_SEL7_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_PSI5OUTSEL0_SEL0 (rw) */
#define RBA_REG_GTM_PSI5OUTSEL0_SEL0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSI5OUTSEL0_SEL0_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5OUTSEL0_SEL1 (rw) */
#define RBA_REG_GTM_PSI5OUTSEL0_SEL1_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_PSI5OUTSEL0_SEL1_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5OUTSEL0_SEL2 (rw) */
#define RBA_REG_GTM_PSI5OUTSEL0_SEL2_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_PSI5OUTSEL0_SEL2_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5OUTSEL0_SEL3 (rw) */
#define RBA_REG_GTM_PSI5OUTSEL0_SEL3_POS                                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_PSI5OUTSEL0_SEL3_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5OUTSEL0_SEL4 (rw) */
#define RBA_REG_GTM_PSI5OUTSEL0_SEL4_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_PSI5OUTSEL0_SEL4_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5OUTSEL0_SEL5 (rw) */
#define RBA_REG_GTM_PSI5OUTSEL0_SEL5_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_PSI5OUTSEL0_SEL5_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG0OUT0_SEL0 (rw) */
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL0_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG0OUT0_SEL1 (rw) */
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL1_POS                                  RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL1_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG0OUT0_SEL2 (rw) */
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL2_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL2_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG0OUT0_SEL3 (rw) */
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL3_POS                                  RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL3_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG0OUT0_SEL4 (rw) */
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL4_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL4_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG0OUT0_SEL5 (rw) */
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL5_POS                                  RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL5_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG0OUT0_SEL6 (rw) */
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL6_POS                                  RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL6_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG0OUT0_SEL7 (rw) */
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL7_POS                                  RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL7_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG0OUT1_SEL0 (rw) */
#define RBA_REG_GTM_ADCTRIG0OUT1_SEL0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ADCTRIG0OUT1_SEL0_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG1OUT0_SEL0 (rw) */
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL0_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG1OUT0_SEL1 (rw) */
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL1_POS                                  RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL1_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG1OUT0_SEL2 (rw) */
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL2_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL2_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG1OUT0_SEL3 (rw) */
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL3_POS                                  RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL3_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG1OUT0_SEL4 (rw) */
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL4_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL4_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG1OUT0_SEL5 (rw) */
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL5_POS                                  RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL5_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG1OUT0_SEL6 (rw) */
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL6_POS                                  RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL6_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG1OUT0_SEL7 (rw) */
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL7_POS                                  RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL7_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG1OUT1_SEL0 (rw) */
#define RBA_REG_GTM_ADCTRIG1OUT1_SEL0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ADCTRIG1OUT1_SEL0_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_OTSS_OTGB0 (rw) */
#define RBA_REG_GTM_OTSS_OTGB0_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_OTSS_OTGB0_LEN                                         RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_OTSS_OTGB1 (rw) */
#define RBA_REG_GTM_OTSS_OTGB1_POS                                         RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_OTSS_OTGB1_LEN                                         RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_OTSS_OTGB2 (rw) */
#define RBA_REG_GTM_OTSS_OTGB2_POS                                         RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_OTSS_OTGB2_LEN                                         RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_OTSC0_B0LMT (rw) */
#define RBA_REG_GTM_OTSC0_B0LMT_POS                                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_OTSC0_B0LMT_LEN                                        RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_OTSC0_B0LMI (rw) */
#define RBA_REG_GTM_OTSC0_B0LMI_POS                                        RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_OTSC0_B0LMI_LEN                                        RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_OTSC0_B0HMT (rw) */
#define RBA_REG_GTM_OTSC0_B0HMT_POS                                        RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_OTSC0_B0HMT_LEN                                        RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_OTSC0_B0HMI (rw) */
#define RBA_REG_GTM_OTSC0_B0HMI_POS                                        RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_OTSC0_B0HMI_LEN                                        RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_OTSC0_B1LMT (rw) */
#define RBA_REG_GTM_OTSC0_B1LMT_POS                                        RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_OTSC0_B1LMT_LEN                                        RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_OTSC0_B1LMI (rw) */
#define RBA_REG_GTM_OTSC0_B1LMI_POS                                        RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_OTSC0_B1LMI_LEN                                        RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_OTSC0_B1HMT (rw) */
#define RBA_REG_GTM_OTSC0_B1HMT_POS                                        RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_OTSC0_B1HMT_LEN                                        RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_OTSC0_B1HMI (rw) */
#define RBA_REG_GTM_OTSC0_B1HMI_POS                                        RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_OTSC0_B1HMI_LEN                                        RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_OTSC1_MCS (rw) */
#define RBA_REG_GTM_OTSC1_MCS_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_OTSC1_MCS_LEN                                          RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_OTSC1_MI (rw) */
#define RBA_REG_GTM_OTSC1_MI_POS                                           RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_OTSC1_MI_LEN                                           RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_OTSC1_MCE (rw) */
#define RBA_REG_GTM_OTSC1_MCE_POS                                          RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_OTSC1_MCE_LEN                                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_OTSC1_MOE (rw) */
#define RBA_REG_GTM_OTSC1_MOE_POS                                          RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_OTSC1_MOE_LEN                                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ODA_DDREN (rw) */
#define RBA_REG_GTM_ODA_DDREN_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ODA_DDREN_LEN                                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_OCS_TGS (rw) */
#define RBA_REG_GTM_OCS_TGS_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_OCS_TGS_LEN                                            RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_OCS_TGB (rw) */
#define RBA_REG_GTM_OCS_TGB_POS                                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_OCS_TGB_LEN                                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_OCS_TG_P (w) */
#define RBA_REG_GTM_OCS_TG_P_POS                                           RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_OCS_TG_P_LEN                                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_OCS_SUS (rw) */
#define RBA_REG_GTM_OCS_SUS_POS                                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_OCS_SUS_LEN                                            RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_OCS_SUS_P (w) */
#define RBA_REG_GTM_OCS_SUS_P_POS                                          RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_OCS_SUS_P_LEN                                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_OCS_SUSSTA (rh) */
#define RBA_REG_GTM_OCS_SUSSTA_POS                                         RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_OCS_SUSSTA_LEN                                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_KRSTCLR_CLR (w) */
#define RBA_REG_GTM_KRSTCLR_CLR_POS                                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_KRSTCLR_CLR_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_KRST1_RST (rwh) */
#define RBA_REG_GTM_KRST1_RST_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_KRST1_RST_LEN                                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_KRST0_RST (rwh) */
#define RBA_REG_GTM_KRST0_RST_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_KRST0_RST_LEN                                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_KRST0_RSTSTAT (rw) */
#define RBA_REG_GTM_KRST0_RSTSTAT_POS                                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_KRST0_RSTSTAT_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN0 (rw) */
#define RBA_REG_GTM_ACCEN0_EN0_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ACCEN0_EN0_LEN                                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN1 (rw) */
#define RBA_REG_GTM_ACCEN0_EN1_POS                                         RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ACCEN0_EN1_LEN                                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN2 (rw) */
#define RBA_REG_GTM_ACCEN0_EN2_POS                                         RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ACCEN0_EN2_LEN                                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN3 (rw) */
#define RBA_REG_GTM_ACCEN0_EN3_POS                                         RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ACCEN0_EN3_LEN                                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN4 (rw) */
#define RBA_REG_GTM_ACCEN0_EN4_POS                                         RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ACCEN0_EN4_LEN                                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN5 (rw) */
#define RBA_REG_GTM_ACCEN0_EN5_POS                                         RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ACCEN0_EN5_LEN                                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN6 (rw) */
#define RBA_REG_GTM_ACCEN0_EN6_POS                                         RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ACCEN0_EN6_LEN                                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN7 (rw) */
#define RBA_REG_GTM_ACCEN0_EN7_POS                                         RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ACCEN0_EN7_LEN                                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN8 (rw) */
#define RBA_REG_GTM_ACCEN0_EN8_POS                                         RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ACCEN0_EN8_LEN                                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN9 (rw) */
#define RBA_REG_GTM_ACCEN0_EN9_POS                                         RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ACCEN0_EN9_LEN                                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN10 (rw) */
#define RBA_REG_GTM_ACCEN0_EN10_POS                                        RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ACCEN0_EN10_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN11 (rw) */
#define RBA_REG_GTM_ACCEN0_EN11_POS                                        RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ACCEN0_EN11_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN12 (rw) */
#define RBA_REG_GTM_ACCEN0_EN12_POS                                        RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ACCEN0_EN12_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN13 (rw) */
#define RBA_REG_GTM_ACCEN0_EN13_POS                                        RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ACCEN0_EN13_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN14 (rw) */
#define RBA_REG_GTM_ACCEN0_EN14_POS                                        RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ACCEN0_EN14_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN15 (rw) */
#define RBA_REG_GTM_ACCEN0_EN15_POS                                        RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ACCEN0_EN15_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN16 (rw) */
#define RBA_REG_GTM_ACCEN0_EN16_POS                                        RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ACCEN0_EN16_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN17 (rw) */
#define RBA_REG_GTM_ACCEN0_EN17_POS                                        RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ACCEN0_EN17_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN18 (rw) */
#define RBA_REG_GTM_ACCEN0_EN18_POS                                        RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ACCEN0_EN18_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN19 (rw) */
#define RBA_REG_GTM_ACCEN0_EN19_POS                                        RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ACCEN0_EN19_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN20 (rw) */
#define RBA_REG_GTM_ACCEN0_EN20_POS                                        RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ACCEN0_EN20_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN21 (rw) */
#define RBA_REG_GTM_ACCEN0_EN21_POS                                        RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ACCEN0_EN21_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN22 (rw) */
#define RBA_REG_GTM_ACCEN0_EN22_POS                                        RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ACCEN0_EN22_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN23 (rw) */
#define RBA_REG_GTM_ACCEN0_EN23_POS                                        RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ACCEN0_EN23_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN24 (rw) */
#define RBA_REG_GTM_ACCEN0_EN24_POS                                        RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ACCEN0_EN24_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN25 (rw) */
#define RBA_REG_GTM_ACCEN0_EN25_POS                                        RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ACCEN0_EN25_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN26 (rw) */
#define RBA_REG_GTM_ACCEN0_EN26_POS                                        RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ACCEN0_EN26_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN27 (rw) */
#define RBA_REG_GTM_ACCEN0_EN27_POS                                        RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ACCEN0_EN27_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN28 (rw) */
#define RBA_REG_GTM_ACCEN0_EN28_POS                                        RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ACCEN0_EN28_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN29 (rw) */
#define RBA_REG_GTM_ACCEN0_EN29_POS                                        RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ACCEN0_EN29_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN30 (rw) */
#define RBA_REG_GTM_ACCEN0_EN30_POS                                        RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ACCEN0_EN30_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN31 (rw) */
#define RBA_REG_GTM_ACCEN0_EN31_POS                                        RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ACCEN0_EN31_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MSCSETxCONy_SEL0 (rw) */
#define RBA_REG_GTM_MSCSETxCONy_SEL0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MSCSETxCONy_SEL0_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCONy_SEL1 (rw) */
#define RBA_REG_GTM_MSCSETxCONy_SEL1_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MSCSETxCONy_SEL1_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCONy_SEL2 (rw) */
#define RBA_REG_GTM_MSCSETxCONy_SEL2_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MSCSETxCONy_SEL2_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCONy_SEL3 (rw) */
#define RBA_REG_GTM_MSCSETxCONy_SEL3_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_MSCSETxCONy_SEL3_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCxINLCON_SEL0 (rw) */
#define RBA_REG_GTM_MSCxINLCON_SEL0_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MSCxINLCON_SEL0_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL1 (rw) */
#define RBA_REG_GTM_MSCxINLCON_SEL1_POS                                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MSCxINLCON_SEL1_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL2 (rw) */
#define RBA_REG_GTM_MSCxINLCON_SEL2_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MSCxINLCON_SEL2_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL3 (rw) */
#define RBA_REG_GTM_MSCxINLCON_SEL3_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MSCxINLCON_SEL3_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL4 (rw) */
#define RBA_REG_GTM_MSCxINLCON_SEL4_POS                                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MSCxINLCON_SEL4_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL5 (rw) */
#define RBA_REG_GTM_MSCxINLCON_SEL5_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MSCxINLCON_SEL5_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL6 (rw) */
#define RBA_REG_GTM_MSCxINLCON_SEL6_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MSCxINLCON_SEL6_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL7 (rw) */
#define RBA_REG_GTM_MSCxINLCON_SEL7_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_MSCxINLCON_SEL7_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL8 (rw) */
#define RBA_REG_GTM_MSCxINLCON_SEL8_POS                                    RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MSCxINLCON_SEL8_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL9 (rw) */
#define RBA_REG_GTM_MSCxINLCON_SEL9_POS                                    RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_MSCxINLCON_SEL9_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL10 (rw) */
#define RBA_REG_GTM_MSCxINLCON_SEL10_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_MSCxINLCON_SEL10_LEN                                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL11 (rw) */
#define RBA_REG_GTM_MSCxINLCON_SEL11_POS                                   RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_MSCxINLCON_SEL11_LEN                                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL12 (rw) */
#define RBA_REG_GTM_MSCxINLCON_SEL12_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_MSCxINLCON_SEL12_LEN                                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL13 (rw) */
#define RBA_REG_GTM_MSCxINLCON_SEL13_POS                                   RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_MSCxINLCON_SEL13_LEN                                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL14 (rw) */
#define RBA_REG_GTM_MSCxINLCON_SEL14_POS                                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_MSCxINLCON_SEL14_LEN                                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL15 (rw) */
#define RBA_REG_GTM_MSCxINLCON_SEL15_POS                                   RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_MSCxINLCON_SEL15_LEN                                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL0 (rw) */
#define RBA_REG_GTM_MSCxINHCON_SEL0_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MSCxINHCON_SEL0_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL1 (rw) */
#define RBA_REG_GTM_MSCxINHCON_SEL1_POS                                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MSCxINHCON_SEL1_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL2 (rw) */
#define RBA_REG_GTM_MSCxINHCON_SEL2_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MSCxINHCON_SEL2_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL3 (rw) */
#define RBA_REG_GTM_MSCxINHCON_SEL3_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MSCxINHCON_SEL3_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL4 (rw) */
#define RBA_REG_GTM_MSCxINHCON_SEL4_POS                                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MSCxINHCON_SEL4_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL5 (rw) */
#define RBA_REG_GTM_MSCxINHCON_SEL5_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MSCxINHCON_SEL5_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL6 (rw) */
#define RBA_REG_GTM_MSCxINHCON_SEL6_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MSCxINHCON_SEL6_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL7 (rw) */
#define RBA_REG_GTM_MSCxINHCON_SEL7_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_MSCxINHCON_SEL7_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL8 (rw) */
#define RBA_REG_GTM_MSCxINHCON_SEL8_POS                                    RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MSCxINHCON_SEL8_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL9 (rw) */
#define RBA_REG_GTM_MSCxINHCON_SEL9_POS                                    RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_MSCxINHCON_SEL9_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL10 (rw) */
#define RBA_REG_GTM_MSCxINHCON_SEL10_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_MSCxINHCON_SEL10_LEN                                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL11 (rw) */
#define RBA_REG_GTM_MSCxINHCON_SEL11_POS                                   RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_MSCxINHCON_SEL11_LEN                                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL12 (rw) */
#define RBA_REG_GTM_MSCxINHCON_SEL12_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_MSCxINHCON_SEL12_LEN                                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL13 (rw) */
#define RBA_REG_GTM_MSCxINHCON_SEL13_POS                                   RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_MSCxINHCON_SEL13_LEN                                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL14 (rw) */
#define RBA_REG_GTM_MSCxINHCON_SEL14_POS                                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_MSCxINHCON_SEL14_LEN                                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL15 (rw) */
#define RBA_REG_GTM_MSCxINHCON_SEL15_POS                                   RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_MSCxINHCON_SEL15_LEN                                   RBA_REG_GTM_UL(2)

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
#define RBA_REG_GTM_MCSx_CHy_PC_PC__POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_PC_PC__LEN                                    RBA_REG_GTM_UL(14)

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

/* RBA_REG_GTM_ATOMx_CHy_RDADDR_RDADDR0 (rw) */
#define RBA_REG_GTM_ATOMx_CHy_RDADDR_RDADDR0_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_RDADDR_RDADDR0_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_ATOMx_CHy_RDADDR_RDADDR1 (rw) */
#define RBA_REG_GTM_ATOMx_CHy_RDADDR_RDADDR1_POS                           RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ATOMx_CHy_RDADDR_RDADDR1_LEN                           RBA_REG_GTM_UL(9)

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
