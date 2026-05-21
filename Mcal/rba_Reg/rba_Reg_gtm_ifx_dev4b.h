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

 #ifndef RBA_GTM_IFX_DEV4B_H
 #define RBA_GTM_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_GTM_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module GTM on TC29x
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
    volatile uint32 GPR0;                                            //[0xF0101000]
    volatile uint32 GPR1;                                            //[0xF0101004]
    volatile uint32 CNT;                                             //[0xF0101008]
    volatile uint32 ECNT;                                            //[0xF010100C]
    volatile uint32 CNTS;                                            //[0xF0101010]
    volatile uint32 TDUC;                                            //[0xF0101014]
    volatile uint32 TDUV;                                            //[0xF0101018]
    volatile uint32 FLT_RE;                                          //[0xF010101C]
    volatile uint32 FLT_FE;                                          //[0xF0101020]
    volatile uint32 CTRL;                                            //[0xF0101024]
    volatile uint32 ECTRL;                                           //[0xF0101028]
    volatile uint32 IRQ_NOTIFY;                                      //[0xF010102C]
    volatile uint32 IRQ_EN;                                          //[0xF0101030]
    volatile uint32 IRQ_FORCINT;                                     //[0xF0101034]
    volatile uint32 IRQ_MODE;                                        //[0xF0101038]
    volatile uint32 EIRQ_EN;                                         //[0xF010103C]
    volatile uint32 RESERVED0[16];                                   //[0xF0101040...0xF010107F]
} rba_Reg_GTM_Tim_Channel_tst;

typedef struct
{
    volatile uint32 RESERVED0[30];                                   //[0xF0101000...0xFFD01077]
    volatile uint32 IN_SRC;                                          //[0xF0101078]
    volatile uint32 RST;                                             //[0xF010107C]
    volatile uint32 RESERVED1[480];                                  //[0xF0101080...0xF01017FF]
} rba_Reg_GTM_TimGc_tst;

typedef union
{
    rba_Reg_GTM_Tim_Channel_tst    CH[16];
    rba_Reg_GTM_TimGc_tst          GC;
} rba_Reg_GTM_Tim_tun;

typedef struct
{
    volatile uint32 CTRL;                                            //[0xF0108000] : TOM0 Channel 0 Control Register
    volatile uint32 SR0;                                             //[0xF0108004] : TOM0 Channel 0 CCU0 Compare Shadow Register
    volatile uint32 SR1;                                             //[0xF0108008] : TOM0 Channel 1 CCU0 Compare Shadow Register
    volatile uint32 CM0;                                             //[0xF010800C] : TOM0 Channel 0 CCU0 Compare Register
    volatile uint32 CM1;                                             //[0xF0108010] : TOM0 Channel 0 CCU0 Compare Register
    volatile uint32 CN0;                                             //[0xF0108014] : TOM0 Channel 0 CCU0 Counter Register
    volatile uint32 STAT;                                            //[0xF0108018] : TOM0 Channel Status Register
    volatile uint32 IRQ_NOTIFY;                                      //[0xF010801C] : TOM0 Channel 0 Interrupt Notification Register
    volatile uint32 IRQ_EN;                                          //[0xF0108020] : TOM0 Channel 0 Interrupt Enable Register
    volatile uint32 IRQ_FORCINT;                                     //[0xF0108024] : TOM0 Channel 0 Software Interrupt Generation Register
    volatile uint32 IRQ_MODE;                                        //[0xF0108028] : TOM0 IRQ Mode Configuration Register
    volatile uint32 RESERVED0[5];                                    //[0xF010802C...0xF010803F] : reserved space
} rba_Reg_GTM_Tom_Channel_tst;

typedef struct
{
    volatile uint32 RESERVED0[12];                                   //[0xF0108000...0xF010802F]
    volatile uint32 GLB_CTRL;                                        //[0xF0108030] : TOM0 TGC0 Global Control Register
    volatile uint32 ACT_TB;                                          //[0xF0108034] : TOM0 TGC0 Action Time Base Register
    volatile uint32 FUPD_CTRL;                                       //[0xF0108038] : TOM0 TGC0 Force Update Control Register
    volatile uint32 INT_TRIG;                                        //[0xF010803C] : TOM0 TGC0 Internal Trigger Control Register
    volatile uint32 RESERVED1[12];                                   //[0xF0108040...0xF010806F] : reserved space
    volatile uint32 ENDIS_CTRL;                                      //[0xF0108070] : TOM0 TGC0 Enable/Disable Control Register
    volatile uint32 ENDIS_STAT;                                      //[0xF0108074] : TOM0 TGC0 Enable/Disable Status Register
    volatile uint32 OUTEN_CTRL;                                      //[0xF0108078] : TOM0 TGC0 Output Enable Control Register
    volatile uint32 OUTEN_STAT;                                      //[0xF010807C] : TOM0 TGC0 Output Enable Status Register
    volatile uint32 RESERVED2[96];                                   //[0xF0108080...0xF01081FF]
} rba_Reg_GTM_Tgc_tst;

typedef union
{
    rba_Reg_GTM_Tom_Channel_tst    CH[32];
    rba_Reg_GTM_Tgc_tst            TGC[4];
} rba_Reg_GTM_Tom_tun;

typedef struct
{
    volatile uint32 RDADDR;                                          //[0xF010D000]
    volatile uint32 CTRL;                                            //[0xF010D004]
    volatile uint32 SR0;                                             //[0xF010D008]
    volatile uint32 SR1;                                             //[0xF010D00C]
    volatile uint32 CM0;                                             //[0xF010D010]
    volatile uint32 CM1;                                             //[0xF010D014]
    volatile uint32 CN0;                                             //[0xF010D018]
    volatile uint32 STAT;                                            //[0xF010D01C]
    volatile uint32 IRQ_NOTIFY;                                      //[0xF010D020]
    volatile uint32 IRQ_EN;                                          //[0xF010D024]
    volatile uint32 IRQ_FORCINT;                                     //[0xF010D028]
    volatile uint32 IRQ_MODE;                                        //[0xF010D02C]
    volatile uint32 RESERVED0[20];                                   //[0xF010D030...0xF010D07F]
} rba_Reg_GTM_Atom_Channel_tst;

typedef struct
{
    volatile uint32 RESERVED0[16];                                   //[0xF010D000...0xF010D03F]
    volatile uint32 GLB_CTRL;                                        //[0xF010D040]
    volatile uint32 ENDIS_CTRL;                                      //[0xF010D044]
    volatile uint32 ENDIS_STAT;                                      //[0xF010D048]
    volatile uint32 ACT_TB;                                          //[0xF010D04C]
    volatile uint32 OUTEN_CTRL;                                      //[0xF010D050]
    volatile uint32 OUTEN_STAT;                                      //[0xF010D054]
    volatile uint32 FUPD_CTRL;                                       //[0xF010D058]
    volatile uint32 INT_TRIG;                                        //[0xF010D05C]
    volatile uint32 RESERVED1[8];                                    //[0xF010D060...0xF010D07F]
    volatile uint32 RESERVED2[480];                                  //[0xF010D080...0xF010D7FF]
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
    volatile uint32 RESERVED[4079];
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
    volatile uint32 CTRL;                                            //[0xF0118400]
    volatile uint32 END_ADDR;                                        //[0xF0118404]
    volatile uint32 START_ADDR;                                      //[0xF0118408]
    volatile uint32 UPPER_WM;                                        //[0xF011840C]
    volatile uint32 LOWER_WM;                                        //[0xF0118410]
    volatile uint32 STATUS;                                          //[0xF0118414]
    volatile uint32 FILL_LEVEL;                                      //[0xF0118418]
    volatile uint32 WR_PTR;                                          //[0xF011841C]
    volatile uint32 RD_PTR;                                          //[0xF0118420]
    volatile uint32 IRQ_NOTIFY;                                      //[0xF0118424]
    volatile uint32 IRQ_EN;                                          //[0xF0118428]
    volatile uint32 IRQ_FORCINT;                                     //[0xF011842C]
    volatile uint32 IRQ_MODE;                                        //[0xF0118430]
    volatile uint32 EIRQ_EN;                                         //[0xF0118434]
    volatile uint32 RESERVED3[2];                                    //[0xF0118438...0xF011843F]
} rba_Reg_GTM_Fifo_Channel_tst;

typedef struct
{
    volatile uint32 RESERVED0[256];
    rba_Reg_GTM_Fifo_Channel_tst   CH[8];
    volatile uint32 RESERVED1[640];                                  //[0xF0118600...0xF0118FFF]
    volatile uint32 MEM[1024];                                       //[0xF0119000]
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
    volatile uint32 R0;                                              //0xF0130000
    volatile uint32 R1;                                              //0xF0130004
    volatile uint32 R2;                                              //0xF0130008
    volatile uint32 R3;                                              //0xF013000C
    volatile uint32 R4;                                              //0xF0130010
    volatile uint32 R5;                                              //0xF0130014
    volatile uint32 R6;                                              //0xF0130018
    volatile uint32 R7;                                              //0xF013001C
    volatile uint32 CTRL;                                            //0xF01300020
    volatile uint32 ACB;                                             //0xF0130024
    volatile uint32 RESERVED0[6];                                    //0xF0130028...0xF013003F
    volatile uint32 PC;                                              //0xF0130040
    volatile uint32 IRQ_NOTIFY;                                      //0xF0130044
    volatile uint32 IRQ_EN;                                          //0xF0130048
    volatile uint32 IRQ_FORCINT;                                     //0xF013004C
    volatile uint32 IRQ_MODE;                                        //0xF0130050
    volatile uint32 EIRQ_EN;                                         //0xF0130054
    volatile uint32 RESERVED1[10];                                   //0xF0130058...0xF013007F
} rba_Reg_GTM_Mcs_Channel_tst;

typedef struct
{
    volatile uint32 RESERVED0[10];                                   //0xF0130000...0xF0130027
    volatile uint32 CTRG;                                            //0xF0130028
    volatile uint32 STRG;                                            //0xF013002C
    volatile uint32 RESERVED1[17];                                   //0xF0130030...0xF0130073
    volatile uint32 CTRL;                                            //0xF0130074
    volatile uint32 RST;                                             //0xF0130078
    volatile uint32 ERR;                                             //0xF013007C
    volatile uint32 RESERVED2[992];                                  //0xF0130080...0xF0130FFF
} rba_Reg_GTM_McsGc_tst;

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
    volatile uint32 MEM[1536];
    volatile uint32 RESERVED0[6656];
} rba_Reg_GTM_Mcs_Mem_tst;

typedef struct
{
    volatile uint32 REV;                                             //[0xF0100000] : GTM Version Control Register
    volatile uint32 RST;                                             //[0xF0100004] : GTM Global Reset Register
    volatile uint32 CTRL;                                            //[0xF0100008] : GTM Global Control Register
    volatile uint32 AEI_ADDR_XPT;                                    //[0xF010000C] : GTM AEI Timeout Exception Address Register
    volatile uint32 IRQ_NOTIFY;                                      //[0xF0100010] : GTM Interrupt Notification Register
    volatile uint32 IRQ_EN;                                          //[0xF0100014] : GTM Interrupt Enable Register
    volatile uint32 IRQ_FORCINT;                                     //[0xF0100018] : GTM Software Interrupt Generation Register
    volatile uint32 IRQ_MODE;                                        //[0xF010001C] : GTM Top Level Interrupts Mode Selection
    volatile uint32 EIRQ_EN;                                         //[0xF0100020] : GTM Error Interrupt Enable Register
    volatile uint32 RESERVED0[3];                                    //[0xF0100024...0xF010002F] : reserved space
    volatile uint32 BRIDGE_MODE;                                     //[0xF0100030] : GTM to SPB BRIDGE MODE
    volatile uint32 BRIDGE_PTR1;                                     //[0xF0100034] : GTM to SPB BRIDGE PTR1
    volatile uint32 BRIDGE_PTR2;                                     //[0xF0100038] : GTM to SPB BRIDGE PTR2
    volatile uint32 RESERVED1[1];                                    //[0xF010003C...0xF010003F] : reserved space
    volatile uint32 TIMx_AUX_IN_SRC[6];                              //[0xF0100040...0xF0100054] : GTM TIM AUX_IN_SRC
    volatile uint32 RESERVED2[42];                                   //[0xF0100058...0xF01000FF] : reserved space
    volatile uint32 TBU_CHEN;                                        //[0xF0100100] : TBU Global Channel Enable Register
    volatile uint32 TBU_CH0_CTRL;                                    //[0xF0100104] : TBU Channel 0 Control Register
    volatile uint32 TBU_CH0_BASE;                                    //[0xF0100108] : TBU Channel 0 Base Register
    volatile uint32 TBU_CH1_CTRL;                                    //[0xF010010C] : TBU Channel 1 Control Register
    volatile uint32 TBU_CH1_BASE;                                    //[0xF0100110] : TBU Channel 1 Base Register
    volatile uint32 TBU_CH2_CTRL;                                    //[0xF0100114] : TBU Channel 2 Control Register
    volatile uint32 TBU_CH2_BASE;                                    //[0xF0100118] : TBU Channel 2 Base Register
    volatile uint32 RESERVED3[25];                                   //[0xF010011C...0xF010017F] : reserved space
    volatile uint32 MON_STATUS;                                      //[0xF0100180] : Monitor Status Register
    volatile uint32 MON_ACTIVITY_0;                                  //[0xF0100184] : Monitor Activity Register 0
    volatile uint32 MON_ACTIVITY_1;                                  //[0xF0100188] : Monitor Activity Register 1
    volatile uint32 RESERVED4[29];                                   //[0xF010018C...0xF01001FF] : reserved space
    volatile uint32 CMP_EN;                                          //[0xF0100200] : CMP Comparator Enable Register
    volatile uint32 CMP_IRQ_NOTIFY;                                  //[0xF0100204] : CMP Event Notification Register
    volatile uint32 CMP_IRQ_EN;                                      //[0xF0100208] : CMP Interrupt Enable Register
    volatile uint32 CMP_IRQ_FORCINT;                                 //[0xF010020C] : CMP Interrupt Force Register
    volatile uint32 CMP_IRQ_MODE;                                    //[0xF0100210] : CMP IRQ Mode Configuration Register
    volatile uint32 CMP_EIRQ_EN;                                     //[0xF0100214] : CMP Error Interrupt Enable Register
    volatile uint32 RESERVED5[26];                                   //[0xF0100218...0xF010027F] : reserved space
    volatile uint32 ARU_ACCESS;                                      //[0xF0100280] : ARU Access Register
    volatile uint32 ARU_DATA_H;                                      //[0xF0100284] : ARU Access Register Upper Data Word
    volatile uint32 ARU_DATA_L;                                      //[0xF0100288] : ARU Access Register Lower Data Word
    volatile uint32 ARU_DBG_ACCESS0;                                 //[0xF010028C] : Debug Access Channel 0
    volatile uint32 ARU_DBG_DATA0_H;                                 //[0xF0100290] : Debug Access 0 Transfer Register Upper Data Word
    volatile uint32 ARU_DBG_DATA0_L;                                 //[0xF0100294] : Debug Access 0 Transfer Register Lower Data Word
    volatile uint32 ARU_DBG_ACCESS1;                                 //[0xF0100298] : Debug Access Channel 0
    volatile uint32 ARU_DBG_DATA1_H;                                 //[0xF010029C] : Debug Access 1 Transfer Register Upper Data Word
    volatile uint32 ARU_DBG_DATA1_L;                                 //[0xF01002A0] : Debug Access 1 Transfer Register Lower Data Word
    volatile uint32 ARU_IRQ_NOTIFY;                                  //[0xF01002A4] : ARU Interrupt Notification Register
    volatile uint32 ARU_IRQ_EN;                                      //[0xF01002A8] : ARU Interrupt Enable Register
    volatile uint32 ARU_IRQ_FORCINT;                                 //[0xF01002AC] : ARU_NEW_DATA_IRQ Forcing Interrupt Register
    volatile uint32 ARU_IRQ_MODE;                                    //[0xF01002B0] : IRQ Mode Configuration Register
    volatile uint32 RESERVED6[19];                                   //[0xF01002B4...0xF01002FF] : reserved space
    rba_Reg_GTM_Cmu_Clk_tst        CMU;
    volatile uint32 RESERVED7[46];                                   //[0xF0100348...0xF01003FF] : reserved space
    rba_Reg_GTM_Brc_Src_tst        BRC_SRC[12];
    volatile uint32 BRC_IRQ_NOTIFY;                                  //[0xF0100460] : BRC Interrupt Notification Register
    volatile uint32 BRC_IRQ_EN;                                      //[0xF0100464] : BRC Interrupt Enable Register
    volatile uint32 BRC_IRQ_FORCINT;                                 //[0xF0100468] : BRC_DEST_ERR Forcing Interrupt Register
    volatile uint32 BRC_IRQ_MODE;                                    //[0xF010046C] : BRC IRQ Mode Configuration Register
    volatile uint32 BRC_RST;                                         //[0xF0100470] : BRC Software Reset Register
    volatile uint32 BRC_EIRQ_EN;                                     //[0xF0100474] : BRC Error Interrupt Enable Register
    volatile uint32 RESERVED8[98];                                   //[0xF0100478...0xF01005FF] : reserved space
    volatile uint32 ICM_IRQG_0;                                      //[0xF0100600] : GTM Infrastructure Interrupt Group 0
    volatile uint32 ICM_IRQG_1;                                      //[0xF0100604] : GTM Infrastructure Interrupt Group 1
    volatile uint32 ICM_IRQG_2;                                      //[0xF0100608] : GTM Infrastructure Interrupt Group 2
    volatile uint32 ICM_IRQG_3;                                      //[0xF010060C] : GTM Infrastructure Interrupt Group 3
    volatile uint32 ICM_IRQG_4;                                      //[0xF0100610] : GTM Infrastructure Interrupt Group 4
    volatile uint32 ICM_IRQG_5;                                      //[0xF0100614] : GTM Infrastructure Interrupt Group 5
    volatile uint32 ICM_IRQG_6;                                      //[0xF0100618] : GTM Infrastructure Interrupt Group 6
    volatile uint32 ICM_IRQG_7;                                      //[0xF010061C] : GTM Infrastructure Interrupt Group 7
    volatile uint32 ICM_IRQG_8;                                      //[0xF0100620] : GTM Infrastructure Interrupt Group 8
    volatile uint32 ICM_IRQG_9;                                      //[0xF0100624] : GTM Infrastructure Interrupt Group 9
    volatile uint32 ICM_IRQG_10;                                     //[0xF0100628] : GTM Infrastructure Interrupt Group 10
    volatile uint32 ICM_IRQG_11;                                     //[0xF010062C] : GTM Infrastructure Interrupt Group 11
    volatile uint32 ICM_IRQG_MEI;                                    //[0xF0100630] : ICM Module Error Interrupt Register
    volatile uint32 ICM_IRQG_CEI0;                                   //[0xF0100634] : ICM Channel Error Interrupt 0 Register
    volatile uint32 ICM_IRQG_CEI1;                                   //[0xF0100638] : ICM Channel Error Interrupt 1 Register
    volatile uint32 ICM_IRQG_CEI2;                                   //[0xF010063C] : ICM Channel Error Interrupt 2 Register
    volatile uint32 ICM_IRQG_CEI3;                                   //[0xF0100640] : ICM Channel Error Interrupt 3 Register
    volatile uint32 ICM_IRQG_CEI4;                                   //[0xF0100644] : ICM Channel Error Interrupt 4 Register
    volatile uint32 RESERVED9[110];                                  //[0xF0100648...0xF01007FF] : reserved space
    volatile uint32 SPE0_CTRL_STAT;                                  //[0xF0100800] : SPE0 Control Status Register
    volatile uint32 SPE0_PAT;                                        //[0xF0100804] : SPE0 Input Pattern Definition Register
    volatile uint32 SPE0_OUT_PAT[8];                                 //[0xF0100808...0xF0100824] : SPE0 Output Definition Register 0
    volatile uint32 SPE0_OUT_CTRL;                                   //[0xF0100828] : SPE0 Output Control Register
    volatile uint32 SPE0_IRQ_NOTIFY;                                 //[0xF010082C] : SPE0 Interrupt Notification Register
    volatile uint32 SPE0_IRQ_EN;                                     //[0xF0100830] : SPE0 Interrupt Enable Register
    volatile uint32 SPE0_IRQ_FORCINT;                                //[0xF0100834] : SPE0 Interrupt Generation by Software
    volatile uint32 SPE0_IRQ_MODE;                                   //[0xF0100838] : SPE0 IRQ Mode Configuration Register
    volatile uint32 SPE0_EIRQ_EN;                                    //[0xF010083C] : SPE0 Error Interrupt Enable Register
    volatile uint32 SPE0_REV_CNT;                                    //[0xF0100840] : SPE0 Revolution Counter Register
    volatile uint32 SPE0_REV_CMP;                                    //[0xF0100844] : SPE0 Revolution Compare Register
    volatile uint32 RESERVED10[14];                                  //[0xF0100848...0xF010087F] : reserved space
    volatile uint32 SPE1_CTRL_STAT;                                  //[0xF0100880] : SPE1 Control Status Register
    volatile uint32 SPE1_PAT;                                        //[0xF0100884] : SPE1 Input Pattern Definition Register
    volatile uint32 SPE1_OUT_PAT[8];                                 //[0xF0100888...0xF01008A4] : SPE1 Output Definition Register 0
    volatile uint32 SPE1_OUT_CTRL;                                   //[0xF01008A8] : SPE1 Output Control Register
    volatile uint32 SPE1_IRQ_NOTIFY;                                 //[0xF01008AC] : SPE1 Interrupt Notification Register
    volatile uint32 SPE1_IRQ_EN;                                     //[0xF01008B0] : SPE1 Interrupt Enable Register
    volatile uint32 SPE1_IRQ_FORCINT;                                //[0xF01008B4] : SPE1 Interrupt Generation by Software
    volatile uint32 SPE1_IRQ_MODE;                                   //[0xF01008B8] : SPE1 IRQ Mode Configuration Register
    volatile uint32 SPE1_EIRQ_EN;                                    //[0xF01008BC] : SPE1 Error Interrupt Enable Register
    volatile uint32 SPE1_REV_CNT;                                    //[0xF01008C0] : SPE1 Revolution Counter Register
    volatile uint32 SPE1_REV_CMP;                                    //[0xF01008C4] : SPE1 Revolution Compare Register
    volatile uint32 RESERVED11[14];                                  //[0xF01008C8...0xF01008FF] : reserved space
    volatile uint32 SPE2_CTRL_STAT;                                  //[0xF0100900] : SPE2 Control Status Register
    volatile uint32 SPE2_PAT;                                        //[0xF0100904] : SPE2 Input Pattern Definition Register
    volatile uint32 SPE2_OUT_PAT[8];                                 //[0xF0100908...0xF0100924] : SPE2 Output Definition Register 0
    volatile uint32 SPE2_OUT_CTRL;                                   //[0xF0100928] : SPE2 Output Control Register
    volatile uint32 SPE2_IRQ_NOTIFY;                                 //[0xF010092C] : SPE2 Interrupt Notification Register
    volatile uint32 SPE2_IRQ_EN;                                     //[0xF0100930] : SPE2 Interrupt Enable Register
    volatile uint32 SPE2_IRQ_FORCINT;                                //[0xF0100934] : SPE2 Interrupt Generation by Software
    volatile uint32 SPE2_IRQ_MODE;                                   //[0xF0100938] : SPE2 IRQ Mode Configuration Register
    volatile uint32 SPE2_EIRQ_EN;                                    //[0xF010093C] : SPE2 Error Interrupt Enable Register
    volatile uint32 SPE2_REV_CNT;                                    //[0xF0100940] : SPE2 Revolution Counter Register
    volatile uint32 SPE2_REV_CMP;                                    //[0xF0100944] : SPE2 Revolution Compare Register
    volatile uint32 RESERVED12[14];                                  //[0xF0100948...0xF010097F] : reserved space
    volatile uint32 SPE3_CTRL_STAT;                                  //[0xF0100980] : SPE3 Control Status Register
    volatile uint32 SPE3_PAT;                                        //[0xF0100984] : SPE3 Input Pattern Definition Register
    volatile uint32 SPE3_OUT_PAT[8];                                 //[0xF0100988...0xF01009A4] : SPE3 Output Definition Register 0
    volatile uint32 SPE3_OUT_CTRL;                                   //[0xF01009A8] : SPE3 Output Control Register
    volatile uint32 SPE3_IRQ_NOTIFY;                                 //[0xF01009AC] : SPE3 Interrupt Notification Register
    volatile uint32 SPE3_IRQ_EN;                                     //[0xF01009B0] : SPE3 Interrupt Enable Register
    volatile uint32 SPE3_IRQ_FORCINT;                                //[0xF01009B4] : SPE3 Interrupt Generation by Software
    volatile uint32 SPE3_IRQ_MODE;                                   //[0xF01009B8] : SPE3 IRQ Mode Configuration Register
    volatile uint32 SPE3_EIRQ_EN;                                    //[0xF01009BC] : SPE3 Error Interrupt Enable Register
    volatile uint32 SPE3_REV_CNT;                                    //[0xF01009C0] : SPE3 Revolution Counter Register
    volatile uint32 SPE3_REV_CMP;                                    //[0xF01009C4] : SPE3 Revolution Compare Register
    volatile uint32 RESERVED13[334];                                 //[0xF01009C8...0xF0100EFF] : reserved space
    volatile uint32 MAP_CTRL;                                        //[0xF0100F00] : MAP Control Register
    volatile uint32 RESERVED14[15];                                  //[0xF0100F04...0xF0100F3F] : reserved space
    volatile uint32 MCFG_CTRL;                                       //[0xF0100F40] : Memory Layout Configuration Register
    volatile uint32 RESERVED15[47];                                  //[0xF0100F44...0xF0100FFF] : reserved space
    rba_Reg_GTM_Tim_tun            TIM[6];
    volatile uint32 RESERVED16[4096];                                //[0xF0103BFF...0xF0107FFF] : reserved space
    rba_Reg_GTM_Tom_tun            TOM[5];
    volatile uint32 RESERVED17[2560];                                //[0xF010A400...0xF010CFFF] : reserved space
    rba_Reg_GTM_Atom_tun           ATOM[9];
    volatile uint32 RESERVED18[6656];                                //[0xF0111400...0xF0117FFF] : reserved space
    rba_Reg_GTM_F2aAfdFifo_tun     F2A_AFD_FIFO[2];
    volatile uint32 RESERVED19[8192];                                //[0xF011C5F8...0xF0127FFF] : reserved space
    volatile uint32 DPLL_CTRL[6];                                    //[0xF0128000...0xF0128014] : DPLL Control Register 0
    volatile uint32 DPLL_ACT_STA;                                    //[0xF0128018] : DPLL ACTION Status Register With Shadow Register
    volatile uint32 DPLL_OSW;                                        //[0xF012801C] : DPLL Offset And Switch Old/New Address Register
    volatile uint32 DPLL_AOSV_2;                                     //[0xF0128020] : DPLL Address Offset Register For APT In RAM Region 2
    volatile uint32 DPLL_APT;                                        //[0xF0128024] : DPLL Actual RAM Pointer to RAM Regions 2A, B and D
    volatile uint32 DPLL_APS;                                        //[0xF0128028] : DPLL Actual RAM Pointer to RAM Regions 1C1, 1C2 and 1C4
    volatile uint32 DPLL_APT_2C;                                     //[0xF012802C] : DPLL Actual RAM Pointer to RAM Region 2C
    volatile uint32 DPLL_APS_1C3;                                    //[0xF0128030] : DPLL Actual RAM Pointer to RAM Region 1C3
    volatile uint32 DPLL_NUTC;                                       //[0xF0128034] : DPLL Number of Recent TRIGGER Events Used for Calculations
    volatile uint32 DPLL_NUSC;                                       //[0xF0128038] : DPLL Number of Recent STATE Events Used for Calculations
    volatile uint32 DPLL_NTI_CNT;                                    //[0xF012803C] : DPLL Number of Active TRIGGER Events to Interrupt
    volatile uint32 DPLL_IRQ_NOTIFY;                                 //[0xF0128040] : DPLL Interrupt Notification Register
    volatile uint32 DPLL_IRQ_EN;                                     //[0xF0128044] : DPLL Interrupt Enable Register
    volatile uint32 DPLL_IRQ_FORCINT;                                //[0xF0128048] : DPLL Interrupt Force Register
    volatile uint32 DPLL_IRQ_MODE;                                   //[0xF012804C] : DPLL Interrupt Mode Register
    volatile uint32 DPLL_EIRQ_EN;                                    //[0xF0128050] : DPLL Error Interrupt Enable Register
    volatile uint32 RESERVED20[23];                                  //[0xF0128054...0xF01280AF] : reserved space
    volatile uint32 DPLL_INC_CNT1;                                   //[0xF01280B0] : DPLL Counter for Pulses for TBU_TS1 to be sent in Automatic End Mode
    volatile uint32 DPLL_INC_CNT2;                                   //[0xF01280B4] : DPLL Counter for Pulses for TBU_TS2 to be sent in Automatic End Mode when SMC=RMO=1
    volatile uint32 DPLL_APT_SYNC;                                   //[0xF01280B8] : DPLL Old RAM Pointer and Offset Value for TRIGGER
    volatile uint32 DPLL_APS_SYNC;                                   //[0xF01280BC] : DPLL Old RAM Pointer and Offset Value for STATE
    volatile uint32 TBU_TS0_T;                                       //[0xF01280C0] : DPLL TBU_TS0 Value at last TRIGGER Event
    volatile uint32 TBU_TS0_S;                                       //[0xF01280C4] : DPLL TBU_TS0 Value at last STATE Event
    volatile uint32 ADD_IN_LD1;                                      //[0xF01280C8] : DPLL Direct Load Input Value for SUB_INC1
    volatile uint32 ADD_IN_LD2;                                      //[0xF01280CC] : DPLL Direct Load Input Value for SUB_INC1
    volatile uint32 RESERVED21[11];                                  //[0xF01280D0...0xF01280FB] : reserved space
    volatile uint32 DPLL_STATUS;                                     //[0xF01280FC] : DPLL Status Register
    volatile uint32 DPLL_ID_PMTR[32];                                //[0xF0128100...0xF012817C] : DPLL ID Information For Input Signal PMTR 0 Register
    volatile uint32 RESERVED22[24];                                  //[0xF0128180...0xF01281DF] : reserved space
    volatile uint32 DPLL_CTRL_0_SHADOW_TRIGGER;                      //[0xF01281E0] : DPLL Control0 Shadow Trigger Register
    volatile uint32 DPLL_CTRL_0_SHADOW_STATE;                        //[0xF01281E4] : DPLL Control 0 Shadow STATE Register
    volatile uint32 DPLL_CTRL_1_SHADOW_TRIGGER;                      //[0xF01281E8] : DPLL Control 1 Shadow TRIGGER Register
    volatile uint32 DPLL_CTRL_1_SHADOW_STATE;                        //[0xF01281EC] : DPLL Control 1 Shadow STATE Register
    volatile uint32 RESERVED23[3];                                   //[0xF01281F0...0xF01281FB] : reserved space
    volatile uint32 DPLL_RAM_INI;                                    //[0xF01281FC] : DPLL RAM Initatlisation Register
    volatile uint32 DPLL_RR1A[128];                                  // [0xF0128200...0xFFD2837F] : DPLL RAM A
     /* DPLL_RR1B:  DPLL RAM B */
    volatile uint32 DPLL_TS_T_OLD_0;                                 //[0xF0128400] : DPLL Previous Signal TRIGGER Time Stamp Register
    volatile uint32 DPLL_TS_T_OLD_1;                                 //[0xF0128404] : DPLL Previous Signal TRIGGER Time Stamp Register
    volatile uint32 DPLL_FTV_T;                                      //[0xF0128408] : DPLL Actual Signal TRIGGER Filter Value Register
    volatile uint32 RESERVED25[1];                                   //[0xF012840C...0xF012840F] : reserved space
    volatile uint32 DPLL_TS_S_OLD_0;                                 //[0xF0128410] : DPLL Previous Signal STATE Time Stamp Register
    volatile uint32 DPLL_TS_S_OLD_1;                                 //[0xF0128414] : DPLL Previous Signal STATE Time Stamp Register
    volatile uint32 DPLL_FTV_S;                                      //[0xF0128418] : DPLL Actual Signal STATE Filter Value Register
    volatile uint32 RESERVED26[1];                                   //[0xF012841C...0xF012841F] : reserved space
    volatile uint32 DPLL_THMI;                                       //[0xF0128420] : DPLL TRIGGER hold time min value
    volatile uint32 DPLL_THMA;                                       //[0xF0128424] : DPLL TRIGGER Hold Time Max Value
    volatile uint32 DPLL_THVAL;                                      //[0xF0128428] : DPLL Measured Last Pulse Time from Valid to Invalid TRIGGER Slope
    volatile uint32 RESERVED27[1];                                   //[0xF012842C...0xF012842F] : reserved space
    volatile uint32 DPLL_TOV;                                        //[0xF0128430] : DPLL Time Out Value of active TRIGGER Slope
    volatile uint32 DPLL_TOV_S;                                      //[0xF0128434] : DPLL Time Out Value of active STATE Slope
    volatile uint32 DPLL_ADD_IN_CAL1;                                //[0xF0128438] : DPLL Calculated ADD_IN Value for SUB_INC1 Generation
    volatile uint32 DPLL_ADD_IN_CAL2;                                //[0xF012843C] : DPLL Calculated ADD_IN Value for SUB_INC2 Generation
    volatile uint32 DPLL_MPVAL1;                                     //[0xF0128440] : DPLL Missing Pulses to be Added/Subtracted Directly to SUB_INC1 and INC_CNT1 Once
    volatile uint32 DPLL_MPVAL2;                                     //[0xF0128444] : DPLL Missing Pulses to be Added/Subtracted Directly to SUB_INC2 and INC_CNT2 Once
    volatile uint32 DPLL_NMB_T_TAR;                                  //[0xF0128448] : DPLL Target Number of Pulses to be sent in normal mode Register
    volatile uint32 DPLL_NMB_T_TAR_OLD;                              //[0xF012844C] : DPLL Target Number of Pulses to be sent in normal mode Register
    volatile uint32 DPLL_NMB_S_TAR;                                  //[0xF0128450] : DPLL Target Number of Pulses to be sent in emergency mode Register
    volatile uint32 DPLL_NMB_S_TAR_OLD;                              //[0xF0128454] : DPLL Target Number of Pulses to be sent in emergency mode Register
    volatile uint32 RESERVED28[2];                                   //[0xF0128458...0xF012845F] : reserved space
    volatile uint32 DPLL_RCDT_TX;                                    //[0xF0128460] : DPLL Reciprocal Value of Expected Increment Duration TRIGGER
    volatile uint32 DPLL_RCDT_SX;                                    //[0xF0128464] : DPLL Reciprocal Value of Expected Increment Duration STATE
    volatile uint32 DPLL_RCDT_TX_NOM;                                //[0xF0128468] : DPLL Reciprocal Value of the Expected Nominal Increment Duration TRIGGER
    volatile uint32 DPLL_RCDT_SX_NOM;                                //[0xF012846C] : DPLL Reciprocal Value of the Expected Nominal Increment Duration STATE
    volatile uint32 DPLL_RDT_T_ACTUAL;                               //[0xF0128470] : DPLL Actual Reciprocal Value of TRIGGER
    volatile uint32 DPLL_RDT_S_ACTUAL;                               //[0xF0128474] : DPLL Actual Reciprocal Value of STATE
    volatile uint32 DPLL_DT_T_ACTUAL;                                //[0xF0128478] : DPLL Duration of Last TRIGGER Increment
    volatile uint32 DPLL_DT_S_ACTUAL;                                //[0xF012847C] : DPLL Duration of Last STATE Increment [DT_S_ACT]
    volatile uint32 DPLL_EDT_T;                                      //[0xF0128480] : DPLL Difference of prediction to actual value of the last TRIGGER increment
    volatile uint32 DPLL_MEDT_T;                                     //[0xF0128484] : DPLL Weighted difference of Prediction up to the Last TRIGGER Increment
    volatile uint32 DPLL_EDT_S;                                      //[0xF0128488] : DPLL Difference of Prediction to actual value for Last STATE Increment
    volatile uint32 DPLL_MEDT_S;                                     //[0xF012848C] : DPLL Weighted difference of Prediction up to the Last STATE Increment
    volatile uint32 DPLL_CDT_TX;                                     //[0xF0128490] : DPLL Prediction of the actual TRIGGER Increment
    volatile uint32 DPLL_CDT_SX;                                     //[0xF0128494] : DPLL Prediction of the actual STATE Increment
    volatile uint32 DPLL_CDT_TX_NOM;                                 //[0xF0128498] : DPLL Prediction of the nominal TRIGGER Increment duration
    volatile uint32 DPLL_CDT_SX_NOM;                                 //[0xF012849C] : DPLL Prediction of the nominal STATE increment duration
    volatile uint32 DPLL_TLR;                                        //[0xF01284A0] : DPLL TRIGGER locking range
    volatile uint32 DPLL_SLR;                                        //[0xF01284A4] : DPLL STATE Locking Range
    volatile uint32 RESERVED29[22];                                  //[0xF01284A8...0xF01284FF] : reserved space
    volatile uint32 DPLL_PDT_T[32];                                  //[0xF0128500...0xF012857C] : DPLL Projected TRIGGER Increment Sum Relat0ons for Action_i
    volatile uint32 RESERVED30[16];                                  //[0xF0128580...0xF01285BF] : reserved space
    volatile uint32 DPLL_MLS1;                                       //[0xF01285C0] : DPLL Calculated Number of Sub-Pulses between Two STATE Events
    volatile uint32 DPLL_MLS2;                                       //[0xF01285C4] : DPLL Calculated Number of Sub-Pulses between Two STATE Events
    volatile uint32 DPLL_CNT_NUM_1;                                  //[0xF01285C8] : DPLL Number of Sub-Pulses of SUB_INC1 in Continuous Mode
    volatile uint32 DPLL_CNT_NUM_2;                                  //[0xF01285CC] : DPLL Number of Sub-Pulses of SUB_INC2 in Continuous Mode
    volatile uint32 DPLL_PVT;                                        //[0xF01285D0] : DPLL Plausibility Value of Next Active TRIGGER Slope
    volatile uint32 RESERVED31[3];                                   //[0xF01285D4...0xF01285DF] : reserved space
    volatile uint32 DPLL_PSTC;                                       //[0xF01285E0] : DPLL Actual Calculated Position Stamp of Last TRIGGER Input
    volatile uint32 DPLL_PSSC;                                       //[0xF01285E4] : DPLL Accurate Calculated Position Stamp of Last STATE Input
    volatile uint32 DPLL_PSTM_OLD_1;                                 //[0xF01285E8] : DPLL Measured Position Stamp of Last But One TRIGGER Input
    volatile uint32 DPLL_PSTM_OLD_0;                                 //[0xF01285EC] : DPLL Measured Position Stamp of Last But One TRIGGER Input
    volatile uint32 DPLL_PSSM_OLD_1;                                 //[0xF01285F0] : DPLL Measured Position Stamp of Last But One STATE Input
    volatile uint32 DPLL_PSSM_OLD_0;                                 //[0xF01285F4] : DPLL Measured Position Stamp of Last But One STATE Input
    volatile uint32 DPLL_NMB_T;                                      //[0xF01285F8] : DPLL Number of Pulses of Current Increment in Normal Mode
    volatile uint32 DPLL_NMB_S;                                      //[0xF01285FC] : DPLL Number of Pulses of Current Increment in Emergency Mode
    volatile uint32 DPLL_RR1C[128];
    volatile uint32 DPLL_RR1C_part2[128];
    volatile uint32 RESERVED32[256];                                 //[0xF0128A00...0xF0128DFF] : reserved space
    volatile uint32 DPLL_TSAC[32];                                   //[0xF0128E00...0xF0128E7C] : DPLL Calculate T0me Stamp Register
    volatile uint32 DPLL_PSAC[32];                                   //[0xF0128E80...0xF0128EFC] : DPLL Calculated Pos0tion Value Register
    volatile uint32 DPLL_ACB[8];                                     //[0xF0128F00...0xF0128F1C] : DPLL Act0on Control i Register
    volatile uint32 RESERVED33[3128];                                //[0xF0128F20...0xF012BFFF] : reserved space
    volatile uint32 DPLL_RR2[4096];                                  //[0xF012C000...0xF012FFFF]
    rba_Reg_GTM_Mcs_tun            MCS[6];
    volatile uint32 RESERVED35[2048];
    rba_Reg_GTM_Mcs_Mem_tst        MCS_MEM[6];
    volatile uint32 RESERVED36[57152];                               //[0xF0160800...0xF019FCFF] : reserved space
    volatile uint32 CLC;                                             //[0xF019FD00] : Clock Control Register
    volatile uint32 RESERVED37[3];                                   //[0xF019FD04...0xF019FD0F] : reserved space
    volatile uint32 TIMINSEL[6];                                     //[0xF019FD10...0xF019FD24] : TIM0 Input Select Register
    volatile uint32 RESERVED38[2];                                   //[0xF019FD28...0xF019FD2F] : reserved space
    volatile uint32 TOUTSEL[17];                                     //[0xF019FD30...0xF019FD70] : Timer Output Select Register
    volatile uint32 RESERVED39[2];                                   //[0xF019FD74...0xF019FD7B] : reserved space
    volatile uint32 DSADCINSEL0;                                     //[0xF019FD7C] : DSADC Input Select 0 Register
    volatile uint32 DSADCINSEL1;                                     //[0xF019FD80] : DSADC Input Select 1 Register
    volatile uint32 DSADCINSEL2;                                     //[0xF019FD84] : DSADC Input Select 2 Register
    volatile uint32 DSADCOUTSEL00;                                   //[0xF019FD88] : DSADC Output Select 00 Register
    volatile uint32 DSADCOUTSEL01;                                   //[0xF019FD8C] : DSADC Output Select 00 Register
    volatile uint32 DSADCOUTSEL10;                                   //[0xF019FD90] : DSADC Output Select 10 Register
    volatile uint32 DSADCOUTSEL11;                                   //[0xF019FD94] : DSADC Output Select 11 Register
    volatile uint32 RESERVED40[2];                                   //[0xF019FD98...0xF019FD9F] : reserved space
    volatile uint32 CANOUTSEL;                                       //[0xF019FDA0] : CAN Output Select Register
    volatile uint32 PSI5OUTSEL0;                                     //[0xF019FDA4] : PSI5 Output Select 0 Register
    volatile uint32 PSI5SOUTSEL;                                     //[0xF019FDA8] : PSI5-S Output Select Register
    volatile uint32 RESERVED41[1];                                   //[0xF019FDAC...0xF019FDAF] : reserved space
    volatile uint32 ADCTRIG0OUT0;                                    //[0xF019FDB0] : ADC Trigger 0 Output Select 0 Register
    volatile uint32 ADCTRIG0OUT1;                                    //[0xF019FDB4] : ADC Trigger 0 Output Select 0 Register
    volatile uint32 ADCTRIG1OUT0;                                    //[0xF019FDB8] : ADC Trigger 1 Output Select 0 Register
    volatile uint32 ADCTRIG1OUT1;                                    //[0xF019FDBC] : ADC Trigger 1 Output Select 0 Register
    volatile uint32 RESERVED42[1];                                   //[0xF019FDC0...0xF019FDC3] : reserved space
    volatile uint32 OTBU0T;                                          //[0xF019FDC4] : OCDS TBU0 Trigger Register
    volatile uint32 OTBU1T;                                          //[0xF019FDC8] : OCDS TBU1 Trigger Register
    volatile uint32 OTBU2T;                                          //[0xF019FDCC] : OCDS TBU2 Trigger Register
    volatile uint32 OTSS;                                            //[0xF019FDD0] : OCDS Trigger Set Select Register
    volatile uint32 OTSC0;                                           //[0xF019FDD4] : OCDS Trigger Set Control 0 Register
    volatile uint32 OTSC1;                                           //[0xF019FDD8] : OCDS Trigger Set Control 0 Register
    volatile uint32 ODA;                                             //[0xF019FDDC] : OCDS Debug Access Register
    volatile uint32 RESERVED43[2];                                   //[0xF019FDE0...0xF019FDE7] : reserved space
    volatile uint32 OCS;                                             //[0xF019FDE8] : OCDS Control and Status
    volatile uint32 KRSTCLR;                                         //[0xF019FDEC] : Kernel Reset Status Clear Register
    volatile uint32 KRST1;                                           //[0xF019FDF0] : Kernel Reset Register 1
    volatile uint32 KRST0;                                           //[0xF019FDF4] : Kernel Reset Register 0
    volatile uint32 ACCEN1;                                          //[0xF019FDF8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF019FDFC] : Access Enable Register 0
    volatile uint32 DXOUTCON;                                        //[0xF019FE00] : Data Exchange Output Control Register
    volatile uint32 TRIGOUT[6];                                      //[0xF019FE04...0xF019FE18] : Trigger Output 0 Register 0
    volatile uint32 RESERVED44[10];                                  //[0xF019FE1C...0xF019FE43] : reserved space
    volatile uint32 TRIGOUT10;                                       //[0xF019FE44] : Trigger Output 0 Register 0
    volatile uint32 TRIGOUT11;                                       //[0xF019FE48] : Trigger Output 0 Register 1
    volatile uint32 TRIGOUT12;                                       //[0xF019FE4C] : Trigger Output 0 Register 2
    volatile uint32 TRIGOUT13;                                       //[0xF019FE50] : Trigger Output 0 Register 3
    volatile uint32 TRIGOUT14;                                       //[0xF019FE54] : Trigger Output 0 Register 4
    volatile uint32 TRIGOUT15;                                       //[0xF019FE58] : Trigger Output 0 Register 5
    volatile uint32 RESERVED45[5];                                   //[0xF019FE5C...0xF019FE6F] : reserved space
    volatile uint32 MCSINTSTAT;                                      //[0xF019FE70] : MCS Interrupt Status Register
    volatile uint32 MCSINTCLR;                                       //[0xF019FE74] : MCS Interrupt Clear Register
    volatile uint32 RESERVED46[6];                                   //[0xF019FE78...0xF019FE8F] : reserved space
    volatile uint32 DXINCON;                                         //[0xF019FE90] : Data Exchange Input Control Register
    volatile uint32 DATAIN[6];                                       //[0xF019FE94...0xF019FEA8] : Data I0put 0 n Register
    volatile uint32 RESERVED47[10];                                  //[0xF019FEAC...0xF019FED3] : reserved space
    volatile uint32 DATAIN10;                                        //[0xF019FED4] : Data I0put n Register
    volatile uint32 DATAIN11;                                        //[0xF019FED8] : Data I1put n Register
    volatile uint32 DATAIN12;                                        //[0xF019FEDC] : Data I2put n Register
    volatile uint32 DATAIN13;                                        //[0xF019FEE0] : Data I3put n Register
    volatile uint32 DATAIN14;                                        //[0xF019FEE4] : Data I4put n Register
    volatile uint32 DATAIN15;                                        //[0xF019FEE8] : Data I5put n Register
    volatile uint32 RESERVED48[5];                                   //[0xF019FEEC...0xF019FEFF] : reserved space
    rba_Reg_GTM_Msc_SetReg_tst     MSCSET[6];
    rba_Reg_GTM_Msc_InputReg_tst   MSC[3];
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

/* RBA_REG_GTM_REV_YEAR (R) */
#define RBA_REG_GTM_REV_YEAR_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_REV_YEAR_LEN                                           RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_REV_NO (R) */
#define RBA_REG_GTM_REV_NO_POS                                             RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_REV_NO_LEN                                             RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_REV_MINOR (R) */
#define RBA_REG_GTM_REV_MINOR_POS                                          RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_REV_MINOR_LEN                                          RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_REV_MAJOR (R) */
#define RBA_REG_GTM_REV_MAJOR_POS                                          RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_REV_MAJOR_LEN                                          RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_REV_DEV_CODE0 (R) */
#define RBA_REG_GTM_REV_DEV_CODE0_POS                                      RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_REV_DEV_CODE0_LEN                                      RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_REV_DEV_CODE1 (R) */
#define RBA_REG_GTM_REV_DEV_CODE1_POS                                      RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_REV_DEV_CODE1_LEN                                      RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_REV_DEV_CODE2 (R) */
#define RBA_REG_GTM_REV_DEV_CODE2_POS                                      RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_REV_DEV_CODE2_LEN                                      RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_RST_RST (W) */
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

/* RBA_REG_GTM_AEI_ADDR_XPT_TO_ADDR (R) */
#define RBA_REG_GTM_AEI_ADDR_XPT_TO_ADDR_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_AEI_ADDR_XPT_TO_ADDR_LEN                               RBA_REG_GTM_UL(20)

/* RBA_REG_GTM_AEI_ADDR_XPT_TO_W1R0 (R) */
#define RBA_REG_GTM_AEI_ADDR_XPT_TO_W1R0_POS                               RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_AEI_ADDR_XPT_TO_W1R0_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_NOTIFY_AEI_TO_XPT (RWH) */
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_TO_XPT_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_TO_XPT_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_NOTIFY_AEI_USP_ADDR (RWH) */
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_USP_ADDR_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_USP_ADDR_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_NOTIFY_AEI_IM_ADDR (RWH) */
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_IM_ADDR_POS                             RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_IM_ADDR_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_NOTIFY_AEI_USP_BE (RWH) */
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

/* RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_TO_XPT (W) */
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_TO_XPT_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_TO_XPT_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_USP_ADDR (W) */
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_USP_ADDR_POS                       RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_USP_ADDR_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_IM_ADDR (W) */
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_IM_ADDR_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_IM_ADDR_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_USP_BE (W) */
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

/* RBA_REG_GTM_BRIDGE_MODE_MODE_UP_PGR (R) */
#define RBA_REG_GTM_BRIDGE_MODE_MODE_UP_PGR_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_BRIDGE_MODE_MODE_UP_PGR_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRIDGE_MODE_BUFF_OVL (RWH) */
#define RBA_REG_GTM_BRIDGE_MODE_BUFF_OVL_POS                               RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_BRIDGE_MODE_BUFF_OVL_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRIDGE_MODE_SYNC_INPUT_REG (RW) */
#define RBA_REG_GTM_BRIDGE_MODE_SYNC_INPUT_REG_POS                         RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_BRIDGE_MODE_SYNC_INPUT_REG_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRIDGE_MODE_BRG_RST (W) */
#define RBA_REG_GTM_BRIDGE_MODE_BRG_RST_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_BRIDGE_MODE_BRG_RST_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRIDGE_MODE_BUFF_DPT (R) */
#define RBA_REG_GTM_BRIDGE_MODE_BUFF_DPT_POS                               RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_BRIDGE_MODE_BUFF_DPT_LEN                               RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_BRIDGE_PTR1_NEW_TRAN_PTR (R) */
#define RBA_REG_GTM_BRIDGE_PTR1_NEW_TRAN_PTR_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRIDGE_PTR1_NEW_TRAN_PTR_LEN                           RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_BRIDGE_PTR1_FIRST_RSP_PTR (R) */
#define RBA_REG_GTM_BRIDGE_PTR1_FIRST_RSP_PTR_POS                          RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_BRIDGE_PTR1_FIRST_RSP_PTR_LEN                          RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_BRIDGE_PTR1_TRAN_IN_PGR (R) */
#define RBA_REG_GTM_BRIDGE_PTR1_TRAN_IN_PGR_POS                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_BRIDGE_PTR1_TRAN_IN_PGR_LEN                            RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_BRIDGE_PTR1_ABT_TRAN_PGR (R) */
#define RBA_REG_GTM_BRIDGE_PTR1_ABT_TRAN_PGR_POS                           RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_BRIDGE_PTR1_ABT_TRAN_PGR_LEN                           RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_BRIDGE_PTR1_FBC (R) */
#define RBA_REG_GTM_BRIDGE_PTR1_FBC_POS                                    RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_BRIDGE_PTR1_FBC_LEN                                    RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_BRIDGE_PTR1_RSP_TRAN_RDY (R) */
#define RBA_REG_GTM_BRIDGE_PTR1_RSP_TRAN_RDY_POS                           RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_BRIDGE_PTR1_RSP_TRAN_RDY_LEN                           RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_BRIDGE_PTR2_TRAN_IN_PGR2 (R) */
#define RBA_REG_GTM_BRIDGE_PTR2_TRAN_IN_PGR2_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRIDGE_PTR2_TRAN_IN_PGR2_LEN                           RBA_REG_GTM_UL(5)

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

/* RBA_REG_GTM_TIM5_AUX_IN_SRC_SRC_CH0 (RW) */
#define RBA_REG_GTM_TIM5_AUX_IN_SRC_SRC_CH0_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIM5_AUX_IN_SRC_SRC_CH0_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM5_AUX_IN_SRC_SRC_CH1 (RW) */
#define RBA_REG_GTM_TIM5_AUX_IN_SRC_SRC_CH1_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIM5_AUX_IN_SRC_SRC_CH1_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM5_AUX_IN_SRC_SRC_CH2 (RW) */
#define RBA_REG_GTM_TIM5_AUX_IN_SRC_SRC_CH2_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIM5_AUX_IN_SRC_SRC_CH2_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM5_AUX_IN_SRC_SRC_CH3 (RW) */
#define RBA_REG_GTM_TIM5_AUX_IN_SRC_SRC_CH3_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIM5_AUX_IN_SRC_SRC_CH3_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM5_AUX_IN_SRC_SRC_CH4 (RW) */
#define RBA_REG_GTM_TIM5_AUX_IN_SRC_SRC_CH4_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIM5_AUX_IN_SRC_SRC_CH4_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM5_AUX_IN_SRC_SRC_CH5 (RW) */
#define RBA_REG_GTM_TIM5_AUX_IN_SRC_SRC_CH5_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIM5_AUX_IN_SRC_SRC_CH5_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM5_AUX_IN_SRC_SRC_CH6 (RW) */
#define RBA_REG_GTM_TIM5_AUX_IN_SRC_SRC_CH6_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TIM5_AUX_IN_SRC_SRC_CH6_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIM5_AUX_IN_SRC_SRC_CH7 (RW) */
#define RBA_REG_GTM_TIM5_AUX_IN_SRC_SRC_CH7_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_TIM5_AUX_IN_SRC_SRC_CH7_LEN                            RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_MON_STATUS_ACT_CMU0 (RWH) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU0_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU0_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU1 (RWH) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU1_POS                                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU1_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU2 (RWH) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU2_POS                                RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU3 (RWH) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU3_POS                                RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU3_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU4 (RWH) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU4_POS                                RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU4_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU5 (RWH) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU5_POS                                RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU5_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU6 (RWH) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU6_POS                                RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU6_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU7 (RWH) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU7_POS                                RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU7_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMUFX0 (RWH) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX0_POS                              RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX0_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMUFX1 (RWH) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX1_POS                              RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX1_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMUFX2 (RWH) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX2_POS                              RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX2_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMUFX3 (RWH) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX3_POS                              RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX3_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMUFX4 (RWH) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX4_POS                              RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX4_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_CMP_ERR (R) */
#define RBA_REG_GTM_MON_STATUS_CMP_ERR_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MON_STATUS_CMP_ERR_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_MCS0_ERR (R) */
#define RBA_REG_GTM_MON_STATUS_MCS0_ERR_POS                                RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_MON_STATUS_MCS0_ERR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_MCS1_ERR (R) */
#define RBA_REG_GTM_MON_STATUS_MCS1_ERR_POS                                RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_MON_STATUS_MCS1_ERR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_MCS2_ERR (R) */
#define RBA_REG_GTM_MON_STATUS_MCS2_ERR_POS                                RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_MON_STATUS_MCS2_ERR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_MCS3_ERR (R) */
#define RBA_REG_GTM_MON_STATUS_MCS3_ERR_POS                                RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_MON_STATUS_MCS3_ERR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_MCS4_ERR (R) */
#define RBA_REG_GTM_MON_STATUS_MCS4_ERR_POS                                RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_MON_STATUS_MCS4_ERR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_MCS5_ERR (R) */
#define RBA_REG_GTM_MON_STATUS_MCS5_ERR_POS                                RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_MON_STATUS_MCS5_ERR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_0 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_0_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_1 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_1_POS                             RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_1_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_2 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_2_POS                             RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_2_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_3 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_3_POS                             RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_3_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_4 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_4_POS                             RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_4_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_5 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_5_POS                             RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_5_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_6 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_6_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_6_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_7 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_7_POS                             RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_7_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_0 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_0_POS                             RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_1 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_1_POS                             RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_1_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_2 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_2_POS                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_2_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_3 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_3_POS                             RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_3_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_4 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_4_POS                             RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_4_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_5 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_5_POS                             RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_5_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_6 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_6_POS                             RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_6_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_7 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_7_POS                             RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_7_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_0 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_0_POS                             RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_1 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_1_POS                             RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_1_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_2 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_2_POS                             RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_2_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_3 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_3_POS                             RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_3_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_4 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_4_POS                             RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_4_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_5 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_5_POS                             RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_5_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_6 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_6_POS                             RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_6_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_7 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_7_POS                             RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_7_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_0 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_0_POS                             RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_1 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_1_POS                             RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_1_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_2 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_2_POS                             RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_2_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_3 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_3_POS                             RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_3_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_4 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_4_POS                             RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_4_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_5 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_5_POS                             RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_5_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_6 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_6_POS                             RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_6_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_7 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_7_POS                             RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_7_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_0 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_0_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_1 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_1_POS                             RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_1_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_2 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_2_POS                             RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_2_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_3 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_3_POS                             RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_3_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_4 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_4_POS                             RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_4_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_5 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_5_POS                             RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_5_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_6 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_6_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_6_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_7 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_7_POS                             RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_4_7_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_0 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_0_POS                             RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_1 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_1_POS                             RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_1_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_2 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_2_POS                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_2_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_3 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_3_POS                             RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_3_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_4 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_4_POS                             RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_4_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_5 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_5_POS                             RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_5_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_6 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_6_POS                             RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_6_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_7 (RWH) */
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_7_POS                             RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_MON_ACTIVITY_1_MCA_5_7_LEN                             RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC0 (RWH) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC0_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC0_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC1 (RWH) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC1_POS                               RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC1_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC2 (RWH) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC2_POS                               RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC2_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC3 (RWH) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC3_POS                               RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC3_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC4 (RWH) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC4_POS                               RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC4_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC5 (RWH) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC5_POS                               RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC5_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC6 (RWH) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC6_POS                               RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC6_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC7 (RWH) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC7_POS                               RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC7_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC8 (RWH) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC8_POS                               RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC8_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC9 (RWH) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC9_POS                               RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC9_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC10 (RWH) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC10_POS                              RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC10_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC11 (RWH) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC11_POS                              RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC11_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC0 (RWH) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC0_POS                               RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC0_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC1 (RWH) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC1_POS                               RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC1_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC2 (RWH) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC2_POS                               RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC2_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC3 (RWH) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC3_POS                               RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC3_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC4 (RWH) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC4_POS                               RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC4_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC5 (RWH) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC5_POS                               RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC5_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC6 (RWH) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC6_POS                               RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC6_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC7 (RWH) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC7_POS                               RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC7_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC8 (RWH) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC8_POS                               RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC8_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC9 (RWH) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC9_POS                               RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC9_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC10 (RWH) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC10_POS                              RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC10_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC11 (RWH) */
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

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC0 (W) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC0_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC0_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC1 (W) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC1_POS                          RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC1_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC2 (W) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC2_POS                          RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC2_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC3 (W) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC3_POS                          RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC3_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC4 (W) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC4_POS                          RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC4_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC5 (W) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC5_POS                          RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC5_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC6 (W) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC6_POS                          RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC6_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC7 (W) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC7_POS                          RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC7_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC8 (W) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC8_POS                          RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC8_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC9 (W) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC9_POS                          RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC9_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC10 (W) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC10_POS                         RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC10_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC11 (W) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC11_POS                         RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC11_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC0 (W) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC0_POS                          RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC0_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC1 (W) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC1_POS                          RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC1_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC2 (W) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC2_POS                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC2_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC3 (W) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC3_POS                          RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC3_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC4 (W) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC4_POS                          RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC4_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC5 (W) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC5_POS                          RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC5_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC6 (W) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC6_POS                          RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC6_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC7 (W) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC7_POS                          RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC7_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC8 (W) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC8_POS                          RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC8_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC9 (W) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC9_POS                          RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC9_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC10 (W) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC10_POS                         RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC10_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC11 (W) */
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

/* RBA_REG_GTM_ARU_ACCESS_RREQ (RWH) */
#define RBA_REG_GTM_ARU_ACCESS_RREQ_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ARU_ACCESS_RREQ_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_ACCESS_WREQ (RWH) */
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

/* RBA_REG_GTM_ARU_DBG_DATA0_H_DATA (R) */
#define RBA_REG_GTM_ARU_DBG_DATA0_H_DATA_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DBG_DATA0_H_DATA_LEN                               RBA_REG_GTM_UL(29)

/* RBA_REG_GTM_ARU_DBG_DATA0_L_DATA (R) */
#define RBA_REG_GTM_ARU_DBG_DATA0_L_DATA_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DBG_DATA0_L_DATA_LEN                               RBA_REG_GTM_UL(29)

/* RBA_REG_GTM_ARU_DBG_ACCESS1_ADDR (RW) */
#define RBA_REG_GTM_ARU_DBG_ACCESS1_ADDR_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DBG_ACCESS1_ADDR_LEN                               RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_ARU_DBG_DATA1_H_DATA (R) */
#define RBA_REG_GTM_ARU_DBG_DATA1_H_DATA_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DBG_DATA1_H_DATA_LEN                               RBA_REG_GTM_UL(29)

/* RBA_REG_GTM_ARU_DBG_DATA1_L_DATA (R) */
#define RBA_REG_GTM_ARU_DBG_DATA1_L_DATA_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DBG_DATA1_L_DATA_LEN                               RBA_REG_GTM_UL(29)

/* RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA0 (RWH) */
#define RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA0_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA0_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA1 (RWH) */
#define RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA1_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA1_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_IRQ_NOTIFY_ACC_ACK (RWH) */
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

/* RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_NEW_DATA0 (W) */
#define RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_NEW_DATA0_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_NEW_DATA0_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_NEW_DATA (W) */
#define RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_NEW_DATA_POS                       RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_NEW_DATA_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_ACC_ACK (W) */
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

/* RBA_REG_GTM_BRC_IRQ_NOTIFY_DEST_ERR (RWH) */
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DEST_ERR_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DEST_ERR_LEN                            RBA_REG_GTM_UL(1)

/* Compatibility macro */

/* RBA_REG_GTM_BRC_IRQ_NOTIFY_DIDX (RWH) */
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DIDX_POS                                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DIDX_LEN                                RBA_REG_GTM_UL(12)

/* End of compatibility */

/* RBA_REG_GTM_BRC_IRQ_NOTIFY_DID0 (RWH) */
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DID0_POS                                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DID0_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_NOTIFY_DID1 (RWH) */
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DID1_POS                                RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DID1_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_NOTIFY_DID2 (RWH) */
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DID2_POS                                RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DID2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_NOTIFY_DID3 (RWH) */
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DID3_POS                                RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DID3_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_NOTIFY_DID4 (RWH) */
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DID4_POS                                RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DID4_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_NOTIFY_DID5 (RWH) */
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DID5_POS                                RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DID5_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_NOTIFY_DID6 (RWH) */
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DID6_POS                                RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DID6_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_NOTIFY_DID7 (RWH) */
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DID7_POS                                RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DID7_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_NOTIFY_DID8 (RWH) */
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DID8_POS                                RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DID8_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_NOTIFY_DID9 (RWH) */
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DID9_POS                                RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DID9_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_NOTIFY_DID10 (RWH) */
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DID10_POS                               RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DID10_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_NOTIFY_DID11 (RWH) */
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DID11_POS                               RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DID11_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DEST_ERR_EN (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DEST_ERR_EN_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRC_IRQ_EN_DEST_ERR_EN_LEN                             RBA_REG_GTM_UL(1)

/* Compatibility macro */

/* RBA_REG_GTM_BRC_IRQ_EN_DID_ENX (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_ENX_POS                                 RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_ENX_LEN                                 RBA_REG_GTM_UL(12)

/* End of compatibility */

/* RBA_REG_GTM_BRC_IRQ_EN_DID_EN0 (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_EN0_POS                                 RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_EN0_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_EN1 (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_EN1_POS                                 RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_EN1_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_EN2 (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_EN2_POS                                 RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_EN2_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_EN3 (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_EN3_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_EN3_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_EN4 (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_EN4_POS                                 RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_EN4_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_EN5 (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_EN5_POS                                 RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_EN5_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_EN6 (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_EN6_POS                                 RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_EN6_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_EN7 (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_EN7_POS                                 RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_EN7_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_EN8 (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_EN8_POS                                 RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_EN8_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_EN9 (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_EN9_POS                                 RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_EN9_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_EN10 (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_EN10_POS                                RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_EN10_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_EN11 (RW) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_EN11_POS                                RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_EN11_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DEST_ERR (W) */
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DEST_ERR_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DEST_ERR_LEN                       RBA_REG_GTM_UL(1)

/* Compatibility macro */

/* RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DIDX (W) */
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DIDX_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DIDX_LEN                           RBA_REG_GTM_UL(12)

/* End of compatibility */

/* RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID0 (W) */
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID0_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID0_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID1 (W) */
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID1_POS                           RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID1_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID2 (W) */
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID2_POS                           RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID2_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID3 (W) */
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID3_POS                           RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID3_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID4 (W) */
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID4_POS                           RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID4_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID5 (W) */
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID5_POS                           RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID5_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID6 (W) */
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID6_POS                           RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID6_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID7 (W) */
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID7_POS                           RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID7_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID8 (W) */
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID8_POS                           RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID8_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID9 (W) */
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID9_POS                           RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID9_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID10 (W) */
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID10_POS                          RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID10_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID11 (W) */
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID11_POS                          RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DID11_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_MODE_IRQ_MODE (RW) */
#define RBA_REG_GTM_BRC_IRQ_MODE_IRQ_MODE_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRC_IRQ_MODE_IRQ_MODE_LEN                              RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_BRC_RST_RST (W) */
#define RBA_REG_GTM_BRC_RST_RST_POS                                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRC_RST_RST_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DEST_ERR_EN (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DEST_ERR_EN_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRC_EIRQ_EN_DEST_ERR_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EN0 (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EN0_POS                                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EN0_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EN1 (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EN1_POS                                RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EN1_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EN2 (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EN2_POS                                RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EN2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EN3 (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EN3_POS                                RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EN3_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EN4 (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EN4_POS                                RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EN4_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EN5 (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EN5_POS                                RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EN5_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EN6 (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EN6_POS                                RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EN6_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EN7 (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EN7_POS                                RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EN7_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EN8 (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EN8_POS                                RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EN8_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EN9 (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EN9_POS                                RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EN9_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EN10 (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EN10_POS                               RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EN10_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_EIRQ_EN_DID_EN11 (RW) */
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EN11_POS                               RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_BRC_EIRQ_EN_DID_EN11_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_ARU_NEW_DATA0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_ARU_NEW_DATA0_IRQ_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_0_ARU_NEW_DATA0_IRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_ARU_NEW_DATA1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_ARU_NEW_DATA1_IRQ_POS                       RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_0_ARU_NEW_DATA1_IRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_ARU_ACC_ACK_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_ARU_ACC_ACK_IRQ_POS                         RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_0_ARU_ACC_ACK_IRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_BRC_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_BRC_IRQ_POS                                 RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_0_BRC_IRQ_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_AEI_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_AEI_IRQ_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_0_AEI_IRQ_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_CMP_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_CMP_IRQ_POS                                 RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_0_CMP_IRQ_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_SPE0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_SPE0_IRQ_POS                                RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_0_SPE0_IRQ_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_SPE1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_SPE1_IRQ_POS                                RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_0_SPE1_IRQ_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_SPE2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_SPE2_IRQ_POS                                RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_0_SPE2_IRQ_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_SPE3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_SPE3_IRQ_POS                                RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_0_SPE3_IRQ_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH0_IRQ_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH1_IRQ_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH2_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH3_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH4_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH5_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH6_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH7_IRQ_POS                            RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM1_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH0_IRQ_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM1_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH1_IRQ_POS                            RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM1_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH2_IRQ_POS                            RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM1_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH3_IRQ_POS                            RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM1_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH4_IRQ_POS                            RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM1_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH5_IRQ_POS                            RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM1_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH6_IRQ_POS                            RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM1_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH7_IRQ_POS                            RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_0_PSM1_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_DCG_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_DCG_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_DCG_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_EDI_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_EDI_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_EDI_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TIN_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TIN_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TIN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TAX_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TAX_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TAX_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_SIS_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SIS_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SIS_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TIS_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TIS_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TIS_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_MSI_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_MSI_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_MSI_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_MTI_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_MTI_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_MTI_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_SAS_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SAS_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SAS_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TAS_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TAS_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TAS_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_PWI_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_PWI_IRQ_POS                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_PWI_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_W2I_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_W2I_IRQ_POS                            RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_W2I_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_W1I_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_W1I_IRQ_POS                            RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_W1I_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_GLI_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_GLI_IRQ_POS                            RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_GLI_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_LLI_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_LLI_IRQ_POS                            RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_LLI_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_EI_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_EI_IRQ_POS                             RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_EI_IRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_GL2I_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_GL2I_IRQ_POS                           RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_GL2I_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_LL2I_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_LL2I_IRQ_POS                           RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_LL2I_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE0_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE1_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE2_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE3_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE4_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_CDIT_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_CDIT_IRQ_POS                           RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_CDIT_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_CDIS_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_CDIS_IRQ_POS                           RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_CDIS_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TORI_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TORI_IRQ_POS                           RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TORI_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_SORI_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SORI_IRQ_POS                           RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SORI_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH0_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH1_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH2_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH3_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH4_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH5_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH6_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH7_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH0_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH1_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH2_IRQ_POS                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH3_IRQ_POS                            RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH4_IRQ_POS                            RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH5_IRQ_POS                            RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH6_IRQ_POS                            RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH7_IRQ_POS                            RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH0_IRQ_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH1_IRQ_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH2_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH3_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH4_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH5_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH6_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH7_IRQ_POS                            RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH0_IRQ_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH1_IRQ_POS                            RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH2_IRQ_POS                            RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH3_IRQ_POS                            RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH4_IRQ_POS                            RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH5_IRQ_POS                            RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH6_IRQ_POS                            RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH7_IRQ_POS                            RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM4_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH0_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM4_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH1_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM4_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH2_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM4_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH3_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM4_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH4_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM4_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH5_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM4_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH6_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM4_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH7_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_3_TIM4_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM5_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH0_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM5_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH1_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM5_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH2_IRQ_POS                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM5_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH3_IRQ_POS                            RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM5_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH4_IRQ_POS                            RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM5_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH5_IRQ_POS                            RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM5_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH6_IRQ_POS                            RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_3_TIM5_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH7_IRQ_POS                            RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_3_TIM5_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH0_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH1_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH2_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH3_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH4_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH5_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH6_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH7_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH0_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH1_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH2_IRQ_POS                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH3_IRQ_POS                            RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH4_IRQ_POS                            RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH5_IRQ_POS                            RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH6_IRQ_POS                            RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH7_IRQ_POS                            RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH0_IRQ_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH1_IRQ_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH2_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH3_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH4_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH5_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH6_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH7_IRQ_POS                            RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH0_IRQ_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH1_IRQ_POS                            RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH2_IRQ_POS                            RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH3_IRQ_POS                            RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH4_IRQ_POS                            RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH5_IRQ_POS                            RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH6_IRQ_POS                            RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH7_IRQ_POS                            RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS4_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH0_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS4_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH1_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS4_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH2_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS4_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH3_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS4_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH4_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS4_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH5_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS4_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH6_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS4_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH7_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_5_MCS4_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS5_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH0_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS5_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH1_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS5_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH2_IRQ_POS                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS5_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH3_IRQ_POS                            RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS5_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH4_IRQ_POS                            RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS5_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH5_IRQ_POS                            RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS5_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH6_IRQ_POS                            RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_5_MCS5_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH7_IRQ_POS                            RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_5_MCS5_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH0_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH1_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH2_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH3_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH4_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH5_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH6_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH7_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH8_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH8_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH8_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH9_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH9_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH9_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH10_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH10_IRQ_POS                           RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH10_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH11_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH11_IRQ_POS                           RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH11_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH12_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH12_IRQ_POS                           RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH12_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH13_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH13_IRQ_POS                           RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH13_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH14_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH14_IRQ_POS                           RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH14_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH15_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH15_IRQ_POS                           RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH15_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH0_IRQ_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH1_IRQ_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH2_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH3_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH4_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH5_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH6_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH7_IRQ_POS                            RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH8_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH8_IRQ_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH8_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH9_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH9_IRQ_POS                            RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH9_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH10_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH10_IRQ_POS                           RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH10_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH11_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH11_IRQ_POS                           RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH11_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH12_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH12_IRQ_POS                           RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH12_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH13_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH13_IRQ_POS                           RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH13_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH14_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH14_IRQ_POS                           RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH14_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH15_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH15_IRQ_POS                           RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH15_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH0_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH1_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH2_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH3_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH4_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH5_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH6_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH7_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH8_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH8_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH8_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH9_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH9_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH9_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH10_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH10_IRQ_POS                           RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH10_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH11_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH11_IRQ_POS                           RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH11_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH12_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH12_IRQ_POS                           RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH12_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH13_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH13_IRQ_POS                           RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH13_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH14_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH14_IRQ_POS                           RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH14_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH15_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH15_IRQ_POS                           RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH15_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH0_IRQ_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH1_IRQ_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH2_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH3_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH4_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH5_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH6_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH7_IRQ_POS                            RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH8_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH8_IRQ_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH8_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH9_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH9_IRQ_POS                            RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH9_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH10_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH10_IRQ_POS                           RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH10_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH11_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH11_IRQ_POS                           RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH11_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH12_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH12_IRQ_POS                           RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH12_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH13_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH13_IRQ_POS                           RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH13_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH14_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH14_IRQ_POS                           RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH14_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM3_CH15_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH15_IRQ_POS                           RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_7_TOM3_CH15_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH0_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH1_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH2_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH3_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH4_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH5_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH6_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH7_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH8_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH8_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH8_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH9_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH9_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH9_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH10_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH10_IRQ_POS                           RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH10_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH11_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH11_IRQ_POS                           RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH11_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH12_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH12_IRQ_POS                           RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH12_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH13_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH13_IRQ_POS                           RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH13_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH14_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH14_IRQ_POS                           RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH14_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM4_CH15_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH15_IRQ_POS                           RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_8_TOM4_CH15_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH0_IRQ_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH1_IRQ_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH2_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH3_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH4_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH5_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH6_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH7_IRQ_POS                            RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH8_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH8_IRQ_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH8_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH9_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH9_IRQ_POS                            RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH9_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH10_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH10_IRQ_POS                           RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH10_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH11_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH11_IRQ_POS                           RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH11_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH12_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH12_IRQ_POS                           RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH12_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH13_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH13_IRQ_POS                           RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH13_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH14_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH14_IRQ_POS                           RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH14_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_8_TOM5_CH15_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH15_IRQ_POS                           RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_8_TOM5_CH15_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH0_IRQ_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH0_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH1_IRQ_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH1_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH2_IRQ_POS                           RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH2_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH3_IRQ_POS                           RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH3_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH4_IRQ_POS                           RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH4_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH5_IRQ_POS                           RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH5_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH6_IRQ_POS                           RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH6_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH7_IRQ_POS                           RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH7_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH0_IRQ_POS                           RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH0_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH1_IRQ_POS                           RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH1_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH2_IRQ_POS                           RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH2_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH3_IRQ_POS                           RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH3_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH4_IRQ_POS                           RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH4_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH5_IRQ_POS                           RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH5_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH6_IRQ_POS                           RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH6_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH7_IRQ_POS                           RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH7_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH0_IRQ_POS                           RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH0_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH1_IRQ_POS                           RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH1_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH2_IRQ_POS                           RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH2_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH3_IRQ_POS                           RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH3_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH4_IRQ_POS                           RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH4_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH5_IRQ_POS                           RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH5_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH6_IRQ_POS                           RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH6_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH7_IRQ_POS                           RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH7_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH0_IRQ_POS                           RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH0_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH1_IRQ_POS                           RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH1_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH2_IRQ_POS                           RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH2_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH3_IRQ_POS                           RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH3_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH4_IRQ_POS                           RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH4_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH5_IRQ_POS                           RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH5_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH6_IRQ_POS                           RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH6_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH7_IRQ_POS                           RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH7_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH0_IRQ_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH0_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH1_IRQ_POS                          RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH1_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH2_IRQ_POS                          RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH2_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH3_IRQ_POS                          RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH3_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH4_IRQ_POS                          RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH4_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH5_IRQ_POS                          RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH5_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH6_IRQ_POS                          RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH6_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH7_IRQ_POS                          RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH7_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH1_IRQ_POS                          RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH1_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH2_IRQ_POS                          RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH2_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH3_IRQ_POS                          RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH3_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH4_IRQ_POS                          RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH4_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH5_IRQ_POS                          RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH5_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH6_IRQ_POS                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH6_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH7_IRQ_POS                          RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM5_CH7_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH1_IRQ_POS                          RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH1_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH2_IRQ_POS                          RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH2_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH3_IRQ_POS                          RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH3_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH4_IRQ_POS                          RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH4_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH5_IRQ_POS                          RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH5_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH6_IRQ_POS                          RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH6_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH7_IRQ_POS                          RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM6_CH7_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH1_IRQ_POS                          RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH1_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH2_IRQ_POS                          RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH2_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH3_IRQ_POS                          RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH3_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH4_IRQ_POS                          RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH4_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH5_IRQ_POS                          RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH5_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH6_IRQ_POS                          RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH6_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH7_IRQ_POS                          RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM7_CH7_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH0_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH0_IRQ_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH0_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH1_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH1_IRQ_POS                          RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH1_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH2_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH2_IRQ_POS                          RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH2_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH3_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH3_IRQ_POS                          RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH3_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH4_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH4_IRQ_POS                          RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH4_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH5_IRQ_POS                          RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH5_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH6_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH6_IRQ_POS                          RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH6_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH7_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH7_IRQ_POS                          RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_11_ATOM8_CH7_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_GTM_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_MEI_GTM_EIRQ_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_MEI_GTM_EIRQ_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_BRC_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_MEI_BRC_EIRQ_POS                              RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_MEI_BRC_EIRQ_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_FIFO0_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_MEI_FIFO0_EIRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_MEI_FIFO0_EIRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_FIFO1_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_MEI_FIFO1_EIRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_MEI_FIFO1_EIRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_TIM0_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM0_EIRQ_POS                             RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM0_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_TIM1_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM1_EIRQ_POS                             RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM1_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_TIM2_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM2_EIRQ_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM2_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_TIM3_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM3_EIRQ_POS                             RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM3_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_TIM4_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM4_EIRQ_POS                             RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM4_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_TIM5_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM5_EIRQ_POS                             RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_MEI_TIM5_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_MCS0_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS0_EIRQ_POS                             RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS0_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_MCS1_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS1_EIRQ_POS                             RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS1_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_MCS2_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS2_EIRQ_POS                             RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS2_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_MCS3_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS3_EIRQ_POS                             RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS3_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_MCS4_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS4_EIRQ_POS                             RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS4_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_MCS5_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS5_EIRQ_POS                             RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_MEI_MCS5_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_SPE0_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_MEI_SPE0_EIRQ_POS                             RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_MEI_SPE0_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_SPE1_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_MEI_SPE1_EIRQ_POS                             RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_MEI_SPE1_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_SPE2_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_MEI_SPE2_EIRQ_POS                             RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_MEI_SPE2_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_SPE3_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_MEI_SPE3_EIRQ_POS                             RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_MEI_SPE3_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_CMP_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_MEI_CMP_EIRQ_POS                              RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_MEI_CMP_EIRQ_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_MEI_DPLL_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_MEI_DPLL_EIRQ_POS                             RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_MEI_DPLL_EIRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH0_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH0_EIRQ_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH0_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH1_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH1_EIRQ_POS                       RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH1_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH2_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH2_EIRQ_POS                       RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH2_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH3_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH3_EIRQ_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH3_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH4_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH4_EIRQ_POS                       RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH4_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH5_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH5_EIRQ_POS                       RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH5_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH6_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH6_EIRQ_POS                       RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH6_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH7_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH7_EIRQ_POS                       RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO0_CH7_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH0_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH0_EIRQ_POS                       RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH0_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH1_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH1_EIRQ_POS                       RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH1_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH2_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH2_EIRQ_POS                       RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH2_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH3_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH3_EIRQ_POS                       RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH3_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH4_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH4_EIRQ_POS                       RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH4_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH5_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH5_EIRQ_POS                       RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH5_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH6_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH6_EIRQ_POS                       RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH6_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH7_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH7_EIRQ_POS                       RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_CEI0_FIFO1_CH7_EIRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH0_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH0_EIRQ_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH1_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH1_EIRQ_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH2_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH2_EIRQ_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH3_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH3_EIRQ_POS                        RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH4_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH4_EIRQ_POS                        RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH5_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH5_EIRQ_POS                        RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH6_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH6_EIRQ_POS                        RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH7_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH7_EIRQ_POS                        RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM0_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH0_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH0_EIRQ_POS                        RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH1_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH1_EIRQ_POS                        RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH2_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH2_EIRQ_POS                        RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH3_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH3_EIRQ_POS                        RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH4_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH4_EIRQ_POS                        RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH5_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH5_EIRQ_POS                        RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH6_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH6_EIRQ_POS                        RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH7_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH7_EIRQ_POS                        RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM1_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH0_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH0_EIRQ_POS                        RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH1_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH1_EIRQ_POS                        RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH2_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH2_EIRQ_POS                        RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH3_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH3_EIRQ_POS                        RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH4_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH4_EIRQ_POS                        RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH5_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH5_EIRQ_POS                        RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH6_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH6_EIRQ_POS                        RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH7_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH7_EIRQ_POS                        RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM2_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH0_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH0_EIRQ_POS                        RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH1_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH1_EIRQ_POS                        RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH2_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH2_EIRQ_POS                        RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH3_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH3_EIRQ_POS                        RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH4_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH4_EIRQ_POS                        RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH5_IRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH5_IRQ_POS                         RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH5_IRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH6_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH6_EIRQ_POS                        RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH7_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH7_EIRQ_POS                        RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_CEI1_TIM3_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH0_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH0_EIRQ_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH1_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH1_EIRQ_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH2_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH2_EIRQ_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH3_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH3_EIRQ_POS                        RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH4_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH4_EIRQ_POS                        RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH5_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH5_EIRQ_POS                        RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH6_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH6_EIRQ_POS                        RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH7_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH7_EIRQ_POS                        RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM4_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH0_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH0_EIRQ_POS                        RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH1_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH1_EIRQ_POS                        RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH2_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH2_EIRQ_POS                        RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH3_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH3_EIRQ_POS                        RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH4_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH4_EIRQ_POS                        RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH5_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH5_EIRQ_POS                        RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH6_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH6_EIRQ_POS                        RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH7_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH7_EIRQ_POS                        RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_CEI2_TIM5_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH0_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH0_EIRQ_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH1_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH1_EIRQ_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH2_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH2_EIRQ_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH3_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH3_EIRQ_POS                        RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH4_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH4_EIRQ_POS                        RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH5_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH5_EIRQ_POS                        RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH6_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH6_EIRQ_POS                        RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH7_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH7_EIRQ_POS                        RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS0_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH0_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH0_EIRQ_POS                        RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH1_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH1_EIRQ_POS                        RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH2_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH2_EIRQ_POS                        RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH3_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH3_EIRQ_POS                        RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH4_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH4_EIRQ_POS                        RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH5_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH5_EIRQ_POS                        RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH6_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH6_EIRQ_POS                        RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH7_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH7_EIRQ_POS                        RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS1_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH0_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH0_EIRQ_POS                        RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH1_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH1_EIRQ_POS                        RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH2_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH2_EIRQ_POS                        RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH3_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH3_EIRQ_POS                        RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH4_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH4_EIRQ_POS                        RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH5_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH5_EIRQ_POS                        RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH6_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH6_EIRQ_POS                        RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH7_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH7_EIRQ_POS                        RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS2_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH0_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH0_EIRQ_POS                        RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH1_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH1_EIRQ_POS                        RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH2_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH2_EIRQ_POS                        RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH3_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH3_EIRQ_POS                        RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH4_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH4_EIRQ_POS                        RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH5_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH5_EIRQ_POS                        RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH6_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH6_EIRQ_POS                        RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH7_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH7_EIRQ_POS                        RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_CEI3_MCS3_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH0_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH0_EIRQ_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH1_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH1_EIRQ_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH2_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH2_EIRQ_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH3_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH3_EIRQ_POS                        RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH4_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH4_EIRQ_POS                        RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH5_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH5_EIRQ_POS                        RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH6_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH6_EIRQ_POS                        RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH7_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH7_EIRQ_POS                        RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS4_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH0_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH0_EIRQ_POS                        RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH0_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH1_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH1_EIRQ_POS                        RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH1_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH2_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH2_EIRQ_POS                        RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH2_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH3_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH3_EIRQ_POS                        RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH3_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH4_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH4_EIRQ_POS                        RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH4_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH5_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH5_EIRQ_POS                        RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH5_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH6_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH6_EIRQ_POS                        RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH6_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH7_EIRQ (RH) */
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH7_EIRQ_POS                        RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_CEI4_MCS5_CH7_EIRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_CTRL_STAT_SPE_EN (RW) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_SPE_EN_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE0_CTRL_STAT_SPE_EN_LEN                              RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_SPE0_CTRL_STAT_NIP (R) */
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

/* RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_NIPD (RWH) */
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_NIPD_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_NIPD_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_DCHG (RWH) */
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_DCHG_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_DCHG_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_PERR (RWH) */
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_PERR_POS                           RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_PERR_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_BIS (RWH) */
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_BIS_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_BIS_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_RCMP (RWH) */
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

/* RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_NIPD (W) */
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_NIPD_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_NIPD_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_DCHG (W) */
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_DCHG_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_DCHG_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_PERR (W) */
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_PERR_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_PERR_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_BIS (W) */
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_BIS_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_BIS_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_RCMP (W) */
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

/* RBA_REG_GTM_SPE1_CTRL_STAT_SPE_EN (RW) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_SPE_EN_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_CTRL_STAT_SPE_EN_LEN                              RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_SPE1_CTRL_STAT_NIP (R) */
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

/* RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_NIPD (RWH) */
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_NIPD_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_NIPD_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_DCHG (RWH) */
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_DCHG_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_DCHG_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_PERR (RWH) */
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_PERR_POS                           RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_PERR_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_BIS (RWH) */
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_BIS_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_BIS_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_RCMP (RWH) */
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

/* RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_NIPD (W) */
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_NIPD_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_NIPD_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_DCHG (W) */
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_DCHG_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_DCHG_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_PERR (W) */
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_PERR_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_PERR_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_BIS (W) */
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_BIS_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_BIS_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_RCMP (W) */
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

/* RBA_REG_GTM_SPE2_CTRL_STAT_SPE_EN (RW) */
#define RBA_REG_GTM_SPE2_CTRL_STAT_SPE_EN_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE2_CTRL_STAT_SPE_EN_LEN                              RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_SPE2_CTRL_STAT_NIP (R) */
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

/* RBA_REG_GTM_SPE2_OUT_PATx_SPE_OUT_PAT (RW) */
#define RBA_REG_GTM_SPE2_OUT_PATx_SPE_OUT_PAT_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE2_OUT_PATx_SPE_OUT_PAT_LEN                          RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE2_OUT_CTRL_SPE_OUT_CTRL (RW) */
#define RBA_REG_GTM_SPE2_OUT_CTRL_SPE_OUT_CTRL_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE2_OUT_CTRL_SPE_OUT_CTRL_LEN                         RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_NIPD (RWH) */
#define RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_NIPD_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_NIPD_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_DCHG (RWH) */
#define RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_DCHG_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_DCHG_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_PERR (RWH) */
#define RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_PERR_POS                           RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_PERR_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_BIS (RWH) */
#define RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_BIS_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_BIS_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_IRQ_NOTIFY_SPE_RCMP (RWH) */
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

/* RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_NIPD (W) */
#define RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_NIPD_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_NIPD_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_DCHG (W) */
#define RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_DCHG_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_DCHG_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_PERR (W) */
#define RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_PERR_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_PERR_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_BIS (W) */
#define RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_BIS_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_BIS_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE2_IRQ_FORCINT_TRG_SPE_RCMP (W) */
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

/* RBA_REG_GTM_SPE3_CTRL_STAT_SPE_EN (RW) */
#define RBA_REG_GTM_SPE3_CTRL_STAT_SPE_EN_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE3_CTRL_STAT_SPE_EN_LEN                              RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_SPE3_CTRL_STAT_NIP (R) */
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

/* RBA_REG_GTM_SPE3_OUT_PATx_SPE_OUT_PAT (RW) */
#define RBA_REG_GTM_SPE3_OUT_PATx_SPE_OUT_PAT_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE3_OUT_PATx_SPE_OUT_PAT_LEN                          RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE3_OUT_CTRL_SPE_OUT_CTRL (RW) */
#define RBA_REG_GTM_SPE3_OUT_CTRL_SPE_OUT_CTRL_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE3_OUT_CTRL_SPE_OUT_CTRL_LEN                         RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_NIPD (RWH) */
#define RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_NIPD_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_NIPD_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_DCHG (RWH) */
#define RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_DCHG_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_DCHG_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_PERR (RWH) */
#define RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_PERR_POS                           RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_PERR_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_BIS (RWH) */
#define RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_BIS_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_BIS_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_IRQ_NOTIFY_SPE_RCMP (RWH) */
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

/* RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_NIPD (W) */
#define RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_NIPD_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_NIPD_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_DCHG (W) */
#define RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_DCHG_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_DCHG_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_PERR (W) */
#define RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_PERR_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_PERR_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_BIS (W) */
#define RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_BIS_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_BIS_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE3_IRQ_FORCINT_TRG_SPE_RCMP (W) */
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

/* RBA_REG_GTM_TIMx_CHy_GPR0_GPR0 (R) */
#define RBA_REG_GTM_TIMx_CHy_GPR0_GPR0_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_GPR0_GPR0_LEN                                 RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHy_GPR0_ECNT (R) */
#define RBA_REG_GTM_TIMx_CHy_GPR0_ECNT_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMx_CHy_GPR0_ECNT_LEN                                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHy_GPRx_GPR1 (R) */
#define RBA_REG_GTM_TIMx_CHy_GPR1_GPR1_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_GPR1_GPR1_LEN                                 RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHy_GPR1_ECNT (R) */
#define RBA_REG_GTM_TIMx_CHy_GPR1_ECNT_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMx_CHy_GPR1_ECNT_LEN                                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHy_CNT_CNT (R) */
#define RBA_REG_GTM_TIMx_CHy_CNT_CNT_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_CNT_CNT_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHy_ECNT_ECNT (RH) */
#define RBA_REG_GTM_TIMx_CHy_ECNT_ECNT_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_ECNT_ECNT_LEN                                 RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TIMx_CHy_CNTS_CNTS (RW) */
#define RBA_REG_GTM_TIMx_CHy_CNTS_CNTS_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_CNTS_CNTS_LEN                                 RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHy_CNTS_ECNT (R) */
#define RBA_REG_GTM_TIMx_CHy_CNTS_ECNT_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMx_CHy_CNTS_ECNT_LEN                                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHy_TDUC_TO_CNT (RH) */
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

/* RBA_REG_GTM_TIMx_CHy_CTRL_TIM_EN (RWH) */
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

/* RBA_REG_GTM_TIMx_CHy_CTRL_TBU0X_SEL (RW) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_TBU0X_SEL_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_TIMx_CHy_CTRL_TBU0X_SEL_LEN                            RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL (RWH) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_ECNTOFL (RWH) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_ECNTOFL_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_ECNTOFL_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_CNTOFL (RWH) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_CNTOFL_POS                         RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_CNTOFL_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GPRZOFL (RWH) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GPRZOFL_POS                        RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GPRZOFL_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_TODET (RWH) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_TODET_POS                          RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_TODET_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GLITCHDET (RWH) */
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

/* RBA_REG_GTM_TIMx_CHy_IRQ_EN_GPRZOFL_IRQ_EN (RW) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_GPRZOFL_IRQ_EN_POS                     RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_GPRZOFL_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_EN_TODET_IRQ_EN (RW) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_TODET_IRQ_EN_POS                       RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_TODET_IRQ_EN_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_EN_GLITCHDET_IRQ_EN (RW) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_GLITCHDET_IRQ_EN_POS                   RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_GLITCHDET_IRQ_EN_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_NEWVAL (W) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_NEWVAL_POS                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_NEWVAL_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_ECNTOFL (W) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_ECNTOFL_POS                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_ECNTOFL_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_CNTOFL (W) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_CNTOFL_POS                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_CNTOFL_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_GPRZOFL (W) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_GPRZOFL_POS                   RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_GPRZOFL_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_TODET (W) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_TODET_POS                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_TODET_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_GLITCHDET (W) */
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

/* RBA_REG_GTM_TIMx_CHy_EIRQ_EN_GPRZOFL_EIRQ_EN (RW) */
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_GPRZOFL_EIRQ_EN_POS                   RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_GPRZOFL_EIRQ_EN_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_EIRQ_EN_TODET_EIRQ_EN (RW) */
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_TODET_EIRQ_EN_POS                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_CHy_EIRQ_EN_TODET_EIRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_EIRQ_EN_GLITCHDET_EIRQ_EN (RW) */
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

/* RBA_REG_GTM_TIMx_RST_RST_CH0 (W) */
#define RBA_REG_GTM_TIMx_RST_RST_CH0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_RST_RST_CH0_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_RST_RST_CH1 (W) */
#define RBA_REG_GTM_TIMx_RST_RST_CH1_POS                                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_RST_RST_CH1_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_RST_RST_CH2 (W) */
#define RBA_REG_GTM_TIMx_RST_RST_CH2_POS                                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIMx_RST_RST_CH2_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_RST_RST_CH3 (W) */
#define RBA_REG_GTM_TIMx_RST_RST_CH3_POS                                   RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIMx_RST_RST_CH3_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_RST_RST_CH4 (W) */
#define RBA_REG_GTM_TIMx_RST_RST_CH4_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_RST_RST_CH4_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_RST_RST_CH5 (W) */
#define RBA_REG_GTM_TIMx_RST_RST_CH5_POS                                   RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIMx_RST_RST_CH5_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_RST_RST_CH6 (W) */
#define RBA_REG_GTM_TIMx_RST_RST_CH6_POS                                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TIMx_RST_RST_CH6_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_RST_RST_CH7 (W) */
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

/* RBA_REG_GTM_TOMx_CHy_SRx_SR0 (RW) */
#define RBA_REG_GTM_TOMx_CHy_SRx_SR0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_SRx_SR0_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TOMx_CHy_SRx_SR1 (RW) */
#define RBA_REG_GTM_TOMx_CHy_SRx_SR1_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_SRx_SR1_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TOMx_CH0_CMx_CM0 (RW) */
#define RBA_REG_GTM_TOMx_CHy_CMx_CM0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_CMx_CM0_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TOMx_CHy_CMx_CM1 (RW) */
#define RBA_REG_GTM_TOMx_CHy_CMx_CM1_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_CMx_CM1_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TOMx_CHy_CN0_CN0 (RW) */
#define RBA_REG_GTM_TOMx_CHy_CN0_CN0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_CN0_CN0_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TOMx_CHy_STAT_OL (R) */
#define RBA_REG_GTM_TOMx_CHy_STAT_OL_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_STAT_OL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_IRQ_NOTIFY_CCU0TC (RWH) */
#define RBA_REG_GTM_TOMx_CHy_IRQ_NOTIFY_CCU0TC_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_IRQ_NOTIFY_CCU0TC_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_IRQ_NOTIFY_CCU1TC (RWH) */
#define RBA_REG_GTM_TOMx_CHy_IRQ_NOTIFY_CCU1TC_POS                         RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TOMx_CHy_IRQ_NOTIFY_CCU1TC_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_IRQ_EN_CCU0TC_IRQ_EN (RW) */
#define RBA_REG_GTM_TOMx_CHy_IRQ_EN_CCU0TC_IRQ_EN_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_IRQ_EN_CCU0TC_IRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_IRQ_EN_CCU1TC_IRQ_EN (RW) */
#define RBA_REG_GTM_TOMx_CHy_IRQ_EN_CCU1TC_IRQ_EN_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TOMx_CHy_IRQ_EN_CCU1TC_IRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_IRQ_FORCINT_TRG_CCU0TC0 (W) */
#define RBA_REG_GTM_TOMx_CHy_IRQ_FORCINT_TRG_CCU0TC0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_IRQ_FORCINT_TRG_CCU0TC0_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_IRQ_FORCINT_TRG_CCU1TC0 (W) */
#define RBA_REG_GTM_TOMx_CHy_IRQ_FORCINT_TRG_CCU1TC0_POS                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TOMx_CHy_IRQ_FORCINT_TRG_CCU1TC0_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_IRQ_MODE_IRQ_MODE (RW) */
#define RBA_REG_GTM_TOMx_CHy_IRQ_MODE_IRQ_MODE_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_IRQ_MODE_IRQ_MODE_LEN                         RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_HOST_TRIG (W) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_HOST_TRIG_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_HOST_TRIG_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH0 (W) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH0_POS                         RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH0_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH1 (W) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH1_POS                         RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH1_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH2 (W) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH2_POS                         RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH2_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH3 (W) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH3_POS                         RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH3_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH4 (W) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH4_POS                         RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH4_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH5 (W) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH5_POS                         RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH5_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH6 (W) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH6_POS                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH6_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH7 (W) */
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

/* RBA_REG_GTM_TOMx_TGCy_ACT_TB_TB_TRIG (RWH) */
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

/* RBA_REG_GTM_ATOMx_CHy_CTRL_CLK_SRC (RW) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_CLK_SRC_POS                             RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_CLK_SRC_LEN                             RBA_REG_GTM_UL(3)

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

/* RBA_REG_GTM_ATOM0_CH0_SR0_SR0 (RW) */
#define RBA_REG_GTM_ATOM0_CH0_SR0_SR0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOM0_CH0_SR0_SR0_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ATOM0_CH0_SR1_SR1 (RW) */
#define RBA_REG_GTM_ATOM0_CH0_SR1_SR1_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOM0_CH0_SR1_SR1_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ATOM0_CH0_CM0_CM0 (RW) */
#define RBA_REG_GTM_ATOM0_CH0_CM0_CM0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOM0_CH0_CM0_CM0_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ATOM0_CH0_CM1_CM1 (RW) */
#define RBA_REG_GTM_ATOM0_CH0_CM1_CM1_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOM0_CH0_CM1_CM1_LEN                                  RBA_REG_GTM_UL(24)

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

/* RBA_REG_GTM_ATOMx_CHy_STAT_OL (R) */
#define RBA_REG_GTM_ATOMx_CHy_STAT_OL_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_STAT_OL_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_STAT_ACBI (R) */
#define RBA_REG_GTM_ATOMx_CHy_STAT_ACBI_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ATOMx_CHy_STAT_ACBI_LEN                                RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_ATOMx_CHy_STAT_DV (R) */
#define RBA_REG_GTM_ATOMx_CHy_STAT_DV_POS                                  RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ATOMx_CHy_STAT_DV_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_STAT_WRF (RWH) */
#define RBA_REG_GTM_ATOMx_CHy_STAT_WRF_POS                                 RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ATOMx_CHy_STAT_WRF_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_STAT_ACBO (R) */
#define RBA_REG_GTM_ATOMx_CHy_STAT_ACBO_POS                                RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ATOMx_CHy_STAT_ACBO_LEN                                RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU0TC (RWH) */
#define RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU0TC_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU0TC_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU1TC (RWH) */
#define RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU1TC_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU1TC_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_IRQ_EN_CCU0TC_IRQ_EN (RW) */
#define RBA_REG_GTM_ATOMx_CHy_IRQ_EN_CCU0TC_IRQ_EN_POS                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_IRQ_EN_CCU0TC_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_IRQ_EN_CCU1TC_IRQ_EN (RW) */
#define RBA_REG_GTM_ATOMx_CHy_IRQ_EN_CCU1TC_IRQ_EN_POS                     RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ATOMx_CHy_IRQ_EN_CCU1TC_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_IRQ_FORCINT_TRG_CCU0TC (W) */
#define RBA_REG_GTM_ATOMx_CHy_IRQ_FORCINT_TRG_CCU0TC_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_IRQ_FORCINT_TRG_CCU0TC_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_IRQ_FORCINT_TRG_CCU1TC (W) */
#define RBA_REG_GTM_ATOMx_CHy_IRQ_FORCINT_TRG_CCU1TC_POS                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ATOMx_CHy_IRQ_FORCINT_TRG_CCU1TC_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_IRQ_MODE_IRQ_MODE (RW) */
#define RBA_REG_GTM_ATOMx_CHy_IRQ_MODE_IRQ_MODE_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_IRQ_MODE_IRQ_MODE_LEN                        RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_HOST_TRIG (W) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_HOST_TRIG_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_HOST_TRIG_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOM0_AGC_GLB_CTRL_HOST_TRIG (W) */
#define RBA_REG_GTM_ATOM0_AGC_GLB_CTRL_HOST_TRIG_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOM0_AGC_GLB_CTRL_HOST_TRIG_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH0 (W) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH0_POS                         RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH0_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH1 (W) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH1_POS                         RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH1_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH2 (W) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH2_POS                         RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH2_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH3 (W) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH3_POS                         RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH3_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH4 (W) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH4_POS                         RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH4_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH5 (W) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH5_POS                         RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH5_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH6 (W) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH6_POS                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH6_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH7 (W) */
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

/* RBA_REG_GTM_ATOMx_AGC_ACT_TB_TB_TRIG (RWH) */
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

/* RBA_REG_GTM_AFDx_CHy_BUF_ACC_DATA (RW) */
#define RBA_REG_GTM_AFDx_CHy_BUF_ACC_DATA_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_AFDx_CHy_BUF_ACC_DATA_LEN                              RBA_REG_GTM_UL(29)

/* RBA_REG_GTM_FIFOx_CHy_CTRL_RBM (RW) */
#define RBA_REG_GTM_FIFOx_CHy_CTRL_RBM_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_CTRL_RBM_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_CTRL_RAP (RW) */
#define RBA_REG_GTM_FIFOx_CHy_CTRL_RAP_POS                                 RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_FIFOx_CHy_CTRL_RAP_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_CTRL_FLUSH (W) */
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

/* RBA_REG_GTM_FIFOx_CHy_STATUS_EMPTY (R) */
#define RBA_REG_GTM_FIFOx_CHy_STATUS_EMPTY_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_STATUS_EMPTY_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_STATUS_FULL (R) */
#define RBA_REG_GTM_FIFOx_CHy_STATUS_FULL_POS                              RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_FIFOx_CHy_STATUS_FULL_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_STATUS_LOW_WM (R) */
#define RBA_REG_GTM_FIFOx_CHy_STATUS_LOW_WM_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHy_STATUS_LOW_WM_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_STATUS_UP_WM (R) */
#define RBA_REG_GTM_FIFOx_CHy_STATUS_UP_WM_POS                             RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_FIFOx_CHy_STATUS_UP_WM_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_FILL_LEVEL_LEVEL (R) */
#define RBA_REG_GTM_FIFOx_CHy_FILL_LEVEL_LEVEL_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_FILL_LEVEL_LEVEL_LEN                         RBA_REG_GTM_UL(11)

/* RBA_REG_GTM_FIFOx_CHy_WR_PTR_ADDR (R) */
#define RBA_REG_GTM_FIFOx_CHy_WR_PTR_ADDR_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_WR_PTR_ADDR_LEN                              RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHy_RD_PTR_ADDR (R) */
#define RBA_REG_GTM_FIFOx_CHy_RD_PTR_ADDR_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_RD_PTR_ADDR_LEN                              RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_EMPTY (RWH) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_EMPTY_POS                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_EMPTY_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_FULL (RWH) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_FULL_POS                     RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_FULL_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_LWM (RWH) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_LWM_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_LWM_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_UWM (RWH) */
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

/* RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_EMPTY (W) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_EMPTY_POS               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_EMPTY_LEN               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_FULL (W) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_FULL_POS                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_FULL_LEN                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_LWM (W) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_LWM_POS                 RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_LWM_LEN                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_UWM (W) */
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
#define RBA_REG_GTM_DPLL_CTRL_1_SYN_NT_LEN                                 RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_CTRL_1_LCD (RW) */
#define RBA_REG_GTM_DPLL_CTRL_1_LCD_POS                                    RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_CTRL_1_LCD_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SWR (W) */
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

/* RBA_REG_GTM_DPLL_CTRL_2_WAD0 (W) */
#define RBA_REG_GTM_DPLL_CTRL_2_WAD0_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_CTRL_2_WAD0_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_WAD1 (W) */
#define RBA_REG_GTM_DPLL_CTRL_2_WAD1_POS                                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_CTRL_2_WAD1_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_WAD2 (W) */
#define RBA_REG_GTM_DPLL_CTRL_2_WAD2_POS                                   RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_CTRL_2_WAD2_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_WAD3 (W) */
#define RBA_REG_GTM_DPLL_CTRL_2_WAD3_POS                                   RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_CTRL_2_WAD3_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_WAD4 (W) */
#define RBA_REG_GTM_DPLL_CTRL_2_WAD4_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_CTRL_2_WAD4_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_WAD5 (W) */
#define RBA_REG_GTM_DPLL_CTRL_2_WAD5_POS                                   RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_CTRL_2_WAD5_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_WAD6 (W) */
#define RBA_REG_GTM_DPLL_CTRL_2_WAD6_POS                                   RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_CTRL_2_WAD6_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_WAD7 (W) */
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

/* RBA_REG_GTM_DPLL_CTRL_3_WAD8 (W) */
#define RBA_REG_GTM_DPLL_CTRL_3_WAD8_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_CTRL_3_WAD8_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_WAD9 (W) */
#define RBA_REG_GTM_DPLL_CTRL_3_WAD9_POS                                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_CTRL_3_WAD9_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_WAD10 (W) */
#define RBA_REG_GTM_DPLL_CTRL_3_WAD10_POS                                  RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_CTRL_3_WAD10_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_WAD11 (W) */
#define RBA_REG_GTM_DPLL_CTRL_3_WAD11_POS                                  RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_CTRL_3_WAD11_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_WAD12 (W) */
#define RBA_REG_GTM_DPLL_CTRL_3_WAD12_POS                                  RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_CTRL_3_WAD12_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_WAD13 (W) */
#define RBA_REG_GTM_DPLL_CTRL_3_WAD13_POS                                  RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_CTRL_3_WAD13_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_WAD14 (W) */
#define RBA_REG_GTM_DPLL_CTRL_3_WAD14_POS                                  RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_CTRL_3_WAD14_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_WAD15 (W) */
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

/* RBA_REG_GTM_DPLL_CTRL_4_WAD16 (W) */
#define RBA_REG_GTM_DPLL_CTRL_4_WAD16_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_CTRL_4_WAD16_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_WAD17 (W) */
#define RBA_REG_GTM_DPLL_CTRL_4_WAD17_POS                                  RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_CTRL_4_WAD17_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_WAD18 (W) */
#define RBA_REG_GTM_DPLL_CTRL_4_WAD18_POS                                  RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_CTRL_4_WAD18_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_WAD19 (W) */
#define RBA_REG_GTM_DPLL_CTRL_4_WAD19_POS                                  RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_CTRL_4_WAD19_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_WAD20 (W) */
#define RBA_REG_GTM_DPLL_CTRL_4_WAD20_POS                                  RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_CTRL_4_WAD20_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_WAD21 (W) */
#define RBA_REG_GTM_DPLL_CTRL_4_WAD21_POS                                  RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_CTRL_4_WAD21_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_WAD22 (W) */
#define RBA_REG_GTM_DPLL_CTRL_4_WAD22_POS                                  RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_CTRL_4_WAD22_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_WAD23 (W) */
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

/* RBA_REG_GTM_DPLL_CTRL_5_WAD24 (W) */
#define RBA_REG_GTM_DPLL_CTRL_5_WAD24_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_CTRL_5_WAD24_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_5_WAD25 (W) */
#define RBA_REG_GTM_DPLL_CTRL_5_WAD25_POS                                  RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_CTRL_5_WAD25_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_5_WAD26 (W) */
#define RBA_REG_GTM_DPLL_CTRL_5_WAD26_POS                                  RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_CTRL_5_WAD26_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_5_WAD27 (W) */
#define RBA_REG_GTM_DPLL_CTRL_5_WAD27_POS                                  RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_CTRL_5_WAD27_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_5_WAD28 (W) */
#define RBA_REG_GTM_DPLL_CTRL_5_WAD28_POS                                  RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_CTRL_5_WAD28_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_5_WAD29 (W) */
#define RBA_REG_GTM_DPLL_CTRL_5_WAD29_POS                                  RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_CTRL_5_WAD29_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_5_WAD30 (W) */
#define RBA_REG_GTM_DPLL_CTRL_5_WAD30_POS                                  RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_CTRL_5_WAD30_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_5_WAD31 (W) */
#define RBA_REG_GTM_DPLL_CTRL_5_WAD31_POS                                  RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_CTRL_5_WAD31_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_ACT_STA_ACT_NI (RW) */
#define RBA_REG_GTM_DPLL_ACT_STA_ACT_NI_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACT_STA_ACT_NI_LEN                                RBA_REG_GTM_UL(32)

/* RBA_REG_GTM_DPLL_OSW_SWON_S (R) */
#define RBA_REG_GTM_DPLL_OSW_SWON_S_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_OSW_SWON_S_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_OSW_SWON_T (R) */
#define RBA_REG_GTM_DPLL_OSW_SWON_T_POS                                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_OSW_SWON_T_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_OSW_OSS (RW) */
#define RBA_REG_GTM_DPLL_OSW_OSS_POS                                       RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_OSW_OSS_LEN                                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DPLL_AOSV_2_AOSV_2A (R) */
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2A_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2A_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_AOSV_2_AOSV_2B (R) */
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2B_POS                                RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2B_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_AOSV_2_AOSV_2C (R) */
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2C_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2C_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_AOSV_2_AOSV_2D (R) */
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2D_POS                                RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2D_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_APT_WAPT (W) */
#define RBA_REG_GTM_DPLL_APT_WAPT_POS                                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_APT_WAPT_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_APT_APT (RW) */
#define RBA_REG_GTM_DPLL_APT_APT_POS                                       RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_APT_APT_LEN                                       RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_APT_WAPT_2B (W) */
#define RBA_REG_GTM_DPLL_APT_WAPT_2B_POS                                   RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_APT_WAPT_2B_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_APT_APT_2B (RW) */
#define RBA_REG_GTM_DPLL_APT_APT_2B_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_APT_APT_2B_LEN                                    RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_APS_WAPS (W) */
#define RBA_REG_GTM_DPLL_APS_WAPS_POS                                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_APS_WAPS_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_APS_APS (RW) */
#define RBA_REG_GTM_DPLL_APS_APS_POS                                       RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_APS_APS_LEN                                       RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_APS_WAPS_1C2 (W) */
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

/* RBA_REG_GTM_DPLL_NUTC_WNUT (W) */
#define RBA_REG_GTM_DPLL_NUTC_WNUT_POS                                     RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_DPLL_NUTC_WNUT_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_NUTC_WSYN (W) */
#define RBA_REG_GTM_DPLL_NUTC_WSYN_POS                                     RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_DPLL_NUTC_WSYN_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_NUTC_WVTN (W) */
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

/* RBA_REG_GTM_DPLL_NUSC_WNUS (W) */
#define RBA_REG_GTM_DPLL_NUSC_WNUS_POS                                     RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_DPLL_NUSC_WNUS_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_NUSC_WSYN (W) */
#define RBA_REG_GTM_DPLL_NUSC_WSYN_POS                                     RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_DPLL_NUSC_WSYN_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_NUSC_WVSN (W) */
#define RBA_REG_GTM_DPLL_NUSC_WVSN_POS                                     RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_DPLL_NUSC_WVSN_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_NTI_CNT_NTI_CNT (RW) */
#define RBA_REG_GTM_DPLL_NTI_CNT_NTI_CNT_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_NTI_CNT_NTI_CNT_LEN                               RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_PDI (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_PDI_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_PDI_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_PEI (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_PEI_POS                                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_PEI_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TINI (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TINI_POS                               RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TINI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TAXI (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TAXI_POS                               RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TAXI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_SISI (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_SISI_POS                               RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_SISI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TISI (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TISI_POS                               RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TISI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_MSI (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_MSI_POS                                RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_MSI_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_MTI (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_MTI_POS                                RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_MTI_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_SASI (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_SASI_POS                               RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_SASI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TASI (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TASI_POS                               RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TASI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_PWI (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_PWI_POS                                RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_PWI_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_W2I (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_W2I_POS                                RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_W2I_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_W1I (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_W1I_POS                                RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_W1I_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_GL1I (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_GL1I_POS                               RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_GL1I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_LL1I (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_LL1I_POS                               RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_LL1I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_EI (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_EI_POS                                 RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_EI_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_GL2I (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_GL2I_POS                               RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_GL2I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_LL2I (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_LL2I_POS                               RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_LL2I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE0I (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE0I_POS                               RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE0I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE1I (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE1I_POS                               RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE1I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE2I (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE2I_POS                               RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE2I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE3I (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE3I_POS                               RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE3I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE4I (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE4I_POS                               RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE4I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_CDTI (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_CDTI_POS                               RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_CDTI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_CDSI (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_CDSI_POS                               RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_CDSI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TORI (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TORI_POS                               RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TORI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_SORI (RWH) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_SORI_POS                               RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_SORI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_DCGI (RWH) */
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

/* RBA_REG_GTM_DPLL_IRQ_EN_TORI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_TORI_POS                                   RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_IRQ_EN_TORI_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_SORI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_SORI_POS                                   RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_IRQ_EN_SORI_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_DCGI (RW) */
#define RBA_REG_GTM_DPLL_IRQ_EN_DCGI_POS                                   RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_IRQ_EN_DCGI_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PDI (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PDI_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PDI_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PEI (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PEI_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PEI_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TINI (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TINI_POS                          RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TINI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TAXI (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TAXI_POS                          RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TAXI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SISI (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SISI_POS                          RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SISI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TISI (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TISI_POS                          RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TISI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_MSI (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_MSI_POS                           RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_MSI_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_MTI (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_MTI_POS                           RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_MTI_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SASI (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SASI_POS                          RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SASI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TASI (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TASI_POS                          RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TASI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PWI (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PWI_POS                           RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PWI_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_W2I (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_W2I_POS                           RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_W2I_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_W1I (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_W1I_POS                           RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_W1I_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_GL1I (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_GL1I_POS                          RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_GL1I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_LL1I (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_LL1I_POS                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_LL1I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_EI (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_EI_POS                            RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_EI_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_GL2I (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_GL2I_POS                          RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_GL2I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_LL2I (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_LL2I_POS                          RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_LL2I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE0I (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE0I_POS                          RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE0I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE1I (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE1I_POS                          RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE1I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE2I (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE2I_POS                          RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE2I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE3I (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE3I_POS                          RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE3I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE4I (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE4I_POS                          RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE4I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_CDTI (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_CDTI_POS                          RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_CDTI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_CDSI (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_CDSI_POS                          RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_CDSI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TORI (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TORI_POS                          RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TORI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SORI (W) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SORI_POS                          RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SORI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_DCGI (W) */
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

/* RBA_REG_GTM_DPLL_EIRQ_EN_TORI (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_TORI_POS                                  RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_EIRQ_EN_TORI_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_SORI (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_SORI_POS                                  RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_EIRQ_EN_SORI_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_EIRQ_EN_DCGI (RW) */
#define RBA_REG_GTM_DPLL_EIRQ_EN_DCGI_POS                                  RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_EIRQ_EN_DCGI_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_INC_CNT1_INC_CNT1 (RW) */
#define RBA_REG_GTM_DPLL_INC_CNT1_INC_CNT1_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_INC_CNT1_INC_CNT1_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_INC_CNT2_INC_CNT2 (RW) */
#define RBA_REG_GTM_DPLL_INC_CNT2_INC_CNT2_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_INC_CNT2_INC_CNT2_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_EXT (RW) */
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_EXT_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_EXT_LEN                           RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_STATUS (RWH) */
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_STATUS_POS                        RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_STATUS_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_OLD (RW) */
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_OLD_POS                           RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_OLD_LEN                           RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_EXT (RW) */
#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_EXT_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_EXT_LEN                          RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_STATUS (RWH) */
#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_STATUS_POS                       RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_STATUS_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_OLD (RW) */
#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_OLD_POS                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_OLD_LEN                          RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_TBU_TS0_T_TBU_TS0_T (RW) */
#define RBA_REG_GTM_TBU_TS0_T_TBU_TS0_T_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_TS0_T_TBU_TS0_T_LEN                                RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TBU_TS0_S_TBU_TS0_S (RW) */
#define RBA_REG_GTM_TBU_TS0_S_TBU_TS0_S_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_TS0_S_TBU_TS0_S_LEN                                RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ADD_IN_LD1_ADD_IN_LD_1 (RW) */
#define RBA_REG_GTM_ADD_IN_LD1_ADD_IN_LD_1_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ADD_IN_LD1_ADD_IN_LD_1_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ADD_IN_LD2_ADD_IN_LD_2 (RW) */
#define RBA_REG_GTM_ADD_IN_LD2_ADD_IN_LD_2_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ADD_IN_LD2_ADD_IN_LD_2_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_STATUS_CSO (RWH) */
#define RBA_REG_GTM_DPLL_STATUS_CSO_POS                                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_STATUS_CSO_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CTO (RWH) */
#define RBA_REG_GTM_DPLL_STATUS_CTO_POS                                    RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_STATUS_CTO_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CRO (RWH) */
#define RBA_REG_GTM_DPLL_STATUS_CRO_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_STATUS_CRO_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_RCS (RH) */
#define RBA_REG_GTM_DPLL_STATUS_RCS_POS                                    RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DPLL_STATUS_RCS_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_RCT (RWH) */
#define RBA_REG_GTM_DPLL_STATUS_RCT_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_STATUS_RCT_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_PSE (RWH) */
#define RBA_REG_GTM_DPLL_STATUS_PSE_POS                                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_STATUS_PSE_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_SOR (RH) */
#define RBA_REG_GTM_DPLL_STATUS_SOR_POS                                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_STATUS_SOR_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_MS (RH) */
#define RBA_REG_GTM_DPLL_STATUS_MS_POS                                     RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_STATUS_MS_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_TOR (RH) */
#define RBA_REG_GTM_DPLL_STATUS_TOR_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_STATUS_TOR_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_MT (RWH) */
#define RBA_REG_GTM_DPLL_STATUS_MT_POS                                     RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_STATUS_MT_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_RAM2_ERR (RWH) */
#define RBA_REG_GTM_DPLL_STATUS_RAM2_ERR_POS                               RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DPLL_STATUS_RAM2_ERR_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_LOW_RES (RWH) */
#define RBA_REG_GTM_DPLL_STATUS_LOW_RES_POS                                RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_DPLL_STATUS_LOW_RES_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CSVS (RH) */
#define RBA_REG_GTM_DPLL_STATUS_CSVS_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_STATUS_CSVS_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CSVT (RH) */
#define RBA_REG_GTM_DPLL_STATUS_CSVT_POS                                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_STATUS_CSVT_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CAIP2 (RH) */
#define RBA_REG_GTM_DPLL_STATUS_CAIP2_POS                                  RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_STATUS_CAIP2_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CAIP1 (RH) */
#define RBA_REG_GTM_DPLL_STATUS_CAIP1_POS                                  RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_STATUS_CAIP1_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_ISN (RH) */
#define RBA_REG_GTM_DPLL_STATUS_ISN_POS                                    RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_STATUS_ISN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_ITN (RH) */
#define RBA_REG_GTM_DPLL_STATUS_ITN_POS                                    RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_STATUS_ITN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_BWD2 (RH) */
#define RBA_REG_GTM_DPLL_STATUS_BWD2_POS                                   RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_STATUS_BWD2_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_BWD1 (RH) */
#define RBA_REG_GTM_DPLL_STATUS_BWD1_POS                                   RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_STATUS_BWD1_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_LOCK2 (RH) */
#define RBA_REG_GTM_DPLL_STATUS_LOCK2_POS                                  RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_STATUS_LOCK2_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_SYS (RH) */
#define RBA_REG_GTM_DPLL_STATUS_SYS_POS                                    RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_STATUS_SYS_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_SYT (RH) */
#define RBA_REG_GTM_DPLL_STATUS_SYT_POS                                    RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_STATUS_SYT_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_FSD (RH) */
#define RBA_REG_GTM_DPLL_STATUS_FSD_POS                                    RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DPLL_STATUS_FSD_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_FTD (RH) */
#define RBA_REG_GTM_DPLL_STATUS_FTD_POS                                    RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_DPLL_STATUS_FTD_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_LOCK1 (RH) */
#define RBA_REG_GTM_DPLL_STATUS_LOCK1_POS                                  RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_DPLL_STATUS_LOCK1_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_ERR (RH) */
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

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_MLT (R) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_MLT_POS                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_MLT_LEN                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IFP (R) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IFP_POS                     RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IFP_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_AMT (R) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_AMT_POS                     RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_AMT_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IDS (R) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IDS_POS                     RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IDS_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IDT (R) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IDT_POS                     RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IDT_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_RMO (R) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_RMO_POS                     RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_RMO_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IFP (R) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IFP_POS                       RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IFP_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_AMS (R) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_AMS_POS                       RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_AMS_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IDS (R) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IDS_POS                       RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IDS_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_RMO (R) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_RMO_POS                       RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_RMO_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DMO (R) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DMO_POS                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DMO_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_COA (R) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_COA_POS                     RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_COA_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PIT (R) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PIT_POS                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PIT_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SGE1 (R) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SGE1_POS                    RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SGE1_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DLM1 (R) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DLM1_POS                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DLM1_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PCM1 (R) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PCM1_POS                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PCM1_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_DMO (R) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_DMO_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_DMO_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_COA (R) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_COA_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_COA_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_PIT (R) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_PIT_POS                       RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_PIT_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SGE1 (R) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SGE1_POS                      RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SGE1_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_DLM1 (R) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_DLM1_POS                      RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_DLM1_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_PCM1 (R) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_PCM1_POS                      RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_PCM1_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SGE2 (R) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SGE2_POS                      RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SGE2_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_DLM2 (R) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_DLM2_POS                      RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_DLM2_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_PCM2 (R) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_PCM2_POS                      RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_PCM2_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SYN_NS (R) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SYN_NS_POS                    RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SYN_NS_LEN                    RBA_REG_GTM_UL(21)

/* RBA_REG_GTM_DPLL_RAM_INI_INIT_1A (R) */
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_1A_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_1A_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_RAM_INI_INIT_1B (R) */
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_1B_POS                               RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_1B_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_RAM_INI_INIT_2 (R) */
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_2_POS                                RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_RAM_INI_INIT_RAM (W) */
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_RAM_POS                              RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_RAM_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_PSAx_PSA (RW) */
#define RBA_REG_GTM_PSAx_PSA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSAx_PSA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLAx_DLA (RW) */
#define RBA_REG_GTM_DLAx_DLA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLAx_DLA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_NAx_DB (RW) */
#define RBA_REG_GTM_NAx_DB_POS                                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NAx_DB_LEN                                             RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NAx_DW (W) */
#define RBA_REG_GTM_NAx_DW_POS                                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NAx_DW_LEN                                             RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DTAx_DTA (RW) */
#define RBA_REG_GTM_DTAx_DTA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTAx_DTA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TS_T_OLD_0_TRIGGER_TS_OLD (RW) */
#define RBA_REG_GTM_TS_T_OLD_0_TRIGGER_TS_OLD_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TS_T_OLD_0_TRIGGER_TS_OLD_LEN                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TS_T_OLD_1_TRIGGER_TS_OLD (RW) */
#define RBA_REG_GTM_TS_T_OLD_1_TRIGGER_TS_OLD_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TS_T_OLD_1_TRIGGER_TS_OLD_LEN                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_FTV_T_TRIGGER_FT (RW) */
#define RBA_REG_GTM_FTV_T_TRIGGER_FT_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FTV_T_TRIGGER_FT_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TS_S_OLD_0_STATE_TS_OLD (RW) */
#define RBA_REG_GTM_TS_S_OLD_0_STATE_TS_OLD_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TS_S_OLD_0_STATE_TS_OLD_LEN                            RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TS_S_OLD_1_STATE_TS_OLD (RW) */
#define RBA_REG_GTM_TS_S_OLD_1_STATE_TS_OLD_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TS_S_OLD_1_STATE_TS_OLD_LEN                            RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_FTV_S_STATE_FT (RW) */
#define RBA_REG_GTM_FTV_S_STATE_FT_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FTV_S_STATE_FT_LEN                                     RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_THMI_THMI (RW) */
#define RBA_REG_GTM_THMI_THMI_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_THMI_THMI_LEN                                          RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_THMA_THMA (RW) */
#define RBA_REG_GTM_THMA_THMA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_THMA_THMA_LEN                                          RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_THVAL_THVAL (RW) */
#define RBA_REG_GTM_THVAL_THVAL_POS                                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_THVAL_THVAL_LEN                                        RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TOV_DB (RW) */
#define RBA_REG_GTM_TOV_DB_POS                                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOV_DB_LEN                                             RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_TOV_DW (RW) */
#define RBA_REG_GTM_TOV_DW_POS                                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOV_DW_LEN                                             RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_TOV_S_DB (RW) */
#define RBA_REG_GTM_TOV_S_DB_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOV_S_DB_LEN                                           RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_TOV_S_DW (RW) */
#define RBA_REG_GTM_TOV_S_DW_POS                                           RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOV_S_DW_LEN                                           RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_ADD_IN_CAL1_ADD_IN_CAL_1 (RW) */
#define RBA_REG_GTM_ADD_IN_CAL1_ADD_IN_CAL_1_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ADD_IN_CAL1_ADD_IN_CAL_1_LEN                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ADD_IN_CAL2_ADD_IN_CAL_2 (RW) */
#define RBA_REG_GTM_ADD_IN_CAL2_ADD_IN_CAL_2_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ADD_IN_CAL2_ADD_IN_CAL_2_LEN                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MPVAL1_MPVAL1 (RW) */
#define RBA_REG_GTM_MPVAL1_MPVAL1_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MPVAL1_MPVAL1_LEN                                      RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_MPVAL1_SIX1 (RW) */
#define RBA_REG_GTM_MPVAL1_SIX1_POS                                        RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MPVAL1_SIX1_LEN                                        RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_MPVAL2_MPVAL2 (RW) */
#define RBA_REG_GTM_MPVAL2_MPVAL2_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MPVAL2_MPVAL2_LEN                                      RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_MPVAL2_SIX2 (RW) */
#define RBA_REG_GTM_MPVAL2_SIX2_POS                                        RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MPVAL2_SIX2_LEN                                        RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_NMB_T_TAR_NMB_T_TAR (RW) */
#define RBA_REG_GTM_NMB_T_TAR_NMB_T_TAR_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NMB_T_TAR_NMB_T_TAR_LEN                                RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_NMB_T_TAR_OLD_NMB_T_TAR_OLD (RW) */
#define RBA_REG_GTM_NMB_T_TAR_OLD_NMB_T_TAR_OLD_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NMB_T_TAR_OLD_NMB_T_TAR_OLD_LEN                        RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_NMB_S_TAR_NMB_S_TAR (RW) */
#define RBA_REG_GTM_NMB_S_TAR_NMB_S_TAR_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NMB_S_TAR_NMB_S_TAR_LEN                                RBA_REG_GTM_UL(20)

/* RBA_REG_GTM_NMB_S_TAR_OLD_NMB_S_TAR_OLD (RW) */
#define RBA_REG_GTM_NMB_S_TAR_OLD_NMB_S_TAR_OLD_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NMB_S_TAR_OLD_NMB_S_TAR_OLD_LEN                        RBA_REG_GTM_UL(20)

/* RBA_REG_GTM_RCDT_TX_RCDT_TX (RW) */
#define RBA_REG_GTM_RCDT_TX_RCDT_TX_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_RCDT_TX_RCDT_TX_LEN                                    RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_RCDT_SX_RCDT_SX (RW) */
#define RBA_REG_GTM_RCDT_SX_RCDT_SX_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_RCDT_SX_RCDT_SX_LEN                                    RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_RCDT_TX_NOM_RCDT_TX_NOM (RW) */
#define RBA_REG_GTM_RCDT_TX_NOM_RCDT_TX_NOM_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_RCDT_TX_NOM_RCDT_TX_NOM_LEN                            RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_RCDT_SX_NOM_RCDT_SX_NOM (RW) */
#define RBA_REG_GTM_RCDT_SX_NOM_RCDT_SX_NOM_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_RCDT_SX_NOM_RCDT_SX_NOM_LEN                            RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_RDT_T_ACT_RDT_T_ACT (RW) */
#define RBA_REG_GTM_RDT_T_ACT_RDT_T_ACT_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_RDT_T_ACT_RDT_T_ACT_LEN                                RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_RDT_S_ACT_RDT_S_ACT (RW) */
#define RBA_REG_GTM_RDT_S_ACT_RDT_S_ACT_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_RDT_S_ACT_RDT_S_ACT_LEN                                RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DT_T_ACT_DT_T_ACT (RW) */
#define RBA_REG_GTM_DT_T_ACT_DT_T_ACT_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DT_T_ACT_DT_T_ACT_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DT_S_ACT_DT_S_ACT (RW) */
#define RBA_REG_GTM_DT_S_ACT_DT_S_ACT_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DT_S_ACT_DT_S_ACT_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_EDT_T_EDT_T (RW) */
#define RBA_REG_GTM_EDT_T_EDT_T_POS                                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_EDT_T_EDT_T_LEN                                        RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MEDT_T_MEDT_T (RW) */
#define RBA_REG_GTM_MEDT_T_MEDT_T_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MEDT_T_MEDT_T_LEN                                      RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_EDT_S_EDT_S (RW) */
#define RBA_REG_GTM_EDT_S_EDT_S_POS                                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_EDT_S_EDT_S_LEN                                        RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MEDT_S_MEDT_S (RW) */
#define RBA_REG_GTM_MEDT_S_MEDT_S_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MEDT_S_MEDT_S_LEN                                      RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CDT_TX_CDT_TX (RW) */
#define RBA_REG_GTM_CDT_TX_CDT_TX_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CDT_TX_CDT_TX_LEN                                      RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CDT_SX_CDT_SX (RW) */
#define RBA_REG_GTM_CDT_SX_CDT_SX_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CDT_SX_CDT_SX_LEN                                      RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CDT_TX_NOM_CDT_TX_NOM (RW) */
#define RBA_REG_GTM_CDT_TX_NOM_CDT_TX_NOM_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CDT_TX_NOM_CDT_TX_NOM_LEN                              RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CDT_SX_NOM_CDT_SX_NOM (RW) */
#define RBA_REG_GTM_CDT_SX_NOM_CDT_SX_NOM_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CDT_SX_NOM_CDT_SX_NOM_LEN                              RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TLR_TLR (RW) */
#define RBA_REG_GTM_TLR_TLR_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TLR_TLR_LEN                                            RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_SLR_SLR (RW) */
#define RBA_REG_GTM_SLR_SLR_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SLR_SLR_LEN                                            RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_PDT_Tx_DB (RW) */
#define RBA_REG_GTM_PDT_Tx_DB_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_Tx_DB_LEN                                          RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_Tx_DW (RW) */
#define RBA_REG_GTM_PDT_Tx_DW_POS                                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_Tx_DW_LEN                                          RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_MLS1_MLS1 (RW) */
#define RBA_REG_GTM_MLS1_MLS1_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MLS1_MLS1_LEN                                          RBA_REG_GTM_UL(18)

/* RBA_REG_GTM_MLS2_MLS2 (RW) */
#define RBA_REG_GTM_MLS2_MLS2_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MLS2_MLS2_LEN                                          RBA_REG_GTM_UL(18)

/* RBA_REG_GTM_CNT_NUM_1_CNT_NUM_1 (RW) */
#define RBA_REG_GTM_CNT_NUM_1_CNT_NUM_1_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CNT_NUM_1_CNT_NUM_1_LEN                                RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CNT_NUM_2_CNT_NUM_2 (RW) */
#define RBA_REG_GTM_CNT_NUM_2_CNT_NUM_2_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CNT_NUM_2_CNT_NUM_2_LEN                                RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PVT_PVT (RW) */
#define RBA_REG_GTM_PVT_PVT_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PVT_PVT_LEN                                            RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSTC_PSTC (RW) */
#define RBA_REG_GTM_PSTC_PSTC_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSTC_PSTC_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSSC_PSSC (RW) */
#define RBA_REG_GTM_PSSC_PSSC_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSSC_PSSC_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSTM_OLD_1_PSTM_OLD (RW) */
#define RBA_REG_GTM_PSTM_OLD_1_PSTM_OLD_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSTM_OLD_1_PSTM_OLD_LEN                                RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSTM_OLD_0_PSTM_OLD (RW) */
#define RBA_REG_GTM_PSTM_OLD_0_PSTM_OLD_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSTM_OLD_0_PSTM_OLD_LEN                                RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSSM_OLD_1_PSSM_OLD (RW) */
#define RBA_REG_GTM_PSSM_OLD_1_PSSM_OLD_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSSM_OLD_1_PSSM_OLD_LEN                                RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSSM_OLD_0_PSSM_OLD (RW) */
#define RBA_REG_GTM_PSSM_OLD_0_PSSM_OLD_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSSM_OLD_0_PSSM_OLD_LEN                                RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_NMB_T_NMB_T (RW) */
#define RBA_REG_GTM_NMB_T_NMB_T_POS                                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NMB_T_NMB_T_LEN                                        RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_NMB_S_NMB_S (RW) */
#define RBA_REG_GTM_NMB_S_NMB_S_POS                                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NMB_S_NMB_S_LEN                                        RBA_REG_GTM_UL(20)

/* RBA_REG_GTM_RDT_Sx_RDT_S (RW) */
#define RBA_REG_GTM_RDT_Sx_RDT_S_POS                                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_RDT_Sx_RDT_S_LEN                                       RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TSF_Sx_TSF_S (RW) */
#define RBA_REG_GTM_TSF_Sx_TSF_S_POS                                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TSF_Sx_TSF_S_LEN                                       RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ADT_Sx_PD_S (RW) */
#define RBA_REG_GTM_ADT_Sx_PD_S_POS                                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ADT_Sx_PD_S_LEN                                        RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_ADT_Sx_NS (RW) */
#define RBA_REG_GTM_ADT_Sx_NS_POS                                          RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ADT_Sx_NS_LEN                                          RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DT_Sx_DT_S (RW) */
#define RBA_REG_GTM_DT_Sx_DT_S_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DT_Sx_DT_S_LEN                                         RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSACx_TSAC (RW) */
#define RBA_REG_GTM_DPLL_TSACx_TSAC_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSACx_TSAC_LEN                                    RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSACx_PSAC (RW) */
#define RBA_REG_GTM_DPLL_PSACx_PSAC_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSACx_PSAC_LEN                                    RBA_REG_GTM_UL(24)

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

/* RBA_REG_GTM_MCSx_CHy_Rx_DATA (RW) */
#define RBA_REG_GTM_MCSx_CHy_Rx_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_Rx_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHy_CTRL_EN (RW) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_EN_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_CTRL_EN_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_IRQ (R) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_IRQ_POS                                  RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHy_CTRL_IRQ_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_ERR (R) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_ERR_POS                                  RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHy_CTRL_ERR_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_CY (R) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_CY_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCSx_CHy_CTRL_CY_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_Z (R) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_Z_POS                                    RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MCSx_CHy_CTRL_Z_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_V (R) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_V_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MCSx_CHy_CTRL_V_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_N (R) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_N_POS                                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MCSx_CHy_CTRL_N_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_CAT (R) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_CAT_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MCSx_CHy_CTRL_CAT_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_CWT (R) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_CWT_POS                                  RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MCSx_CHy_CTRL_CWT_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_SP_CNT (R) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_SP_CNT_POS                               RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MCSx_CHy_CTRL_SP_CNT_LEN                               RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_MCSx_CHy_ACB_ACB0 (R) */
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB0_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_ACB_ACB1 (R) */
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB1_POS                                  RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB1_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_ACB_ACB2 (R) */
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB2_POS                                  RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB2_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_ACB_ACB3 (R) */
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB3_POS                                  RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB3_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_ACB_ACB4 (R) */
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

/* RBA_REG_GTM_MCSx_CHy_PC_PC (RW) */
#define RBA_REG_GTM_MCSx_CHy_PC_PC_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_PC_PC_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_MCS_IRQ (RWH) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_MCS_IRQ_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_MCS_IRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_STK_ERR_IRQ (RWH) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_STK_ERR_IRQ_POS                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_STK_ERR_IRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_MEM_ERR_IRQ (RWH) */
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

/* RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_MCS_IRQ (W) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_MCS_IRQ_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_MCS_IRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_STK_ERR_IRQ (W) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_STK_ERR_IRQ_POS               RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_STK_ERR_IRQ_LEN               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_MEM_ERR_IRQ (W) */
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

/* RBA_REG_GTM_MCSx_CTRL_RAM_RST (R) */
#define RBA_REG_GTM_MCSx_CTRL_RAM_RST_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MCSx_CTRL_RAM_RST_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_RST0 (W) */
#define RBA_REG_GTM_MCSx_RST_RST0_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_RST_RST0_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_RST1 (W) */
#define RBA_REG_GTM_MCSx_RST_RST1_POS                                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_RST_RST1_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_RST2 (W) */
#define RBA_REG_GTM_MCSx_RST_RST2_POS                                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_RST_RST2_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_RST3 (W) */
#define RBA_REG_GTM_MCSx_RST_RST3_POS                                      RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MCSx_RST_RST3_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_RST4 (W) */
#define RBA_REG_GTM_MCSx_RST_RST4_POS                                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCSx_RST_RST4_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_RST5 (W) */
#define RBA_REG_GTM_MCSx_RST_RST5_POS                                      RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MCSx_RST_RST5_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_RST6 (W) */
#define RBA_REG_GTM_MCSx_RST_RST6_POS                                      RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MCSx_RST_RST6_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_RST7 (W) */
#define RBA_REG_GTM_MCSx_RST_RST7_POS                                      RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MCSx_RST_RST7_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CAT0 (RWH) */
#define RBA_REG_GTM_MCSx_RST_CAT0_POS                                      RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MCSx_RST_CAT0_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CAT1 (RWH) */
#define RBA_REG_GTM_MCSx_RST_CAT1_POS                                      RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MCSx_RST_CAT1_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CAT2 (RWH) */
#define RBA_REG_GTM_MCSx_RST_CAT2_POS                                      RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MCSx_RST_CAT2_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CAT3 (RWH) */
#define RBA_REG_GTM_MCSx_RST_CAT3_POS                                      RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_MCSx_RST_CAT3_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CAT4 (RWH) */
#define RBA_REG_GTM_MCSx_RST_CAT4_POS                                      RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MCSx_RST_CAT4_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CAT5 (RWH) */
#define RBA_REG_GTM_MCSx_RST_CAT5_POS                                      RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_MCSx_RST_CAT5_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CAT6 (RWH) */
#define RBA_REG_GTM_MCSx_RST_CAT6_POS                                      RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_MCSx_RST_CAT6_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CAT7 (RWH) */
#define RBA_REG_GTM_MCSx_RST_CAT7_POS                                      RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_MCSx_RST_CAT7_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CWT0 (RWH) */
#define RBA_REG_GTM_MCSx_RST_CWT0_POS                                      RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MCSx_RST_CWT0_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CWT1 (RWH) */
#define RBA_REG_GTM_MCSx_RST_CWT1_POS                                      RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_MCSx_RST_CWT1_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CWT2 (RWH) */
#define RBA_REG_GTM_MCSx_RST_CWT2_POS                                      RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_MCSx_RST_CWT2_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CWT3 (RWH) */
#define RBA_REG_GTM_MCSx_RST_CWT3_POS                                      RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_MCSx_RST_CWT3_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CWT4 (RWH) */
#define RBA_REG_GTM_MCSx_RST_CWT4_POS                                      RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_MCSx_RST_CWT4_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CWT5 (RWH) */
#define RBA_REG_GTM_MCSx_RST_CWT5_POS                                      RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_MCSx_RST_CWT5_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CWT6 (RWH) */
#define RBA_REG_GTM_MCSx_RST_CWT6_POS                                      RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_MCSx_RST_CWT6_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CWT7 (RWH) */
#define RBA_REG_GTM_MCSx_RST_CWT7_POS                                      RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_MCSx_RST_CWT7_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR0 (RWH) */
#define RBA_REG_GTM_MCSx_ERR_ERR0_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_ERR_ERR0_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR1 (RWH) */
#define RBA_REG_GTM_MCSx_ERR_ERR1_POS                                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_ERR_ERR1_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR2 (RWH) */
#define RBA_REG_GTM_MCSx_ERR_ERR2_POS                                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_ERR_ERR2_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR3 (RWH) */
#define RBA_REG_GTM_MCSx_ERR_ERR3_POS                                      RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MCSx_ERR_ERR3_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR4 (RWH) */
#define RBA_REG_GTM_MCSx_ERR_ERR4_POS                                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCSx_ERR_ERR4_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR5 (RWH) */
#define RBA_REG_GTM_MCSx_ERR_ERR5_POS                                      RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MCSx_ERR_ERR5_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR6 (RWH) */
#define RBA_REG_GTM_MCSx_ERR_ERR6_POS                                      RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MCSx_ERR_ERR6_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR7 (RWH) */
#define RBA_REG_GTM_MCSx_ERR_ERR7_POS                                      RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MCSx_ERR_ERR7_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CLC_DISR (RW) */
#define RBA_REG_GTM_CLC_DISR_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CLC_DISR_LEN                                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CLC_DISS (R) */
#define RBA_REG_GTM_CLC_DISS_POS                                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_CLC_DISS_LEN                                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CLC_EDIS (RW) */
#define RBA_REG_GTM_CLC_EDIS_POS                                           RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_CLC_EDIS_LEN                                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMxINSEL_CH0SEL (RW) */
#define RBA_REG_GTM_TIMxINSEL_CH0SEL_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMxINSEL_CH0SEL_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TIMxINSEL_CH1SEL (RW) */
#define RBA_REG_GTM_TIMxINSEL_CH1SEL_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMxINSEL_CH1SEL_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TIMxINSEL_CH2SEL (RW) */
#define RBA_REG_GTM_TIMxINSEL_CH2SEL_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TIMxINSEL_CH2SEL_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TIMxINSEL_CH3SEL (RW) */
#define RBA_REG_GTM_TIMxINSEL_CH3SEL_POS                                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TIMxINSEL_CH3SEL_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TIMxINSEL_CH4SEL (RW) */
#define RBA_REG_GTM_TIMxINSEL_CH4SEL_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TIMxINSEL_CH4SEL_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TIMxINSEL_CH5SEL (RW) */
#define RBA_REG_GTM_TIMxINSEL_CH5SEL_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_TIMxINSEL_CH5SEL_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TIMxINSEL_CH6SEL (RW) */
#define RBA_REG_GTM_TIMxINSEL_CH6SEL_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMxINSEL_CH6SEL_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TIMxINSEL_CH7SEL (RW) */
#define RBA_REG_GTM_TIMxINSEL_CH7SEL_POS                                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_TIMxINSEL_CH7SEL_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_TOUTSELx_SEL0 (RW) */
#define RBA_REG_GTM_TOUTSELx_SEL0_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOUTSELx_SEL0_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL1 (RW) */
#define RBA_REG_GTM_TOUTSELx_SEL1_POS                                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TOUTSELx_SEL1_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL2 (RW) */
#define RBA_REG_GTM_TOUTSELx_SEL2_POS                                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TOUTSELx_SEL2_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL3 (RW) */
#define RBA_REG_GTM_TOUTSELx_SEL3_POS                                      RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TOUTSELx_SEL3_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL4 (RW) */
#define RBA_REG_GTM_TOUTSELx_SEL4_POS                                      RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOUTSELx_SEL4_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL5 (RW) */
#define RBA_REG_GTM_TOUTSELx_SEL5_POS                                      RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOUTSELx_SEL5_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL6 (RW) */
#define RBA_REG_GTM_TOUTSELx_SEL6_POS                                      RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOUTSELx_SEL6_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL7 (RW) */
#define RBA_REG_GTM_TOUTSELx_SEL7_POS                                      RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOUTSELx_SEL7_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL8 (RW) */
#define RBA_REG_GTM_TOUTSELx_SEL8_POS                                      RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TOUTSELx_SEL8_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL9 (RW) */
#define RBA_REG_GTM_TOUTSELx_SEL9_POS                                      RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_TOUTSELx_SEL9_LEN                                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL10 (RW) */
#define RBA_REG_GTM_TOUTSELx_SEL10_POS                                     RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_TOUTSELx_SEL10_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL11 (RW) */
#define RBA_REG_GTM_TOUTSELx_SEL11_POS                                     RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_TOUTSELx_SEL11_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL12 (RW) */
#define RBA_REG_GTM_TOUTSELx_SEL12_POS                                     RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TOUTSELx_SEL12_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL13 (RW) */
#define RBA_REG_GTM_TOUTSELx_SEL13_POS                                     RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_TOUTSELx_SEL13_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL14 (RW) */
#define RBA_REG_GTM_TOUTSELx_SEL14_POS                                     RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_TOUTSELx_SEL14_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOUTSELx_SEL15 (RW) */
#define RBA_REG_GTM_TOUTSELx_SEL15_POS                                     RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_TOUTSELx_SEL15_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DSADCINSEL0_INSEL0 (RW) */
#define RBA_REG_GTM_DSADCINSEL0_INSEL0_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DSADCINSEL0_INSEL0_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL0_INSEL1 (RW) */
#define RBA_REG_GTM_DSADCINSEL0_INSEL1_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DSADCINSEL0_INSEL1_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL0_INSEL2 (RW) */
#define RBA_REG_GTM_DSADCINSEL0_INSEL2_POS                                 RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DSADCINSEL0_INSEL2_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL0_INSEL3 (RW) */
#define RBA_REG_GTM_DSADCINSEL0_INSEL3_POS                                 RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DSADCINSEL0_INSEL3_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL0_INSEL4 (RW) */
#define RBA_REG_GTM_DSADCINSEL0_INSEL4_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DSADCINSEL0_INSEL4_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL0_INSEL5 (RW) */
#define RBA_REG_GTM_DSADCINSEL0_INSEL5_POS                                 RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DSADCINSEL0_INSEL5_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL0_INSEL6 (RW) */
#define RBA_REG_GTM_DSADCINSEL0_INSEL6_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DSADCINSEL0_INSEL6_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL0_INSEL7 (RW) */
#define RBA_REG_GTM_DSADCINSEL0_INSEL7_POS                                 RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DSADCINSEL0_INSEL7_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL1_INSEL0 (RW) */
#define RBA_REG_GTM_DSADCINSEL1_INSEL0_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DSADCINSEL1_INSEL0_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL1_INSEL1 (RW) */
#define RBA_REG_GTM_DSADCINSEL1_INSEL1_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DSADCINSEL1_INSEL1_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL1_INSEL2 (RW) */
#define RBA_REG_GTM_DSADCINSEL1_INSEL2_POS                                 RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DSADCINSEL1_INSEL2_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL1_INSEL3 (RW) */
#define RBA_REG_GTM_DSADCINSEL1_INSEL3_POS                                 RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DSADCINSEL1_INSEL3_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL1_INSEL4 (RW) */
#define RBA_REG_GTM_DSADCINSEL1_INSEL4_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DSADCINSEL1_INSEL4_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL1_INSEL5 (RW) */
#define RBA_REG_GTM_DSADCINSEL1_INSEL5_POS                                 RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DSADCINSEL1_INSEL5_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL1_INSEL6 (RW) */
#define RBA_REG_GTM_DSADCINSEL1_INSEL6_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DSADCINSEL1_INSEL6_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL1_INSEL7 (RW) */
#define RBA_REG_GTM_DSADCINSEL1_INSEL7_POS                                 RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DSADCINSEL1_INSEL7_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL2_INSEL0 (RW) */
#define RBA_REG_GTM_DSADCINSEL2_INSEL0_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DSADCINSEL2_INSEL0_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL2_INSEL1 (RW) */
#define RBA_REG_GTM_DSADCINSEL2_INSEL1_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DSADCINSEL2_INSEL1_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL2_INSEL2 (RW) */
#define RBA_REG_GTM_DSADCINSEL2_INSEL2_POS                                 RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DSADCINSEL2_INSEL2_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL2_INSEL3 (RW) */
#define RBA_REG_GTM_DSADCINSEL2_INSEL3_POS                                 RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DSADCINSEL2_INSEL3_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL2_INSEL4 (RW) */
#define RBA_REG_GTM_DSADCINSEL2_INSEL4_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DSADCINSEL2_INSEL4_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL2_INSEL5 (RW) */
#define RBA_REG_GTM_DSADCINSEL2_INSEL5_POS                                 RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DSADCINSEL2_INSEL5_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL2_INSEL6 (RW) */
#define RBA_REG_GTM_DSADCINSEL2_INSEL6_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DSADCINSEL2_INSEL6_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCINSEL2_INSEL7 (RW) */
#define RBA_REG_GTM_DSADCINSEL2_INSEL7_POS                                 RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DSADCINSEL2_INSEL7_LEN                                 RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_DSADCOUTSEL00_SEL0 (RW) */
#define RBA_REG_GTM_DSADCOUTSEL00_SEL0_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DSADCOUTSEL00_SEL0_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL00_SEL1 (RW) */
#define RBA_REG_GTM_DSADCOUTSEL00_SEL1_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DSADCOUTSEL00_SEL1_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL00_SEL2 (RW) */
#define RBA_REG_GTM_DSADCOUTSEL00_SEL2_POS                                 RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DSADCOUTSEL00_SEL2_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL00_SEL3 (RW) */
#define RBA_REG_GTM_DSADCOUTSEL00_SEL3_POS                                 RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DSADCOUTSEL00_SEL3_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL00_SEL4 (RW) */
#define RBA_REG_GTM_DSADCOUTSEL00_SEL4_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DSADCOUTSEL00_SEL4_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL00_SEL5 (RW) */
#define RBA_REG_GTM_DSADCOUTSEL00_SEL5_POS                                 RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DSADCOUTSEL00_SEL5_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL00_SEL6 (RW) */
#define RBA_REG_GTM_DSADCOUTSEL00_SEL6_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DSADCOUTSEL00_SEL6_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL00_SEL7 (RW) */
#define RBA_REG_GTM_DSADCOUTSEL00_SEL7_POS                                 RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DSADCOUTSEL00_SEL7_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL01_SEL8 (RW) */
#define RBA_REG_GTM_DSADCOUTSEL01_SEL8_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DSADCOUTSEL01_SEL8_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL01_SEL9 (RW) */
#define RBA_REG_GTM_DSADCOUTSEL01_SEL9_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DSADCOUTSEL01_SEL9_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL10_SEL0 (RW) */
#define RBA_REG_GTM_DSADCOUTSEL10_SEL0_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DSADCOUTSEL10_SEL0_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL10_SEL1 (RW) */
#define RBA_REG_GTM_DSADCOUTSEL10_SEL1_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DSADCOUTSEL10_SEL1_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL10_SEL2 (RW) */
#define RBA_REG_GTM_DSADCOUTSEL10_SEL2_POS                                 RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DSADCOUTSEL10_SEL2_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL10_SEL3 (RW) */
#define RBA_REG_GTM_DSADCOUTSEL10_SEL3_POS                                 RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DSADCOUTSEL10_SEL3_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL10_SEL4 (RW) */
#define RBA_REG_GTM_DSADCOUTSEL10_SEL4_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DSADCOUTSEL10_SEL4_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL10_SEL5 (RW) */
#define RBA_REG_GTM_DSADCOUTSEL10_SEL5_POS                                 RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DSADCOUTSEL10_SEL5_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL10_SEL6 (RW) */
#define RBA_REG_GTM_DSADCOUTSEL10_SEL6_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DSADCOUTSEL10_SEL6_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL10_SEL7 (RW) */
#define RBA_REG_GTM_DSADCOUTSEL10_SEL7_POS                                 RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DSADCOUTSEL10_SEL7_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL11_SEL8 (RW) */
#define RBA_REG_GTM_DSADCOUTSEL11_SEL8_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DSADCOUTSEL11_SEL8_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DSADCOUTSEL11_SEL9 (RW) */
#define RBA_REG_GTM_DSADCOUTSEL11_SEL9_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DSADCOUTSEL11_SEL9_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_CANOUTSEL_SEL0 (RW) */
#define RBA_REG_GTM_CANOUTSEL_SEL0_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CANOUTSEL_SEL0_LEN                                     RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_CANOUTSEL_SEL1 (RW) */
#define RBA_REG_GTM_CANOUTSEL_SEL1_POS                                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_CANOUTSEL_SEL1_LEN                                     RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_CANOUTSEL_SEL2 (RW) */
#define RBA_REG_GTM_CANOUTSEL_SEL2_POS                                     RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_CANOUTSEL_SEL2_LEN                                     RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_CANOUTSEL_SEL3 (RW) */
#define RBA_REG_GTM_CANOUTSEL_SEL3_POS                                     RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_CANOUTSEL_SEL3_LEN                                     RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_CANOUTSEL_SEL4 (RW) */
#define RBA_REG_GTM_CANOUTSEL_SEL4_POS                                     RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_CANOUTSEL_SEL4_LEN                                     RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_CANOUTSEL_SEL5 (RW) */
#define RBA_REG_GTM_CANOUTSEL_SEL5_POS                                     RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_CANOUTSEL_SEL5_LEN                                     RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_CANOUTSEL_SEL6 (RW) */
#define RBA_REG_GTM_CANOUTSEL_SEL6_POS                                     RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_CANOUTSEL_SEL6_LEN                                     RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_CANOUTSEL_SEL7 (RW) */
#define RBA_REG_GTM_CANOUTSEL_SEL7_POS                                     RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_CANOUTSEL_SEL7_LEN                                     RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5OUTSEL0_SEL0 (RW) */
#define RBA_REG_GTM_PSI5OUTSEL0_SEL0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSI5OUTSEL0_SEL0_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5OUTSEL0_SEL1 (RW) */
#define RBA_REG_GTM_PSI5OUTSEL0_SEL1_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_PSI5OUTSEL0_SEL1_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5OUTSEL0_SEL2 (RW) */
#define RBA_REG_GTM_PSI5OUTSEL0_SEL2_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_PSI5OUTSEL0_SEL2_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5OUTSEL0_SEL3 (RW) */
#define RBA_REG_GTM_PSI5OUTSEL0_SEL3_POS                                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_PSI5OUTSEL0_SEL3_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5OUTSEL0_SEL4 (RW) */
#define RBA_REG_GTM_PSI5OUTSEL0_SEL4_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_PSI5OUTSEL0_SEL4_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5OUTSEL0_SEL5 (RW) */
#define RBA_REG_GTM_PSI5OUTSEL0_SEL5_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_PSI5OUTSEL0_SEL5_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5SOUTSEL_SEL0 (RW) */
#define RBA_REG_GTM_PSI5SOUTSEL_SEL0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSI5SOUTSEL_SEL0_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5SOUTSEL_SEL1 (RW) */
#define RBA_REG_GTM_PSI5SOUTSEL_SEL1_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_PSI5SOUTSEL_SEL1_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5SOUTSEL_SEL2 (RW) */
#define RBA_REG_GTM_PSI5SOUTSEL_SEL2_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_PSI5SOUTSEL_SEL2_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5SOUTSEL_SEL3 (RW) */
#define RBA_REG_GTM_PSI5SOUTSEL_SEL3_POS                                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_PSI5SOUTSEL_SEL3_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5SOUTSEL_SEL4 (RW) */
#define RBA_REG_GTM_PSI5SOUTSEL_SEL4_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_PSI5SOUTSEL_SEL4_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5SOUTSEL_SEL5 (RW) */
#define RBA_REG_GTM_PSI5SOUTSEL_SEL5_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_PSI5SOUTSEL_SEL5_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5SOUTSEL_SEL6 (RW) */
#define RBA_REG_GTM_PSI5SOUTSEL_SEL6_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_PSI5SOUTSEL_SEL6_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5SOUTSEL_SEL7 (RW) */
#define RBA_REG_GTM_PSI5SOUTSEL_SEL7_POS                                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_PSI5SOUTSEL_SEL7_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG0OUT0_SEL0 (RW) */
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL0_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG0OUT0_SEL1 (RW) */
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL1_POS                                  RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL1_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG0OUT0_SEL2 (RW) */
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL2_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL2_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG0OUT0_SEL3 (RW) */
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL3_POS                                  RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL3_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG0OUT0_SEL4 (RW) */
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL4_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL4_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG0OUT0_SEL5 (RW) */
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL5_POS                                  RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL5_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG0OUT0_SEL6 (RW) */
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL6_POS                                  RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL6_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG0OUT0_SEL7 (RW) */
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL7_POS                                  RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ADCTRIG0OUT0_SEL7_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG0OUT1_SEL0 (RW) */
#define RBA_REG_GTM_ADCTRIG0OUT1_SEL0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ADCTRIG0OUT1_SEL0_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG0OUT1_SEL1 (RW) */
#define RBA_REG_GTM_ADCTRIG0OUT1_SEL1_POS                                  RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ADCTRIG0OUT1_SEL1_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG0OUT1_SEL2 (RW) */
#define RBA_REG_GTM_ADCTRIG0OUT1_SEL2_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ADCTRIG0OUT1_SEL2_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG0OUT1_SEL3 (RW) */
#define RBA_REG_GTM_ADCTRIG0OUT1_SEL3_POS                                  RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ADCTRIG0OUT1_SEL3_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG1OUT0_SEL0 (RW) */
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL0_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG1OUT0_SEL1 (RW) */
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL1_POS                                  RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL1_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG1OUT0_SEL2 (RW) */
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL2_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL2_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG1OUT0_SEL3 (RW) */
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL3_POS                                  RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL3_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG1OUT0_SEL4 (RW) */
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL4_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL4_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG1OUT0_SEL5 (RW) */
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL5_POS                                  RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL5_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG1OUT0_SEL6 (RW) */
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL6_POS                                  RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL6_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG1OUT0_SEL7 (RW) */
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL7_POS                                  RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ADCTRIG1OUT0_SEL7_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG1OUT1_SEL0 (RW) */
#define RBA_REG_GTM_ADCTRIG1OUT1_SEL0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ADCTRIG1OUT1_SEL0_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG1OUT1_SEL1 (RW) */
#define RBA_REG_GTM_ADCTRIG1OUT1_SEL1_POS                                  RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ADCTRIG1OUT1_SEL1_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG1OUT1_SEL2 (RW) */
#define RBA_REG_GTM_ADCTRIG1OUT1_SEL2_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ADCTRIG1OUT1_SEL2_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG1OUT1_SEL3 (RW) */
#define RBA_REG_GTM_ADCTRIG1OUT1_SEL3_POS                                  RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ADCTRIG1OUT1_SEL3_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_ADCTRIG1OUT1_SEL4 (RW) */
#define RBA_REG_GTM_ADCTRIG1OUT1_SEL4_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ADCTRIG1OUT1_SEL4_LEN                                  RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_OTBU0T_CV (RW) */
#define RBA_REG_GTM_OTBU0T_CV_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_OTBU0T_CV_LEN                                          RBA_REG_GTM_UL(27)

/* RBA_REG_GTM_OTBU0T_CM (RW) */
#define RBA_REG_GTM_OTBU0T_CM_POS                                          RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_OTBU0T_CM_LEN                                          RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_OTBU1T_CV (RW) */
#define RBA_REG_GTM_OTBU1T_CV_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_OTBU1T_CV_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_OTBU1T_EN (RW) */
#define RBA_REG_GTM_OTBU1T_EN_POS                                          RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_OTBU1T_EN_LEN                                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_OTBU2T_CV (RW) */
#define RBA_REG_GTM_OTBU2T_CV_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_OTBU2T_CV_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_OTBU2T_EN (RW) */
#define RBA_REG_GTM_OTBU2T_EN_POS                                          RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_OTBU2T_EN_LEN                                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_OTSS_OTGB0 (RW) */
#define RBA_REG_GTM_OTSS_OTGB0_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_OTSS_OTGB0_LEN                                         RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_OTSS_OTGB1 (RW) */
#define RBA_REG_GTM_OTSS_OTGB1_POS                                         RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_OTSS_OTGB1_LEN                                         RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_OTSS_OTGB2 (RW) */
#define RBA_REG_GTM_OTSS_OTGB2_POS                                         RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_OTSS_OTGB2_LEN                                         RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_OTSC0_B0LMT (RW) */
#define RBA_REG_GTM_OTSC0_B0LMT_POS                                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_OTSC0_B0LMT_LEN                                        RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_OTSC0_B0LMI (RW) */
#define RBA_REG_GTM_OTSC0_B0LMI_POS                                        RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_OTSC0_B0LMI_LEN                                        RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_OTSC0_B0HMT (RW) */
#define RBA_REG_GTM_OTSC0_B0HMT_POS                                        RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_OTSC0_B0HMT_LEN                                        RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_OTSC0_B0HMI (RW) */
#define RBA_REG_GTM_OTSC0_B0HMI_POS                                        RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_OTSC0_B0HMI_LEN                                        RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_OTSC0_B1LMT (RW) */
#define RBA_REG_GTM_OTSC0_B1LMT_POS                                        RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_OTSC0_B1LMT_LEN                                        RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_OTSC0_B1LMI (RW) */
#define RBA_REG_GTM_OTSC0_B1LMI_POS                                        RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_OTSC0_B1LMI_LEN                                        RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_OTSC0_B1HMT (RW) */
#define RBA_REG_GTM_OTSC0_B1HMT_POS                                        RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_OTSC0_B1HMT_LEN                                        RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_OTSC0_B1HMI (RW) */
#define RBA_REG_GTM_OTSC0_B1HMI_POS                                        RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_OTSC0_B1HMI_LEN                                        RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_OTSC1_MCS (RW) */
#define RBA_REG_GTM_OTSC1_MCS_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_OTSC1_MCS_LEN                                          RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_OTSC1_MI (RW) */
#define RBA_REG_GTM_OTSC1_MI_POS                                           RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_OTSC1_MI_LEN                                           RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_OTSC1_MOE (RW) */
#define RBA_REG_GTM_OTSC1_MOE_POS                                          RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_OTSC1_MOE_LEN                                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ODA_DDREN (RW) */
#define RBA_REG_GTM_ODA_DDREN_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ODA_DDREN_LEN                                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ODA_DREN (RW) */
#define RBA_REG_GTM_ODA_DREN_POS                                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ODA_DREN_LEN                                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_OCS_SUS (RW) */
#define RBA_REG_GTM_OCS_SUS_POS                                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_OCS_SUS_LEN                                            RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_OCS_SUS_P (W) */
#define RBA_REG_GTM_OCS_SUS_P_POS                                          RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_OCS_SUS_P_LEN                                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_OCS_SUSSTA (RH) */
#define RBA_REG_GTM_OCS_SUSSTA_POS                                         RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_OCS_SUSSTA_LEN                                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_KRSTCLR_CLR (W) */
#define RBA_REG_GTM_KRSTCLR_CLR_POS                                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_KRSTCLR_CLR_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_KRST1_RST (RWH) */
#define RBA_REG_GTM_KRST1_RST_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_KRST1_RST_LEN                                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_KRST0_RST (RWH) */
#define RBA_REG_GTM_KRST0_RST_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_KRST0_RST_LEN                                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_KRST0_RSTSTAT (RW) */
#define RBA_REG_GTM_KRST0_RSTSTAT_POS                                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_KRST0_RSTSTAT_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN0 (RW) */
#define RBA_REG_GTM_ACCEN0_EN0_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ACCEN0_EN0_LEN                                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN1 (RW) */
#define RBA_REG_GTM_ACCEN0_EN1_POS                                         RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ACCEN0_EN1_LEN                                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN2 (RW) */
#define RBA_REG_GTM_ACCEN0_EN2_POS                                         RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ACCEN0_EN2_LEN                                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN3 (RW) */
#define RBA_REG_GTM_ACCEN0_EN3_POS                                         RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ACCEN0_EN3_LEN                                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN4 (RW) */
#define RBA_REG_GTM_ACCEN0_EN4_POS                                         RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ACCEN0_EN4_LEN                                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN5 (RW) */
#define RBA_REG_GTM_ACCEN0_EN5_POS                                         RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ACCEN0_EN5_LEN                                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN6 (RW) */
#define RBA_REG_GTM_ACCEN0_EN6_POS                                         RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ACCEN0_EN6_LEN                                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN7 (RW) */
#define RBA_REG_GTM_ACCEN0_EN7_POS                                         RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ACCEN0_EN7_LEN                                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN8 (RW) */
#define RBA_REG_GTM_ACCEN0_EN8_POS                                         RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ACCEN0_EN8_LEN                                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN9 (RW) */
#define RBA_REG_GTM_ACCEN0_EN9_POS                                         RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ACCEN0_EN9_LEN                                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN10 (RW) */
#define RBA_REG_GTM_ACCEN0_EN10_POS                                        RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ACCEN0_EN10_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN11 (RW) */
#define RBA_REG_GTM_ACCEN0_EN11_POS                                        RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ACCEN0_EN11_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN12 (RW) */
#define RBA_REG_GTM_ACCEN0_EN12_POS                                        RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ACCEN0_EN12_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN13 (RW) */
#define RBA_REG_GTM_ACCEN0_EN13_POS                                        RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ACCEN0_EN13_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN14 (RW) */
#define RBA_REG_GTM_ACCEN0_EN14_POS                                        RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ACCEN0_EN14_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN15 (RW) */
#define RBA_REG_GTM_ACCEN0_EN15_POS                                        RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ACCEN0_EN15_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN16 (RW) */
#define RBA_REG_GTM_ACCEN0_EN16_POS                                        RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ACCEN0_EN16_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN17 (RW) */
#define RBA_REG_GTM_ACCEN0_EN17_POS                                        RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ACCEN0_EN17_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN18 (RW) */
#define RBA_REG_GTM_ACCEN0_EN18_POS                                        RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ACCEN0_EN18_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN19 (RW) */
#define RBA_REG_GTM_ACCEN0_EN19_POS                                        RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ACCEN0_EN19_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN20 (RW) */
#define RBA_REG_GTM_ACCEN0_EN20_POS                                        RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ACCEN0_EN20_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN21 (RW) */
#define RBA_REG_GTM_ACCEN0_EN21_POS                                        RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ACCEN0_EN21_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN22 (RW) */
#define RBA_REG_GTM_ACCEN0_EN22_POS                                        RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ACCEN0_EN22_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN23 (RW) */
#define RBA_REG_GTM_ACCEN0_EN23_POS                                        RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ACCEN0_EN23_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN24 (RW) */
#define RBA_REG_GTM_ACCEN0_EN24_POS                                        RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ACCEN0_EN24_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN25 (RW) */
#define RBA_REG_GTM_ACCEN0_EN25_POS                                        RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ACCEN0_EN25_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN26 (RW) */
#define RBA_REG_GTM_ACCEN0_EN26_POS                                        RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ACCEN0_EN26_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN27 (RW) */
#define RBA_REG_GTM_ACCEN0_EN27_POS                                        RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ACCEN0_EN27_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN28 (RW) */
#define RBA_REG_GTM_ACCEN0_EN28_POS                                        RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ACCEN0_EN28_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN29 (RW) */
#define RBA_REG_GTM_ACCEN0_EN29_POS                                        RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ACCEN0_EN29_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN30 (RW) */
#define RBA_REG_GTM_ACCEN0_EN30_POS                                        RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ACCEN0_EN30_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ACCEN0_EN31 (RW) */
#define RBA_REG_GTM_ACCEN0_EN31_POS                                        RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ACCEN0_EN31_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXOUTCON_OUT00 (RW) */
#define RBA_REG_GTM_DXOUTCON_OUT00_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DXOUTCON_OUT00_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXOUTCON_OUT01 (RW) */
#define RBA_REG_GTM_DXOUTCON_OUT01_POS                                     RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DXOUTCON_OUT01_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXOUTCON_OUT02 (RW) */
#define RBA_REG_GTM_DXOUTCON_OUT02_POS                                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DXOUTCON_OUT02_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXOUTCON_OUT03 (RW) */
#define RBA_REG_GTM_DXOUTCON_OUT03_POS                                     RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DXOUTCON_OUT03_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXOUTCON_OUT04 (RW) */
#define RBA_REG_GTM_DXOUTCON_OUT04_POS                                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DXOUTCON_OUT04_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXOUTCON_OUT05 (RW) */
#define RBA_REG_GTM_DXOUTCON_OUT05_POS                                     RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DXOUTCON_OUT05_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXOUTCON_OUT10 (RW) */
#define RBA_REG_GTM_DXOUTCON_OUT10_POS                                     RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DXOUTCON_OUT10_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXOUTCON_OUT11 (RW) */
#define RBA_REG_GTM_DXOUTCON_OUT11_POS                                     RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DXOUTCON_OUT11_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXOUTCON_OUT12 (RW) */
#define RBA_REG_GTM_DXOUTCON_OUT12_POS                                     RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DXOUTCON_OUT12_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXOUTCON_OUT13 (RW) */
#define RBA_REG_GTM_DXOUTCON_OUT13_POS                                     RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DXOUTCON_OUT13_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXOUTCON_OUT14 (RW) */
#define RBA_REG_GTM_DXOUTCON_OUT14_POS                                     RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DXOUTCON_OUT14_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXOUTCON_OUT15 (RW) */
#define RBA_REG_GTM_DXOUTCON_OUT15_POS                                     RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DXOUTCON_OUT15_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TRIGOUT00_INT0 (W) */
#define RBA_REG_GTM_TRIGOUT00_INT0_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TRIGOUT00_INT0_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT00_INT1 (W) */
#define RBA_REG_GTM_TRIGOUT00_INT1_POS                                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TRIGOUT00_INT1_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT00_TRIG0 (W) */
#define RBA_REG_GTM_TRIGOUT00_TRIG0_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TRIGOUT00_TRIG0_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT00_TRIG1 (W) */
#define RBA_REG_GTM_TRIGOUT00_TRIG1_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TRIGOUT00_TRIG1_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT00_TRIG2 (W) */
#define RBA_REG_GTM_TRIGOUT00_TRIG2_POS                                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TRIGOUT00_TRIG2_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT00_TRIG3 (W) */
#define RBA_REG_GTM_TRIGOUT00_TRIG3_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TRIGOUT00_TRIG3_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT00_TRIG4 (W) */
#define RBA_REG_GTM_TRIGOUT00_TRIG4_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TRIGOUT00_TRIG4_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT00_TRIG5 (W) */
#define RBA_REG_GTM_TRIGOUT00_TRIG5_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TRIGOUT00_TRIG5_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT01_INT0 (W) */
#define RBA_REG_GTM_TRIGOUT01_INT0_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TRIGOUT01_INT0_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT01_INT1 (W) */
#define RBA_REG_GTM_TRIGOUT01_INT1_POS                                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TRIGOUT01_INT1_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT01_TRIG0 (W) */
#define RBA_REG_GTM_TRIGOUT01_TRIG0_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TRIGOUT01_TRIG0_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT01_TRIG1 (W) */
#define RBA_REG_GTM_TRIGOUT01_TRIG1_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TRIGOUT01_TRIG1_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT01_TRIG2 (W) */
#define RBA_REG_GTM_TRIGOUT01_TRIG2_POS                                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TRIGOUT01_TRIG2_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT01_TRIG3 (W) */
#define RBA_REG_GTM_TRIGOUT01_TRIG3_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TRIGOUT01_TRIG3_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT01_TRIG4 (W) */
#define RBA_REG_GTM_TRIGOUT01_TRIG4_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TRIGOUT01_TRIG4_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT01_TRIG5 (W) */
#define RBA_REG_GTM_TRIGOUT01_TRIG5_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TRIGOUT01_TRIG5_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT02_INT0 (W) */
#define RBA_REG_GTM_TRIGOUT02_INT0_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TRIGOUT02_INT0_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT02_INT1 (W) */
#define RBA_REG_GTM_TRIGOUT02_INT1_POS                                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TRIGOUT02_INT1_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT02_TRIG0 (W) */
#define RBA_REG_GTM_TRIGOUT02_TRIG0_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TRIGOUT02_TRIG0_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT02_TRIG1 (W) */
#define RBA_REG_GTM_TRIGOUT02_TRIG1_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TRIGOUT02_TRIG1_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT02_TRIG2 (W) */
#define RBA_REG_GTM_TRIGOUT02_TRIG2_POS                                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TRIGOUT02_TRIG2_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT02_TRIG3 (W) */
#define RBA_REG_GTM_TRIGOUT02_TRIG3_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TRIGOUT02_TRIG3_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT02_TRIG4 (W) */
#define RBA_REG_GTM_TRIGOUT02_TRIG4_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TRIGOUT02_TRIG4_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT02_TRIG5 (W) */
#define RBA_REG_GTM_TRIGOUT02_TRIG5_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TRIGOUT02_TRIG5_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT03_INT0 (W) */
#define RBA_REG_GTM_TRIGOUT03_INT0_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TRIGOUT03_INT0_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT03_INT1 (W) */
#define RBA_REG_GTM_TRIGOUT03_INT1_POS                                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TRIGOUT03_INT1_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT03_TRIG0 (W) */
#define RBA_REG_GTM_TRIGOUT03_TRIG0_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TRIGOUT03_TRIG0_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT03_TRIG1 (W) */
#define RBA_REG_GTM_TRIGOUT03_TRIG1_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TRIGOUT03_TRIG1_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT03_TRIG2 (W) */
#define RBA_REG_GTM_TRIGOUT03_TRIG2_POS                                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TRIGOUT03_TRIG2_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT03_TRIG3 (W) */
#define RBA_REG_GTM_TRIGOUT03_TRIG3_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TRIGOUT03_TRIG3_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT03_TRIG4 (W) */
#define RBA_REG_GTM_TRIGOUT03_TRIG4_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TRIGOUT03_TRIG4_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT03_TRIG5 (W) */
#define RBA_REG_GTM_TRIGOUT03_TRIG5_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TRIGOUT03_TRIG5_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT04_INT0 (W) */
#define RBA_REG_GTM_TRIGOUT04_INT0_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TRIGOUT04_INT0_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT04_INT1 (W) */
#define RBA_REG_GTM_TRIGOUT04_INT1_POS                                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TRIGOUT04_INT1_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT04_TRIG0 (W) */
#define RBA_REG_GTM_TRIGOUT04_TRIG0_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TRIGOUT04_TRIG0_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT04_TRIG1 (W) */
#define RBA_REG_GTM_TRIGOUT04_TRIG1_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TRIGOUT04_TRIG1_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT04_TRIG2 (W) */
#define RBA_REG_GTM_TRIGOUT04_TRIG2_POS                                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TRIGOUT04_TRIG2_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT04_TRIG3 (W) */
#define RBA_REG_GTM_TRIGOUT04_TRIG3_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TRIGOUT04_TRIG3_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT04_TRIG4 (W) */
#define RBA_REG_GTM_TRIGOUT04_TRIG4_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TRIGOUT04_TRIG4_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT04_TRIG5 (W) */
#define RBA_REG_GTM_TRIGOUT04_TRIG5_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TRIGOUT04_TRIG5_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT05_INT0 (W) */
#define RBA_REG_GTM_TRIGOUT05_INT0_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TRIGOUT05_INT0_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT05_INT1 (W) */
#define RBA_REG_GTM_TRIGOUT05_INT1_POS                                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TRIGOUT05_INT1_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT05_TRIG0 (W) */
#define RBA_REG_GTM_TRIGOUT05_TRIG0_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TRIGOUT05_TRIG0_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT05_TRIG1 (W) */
#define RBA_REG_GTM_TRIGOUT05_TRIG1_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TRIGOUT05_TRIG1_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT05_TRIG2 (W) */
#define RBA_REG_GTM_TRIGOUT05_TRIG2_POS                                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TRIGOUT05_TRIG2_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT05_TRIG3 (W) */
#define RBA_REG_GTM_TRIGOUT05_TRIG3_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TRIGOUT05_TRIG3_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT05_TRIG4 (W) */
#define RBA_REG_GTM_TRIGOUT05_TRIG4_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TRIGOUT05_TRIG4_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT05_TRIG5 (W) */
#define RBA_REG_GTM_TRIGOUT05_TRIG5_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TRIGOUT05_TRIG5_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT10_INT0 (W) */
#define RBA_REG_GTM_TRIGOUT10_INT0_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TRIGOUT10_INT0_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT10_INT1 (W) */
#define RBA_REG_GTM_TRIGOUT10_INT1_POS                                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TRIGOUT10_INT1_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT10_TRIG0 (W) */
#define RBA_REG_GTM_TRIGOUT10_TRIG0_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TRIGOUT10_TRIG0_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT10_TRIG1 (W) */
#define RBA_REG_GTM_TRIGOUT10_TRIG1_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TRIGOUT10_TRIG1_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT10_TRIG2 (W) */
#define RBA_REG_GTM_TRIGOUT10_TRIG2_POS                                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TRIGOUT10_TRIG2_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT10_TRIG3 (W) */
#define RBA_REG_GTM_TRIGOUT10_TRIG3_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TRIGOUT10_TRIG3_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT10_TRIG4 (W) */
#define RBA_REG_GTM_TRIGOUT10_TRIG4_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TRIGOUT10_TRIG4_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT10_TRIG5 (W) */
#define RBA_REG_GTM_TRIGOUT10_TRIG5_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TRIGOUT10_TRIG5_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT11_INT0 (W) */
#define RBA_REG_GTM_TRIGOUT11_INT0_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TRIGOUT11_INT0_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT11_INT1 (W) */
#define RBA_REG_GTM_TRIGOUT11_INT1_POS                                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TRIGOUT11_INT1_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT11_TRIG0 (W) */
#define RBA_REG_GTM_TRIGOUT11_TRIG0_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TRIGOUT11_TRIG0_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT11_TRIG1 (W) */
#define RBA_REG_GTM_TRIGOUT11_TRIG1_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TRIGOUT11_TRIG1_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT11_TRIG2 (W) */
#define RBA_REG_GTM_TRIGOUT11_TRIG2_POS                                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TRIGOUT11_TRIG2_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT11_TRIG3 (W) */
#define RBA_REG_GTM_TRIGOUT11_TRIG3_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TRIGOUT11_TRIG3_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT11_TRIG4 (W) */
#define RBA_REG_GTM_TRIGOUT11_TRIG4_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TRIGOUT11_TRIG4_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT11_TRIG5 (W) */
#define RBA_REG_GTM_TRIGOUT11_TRIG5_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TRIGOUT11_TRIG5_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT12_INT0 (W) */
#define RBA_REG_GTM_TRIGOUT12_INT0_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TRIGOUT12_INT0_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT12_INT1 (W) */
#define RBA_REG_GTM_TRIGOUT12_INT1_POS                                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TRIGOUT12_INT1_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT12_TRIG0 (W) */
#define RBA_REG_GTM_TRIGOUT12_TRIG0_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TRIGOUT12_TRIG0_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT12_TRIG1 (W) */
#define RBA_REG_GTM_TRIGOUT12_TRIG1_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TRIGOUT12_TRIG1_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT12_TRIG2 (W) */
#define RBA_REG_GTM_TRIGOUT12_TRIG2_POS                                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TRIGOUT12_TRIG2_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT12_TRIG3 (W) */
#define RBA_REG_GTM_TRIGOUT12_TRIG3_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TRIGOUT12_TRIG3_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT12_TRIG4 (W) */
#define RBA_REG_GTM_TRIGOUT12_TRIG4_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TRIGOUT12_TRIG4_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT12_TRIG5 (W) */
#define RBA_REG_GTM_TRIGOUT12_TRIG5_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TRIGOUT12_TRIG5_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT13_INT0 (W) */
#define RBA_REG_GTM_TRIGOUT13_INT0_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TRIGOUT13_INT0_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT13_INT1 (W) */
#define RBA_REG_GTM_TRIGOUT13_INT1_POS                                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TRIGOUT13_INT1_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT13_TRIG0 (W) */
#define RBA_REG_GTM_TRIGOUT13_TRIG0_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TRIGOUT13_TRIG0_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT13_TRIG1 (W) */
#define RBA_REG_GTM_TRIGOUT13_TRIG1_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TRIGOUT13_TRIG1_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT13_TRIG2 (W) */
#define RBA_REG_GTM_TRIGOUT13_TRIG2_POS                                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TRIGOUT13_TRIG2_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT13_TRIG3 (W) */
#define RBA_REG_GTM_TRIGOUT13_TRIG3_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TRIGOUT13_TRIG3_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT13_TRIG4 (W) */
#define RBA_REG_GTM_TRIGOUT13_TRIG4_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TRIGOUT13_TRIG4_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT13_TRIG5 (W) */
#define RBA_REG_GTM_TRIGOUT13_TRIG5_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TRIGOUT13_TRIG5_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT14_INT0 (W) */
#define RBA_REG_GTM_TRIGOUT14_INT0_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TRIGOUT14_INT0_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT14_INT1 (W) */
#define RBA_REG_GTM_TRIGOUT14_INT1_POS                                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TRIGOUT14_INT1_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT14_TRIG0 (W) */
#define RBA_REG_GTM_TRIGOUT14_TRIG0_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TRIGOUT14_TRIG0_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT14_TRIG1 (W) */
#define RBA_REG_GTM_TRIGOUT14_TRIG1_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TRIGOUT14_TRIG1_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT14_TRIG2 (W) */
#define RBA_REG_GTM_TRIGOUT14_TRIG2_POS                                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TRIGOUT14_TRIG2_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT14_TRIG3 (W) */
#define RBA_REG_GTM_TRIGOUT14_TRIG3_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TRIGOUT14_TRIG3_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT14_TRIG4 (W) */
#define RBA_REG_GTM_TRIGOUT14_TRIG4_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TRIGOUT14_TRIG4_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT14_TRIG5 (W) */
#define RBA_REG_GTM_TRIGOUT14_TRIG5_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TRIGOUT14_TRIG5_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT15_INT0 (W) */
#define RBA_REG_GTM_TRIGOUT15_INT0_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TRIGOUT15_INT0_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT15_INT1 (W) */
#define RBA_REG_GTM_TRIGOUT15_INT1_POS                                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TRIGOUT15_INT1_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT15_TRIG0 (W) */
#define RBA_REG_GTM_TRIGOUT15_TRIG0_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TRIGOUT15_TRIG0_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT15_TRIG1 (W) */
#define RBA_REG_GTM_TRIGOUT15_TRIG1_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TRIGOUT15_TRIG1_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT15_TRIG2 (W) */
#define RBA_REG_GTM_TRIGOUT15_TRIG2_POS                                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TRIGOUT15_TRIG2_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT15_TRIG3 (W) */
#define RBA_REG_GTM_TRIGOUT15_TRIG3_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TRIGOUT15_TRIG3_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT15_TRIG4 (W) */
#define RBA_REG_GTM_TRIGOUT15_TRIG4_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TRIGOUT15_TRIG4_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TRIGOUT15_TRIG5 (W) */
#define RBA_REG_GTM_TRIGOUT15_TRIG5_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TRIGOUT15_TRIG5_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MCSINTSTAT_MCS000 (RH) */
#define RBA_REG_GTM_MCSINTSTAT_MCS000_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSINTSTAT_MCS000_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTSTAT_MCS001 (RH) */
#define RBA_REG_GTM_MCSINTSTAT_MCS001_POS                                  RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSINTSTAT_MCS001_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTSTAT_MCS010 (RH) */
#define RBA_REG_GTM_MCSINTSTAT_MCS010_POS                                  RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSINTSTAT_MCS010_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTSTAT_MCS011 (RH) */
#define RBA_REG_GTM_MCSINTSTAT_MCS011_POS                                  RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MCSINTSTAT_MCS011_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTSTAT_MCS100 (RH) */
#define RBA_REG_GTM_MCSINTSTAT_MCS100_POS                                  RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCSINTSTAT_MCS100_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTSTAT_MCS101 (RH) */
#define RBA_REG_GTM_MCSINTSTAT_MCS101_POS                                  RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MCSINTSTAT_MCS101_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTSTAT_MCS110 (RH) */
#define RBA_REG_GTM_MCSINTSTAT_MCS110_POS                                  RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MCSINTSTAT_MCS110_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTSTAT_MCS111 (RH) */
#define RBA_REG_GTM_MCSINTSTAT_MCS111_POS                                  RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MCSINTSTAT_MCS111_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTSTAT_MCS200 (RH) */
#define RBA_REG_GTM_MCSINTSTAT_MCS200_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MCSINTSTAT_MCS200_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTSTAT_MCS201 (RH) */
#define RBA_REG_GTM_MCSINTSTAT_MCS201_POS                                  RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MCSINTSTAT_MCS201_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTSTAT_MCS210 (RH) */
#define RBA_REG_GTM_MCSINTSTAT_MCS210_POS                                  RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MCSINTSTAT_MCS210_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTSTAT_MCS211 (RH) */
#define RBA_REG_GTM_MCSINTSTAT_MCS211_POS                                  RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_MCSINTSTAT_MCS211_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTSTAT_MCS300 (RH) */
#define RBA_REG_GTM_MCSINTSTAT_MCS300_POS                                  RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MCSINTSTAT_MCS300_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTSTAT_MCS301 (RH) */
#define RBA_REG_GTM_MCSINTSTAT_MCS301_POS                                  RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_MCSINTSTAT_MCS301_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTSTAT_MCS310 (RH) */
#define RBA_REG_GTM_MCSINTSTAT_MCS310_POS                                  RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_MCSINTSTAT_MCS310_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTSTAT_MCS311 (RH) */
#define RBA_REG_GTM_MCSINTSTAT_MCS311_POS                                  RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_MCSINTSTAT_MCS311_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTSTAT_MCS400 (RH) */
#define RBA_REG_GTM_MCSINTSTAT_MCS400_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MCSINTSTAT_MCS400_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTSTAT_MCS401 (RH) */
#define RBA_REG_GTM_MCSINTSTAT_MCS401_POS                                  RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_MCSINTSTAT_MCS401_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTSTAT_MCS410 (RH) */
#define RBA_REG_GTM_MCSINTSTAT_MCS410_POS                                  RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_MCSINTSTAT_MCS410_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTSTAT_MCS411 (RH) */
#define RBA_REG_GTM_MCSINTSTAT_MCS411_POS                                  RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_MCSINTSTAT_MCS411_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTSTAT_MCS500 (RH) */
#define RBA_REG_GTM_MCSINTSTAT_MCS500_POS                                  RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_MCSINTSTAT_MCS500_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTSTAT_MCS501 (RH) */
#define RBA_REG_GTM_MCSINTSTAT_MCS501_POS                                  RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_MCSINTSTAT_MCS501_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTSTAT_MCS510 (RH) */
#define RBA_REG_GTM_MCSINTSTAT_MCS510_POS                                  RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_MCSINTSTAT_MCS510_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTSTAT_MCS511 (RH) */
#define RBA_REG_GTM_MCSINTSTAT_MCS511_POS                                  RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_MCSINTSTAT_MCS511_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTCLR_MCS000 (W) */
#define RBA_REG_GTM_MCSINTCLR_MCS000_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSINTCLR_MCS000_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTCLR_MCS001 (W) */
#define RBA_REG_GTM_MCSINTCLR_MCS001_POS                                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSINTCLR_MCS001_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTCLR_MCS010 (W) */
#define RBA_REG_GTM_MCSINTCLR_MCS010_POS                                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSINTCLR_MCS010_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTCLR_MCS011 (W) */
#define RBA_REG_GTM_MCSINTCLR_MCS011_POS                                   RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MCSINTCLR_MCS011_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTCLR_MCS100 (W) */
#define RBA_REG_GTM_MCSINTCLR_MCS100_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCSINTCLR_MCS100_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTCLR_MCS101 (W) */
#define RBA_REG_GTM_MCSINTCLR_MCS101_POS                                   RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MCSINTCLR_MCS101_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTCLR_MCS110 (W) */
#define RBA_REG_GTM_MCSINTCLR_MCS110_POS                                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MCSINTCLR_MCS110_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTCLR_MCS111 (W) */
#define RBA_REG_GTM_MCSINTCLR_MCS111_POS                                   RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MCSINTCLR_MCS111_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTCLR_MCS200 (W) */
#define RBA_REG_GTM_MCSINTCLR_MCS200_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MCSINTCLR_MCS200_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTCLR_MCS201 (W) */
#define RBA_REG_GTM_MCSINTCLR_MCS201_POS                                   RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MCSINTCLR_MCS201_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTCLR_MCS210 (W) */
#define RBA_REG_GTM_MCSINTCLR_MCS210_POS                                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MCSINTCLR_MCS210_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTCLR_MCS211 (W) */
#define RBA_REG_GTM_MCSINTCLR_MCS211_POS                                   RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_MCSINTCLR_MCS211_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTCLR_MCS300 (W) */
#define RBA_REG_GTM_MCSINTCLR_MCS300_POS                                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MCSINTCLR_MCS300_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTCLR_MCS301 (W) */
#define RBA_REG_GTM_MCSINTCLR_MCS301_POS                                   RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_MCSINTCLR_MCS301_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTCLR_MCS310 (W) */
#define RBA_REG_GTM_MCSINTCLR_MCS310_POS                                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_MCSINTCLR_MCS310_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTCLR_MCS311 (W) */
#define RBA_REG_GTM_MCSINTCLR_MCS311_POS                                   RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_MCSINTCLR_MCS311_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTCLR_MCS400 (W) */
#define RBA_REG_GTM_MCSINTCLR_MCS400_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MCSINTCLR_MCS400_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTCLR_MCS401 (W) */
#define RBA_REG_GTM_MCSINTCLR_MCS401_POS                                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_MCSINTCLR_MCS401_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTCLR_MCS410 (W) */
#define RBA_REG_GTM_MCSINTCLR_MCS410_POS                                   RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_MCSINTCLR_MCS410_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTCLR_MCS411 (W) */
#define RBA_REG_GTM_MCSINTCLR_MCS411_POS                                   RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_MCSINTCLR_MCS411_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTCLR_MCS500 (W) */
#define RBA_REG_GTM_MCSINTCLR_MCS500_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_MCSINTCLR_MCS500_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTCLR_MCS501 (W) */
#define RBA_REG_GTM_MCSINTCLR_MCS501_POS                                   RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_MCSINTCLR_MCS501_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTCLR_MCS510 (W) */
#define RBA_REG_GTM_MCSINTCLR_MCS510_POS                                   RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_MCSINTCLR_MCS510_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSINTCLR_MCS511 (W) */
#define RBA_REG_GTM_MCSINTCLR_MCS511_POS                                   RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_MCSINTCLR_MCS511_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXINCON_IN00 (RW) */
#define RBA_REG_GTM_DXINCON_IN00_POS                                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DXINCON_IN00_LEN                                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXINCON_IN01 (RW) */
#define RBA_REG_GTM_DXINCON_IN01_POS                                       RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DXINCON_IN01_LEN                                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXINCON_IN02 (RW) */
#define RBA_REG_GTM_DXINCON_IN02_POS                                       RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DXINCON_IN02_LEN                                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXINCON_IN03 (RW) */
#define RBA_REG_GTM_DXINCON_IN03_POS                                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DXINCON_IN03_LEN                                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXINCON_IN04 (RW) */
#define RBA_REG_GTM_DXINCON_IN04_POS                                       RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DXINCON_IN04_LEN                                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXINCON_IN05 (RW) */
#define RBA_REG_GTM_DXINCON_IN05_POS                                       RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DXINCON_IN05_LEN                                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXINCON_IN10 (RW) */
#define RBA_REG_GTM_DXINCON_IN10_POS                                       RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DXINCON_IN10_LEN                                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXINCON_IN11 (RW) */
#define RBA_REG_GTM_DXINCON_IN11_POS                                       RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DXINCON_IN11_LEN                                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXINCON_IN12 (RW) */
#define RBA_REG_GTM_DXINCON_IN12_POS                                       RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DXINCON_IN12_LEN                                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXINCON_IN13 (RW) */
#define RBA_REG_GTM_DXINCON_IN13_POS                                       RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DXINCON_IN13_LEN                                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXINCON_IN14 (RW) */
#define RBA_REG_GTM_DXINCON_IN14_POS                                       RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DXINCON_IN14_LEN                                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXINCON_IN15 (RW) */
#define RBA_REG_GTM_DXINCON_IN15_POS                                       RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DXINCON_IN15_LEN                                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXINCON_DSS00 (RW) */
#define RBA_REG_GTM_DXINCON_DSS00_POS                                      RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DXINCON_DSS00_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXINCON_DSS01 (RW) */
#define RBA_REG_GTM_DXINCON_DSS01_POS                                      RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DXINCON_DSS01_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXINCON_DSS02 (RW) */
#define RBA_REG_GTM_DXINCON_DSS02_POS                                      RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DXINCON_DSS02_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXINCON_DSS03 (RW) */
#define RBA_REG_GTM_DXINCON_DSS03_POS                                      RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DXINCON_DSS03_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXINCON_DSS04 (RW) */
#define RBA_REG_GTM_DXINCON_DSS04_POS                                      RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DXINCON_DSS04_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXINCON_DSS05 (RW) */
#define RBA_REG_GTM_DXINCON_DSS05_POS                                      RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DXINCON_DSS05_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXINCON_DSS10 (RW) */
#define RBA_REG_GTM_DXINCON_DSS10_POS                                      RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DXINCON_DSS10_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXINCON_DSS11 (RW) */
#define RBA_REG_GTM_DXINCON_DSS11_POS                                      RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DXINCON_DSS11_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXINCON_DSS12 (RW) */
#define RBA_REG_GTM_DXINCON_DSS12_POS                                      RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DXINCON_DSS12_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXINCON_DSS13 (RW) */
#define RBA_REG_GTM_DXINCON_DSS13_POS                                      RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DXINCON_DSS13_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXINCON_DSS14 (RW) */
#define RBA_REG_GTM_DXINCON_DSS14_POS                                      RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DXINCON_DSS14_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DXINCON_DSS15 (RW) */
#define RBA_REG_GTM_DXINCON_DSS15_POS                                      RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_DXINCON_DSS15_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DATAIN00_DATA (RW) */
#define RBA_REG_GTM_DATAIN00_DATA_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DATAIN00_DATA_LEN                                      RBA_REG_GTM_UL(32)

/* RBA_REG_GTM_DATAIN01_DATA (RW) */
#define RBA_REG_GTM_DATAIN01_DATA_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DATAIN01_DATA_LEN                                      RBA_REG_GTM_UL(32)

/* RBA_REG_GTM_DATAIN02_DATA (RW) */
#define RBA_REG_GTM_DATAIN02_DATA_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DATAIN02_DATA_LEN                                      RBA_REG_GTM_UL(32)

/* RBA_REG_GTM_DATAIN03_DATA (RW) */
#define RBA_REG_GTM_DATAIN03_DATA_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DATAIN03_DATA_LEN                                      RBA_REG_GTM_UL(32)

/* RBA_REG_GTM_DATAIN04_DATA (RW) */
#define RBA_REG_GTM_DATAIN04_DATA_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DATAIN04_DATA_LEN                                      RBA_REG_GTM_UL(32)

/* RBA_REG_GTM_DATAIN05_DATA (RW) */
#define RBA_REG_GTM_DATAIN05_DATA_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DATAIN05_DATA_LEN                                      RBA_REG_GTM_UL(32)

/* RBA_REG_GTM_DATAIN10_DATA (RW) */
#define RBA_REG_GTM_DATAIN10_DATA_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DATAIN10_DATA_LEN                                      RBA_REG_GTM_UL(32)

/* RBA_REG_GTM_DATAIN11_DATA (RW) */
#define RBA_REG_GTM_DATAIN11_DATA_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DATAIN11_DATA_LEN                                      RBA_REG_GTM_UL(32)

/* RBA_REG_GTM_DATAIN12_DATA (RW) */
#define RBA_REG_GTM_DATAIN12_DATA_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DATAIN12_DATA_LEN                                      RBA_REG_GTM_UL(32)

/* RBA_REG_GTM_DATAIN13_DATA (RW) */
#define RBA_REG_GTM_DATAIN13_DATA_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DATAIN13_DATA_LEN                                      RBA_REG_GTM_UL(32)

/* RBA_REG_GTM_DATAIN14_DATA (RW) */
#define RBA_REG_GTM_DATAIN14_DATA_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DATAIN14_DATA_LEN                                      RBA_REG_GTM_UL(32)

/* RBA_REG_GTM_DATAIN15_DATA (RW) */
#define RBA_REG_GTM_DATAIN15_DATA_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DATAIN15_DATA_LEN                                      RBA_REG_GTM_UL(32)

/* RBA_REG_GTM_MSCSETxCON0_SEL0 (RW) */
#define RBA_REG_GTM_MSCSETxCON0_SEL0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MSCSETxCON0_SEL0_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON0_SEL1 (RW) */
#define RBA_REG_GTM_MSCSETxCON0_SEL1_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MSCSETxCON0_SEL1_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON0_SEL2 (RW) */
#define RBA_REG_GTM_MSCSETxCON0_SEL2_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MSCSETxCON0_SEL2_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON0_SEL3 (RW) */
#define RBA_REG_GTM_MSCSETxCON0_SEL3_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_MSCSETxCON0_SEL3_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON1_SEL4 (RW) */
#define RBA_REG_GTM_MSCSETxCON1_SEL4_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MSCSETxCON1_SEL4_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON1_SEL5 (RW) */
#define RBA_REG_GTM_MSCSETxCON1_SEL5_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MSCSETxCON1_SEL5_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON1_SEL6 (RW) */
#define RBA_REG_GTM_MSCSETxCON1_SEL6_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MSCSETxCON1_SEL6_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON1_SEL7 (RW) */
#define RBA_REG_GTM_MSCSETxCON1_SEL7_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_MSCSETxCON1_SEL7_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON2_SEL8 (RW) */
#define RBA_REG_GTM_MSCSETxCON2_SEL8_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MSCSETxCON2_SEL8_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON2_SEL9 (RW) */
#define RBA_REG_GTM_MSCSETxCON2_SEL9_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MSCSETxCON2_SEL9_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON2_SEL10 (RW) */
#define RBA_REG_GTM_MSCSETxCON2_SEL10_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MSCSETxCON2_SEL10_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON2_SEL11 (RW) */
#define RBA_REG_GTM_MSCSETxCON2_SEL11_POS                                  RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_MSCSETxCON2_SEL11_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON3_SEL12 (RW) */
#define RBA_REG_GTM_MSCSETxCON3_SEL12_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MSCSETxCON3_SEL12_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON3_SEL13 (RW) */
#define RBA_REG_GTM_MSCSETxCON3_SEL13_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MSCSETxCON3_SEL13_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON3_SEL14 (RW) */
#define RBA_REG_GTM_MSCSETxCON3_SEL14_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MSCSETxCON3_SEL14_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON3_SEL15 (RW) */
#define RBA_REG_GTM_MSCSETxCON3_SEL15_POS                                  RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_MSCSETxCON3_SEL15_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCxINLCON_SEL0 (RW) */
#define RBA_REG_GTM_MSCxINLCON_SEL0_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MSCxINLCON_SEL0_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL1 (RW) */
#define RBA_REG_GTM_MSCxINLCON_SEL1_POS                                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MSCxINLCON_SEL1_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL2 (RW) */
#define RBA_REG_GTM_MSCxINLCON_SEL2_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MSCxINLCON_SEL2_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL3 (RW) */
#define RBA_REG_GTM_MSCxINLCON_SEL3_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MSCxINLCON_SEL3_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL4 (RW) */
#define RBA_REG_GTM_MSCxINLCON_SEL4_POS                                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MSCxINLCON_SEL4_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL5 (RW) */
#define RBA_REG_GTM_MSCxINLCON_SEL5_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MSCxINLCON_SEL5_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL6 (RW) */
#define RBA_REG_GTM_MSCxINLCON_SEL6_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MSCxINLCON_SEL6_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL7 (RW) */
#define RBA_REG_GTM_MSCxINLCON_SEL7_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_MSCxINLCON_SEL7_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL8 (RW) */
#define RBA_REG_GTM_MSCxINLCON_SEL8_POS                                    RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MSCxINLCON_SEL8_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL9 (RW) */
#define RBA_REG_GTM_MSCxINLCON_SEL9_POS                                    RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_MSCxINLCON_SEL9_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL10 (RW) */
#define RBA_REG_GTM_MSCxINLCON_SEL10_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_MSCxINLCON_SEL10_LEN                                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL11 (RW) */
#define RBA_REG_GTM_MSCxINLCON_SEL11_POS                                   RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_MSCxINLCON_SEL11_LEN                                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL12 (RW) */
#define RBA_REG_GTM_MSCxINLCON_SEL12_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_MSCxINLCON_SEL12_LEN                                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL13 (RW) */
#define RBA_REG_GTM_MSCxINLCON_SEL13_POS                                   RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_MSCxINLCON_SEL13_LEN                                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL14 (RW) */
#define RBA_REG_GTM_MSCxINLCON_SEL14_POS                                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_MSCxINLCON_SEL14_LEN                                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINLCON_SEL15 (RW) */
#define RBA_REG_GTM_MSCxINLCON_SEL15_POS                                   RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_MSCxINLCON_SEL15_LEN                                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL0 (RW) */
#define RBA_REG_GTM_MSCxINHCON_SEL0_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MSCxINHCON_SEL0_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL1 (RW) */
#define RBA_REG_GTM_MSCxINHCON_SEL1_POS                                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MSCxINHCON_SEL1_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL2 (RW) */
#define RBA_REG_GTM_MSCxINHCON_SEL2_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MSCxINHCON_SEL2_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL3 (RW) */
#define RBA_REG_GTM_MSCxINHCON_SEL3_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MSCxINHCON_SEL3_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL4 (RW) */
#define RBA_REG_GTM_MSCxINHCON_SEL4_POS                                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MSCxINHCON_SEL4_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL5 (RW) */
#define RBA_REG_GTM_MSCxINHCON_SEL5_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MSCxINHCON_SEL5_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL6 (RW) */
#define RBA_REG_GTM_MSCxINHCON_SEL6_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MSCxINHCON_SEL6_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL7 (RW) */
#define RBA_REG_GTM_MSCxINHCON_SEL7_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_MSCxINHCON_SEL7_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL8 (RW) */
#define RBA_REG_GTM_MSCxINHCON_SEL8_POS                                    RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MSCxINHCON_SEL8_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL9 (RW) */
#define RBA_REG_GTM_MSCxINHCON_SEL9_POS                                    RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_MSCxINHCON_SEL9_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL10 (RW) */
#define RBA_REG_GTM_MSCxINHCON_SEL10_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_MSCxINHCON_SEL10_LEN                                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL11 (RW) */
#define RBA_REG_GTM_MSCxINHCON_SEL11_POS                                   RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_MSCxINHCON_SEL11_LEN                                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL12 (RW) */
#define RBA_REG_GTM_MSCxINHCON_SEL12_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_MSCxINHCON_SEL12_LEN                                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL13 (RW) */
#define RBA_REG_GTM_MSCxINHCON_SEL13_POS                                   RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_MSCxINHCON_SEL13_LEN                                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL14 (RW) */
#define RBA_REG_GTM_MSCxINHCON_SEL14_POS                                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_MSCxINHCON_SEL14_LEN                                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MSCxINHCON_SEL15 (RW) */
#define RBA_REG_GTM_MSCxINHCON_SEL15_POS                                   RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_MSCxINHCON_SEL15_LEN                                   RBA_REG_GTM_UL(2)

/* To provide backward compatibility the below defines are used. It will be Removed soon */

/* RBA_REG_GTM_TIMx_CHx_CTRL_TIM_EN (rwh) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_TIM_EN_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHx_CTRL_TIM_EN_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_TIM_MODE (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_TIM_MODE_POS                             RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_CHx_CTRL_TIM_MODE_LEN                             RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TIMx_CHx_CTRL_OSM (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_OSM_POS                                  RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_CHx_CTRL_OSM_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_ARU_EN (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_ARU_EN_POS                               RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIMx_CHx_CTRL_ARU_EN_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_CICTRL (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_CICTRL_POS                               RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TIMx_CHx_CTRL_CICTRL_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_TBU0X_SEL (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_TBU0X_SEL_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_TIMx_CHx_CTRL_TBU0X_SEL_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_GPR0_SEL (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_GPR0_SEL_POS                             RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TIMx_CHx_CTRL_GPR0_SEL_LEN                             RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_CHx_CTRL_GPR1_SEL (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_GPR1_SEL_POS                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TIMx_CHx_CTRL_GPR1_SEL_LEN                             RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_CHx_CTRL_CNTS_SEL (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_CNTS_SEL_POS                             RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TIMx_CHx_CTRL_CNTS_SEL_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_DSL (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_DSL_POS                                  RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_TIMx_CHx_CTRL_DSL_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_ISL (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_ISL_POS                                  RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TIMx_CHx_CTRL_ISL_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_FLT_EN (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_FLT_EN_POS                               RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TIMx_CHx_CTRL_FLT_EN_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_FLT_CNT_FRQ (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_FLT_CNT_FRQ_POS                          RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_TIMx_CHx_CTRL_FLT_CNT_FRQ_LEN                          RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_CHx_CTRL_FLT_MODE_RE (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_FLT_MODE_RE_POS                          RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_TIMx_CHx_CTRL_FLT_MODE_RE_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_FLT_CTR_RE (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_FLT_CTR_RE_POS                           RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_TIMx_CHx_CTRL_FLT_CTR_RE_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_FLT_MODE_FE (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_FLT_MODE_FE_POS                          RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_TIMx_CHx_CTRL_FLT_MODE_FE_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_FLT_CTR_FE (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_FLT_CTR_FE_POS                           RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_TIMx_CHx_CTRL_FLT_CTR_FE_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_CTRL_CLK_SEL (rw) */
#define RBA_REG_GTM_TIMx_CHx_CTRL_CLK_SEL_POS                              RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMx_CHx_CTRL_CLK_SEL_LEN                              RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TIMx_CHx_FLT_RE_FLT_RE (rw) */
#define RBA_REG_GTM_TIMx_CHx_FLT_RE_FLT_RE_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHx_FLT_RE_FLT_RE_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHx_FLT_FE_FLT_FE (rw) */
#define RBA_REG_GTM_TIMx_CHx_FLT_FE_FLT_FE_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHx_FLT_FE_FLT_FE_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHx_TDU_TO_EN (rw) */
#define RBA_REG_GTM_TIMx_CHx_TDU_TO_EN_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHx_TDU_TO_EN_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_TDU_TCS (rw) */
#define RBA_REG_GTM_TIMx_CHx_TDU_TCS_POS                                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_CHx_TDU_TCS_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TIMx_CHx_TDU_TOV (rw) */
#define RBA_REG_GTM_TIMx_CHx_TDU_TOV_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TIMx_CHx_TDU_TOV_LEN                                   RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHx_TDU_TO_CNT (r) */
#define RBA_REG_GTM_TIMx_CHx_TDU_TO_CNT_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TIMx_CHx_TDU_TO_CNT_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHx_GPR0_GPR0 (r) */
#define RBA_REG_GTM_TIMx_CHx_GPR0_GPR0_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHx_GPR0_GPR0_LEN                                 RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHx_GPR0_ECNT (r) */
#define RBA_REG_GTM_TIMx_CHx_GPR0_ECNT_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMx_CHx_GPR0_ECNT_LEN                                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHx_GPR1_GPR1 (r) */
#define RBA_REG_GTM_TIMx_CHx_GPR1_GPR1_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHx_GPR1_GPR1_LEN                                 RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHx_GPR1_ECNT (r) */
#define RBA_REG_GTM_TIMx_CHx_GPR1_ECNT_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMx_CHx_GPR1_ECNT_LEN                                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHx_CNT_CNT (r) */
#define RBA_REG_GTM_TIMx_CHx_CNT_CNT_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHx_CNT_CNT_LEN                                   RBA_REG_GTM_UL(24)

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

/* RBA_REG_GTM_TIMx_CHx_IRQ_NOTIFY_GPRZOFL (rwh) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_NOTIFY_GPRZOFL_POS                        RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIMx_CHx_IRQ_NOTIFY_GPRZOFL_LEN                        RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_TIMx_CHx_IRQ_EN_GPRZOFL_IRQ_EN (rw) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_EN_GPRZOFL_IRQ_EN_POS                     RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIMx_CHx_IRQ_EN_GPRZOFL_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_CNTOFL (w) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_CNTOFL_POS                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_CNTOFL_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_GPRZOFL (w) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_GPRZOFL_POS                   RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_GPRZOFL_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_TODET (w) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_TODET_POS                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_TODET_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_GLITCHDET (w) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_GLITCHDET_POS                 RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIMx_CHx_IRQ_FORCINT_TRG_GLITCHDET_LEN                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHx_IRQ_MODE_IRQ_MODE (rw) */
#define RBA_REG_GTM_TIMx_CHx_IRQ_MODE_IRQ_MODE_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHx_IRQ_MODE_IRQ_MODE_LEN                         RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_HOST_TRIG (w) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_HOST_TRIG_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_HOST_TRIG_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH0 (w) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH0_POS                         RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH0_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH1 (w) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH1_POS                         RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH1_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH2 (w) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH2_POS                         RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH2_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH3 (w) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH3_POS                         RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH3_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH4 (w) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH4_POS                         RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH4_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH5 (w) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH5_POS                         RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH5_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH6 (w) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH6_POS                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH6_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH7 (w) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH7_POS                         RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_RST_CH7_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL0 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL0_POS                      RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL0_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL1 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL1_POS                      RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL1_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL2 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL2_POS                      RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL2_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL3 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL3_POS                      RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL3_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL4 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL4_POS                      RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL4_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL5 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL5_POS                      RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL5_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL6 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL6_POS                      RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_TOMx_TGCx_GLB_CTRL_UPEN_CTRL6_LEN                      RBA_REG_GTM_UL(2)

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

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL4 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL4_POS                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL4_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL5 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL5_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL5_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL6 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL6_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL6_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL7 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL7_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_CTRL_ENDIS_CTRL7_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT0 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT0_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT1 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT1_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT1_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT2 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT2_POS                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT2_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT3 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT3_POS                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT3_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT4 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT4_POS                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT4_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT5 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT5_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT5_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT6 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT6_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT6_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT7 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT7_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCx_ENDIS_STAT_ENDIS_STAT7_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_ACT_TB_ACT_TB (rw) */
#define RBA_REG_GTM_TOMx_TGCx_ACT_TB_ACT_TB_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCx_ACT_TB_ACT_TB_LEN                            RBA_REG_GTM_UL(24)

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

/* RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT0 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT0_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT1 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT1_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT1_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT2 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT2_POS                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT2_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT3 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT3_POS                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT3_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT4 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT4_POS                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCx_OUTEN_STAT_OUTEN_STAT4_LEN                   RBA_REG_GTM_UL(2)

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

/* RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG4 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG4_POS                       RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG4_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG5 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG5_POS                       RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG5_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG6 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG6_POS                       RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG6_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG7 (rw) */
#define RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG7_POS                       RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCx_INT_TRIG_INT_TRIG7_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_CHx_CTRL_SL (rw) */
#define RBA_REG_GTM_TOMx_CHx_CTRL_SL_POS                                   RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_TOMx_CHx_CTRL_SL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_CTRL_CLK_SRC_SR (rw) */
#define RBA_REG_GTM_TOMx_CHx_CTRL_CLK_SRC_SR_POS                           RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_CHx_CTRL_CLK_SRC_SR_LEN                           RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TOMx_CHx_CTRL_RST_CCU0 (rw) */
#define RBA_REG_GTM_TOMx_CHx_CTRL_RST_CCU0_POS                             RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_TOMx_CHx_CTRL_RST_CCU0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_CTRL_TRIGOUT (rw) */
#define RBA_REG_GTM_TOMx_CHx_CTRL_TRIGOUT_POS                              RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TOMx_CHx_CTRL_TRIGOUT_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_CTRL_OSM (rw) */
#define RBA_REG_GTM_TOMx_CHx_CTRL_OSM_POS                                  RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_TOMx_CHx_CTRL_OSM_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_CTRL_SPEM (rw) */
#define RBA_REG_GTM_TOMx_CHx_CTRL_SPEM_POS                                 RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_TOMx_CHx_CTRL_SPEM_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_CTRL_GCM (rw) */
#define RBA_REG_GTM_TOMx_CHx_CTRL_GCM_POS                                  RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_TOMx_CHx_CTRL_GCM_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_CN0_CN0 (rw) */
#define RBA_REG_GTM_TOMx_CHx_CN0_CN0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHx_CN0_CN0_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TOMx_CHx_CM0_CM0 (rw) */
#define RBA_REG_GTM_TOMx_CHx_CM0_CM0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHx_CM0_CM0_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TOMx_CHx_SR0_SR0 (rw) */
#define RBA_REG_GTM_TOMx_CHx_SR0_SR0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHx_SR0_SR0_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TOMx_CHx_CM1_CM1 (rw) */
#define RBA_REG_GTM_TOMx_CHx_CM1_CM1_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHx_CM1_CM1_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TOMx_CHx_SR1_SR1 (rw) */
#define RBA_REG_GTM_TOMx_CHx_SR1_SR1_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHx_SR1_SR1_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TOMx_CHx_STAT_OL (r) */
#define RBA_REG_GTM_TOMx_CHx_STAT_OL_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHx_STAT_OL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_IRQ_NOTIFY_CCU0TC (rwh) */
#define RBA_REG_GTM_TOMx_CHx_IRQ_NOTIFY_CCU0TC_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHx_IRQ_NOTIFY_CCU0TC_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_IRQ_NOTIFY_CCU1TC (rwh) */
#define RBA_REG_GTM_TOMx_CHx_IRQ_NOTIFY_CCU1TC_POS                         RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TOMx_CHx_IRQ_NOTIFY_CCU1TC_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_IRQ_EN_CCU0TC_IRQ_EN (rw) */
#define RBA_REG_GTM_TOMx_CHx_IRQ_EN_CCU0TC_IRQ_EN_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHx_IRQ_EN_CCU0TC_IRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_IRQ_EN_CCU1TC_IRQ_EN (rw) */
#define RBA_REG_GTM_TOMx_CHx_IRQ_EN_CCU1TC_IRQ_EN_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TOMx_CHx_IRQ_EN_CCU1TC_IRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_IRQ_FORCINT_TRG_CCU0TC0 (w) */
#define RBA_REG_GTM_TOMx_CHx_IRQ_FORCINT_TRG_CCU0TC0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHx_IRQ_FORCINT_TRG_CCU0TC0_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_IRQ_FORCINT_TRG_CCU1TC0 (w) */
#define RBA_REG_GTM_TOMx_CHx_IRQ_FORCINT_TRG_CCU1TC0_POS                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TOMx_CHx_IRQ_FORCINT_TRG_CCU1TC0_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHx_IRQ_MODE_IRQ_MODE (rw) */
#define RBA_REG_GTM_TOMx_CHx_IRQ_MODE_IRQ_MODE_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHx_IRQ_MODE_IRQ_MODE_LEN                         RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_CHx_CTRL_TB12_SEL (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CTRL_TB12_SEL_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ATOMx_CHx_CTRL_TB12_SEL_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_CTRL_ARU_EN (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CTRL_ARU_EN_POS                              RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ATOMx_CHx_CTRL_ARU_EN_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_CTRL_ACB (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CTRL_ACB_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ATOMx_CHx_CTRL_ACB_LEN                                 RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_ATOMx_CHx_CTRL_CMP_CTRL (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CTRL_CMP_CTRL_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ATOMx_CHx_CTRL_CMP_CTRL_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_CTRL_SL (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CTRL_SL_POS                                  RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ATOMx_CHx_CTRL_SL_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_CTRL_CLK_SRC (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CTRL_CLK_SRC_POS                             RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ATOMx_CHx_CTRL_CLK_SRC_LEN                             RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_ATOMx_CHx_CTRL_WR_REQ (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CTRL_WR_REQ_POS                              RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ATOMx_CHx_CTRL_WR_REQ_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_CTRL_RST_CCU0 (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CTRL_RST_CCU0_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ATOMx_CHx_CTRL_RST_CCU0_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_CTRL_TRIGOUT (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CTRL_TRIGOUT_POS                             RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ATOMx_CHx_CTRL_TRIGOUT_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_CTRL_SLA (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CTRL_SLA_POS                                 RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ATOMx_CHx_CTRL_SLA_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_CTRL_OSM (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CTRL_OSM_POS                                 RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ATOMx_CHx_CTRL_OSM_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_CTRL_ABM (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CTRL_ABM_POS                                 RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ATOMx_CHx_CTRL_ABM_LEN                                 RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_ATOMx_CHx_CN0_CN0 (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CN0_CN0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHx_CN0_CN0_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ATOMx_CHx_CM0_CM0 (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CM0_CM0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHx_CM0_CM0_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ATOMx_CHx_SR0_SR0 (rw) */
#define RBA_REG_GTM_ATOMx_CHx_SR0_SR0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHx_SR0_SR0_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ATOMx_CHx_CM1_CM1 (rw) */
#define RBA_REG_GTM_ATOMx_CHx_CM1_CM1_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHx_CM1_CM1_LEN                                  RBA_REG_GTM_UL(24)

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

/* RBA_REG_GTM_ATOMx_CHx_IRQ_FORCINT_TRG_CCU1TC (w) */
#define RBA_REG_GTM_ATOMx_CHx_IRQ_FORCINT_TRG_CCU1TC_POS                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ATOMx_CHx_IRQ_FORCINT_TRG_CCU1TC_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHx_IRQ_MODE_IRQ_MODE (rw) */
#define RBA_REG_GTM_ATOMx_CHx_IRQ_MODE_IRQ_MODE_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHx_IRQ_MODE_IRQ_MODE_LEN                        RBA_REG_GTM_UL(2)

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

/* RBA_REG_GTM_FIFOx_CHx_START_ADDR_ADDR (rw) */
#define RBA_REG_GTM_FIFOx_CHx_START_ADDR_ADDR_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHx_START_ADDR_ADDR_LEN                          RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHx_UPPER_WM_ADDR (rw) */
#define RBA_REG_GTM_FIFOx_CHx_UPPER_WM_ADDR_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHx_UPPER_WM_ADDR_LEN                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHx_LOWER_WM_ADDR (rw) */
#define RBA_REG_GTM_FIFOx_CHx_LOWER_WM_ADDR_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHx_LOWER_WM_ADDR_LEN                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHx_STATUS_EMPTY (r) */
#define RBA_REG_GTM_FIFOx_CHx_STATUS_EMPTY_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHx_STATUS_EMPTY_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_STATUS_FULL (r) */
#define RBA_REG_GTM_FIFOx_CHx_STATUS_FULL_POS                              RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_FIFOx_CHx_STATUS_FULL_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_STATUS_LOW_WM (r) */
#define RBA_REG_GTM_FIFOx_CHx_STATUS_LOW_WM_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHx_STATUS_LOW_WM_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_STATUS_UP_WM (r) */
#define RBA_REG_GTM_FIFOx_CHx_STATUS_UP_WM_POS                             RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_FIFOx_CHx_STATUS_UP_WM_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_FILL_LEVEL_LEVEL (r) */
#define RBA_REG_GTM_FIFOx_CHx_FILL_LEVEL_LEVEL_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHx_FILL_LEVEL_LEVEL_LEN                         RBA_REG_GTM_UL(11)

/* RBA_REG_GTM_FIFOx_CHx_WR_PTR_ADDR (r) */
#define RBA_REG_GTM_FIFOx_CHx_WR_PTR_ADDR_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHx_WR_PTR_ADDR_LEN                              RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHx_RD_PTR_ADDR (r) */
#define RBA_REG_GTM_FIFOx_CHx_RD_PTR_ADDR_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHx_RD_PTR_ADDR_LEN                              RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHx_IRQ_NOTIFY_FIFO_EMPTY (rwh) */
#define RBA_REG_GTM_FIFOx_CHx_IRQ_NOTIFY_FIFO_EMPTY_POS                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHx_IRQ_NOTIFY_FIFO_EMPTY_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_IRQ_NOTIFY_FIFO_FULL (rwh) */
#define RBA_REG_GTM_FIFOx_CHx_IRQ_NOTIFY_FIFO_FULL_POS                     RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_FIFOx_CHx_IRQ_NOTIFY_FIFO_FULL_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_IRQ_NOTIFY_FIFO_LWM (rwh) */
#define RBA_REG_GTM_FIFOx_CHx_IRQ_NOTIFY_FIFO_LWM_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHx_IRQ_NOTIFY_FIFO_LWM_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_IRQ_NOTIFY_FIFO_UWM (rwh) */
#define RBA_REG_GTM_FIFOx_CHx_IRQ_NOTIFY_FIFO_UWM_POS                      RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_FIFOx_CHx_IRQ_NOTIFY_FIFO_UWM_LEN                      RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_FIFOx_CHx_IRQ_MODE_IRQ_MODE (rw) */
#define RBA_REG_GTM_FIFOx_CHx_IRQ_MODE_IRQ_MODE_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHx_IRQ_MODE_IRQ_MODE_LEN                        RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_FIFOx_CHx_IRQ_MODE_DMA_HYSTERESIS (rw) */
#define RBA_REG_GTM_FIFOx_CHx_IRQ_MODE_DMA_HYSTERESIS_POS                  RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHx_IRQ_MODE_DMA_HYSTERESIS_LEN                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHx_IRQ_MODE_DMA_HYST_DIR (rw) */
#define RBA_REG_GTM_FIFOx_CHx_IRQ_MODE_DMA_HYST_DIR_POS                    RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_FIFOx_CHx_IRQ_MODE_DMA_HYST_DIR_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_CTRL_EN (rw) */
#define RBA_REG_GTM_MCSx_CHx_CTRL_EN_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHx_CTRL_EN_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_CTRL_IRQ (r) */
#define RBA_REG_GTM_MCSx_CHx_CTRL_IRQ_POS                                  RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHx_CTRL_IRQ_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_CTRL_ERR (r) */
#define RBA_REG_GTM_MCSx_CHx_CTRL_ERR_POS                                  RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHx_CTRL_ERR_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_CTRL_CY (r) */
#define RBA_REG_GTM_MCSx_CHx_CTRL_CY_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCSx_CHx_CTRL_CY_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_CTRL_Z (r) */
#define RBA_REG_GTM_MCSx_CHx_CTRL_Z_POS                                    RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MCSx_CHx_CTRL_Z_LEN                                    RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_MCSx_CHx_PC_PC (rw) */
#define RBA_REG_GTM_MCSx_CHx_PC_PC_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHx_PC_PC_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_MCSx_CHx_R0_DATA (rw) */
#define RBA_REG_GTM_MCSx_CHx_R0_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHx_R0_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHx_R1_DATA (rw) */
#define RBA_REG_GTM_MCSx_CHx_R1_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHx_R1_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHx_R2_DATA (rw) */
#define RBA_REG_GTM_MCSx_CHx_R2_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHx_R2_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHx_R3_DATA (rw) */
#define RBA_REG_GTM_MCSx_CHx_R3_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHx_R3_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHx_R4_DATA (rw) */
#define RBA_REG_GTM_MCSx_CHx_R4_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHx_R4_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHx_R5_DATA (rw) */
#define RBA_REG_GTM_MCSx_CHx_R5_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHx_R5_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHx_R6_DATA (rw) */
#define RBA_REG_GTM_MCSx_CHx_R6_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHx_R6_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHx_R7_DATA (rw) */
#define RBA_REG_GTM_MCSx_CHx_R7_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHx_R7_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHx_ACB_ACB0 (r) */
#define RBA_REG_GTM_MCSx_CHx_ACB_ACB0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHx_ACB_ACB0_LEN                                  RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_MCSx_CHx_IRQ_NOTIFY_MCS_IRQ (rwh) */
#define RBA_REG_GTM_MCSx_CHx_IRQ_NOTIFY_MCS_IRQ_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHx_IRQ_NOTIFY_MCS_IRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_IRQ_NOTIFY_STK_ERR_IRQ (rwh) */
#define RBA_REG_GTM_MCSx_CHx_IRQ_NOTIFY_STK_ERR_IRQ_POS                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHx_IRQ_NOTIFY_STK_ERR_IRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_IRQ_NOTIFY_MEM_ERR_IRQ (rwh) */
#define RBA_REG_GTM_MCSx_CHx_IRQ_NOTIFY_MEM_ERR_IRQ_POS                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHx_IRQ_NOTIFY_MEM_ERR_IRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_IRQ_EN_MCS_IRQ_EN (rw) */
#define RBA_REG_GTM_MCSx_CHx_IRQ_EN_MCS_IRQ_EN_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHx_IRQ_EN_MCS_IRQ_EN_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_IRQ_EN_STK_ERR_IRQ_EN (rw) */
#define RBA_REG_GTM_MCSx_CHx_IRQ_EN_STK_ERR_IRQ_EN_POS                     RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHx_IRQ_EN_STK_ERR_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_IRQ_EN_MEM_ERR_IRQ_EN (rw) */
#define RBA_REG_GTM_MCSx_CHx_IRQ_EN_MEM_ERR_IRQ_EN_POS                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHx_IRQ_EN_MEM_ERR_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_IRQ_FORCINT_TRG_MCS_IRQ (w) */
#define RBA_REG_GTM_MCSx_CHx_IRQ_FORCINT_TRG_MCS_IRQ_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHx_IRQ_FORCINT_TRG_MCS_IRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_IRQ_FORCINT_TRG_STK_ERR_IRQ (w) */
#define RBA_REG_GTM_MCSx_CHx_IRQ_FORCINT_TRG_STK_ERR_IRQ_POS               RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHx_IRQ_FORCINT_TRG_STK_ERR_IRQ_LEN               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_IRQ_FORCINT_TRG_MEM_ERR_IRQ (w) */
#define RBA_REG_GTM_MCSx_CHx_IRQ_FORCINT_TRG_MEM_ERR_IRQ_POS               RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHx_IRQ_FORCINT_TRG_MEM_ERR_IRQ_LEN               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHx_IRQ_MODE_IRQ_MODE (rw) */
#define RBA_REG_GTM_MCSx_CHx_IRQ_MODE_IRQ_MODE_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHx_IRQ_MODE_IRQ_MODE_LEN                         RBA_REG_GTM_UL(2)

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

/* Compatibility macros */

/* RBA_REG_GTM_PSA0_PSA (RW) */
#define RBA_REG_GTM_PSA0_PSA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA0_PSA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA1_PSA (RW) */
#define RBA_REG_GTM_PSA1_PSA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA1_PSA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA2_PSA (RW) */
#define RBA_REG_GTM_PSA2_PSA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA2_PSA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA3_PSA (RW) */
#define RBA_REG_GTM_PSA3_PSA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA3_PSA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA4_PSA (RW) */
#define RBA_REG_GTM_PSA4_PSA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA4_PSA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA5_PSA (RW) */
#define RBA_REG_GTM_PSA5_PSA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA5_PSA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA6_PSA (RW) */
#define RBA_REG_GTM_PSA6_PSA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA6_PSA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA7_PSA (RW) */
#define RBA_REG_GTM_PSA7_PSA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA7_PSA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA8_PSA (RW) */
#define RBA_REG_GTM_PSA8_PSA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA8_PSA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA9_PSA (RW) */
#define RBA_REG_GTM_PSA9_PSA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA9_PSA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA10_PSA (RW) */
#define RBA_REG_GTM_PSA10_PSA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA10_PSA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA11_PSA (RW) */
#define RBA_REG_GTM_PSA11_PSA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA11_PSA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA12_PSA (RW) */
#define RBA_REG_GTM_PSA12_PSA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA12_PSA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA13_PSA (RW) */
#define RBA_REG_GTM_PSA13_PSA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA13_PSA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA14_PSA (RW) */
#define RBA_REG_GTM_PSA14_PSA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA14_PSA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA15_PSA (RW) */
#define RBA_REG_GTM_PSA15_PSA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA15_PSA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA16_PSA (RW) */
#define RBA_REG_GTM_PSA16_PSA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA16_PSA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA17_PSA (RW) */
#define RBA_REG_GTM_PSA17_PSA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA17_PSA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA18_PSA (RW) */
#define RBA_REG_GTM_PSA18_PSA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA18_PSA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA19_PSA (RW) */
#define RBA_REG_GTM_PSA19_PSA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA19_PSA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA20_PSA (RW) */
#define RBA_REG_GTM_PSA20_PSA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA20_PSA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA21_PSA (RW) */
#define RBA_REG_GTM_PSA21_PSA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA21_PSA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA22_PSA (RW) */
#define RBA_REG_GTM_PSA22_PSA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA22_PSA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA23_PSA (RW) */
#define RBA_REG_GTM_PSA23_PSA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA23_PSA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA24_PSA (RW) */
#define RBA_REG_GTM_PSA24_PSA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA24_PSA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA25_PSA (RW) */
#define RBA_REG_GTM_PSA25_PSA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA25_PSA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA26_PSA (RW) */
#define RBA_REG_GTM_PSA26_PSA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA26_PSA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA27_PSA (RW) */
#define RBA_REG_GTM_PSA27_PSA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA27_PSA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA28_PSA (RW) */
#define RBA_REG_GTM_PSA28_PSA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA28_PSA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA29_PSA (RW) */
#define RBA_REG_GTM_PSA29_PSA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA29_PSA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA30_PSA (RW) */
#define RBA_REG_GTM_PSA30_PSA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA30_PSA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PSA31_PSA (RW) */
#define RBA_REG_GTM_PSA31_PSA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSA31_PSA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA0_DLA (RW) */
#define RBA_REG_GTM_DLA0_DLA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA0_DLA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA1_DLA (RW) */
#define RBA_REG_GTM_DLA1_DLA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA1_DLA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA2_DLA (RW) */
#define RBA_REG_GTM_DLA2_DLA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA2_DLA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA3_DLA (RW) */
#define RBA_REG_GTM_DLA3_DLA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA3_DLA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA4_DLA (RW) */
#define RBA_REG_GTM_DLA4_DLA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA4_DLA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA5_DLA (RW) */
#define RBA_REG_GTM_DLA5_DLA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA5_DLA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA6_DLA (RW) */
#define RBA_REG_GTM_DLA6_DLA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA6_DLA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA7_DLA (RW) */
#define RBA_REG_GTM_DLA7_DLA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA7_DLA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA8_DLA (RW) */
#define RBA_REG_GTM_DLA8_DLA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA8_DLA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA9_DLA (RW) */
#define RBA_REG_GTM_DLA9_DLA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA9_DLA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA10_DLA (RW) */
#define RBA_REG_GTM_DLA10_DLA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA10_DLA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA11_DLA (RW) */
#define RBA_REG_GTM_DLA11_DLA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA11_DLA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA12_DLA (RW) */
#define RBA_REG_GTM_DLA12_DLA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA12_DLA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA13_DLA (RW) */
#define RBA_REG_GTM_DLA13_DLA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA13_DLA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA14_DLA (RW) */
#define RBA_REG_GTM_DLA14_DLA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA14_DLA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA15_DLA (RW) */
#define RBA_REG_GTM_DLA15_DLA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA15_DLA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA16_DLA (RW) */
#define RBA_REG_GTM_DLA16_DLA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA16_DLA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA17_DLA (RW) */
#define RBA_REG_GTM_DLA17_DLA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA17_DLA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA18_DLA (RW) */
#define RBA_REG_GTM_DLA18_DLA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA18_DLA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA19_DLA (RW) */
#define RBA_REG_GTM_DLA19_DLA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA19_DLA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA20_DLA (RW) */
#define RBA_REG_GTM_DLA20_DLA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA20_DLA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA21_DLA (RW) */
#define RBA_REG_GTM_DLA21_DLA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA21_DLA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA22_DLA (RW) */
#define RBA_REG_GTM_DLA22_DLA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA22_DLA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA23_DLA (RW) */
#define RBA_REG_GTM_DLA23_DLA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA23_DLA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA24_DLA (RW) */
#define RBA_REG_GTM_DLA24_DLA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA24_DLA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA25_DLA (RW) */
#define RBA_REG_GTM_DLA25_DLA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA25_DLA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA26_DLA (RW) */
#define RBA_REG_GTM_DLA26_DLA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA26_DLA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA27_DLA (RW) */
#define RBA_REG_GTM_DLA27_DLA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA27_DLA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA28_DLA (RW) */
#define RBA_REG_GTM_DLA28_DLA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA28_DLA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA29_DLA (RW) */
#define RBA_REG_GTM_DLA29_DLA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA29_DLA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA30_DLA (RW) */
#define RBA_REG_GTM_DLA30_DLA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA30_DLA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DLA31_DLA (RW) */
#define RBA_REG_GTM_DLA31_DLA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DLA31_DLA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_NA0_DB (RW) */
#define RBA_REG_GTM_NA0_DB_POS                                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA0_DB_LEN                                             RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA0_DW (W) */
#define RBA_REG_GTM_NA0_DW_POS                                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA0_DW_LEN                                             RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA1_DB (RW) */
#define RBA_REG_GTM_NA1_DB_POS                                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA1_DB_LEN                                             RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA1_DW (W) */
#define RBA_REG_GTM_NA1_DW_POS                                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA1_DW_LEN                                             RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA2_DB (RW) */
#define RBA_REG_GTM_NA2_DB_POS                                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA2_DB_LEN                                             RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA2_DW (W) */
#define RBA_REG_GTM_NA2_DW_POS                                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA2_DW_LEN                                             RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA3_DB (RW) */
#define RBA_REG_GTM_NA3_DB_POS                                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA3_DB_LEN                                             RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA3_DW (W) */
#define RBA_REG_GTM_NA3_DW_POS                                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA3_DW_LEN                                             RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA4_DB (RW) */
#define RBA_REG_GTM_NA4_DB_POS                                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA4_DB_LEN                                             RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA4_DW (W) */
#define RBA_REG_GTM_NA4_DW_POS                                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA4_DW_LEN                                             RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA5_DB (RW) */
#define RBA_REG_GTM_NA5_DB_POS                                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA5_DB_LEN                                             RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA5_DW (W) */
#define RBA_REG_GTM_NA5_DW_POS                                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA5_DW_LEN                                             RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA6_DB (RW) */
#define RBA_REG_GTM_NA6_DB_POS                                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA6_DB_LEN                                             RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA6_DW (W) */
#define RBA_REG_GTM_NA6_DW_POS                                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA6_DW_LEN                                             RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA7_DB (RW) */
#define RBA_REG_GTM_NA7_DB_POS                                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA7_DB_LEN                                             RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA7_DW (W) */
#define RBA_REG_GTM_NA7_DW_POS                                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA7_DW_LEN                                             RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA8_DB (RW) */
#define RBA_REG_GTM_NA8_DB_POS                                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA8_DB_LEN                                             RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA8_DW (W) */
#define RBA_REG_GTM_NA8_DW_POS                                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA8_DW_LEN                                             RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA9_DB (RW) */
#define RBA_REG_GTM_NA9_DB_POS                                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA9_DB_LEN                                             RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA9_DW (W) */
#define RBA_REG_GTM_NA9_DW_POS                                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA9_DW_LEN                                             RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA10_DB (RW) */
#define RBA_REG_GTM_NA10_DB_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA10_DB_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA10_DW (W) */
#define RBA_REG_GTM_NA10_DW_POS                                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA10_DW_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA11_DB (RW) */
#define RBA_REG_GTM_NA11_DB_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA11_DB_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA11_DW (W) */
#define RBA_REG_GTM_NA11_DW_POS                                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA11_DW_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA12_DB (RW) */
#define RBA_REG_GTM_NA12_DB_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA12_DB_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA12_DW (W) */
#define RBA_REG_GTM_NA12_DW_POS                                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA12_DW_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA13_DB (RW) */
#define RBA_REG_GTM_NA13_DB_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA13_DB_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA13_DW (W) */
#define RBA_REG_GTM_NA13_DW_POS                                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA13_DW_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA14_DB (RW) */
#define RBA_REG_GTM_NA14_DB_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA14_DB_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA14_DW (W) */
#define RBA_REG_GTM_NA14_DW_POS                                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA14_DW_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA15_DB (RW) */
#define RBA_REG_GTM_NA15_DB_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA15_DB_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA15_DW (W) */
#define RBA_REG_GTM_NA15_DW_POS                                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA15_DW_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA16_DB (RW) */
#define RBA_REG_GTM_NA16_DB_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA16_DB_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA16_DW (W) */
#define RBA_REG_GTM_NA16_DW_POS                                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA16_DW_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA17_DB (RW) */
#define RBA_REG_GTM_NA17_DB_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA17_DB_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA17_DW (W) */
#define RBA_REG_GTM_NA17_DW_POS                                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA17_DW_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA18_DB (RW) */
#define RBA_REG_GTM_NA18_DB_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA18_DB_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA18_DW (W) */
#define RBA_REG_GTM_NA18_DW_POS                                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA18_DW_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA19_DB (RW) */
#define RBA_REG_GTM_NA19_DB_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA19_DB_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA19_DW (W) */
#define RBA_REG_GTM_NA19_DW_POS                                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA19_DW_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA20_DB (RW) */
#define RBA_REG_GTM_NA20_DB_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA20_DB_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA20_DW (W) */
#define RBA_REG_GTM_NA20_DW_POS                                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA20_DW_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA21_DB (RW) */
#define RBA_REG_GTM_NA21_DB_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA21_DB_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA21_DW (W) */
#define RBA_REG_GTM_NA21_DW_POS                                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA21_DW_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA22_DB (RW) */
#define RBA_REG_GTM_NA22_DB_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA22_DB_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA22_DW (W) */
#define RBA_REG_GTM_NA22_DW_POS                                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA22_DW_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA23_DB (RW) */
#define RBA_REG_GTM_NA23_DB_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA23_DB_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA23_DW (W) */
#define RBA_REG_GTM_NA23_DW_POS                                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA23_DW_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA24_DB (RW) */
#define RBA_REG_GTM_NA24_DB_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA24_DB_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA24_DW (W) */
#define RBA_REG_GTM_NA24_DW_POS                                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA24_DW_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA25_DB (RW) */
#define RBA_REG_GTM_NA25_DB_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA25_DB_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA25_DW (W) */
#define RBA_REG_GTM_NA25_DW_POS                                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA25_DW_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA26_DB (RW) */
#define RBA_REG_GTM_NA26_DB_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA26_DB_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA26_DW (W) */
#define RBA_REG_GTM_NA26_DW_POS                                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA26_DW_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA27_DB (RW) */
#define RBA_REG_GTM_NA27_DB_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA27_DB_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA27_DW (W) */
#define RBA_REG_GTM_NA27_DW_POS                                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA27_DW_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA28_DB (RW) */
#define RBA_REG_GTM_NA28_DB_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA28_DB_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA28_DW (W) */
#define RBA_REG_GTM_NA28_DW_POS                                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA28_DW_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA29_DB (RW) */
#define RBA_REG_GTM_NA29_DB_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA29_DB_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA29_DW (W) */
#define RBA_REG_GTM_NA29_DW_POS                                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA29_DW_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA30_DB (RW) */
#define RBA_REG_GTM_NA30_DB_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA30_DB_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA30_DW (W) */
#define RBA_REG_GTM_NA30_DW_POS                                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA30_DW_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA31_DB (RW) */
#define RBA_REG_GTM_NA31_DB_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_NA31_DB_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_NA31_DW (W) */
#define RBA_REG_GTM_NA31_DW_POS                                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_NA31_DW_LEN                                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DTA0_DTA (RW) */
#define RBA_REG_GTM_DTA0_DTA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA0_DTA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA1_DTA (RW) */
#define RBA_REG_GTM_DTA1_DTA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA1_DTA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA2_DTA (RW) */
#define RBA_REG_GTM_DTA2_DTA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA2_DTA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA3_DTA (RW) */
#define RBA_REG_GTM_DTA3_DTA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA3_DTA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA4_DTA (RW) */
#define RBA_REG_GTM_DTA4_DTA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA4_DTA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA5_DTA (RW) */
#define RBA_REG_GTM_DTA5_DTA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA5_DTA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA6_DTA (RW) */
#define RBA_REG_GTM_DTA6_DTA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA6_DTA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA7_DTA (RW) */
#define RBA_REG_GTM_DTA7_DTA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA7_DTA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA8_DTA (RW) */
#define RBA_REG_GTM_DTA8_DTA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA8_DTA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA9_DTA (RW) */
#define RBA_REG_GTM_DTA9_DTA_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA9_DTA_LEN                                           RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA10_DTA (RW) */
#define RBA_REG_GTM_DTA10_DTA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA10_DTA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA11_DTA (RW) */
#define RBA_REG_GTM_DTA11_DTA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA11_DTA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA12_DTA (RW) */
#define RBA_REG_GTM_DTA12_DTA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA12_DTA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA13_DTA (RW) */
#define RBA_REG_GTM_DTA13_DTA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA13_DTA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA14_DTA (RW) */
#define RBA_REG_GTM_DTA14_DTA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA14_DTA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA15_DTA (RW) */
#define RBA_REG_GTM_DTA15_DTA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA15_DTA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA16_DTA (RW) */
#define RBA_REG_GTM_DTA16_DTA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA16_DTA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA17_DTA (RW) */
#define RBA_REG_GTM_DTA17_DTA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA17_DTA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA18_DTA (RW) */
#define RBA_REG_GTM_DTA18_DTA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA18_DTA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA19_DTA (RW) */
#define RBA_REG_GTM_DTA19_DTA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA19_DTA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA20_DTA (RW) */
#define RBA_REG_GTM_DTA20_DTA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA20_DTA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA21_DTA (RW) */
#define RBA_REG_GTM_DTA21_DTA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA21_DTA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA22_DTA (RW) */
#define RBA_REG_GTM_DTA22_DTA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA22_DTA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA23_DTA (RW) */
#define RBA_REG_GTM_DTA23_DTA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA23_DTA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA24_DTA (RW) */
#define RBA_REG_GTM_DTA24_DTA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA24_DTA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA25_DTA (RW) */
#define RBA_REG_GTM_DTA25_DTA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA25_DTA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA26_DTA (RW) */
#define RBA_REG_GTM_DTA26_DTA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA26_DTA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA27_DTA (RW) */
#define RBA_REG_GTM_DTA27_DTA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA27_DTA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA28_DTA (RW) */
#define RBA_REG_GTM_DTA28_DTA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA28_DTA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA29_DTA (RW) */
#define RBA_REG_GTM_DTA29_DTA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA29_DTA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA30_DTA (RW) */
#define RBA_REG_GTM_DTA30_DTA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA30_DTA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DTA31_DTA (RW) */
#define RBA_REG_GTM_DTA31_DTA_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DTA31_DTA_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_PDT_T0_DB (RW) */
#define RBA_REG_GTM_PDT_T0_DB_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T0_DB_LEN                                          RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T0_DW (RW) */
#define RBA_REG_GTM_PDT_T0_DW_POS                                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T0_DW_LEN                                          RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T1_DB (RW) */
#define RBA_REG_GTM_PDT_T1_DB_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T1_DB_LEN                                          RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T1_DW (RW) */
#define RBA_REG_GTM_PDT_T1_DW_POS                                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T1_DW_LEN                                          RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T2_DB (RW) */
#define RBA_REG_GTM_PDT_T2_DB_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T2_DB_LEN                                          RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T2_DW (RW) */
#define RBA_REG_GTM_PDT_T2_DW_POS                                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T2_DW_LEN                                          RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T3_DB (RW) */
#define RBA_REG_GTM_PDT_T3_DB_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T3_DB_LEN                                          RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T3_DW (RW) */
#define RBA_REG_GTM_PDT_T3_DW_POS                                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T3_DW_LEN                                          RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T4_DB (RW) */
#define RBA_REG_GTM_PDT_T4_DB_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T4_DB_LEN                                          RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T4_DW (RW) */
#define RBA_REG_GTM_PDT_T4_DW_POS                                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T4_DW_LEN                                          RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T5_DB (RW) */
#define RBA_REG_GTM_PDT_T5_DB_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T5_DB_LEN                                          RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T5_DW (RW) */
#define RBA_REG_GTM_PDT_T5_DW_POS                                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T5_DW_LEN                                          RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T6_DB (RW) */
#define RBA_REG_GTM_PDT_T6_DB_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T6_DB_LEN                                          RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T6_DW (RW) */
#define RBA_REG_GTM_PDT_T6_DW_POS                                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T6_DW_LEN                                          RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T7_DB (RW) */
#define RBA_REG_GTM_PDT_T7_DB_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T7_DB_LEN                                          RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T7_DW (RW) */
#define RBA_REG_GTM_PDT_T7_DW_POS                                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T7_DW_LEN                                          RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T8_DB (RW) */
#define RBA_REG_GTM_PDT_T8_DB_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T8_DB_LEN                                          RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T8_DW (RW) */
#define RBA_REG_GTM_PDT_T8_DW_POS                                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T8_DW_LEN                                          RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T9_DB (RW) */
#define RBA_REG_GTM_PDT_T9_DB_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T9_DB_LEN                                          RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T9_DW (RW) */
#define RBA_REG_GTM_PDT_T9_DW_POS                                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T9_DW_LEN                                          RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T10_DB (RW) */
#define RBA_REG_GTM_PDT_T10_DB_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T10_DB_LEN                                         RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T10_DW (RW) */
#define RBA_REG_GTM_PDT_T10_DW_POS                                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T10_DW_LEN                                         RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T11_DB (RW) */
#define RBA_REG_GTM_PDT_T11_DB_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T11_DB_LEN                                         RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T11_DW (RW) */
#define RBA_REG_GTM_PDT_T11_DW_POS                                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T11_DW_LEN                                         RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T12_DB (RW) */
#define RBA_REG_GTM_PDT_T12_DB_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T12_DB_LEN                                         RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T12_DW (RW) */
#define RBA_REG_GTM_PDT_T12_DW_POS                                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T12_DW_LEN                                         RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T13_DB (RW) */
#define RBA_REG_GTM_PDT_T13_DB_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T13_DB_LEN                                         RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T13_DW (RW) */
#define RBA_REG_GTM_PDT_T13_DW_POS                                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T13_DW_LEN                                         RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T14_DB (RW) */
#define RBA_REG_GTM_PDT_T14_DB_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T14_DB_LEN                                         RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T14_DW (RW) */
#define RBA_REG_GTM_PDT_T14_DW_POS                                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T14_DW_LEN                                         RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T15_DB (RW) */
#define RBA_REG_GTM_PDT_T15_DB_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T15_DB_LEN                                         RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T15_DW (RW) */
#define RBA_REG_GTM_PDT_T15_DW_POS                                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T15_DW_LEN                                         RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T16_DB (RW) */
#define RBA_REG_GTM_PDT_T16_DB_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T16_DB_LEN                                         RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T16_DW (RW) */
#define RBA_REG_GTM_PDT_T16_DW_POS                                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T16_DW_LEN                                         RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T17_DB (RW) */
#define RBA_REG_GTM_PDT_T17_DB_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T17_DB_LEN                                         RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T17_DW (RW) */
#define RBA_REG_GTM_PDT_T17_DW_POS                                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T17_DW_LEN                                         RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T18_DB (RW) */
#define RBA_REG_GTM_PDT_T18_DB_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T18_DB_LEN                                         RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T18_DW (RW) */
#define RBA_REG_GTM_PDT_T18_DW_POS                                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T18_DW_LEN                                         RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T19_DB (RW) */
#define RBA_REG_GTM_PDT_T19_DB_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T19_DB_LEN                                         RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T19_DW (RW) */
#define RBA_REG_GTM_PDT_T19_DW_POS                                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T19_DW_LEN                                         RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T20_DB (RW) */
#define RBA_REG_GTM_PDT_T20_DB_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T20_DB_LEN                                         RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T20_DW (RW) */
#define RBA_REG_GTM_PDT_T20_DW_POS                                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T20_DW_LEN                                         RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T21_DB (RW) */
#define RBA_REG_GTM_PDT_T21_DB_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T21_DB_LEN                                         RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T21_DW (RW) */
#define RBA_REG_GTM_PDT_T21_DW_POS                                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T21_DW_LEN                                         RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T22_DB (RW) */
#define RBA_REG_GTM_PDT_T22_DB_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T22_DB_LEN                                         RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T22_DW (RW) */
#define RBA_REG_GTM_PDT_T22_DW_POS                                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T22_DW_LEN                                         RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T23_DB (RW) */
#define RBA_REG_GTM_PDT_T23_DB_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T23_DB_LEN                                         RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T23_DW (RW) */
#define RBA_REG_GTM_PDT_T23_DW_POS                                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T23_DW_LEN                                         RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T24_DB (RW) */
#define RBA_REG_GTM_PDT_T24_DB_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T24_DB_LEN                                         RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T24_DW (RW) */
#define RBA_REG_GTM_PDT_T24_DW_POS                                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T24_DW_LEN                                         RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T25_DB (RW) */
#define RBA_REG_GTM_PDT_T25_DB_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T25_DB_LEN                                         RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T25_DW (RW) */
#define RBA_REG_GTM_PDT_T25_DW_POS                                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T25_DW_LEN                                         RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T26_DB (RW) */
#define RBA_REG_GTM_PDT_T26_DB_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T26_DB_LEN                                         RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T26_DW (RW) */
#define RBA_REG_GTM_PDT_T26_DW_POS                                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T26_DW_LEN                                         RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T27_DB (RW) */
#define RBA_REG_GTM_PDT_T27_DB_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T27_DB_LEN                                         RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T27_DW (RW) */
#define RBA_REG_GTM_PDT_T27_DW_POS                                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T27_DW_LEN                                         RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T28_DB (RW) */
#define RBA_REG_GTM_PDT_T28_DB_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T28_DB_LEN                                         RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T28_DW (RW) */
#define RBA_REG_GTM_PDT_T28_DW_POS                                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T28_DW_LEN                                         RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T29_DB (RW) */
#define RBA_REG_GTM_PDT_T29_DB_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T29_DB_LEN                                         RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T29_DW (RW) */
#define RBA_REG_GTM_PDT_T29_DW_POS                                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T29_DW_LEN                                         RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T30_DB (RW) */
#define RBA_REG_GTM_PDT_T30_DB_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T30_DB_LEN                                         RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T30_DW (RW) */
#define RBA_REG_GTM_PDT_T30_DW_POS                                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T30_DW_LEN                                         RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_PDT_T31_DB (RW) */
#define RBA_REG_GTM_PDT_T31_DB_POS                                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PDT_T31_DB_LEN                                         RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_PDT_T31_DW (RW) */
#define RBA_REG_GTM_PDT_T31_DW_POS                                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_PDT_T31_DW_LEN                                         RBA_REG_GTM_UL(10)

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

#define RBA_REG_GTM_DPLL_RAM_INI_INIT_1b_POS                               RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_1b_LEN                               RBA_REG_GTM_UL(1)

/* End of Compatibility */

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
